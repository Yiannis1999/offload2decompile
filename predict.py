import os

import torch
from ipynb.fs.defs.offload2decompile import preprocess_binary, reconstruct_source
from transformers import AutoModelForSeq2SeqLM, AutoTokenizer

from flex_attention_patch import patch_t5_with_flex_attention

BIN_DIR = "data/test/bin"
PREDS_DIR = "preds"


if __name__ == "__main__":
    tokenizer = AutoTokenizer.from_pretrained("model")

    model = AutoModelForSeq2SeqLM.from_pretrained("model", dtype=torch.bfloat16).to("cuda").eval()
    model = patch_t5_with_flex_attention(model)

    special_ids = {tokenizer.pad_token_id, tokenizer.unk_token_id, tokenizer.eos_token_id}
    os.makedirs(PREDS_DIR, exist_ok=True)

    for bin_name in os.listdir(BIN_DIR):
        bin_path = os.path.join(BIN_DIR, bin_name)
        pred_path = os.path.join(PREDS_DIR, f"{bin_name}.c")

        if os.path.exists(pred_path):
            print(f"Prediction already exists for {bin_name}")
            continue

        input_text = preprocess_binary(bin_path)
        inputs = tokenizer(input_text, return_tensors="pt")
        input_ids = inputs.input_ids.to("cuda")

        with torch.inference_mode():
            outputs = model.generate(
                input_ids=input_ids,
                num_beams=4,
            )

        output_tokens = outputs[0].tolist()
        clean_output = [token_id for token_id in output_tokens if token_id not in special_ids]
        generated_text = tokenizer.decode(clean_output)
        generated_src = reconstruct_source(generated_text, bin_path)

        with open(pred_path, "w", encoding="utf-8") as f:
            f.write(generated_src)

        print(f"Generated prediction for {bin_name}")
