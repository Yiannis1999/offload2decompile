import math

import torch
from torch import nn
from torch.nn.attention.flex_attention import flex_attention
from transformers import T5ForConditionalGeneration
from transformers.models.t5.modeling_t5 import T5Attention


@torch.compile(dynamic=True)
def _flex_enc(q, k, v, bias_w, bucket_map, mask_qk, mask_1d, num_buckets_half):
    def score_mod(score, b, h, q_idx, kv_idx):
        if mask_qk is not None:
            score = score + mask_qk[b, q_idx, kv_idx]
        elif mask_1d is not None:
            score = score + mask_1d[b, kv_idx]

        if bias_w is not None:
            rel = kv_idx - q_idx
            bucket = bucket_map[torch.clamp(rel.abs(), max=32767)]
            bucket = torch.where(rel > 0, bucket + num_buckets_half, bucket)
            score = score + bias_w[bucket, h]

        return score

    return flex_attention(q, k, v, score_mod=score_mod, scale=1.0)


@torch.compile(dynamic=True)
def _flex_dec_self(q, k, v, bias_w, bucket_map, mask_qk, mask_1d):
    def score_mod(score, b, h, q_idx, kv_idx):
        if mask_qk is not None:
            score = score + mask_qk[b, q_idx, kv_idx]
        elif mask_1d is not None:
            score = score + mask_1d[b, kv_idx]

        score = torch.where(q_idx >= kv_idx, score, float("-inf"))

        if bias_w is not None:
            rel = kv_idx - q_idx
            bucket = bucket_map[torch.clamp(torch.where(rel < 0, -rel, 0), max=32767)]
            score = score + bias_w[bucket, h]

        return score

    return flex_attention(q, k, v, score_mod=score_mod, scale=1.0)


@torch.compile(dynamic=True)
def _flex_cross(q, k, v, mask_qk, mask_1d):
    def score_mod(score, b, h, q_idx, kv_idx):
        if mask_qk is not None:
            score = score + mask_qk[b, q_idx, kv_idx]
        elif mask_1d is not None:
            score = score + mask_1d[b, kv_idx]
        return score

    return flex_attention(q, k, v, score_mod=score_mod, scale=1.0)


class FlexT5Attention(nn.Module):
    def __init__(self, original_attn: T5Attention, *, is_causal: bool):
        super().__init__()
        self.is_causal = is_causal
        self.is_decoder = original_attn.is_decoder
        self.is_cross_attention = self.is_decoder and not is_causal

        self.n_heads = original_attn.n_heads
        self.head_dim = original_attn.key_value_proj_dim
        self.inner_dim = original_attn.inner_dim

        self.q = original_attn.q
        self.k = original_attn.k
        self.v = original_attn.v
        self.o = original_attn.o
        self._stock_forward = original_attn.forward

        self.bias_owner_ref = None
        self.is_bidir = not is_causal

        device = original_attn.q.weight.device
        rel_bias = getattr(original_attn, "relative_attention_bias", None)
        if rel_bias is not None:
            self.relative_attention_bias = rel_bias
            self.num_buckets = int(original_attn.relative_attention_num_buckets)
            self.max_distance = int(original_attn.relative_attention_max_distance)

            self.register_buffer("bucket_map", self._build_bucket_map().to(device), persistent=False)

            half = self.num_buckets // 2 if self.is_bidir else self.num_buckets
            self.register_buffer(
                "num_buckets_half",
                torch.tensor(half, dtype=torch.int32, device=device),
                persistent=False,
            )
        else:
            self.relative_attention_bias = None
            self.register_buffer("bucket_map", torch.empty(0, dtype=torch.int32, device=device), persistent=False)
            self.register_buffer("num_buckets_half", torch.tensor(0, dtype=torch.int32, device=device), persistent=False)

    def _build_bucket_map(self, max_seq_len: int = 32768):
        rel = torch.arange(max_seq_len, dtype=torch.float32)
        num_buckets = self.num_buckets // 2 if self.is_bidir else self.num_buckets
        max_exact = num_buckets // 2

        small = rel < max_exact
        safe_rel = torch.clamp(rel, min=1.0)
        large = max_exact + (torch.log(safe_rel / max_exact) / math.log(self.max_distance / max_exact) * (num_buckets - max_exact))
        large = torch.clamp(large.to(torch.int32), max=num_buckets - 1)
        return torch.where(small, rel.to(torch.int32), large)

    def _shape(self, x):
        batch, seq_len = x.shape[:2]
        return x.view(batch, seq_len, self.n_heads, self.head_dim).transpose(1, 2)

    def _extract_masks(self, mask, q_len, kv_len):
        if isinstance(mask, tuple):
            mask = mask[0]
        if mask is None:
            return None, None

        while mask.dim() < 4:
            mask = mask.unsqueeze(1)

        # [B, 1, 1, K] -> broadcastable 1D mask
        if mask.shape[2] == 1:
            return None, mask[:, 0, 0, :kv_len]

        # [B, 1, Q, K] -> full q x k mask
        mask_qk = mask[:, 0, :q_len, :kv_len]
        return mask_qk, None

    def forward(
        self,
        hidden_states,
        mask=None,
        key_value_states=None,
        position_bias=None,
        past_key_value=None,
        use_cache=False,
        output_attentions=False,
        **kwargs,
    ):
        q_len = hidden_states.shape[1]

        if not self.is_decoder:
            use_cache = False
            past_key_value = None
        elif past_key_value is None:
            past_key_value = kwargs.get("past_key_values")

        pb = position_bias[0] if isinstance(position_bias, tuple) else position_bias

        use_flex = q_len > 1 and not use_cache and not output_attentions and (pb is None or pb.numel() == 0) and past_key_value is None

        if not use_flex:
            return self._stock_forward(
                hidden_states,
                mask=mask,
                key_value_states=key_value_states,
                position_bias=position_bias,
                past_key_value=past_key_value,
                use_cache=use_cache,
                output_attentions=output_attentions,
                **kwargs,
            )

        batch = hidden_states.shape[0]
        q = self._shape(self.q(hidden_states)).contiguous()

        kv_states = key_value_states if self.is_cross_attention else hidden_states
        kv_len = kv_states.shape[1]
        k = self._shape(self.k(kv_states)).contiguous()
        v = self._shape(self.v(kv_states)).contiguous()

        mask_qk, mask_1d = self._extract_masks(mask, q_len, kv_len)
        if mask_qk is not None:
            mask_qk = mask_qk.to(q.dtype)
        if mask_1d is not None:
            mask_1d = mask_1d.to(q.dtype)

        src = self.bias_owner_ref[0] if self.bias_owner_ref is not None else self
        bias_w = src.relative_attention_bias.weight if src.relative_attention_bias is not None else None
        if bias_w is not None:
            bias_w = bias_w.to(q.dtype)

        if self.is_cross_attention:
            attn_out = _flex_cross(q, k, v, mask_qk, mask_1d)
        elif self.is_causal:
            attn_out = _flex_dec_self(q, k, v, bias_w, src.bucket_map, mask_qk, mask_1d)
        else:
            attn_out = _flex_enc(q, k, v, bias_w, src.bucket_map, mask_qk, mask_1d, src.num_buckets_half)

        attn_out = self.o(attn_out.transpose(1, 2).contiguous().view(batch, q_len, self.inner_dim))
        return attn_out, torch.empty(0, device=q.device)


def patch_t5_with_flex_attention(model: T5ForConditionalGeneration) -> T5ForConditionalGeneration:
    def patch_stack(blocks, layer_idx, attn_name, *, is_causal):
        shared_bias = None
        for block in blocks:
            layer = block.layer[layer_idx]
            orig = getattr(layer, attn_name)
            mod = FlexT5Attention(orig, is_causal=is_causal)

            if shared_bias is None and mod.relative_attention_bias is not None:
                shared_bias = mod
            elif shared_bias is not None:
                mod.bias_owner_ref = [shared_bias]

            setattr(layer, attn_name, mod)

    patch_stack(model.encoder.block, 0, "SelfAttention", is_causal=False)
    patch_stack(model.decoder.block, 0, "SelfAttention", is_causal=True)
    patch_stack(model.decoder.block, 1, "EncDecAttention", is_causal=False)
    return model
