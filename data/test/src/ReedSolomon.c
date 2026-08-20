#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static int pp[9] = {1, 0, 1, 1, 1, 0, 0, 0, 1};
static int alpha_to[256], index_of[256], gg[17];
static int recd[255], data[239], bb[16];
static inited = 0;
static void generate_gf() {
  register int i, mask;
  mask = 1;
  alpha_to[8] = 0;
  for (i = 0; i < 8; i++) {
    alpha_to[i] = mask;
    index_of[alpha_to[i]] = i;
    if (pp[i] != 0)
      alpha_to[8] ^= mask;
    mask <<= 1;
  }
  index_of[alpha_to[8]] = 8;
  mask >>= 1;
  for (i = 9; i < 255; i++) {
    if (alpha_to[i - 1] >= mask)
      alpha_to[i] = alpha_to[8] ^ ((alpha_to[i - 1] ^ mask) << 1);
    else
      alpha_to[i] = alpha_to[i - 1] << 1;
    index_of[alpha_to[i]] = i;
  }
  index_of[0] = -1;
}
static void gen_poly() {
  register int i, j;
  gg[0] = 2;
  gg[1] = 1;
  for (i = 2; i <= 16; i++) {
    gg[i] = 1;
    for (j = i - 1; j > 0; j--)
      if (gg[j] != 0)
        gg[j] = gg[j - 1] ^ alpha_to[(index_of[gg[j]] + i) % 255];
      else
        gg[j] = gg[j - 1];
    gg[0] = alpha_to[(index_of[gg[0]] + i) % 255];
  }
  for (i = 0; i <= 16; i++)
    gg[i] = index_of[gg[i]];
}
static void encode_rs() {
  register int i, j;
  int feedback;
  for (i = 0; i < 16; i++)
    bb[i] = 0;
  for (i = 238; i >= 0; i--) {
    feedback = index_of[data[i] ^ bb[15]];
    if (feedback != -1) {
      for (j = 15; j > 0; j--)
        if (gg[j] != -1)
          bb[j] = bb[j - 1] ^ alpha_to[(gg[j] + feedback) % 255];
        else
          bb[j] = bb[j - 1];
      bb[0] = alpha_to[(gg[0] + feedback) % 255];
    } else {
      for (j = 15; j > 0; j--)
        bb[j] = bb[j - 1];
      bb[0] = 0;
    };
  };
};
static void decode_rs() {
  register int i, j, u, q;
  int elp[18][16], d[18], l[18], u_lu[18], s[17];
  int count = 0, syn_error = 0, root[8], loc[8], z[9], err[255], reg[9];
  for (i = 1; i <= 16; i++) {
    s[i] = 0;
    for (j = 0; j < 255; j++)
      if (recd[j] != -1)
        s[i] ^= alpha_to[(recd[j] + i * j) % 255];
    if (s[i] != 0)
      syn_error = 1;
    s[i] = index_of[s[i]];
  };
  if (syn_error) {
    d[0] = 0;
    d[1] = s[1];
    elp[0][0] = 0;
    elp[1][0] = 1;
    for (i = 1; i < 16; i++) {
      elp[0][i] = -1;
      elp[1][i] = 0;
    }
    l[0] = 0;
    l[1] = 0;
    u_lu[0] = -1;
    u_lu[1] = 0;
    u = 0;
    do {
      u++;
      if (d[u] == -1) {
        l[1 + u] = l[u];
        for (i = 0; i <= l[u]; i++) {
          elp[1 + u][i] = elp[u][i];
          elp[u][i] = index_of[elp[u][i]];
        }
      } else {
        q = u - 1;
        while ((d[q] == -1) && (q > 0))
          q--;
        if (q > 0) {
          j = q;
          do {
            j--;
            if ((d[j] != -1) && (u_lu[q] < u_lu[j]))
              q = j;
          } while (j > 0);
        };
        if (l[u] > l[q] + u - q)
          l[1 + u] = l[u];
        else
          l[1 + u] = l[q] + u - q;
        for (i = 0; i < 16; i++)
          elp[1 + u][i] = 0;
        for (i = 0; i <= l[q]; i++)
          if (elp[q][i] != -1)
            elp[1 + u][i + u - q] = alpha_to[(255 + d[u] - d[q] + elp[q][i]) % 255];
        for (i = 0; i <= l[u]; i++) {
          elp[1 + u][i] ^= elp[u][i];
          elp[u][i] = index_of[elp[u][i]];
        }
      }
      u_lu[1 + u] = u - l[1 + u];
      if (u < 16) {
        if (s[1 + u] != -1)
          d[1 + u] = alpha_to[s[1 + u]];
        else
          d[1 + u] = 0;
        for (i = 1; i <= l[1 + u]; i++)
          if ((s[1 + u - i] != -1) && (elp[1 + u][i] != 0))
            d[1 + u] ^= alpha_to[(s[1 + u - i] + index_of[elp[1 + u][i]]) % 255];
        d[1 + u] = index_of[d[1 + u]];
      }
    } while ((u < 16) && (l[1 + u] <= 8));
    u++;
    if (l[u] <= 8) {
      for (i = 0; i <= l[u]; i++)
        elp[u][i] = index_of[elp[u][i]];
      for (i = 1; i <= l[u]; i++)
        reg[i] = elp[u][i];
      count = 0;
      for (i = 1; i <= 255; i++) {
        q = 1;
        for (j = 1; j <= l[u]; j++)
          if (reg[j] != -1) {
            reg[j] = (reg[j] + j) % 255;
            q ^= alpha_to[reg[j]];
          };
        if (!q) {
          root[count] = i;
          loc[count] = 255 - i;
          count++;
        };
      };
      if (count == l[u]) {
        for (i = 1; i <= l[u]; i++) {
          if ((s[i] != -1) && (elp[u][i] != -1))
            z[i] = alpha_to[s[i]] ^ alpha_to[elp[u][i]];
          else if ((s[i] != -1) && (elp[u][i] == -1))
            z[i] = alpha_to[s[i]];
          else if ((s[i] == -1) && (elp[u][i] != -1))
            z[i] = alpha_to[elp[u][i]];
          else
            z[i] = 0;
          for (j = 1; j < i; j++)
            if ((s[j] != -1) && (elp[u][i - j] != -1))
              z[i] ^= alpha_to[(elp[u][i - j] + s[j]) % 255];
          z[i] = index_of[z[i]];
        };
        for (i = 0; i < 255; i++) {
          err[i] = 0;
          if (recd[i] != -1)
            recd[i] = alpha_to[recd[i]];
          else
            recd[i] = 0;
        }
        for (i = 0; i < l[u]; i++) {
          err[loc[i]] = 1;
          for (j = 1; j <= l[u]; j++)
            if (z[j] != -1)
              err[loc[i]] ^= alpha_to[(z[j] + j * root[i]) % 255];
          if (err[loc[i]] != 0) {
            err[loc[i]] = index_of[err[loc[i]]];
            q = 0;
            for (j = 0; j < l[u]; j++)
              if (j != i)
                q += index_of[1 ^ alpha_to[(loc[j] + root[i]) % 255]];
            q = q % 255;
            err[loc[i]] = alpha_to[(255 + err[loc[i]] - q) % 255];
            recd[loc[i]] ^= err[loc[i]];
          }
        }
      } else
        for (i = 0; i < 255; i++)
          if (recd[i] != -1)
            recd[i] = alpha_to[recd[i]];
          else
            recd[i] = 0;
    } else
      for (i = 0; i < 255; i++)
        if (recd[i] != -1)
          recd[i] = alpha_to[recd[i]];
        else
          recd[i] = 0;
  } else
    for (i = 0; i < 255; i++)
      if (recd[i] != -1)
        recd[i] = alpha_to[recd[i]];
      else
        recd[i] = 0;
}
void rsdec_204(unsigned char *data_out, unsigned char *data_in) {
  int i;
  if (!inited) {
    generate_gf();
    gen_poly();
    inited = 1;
  }
  for (i = 0; i < 16; ++i) {
    recd[i] = data_in[188 + i];
  }
  for (i = 0; i < 51; ++i) {
    recd[16 + i] = 0;
  }
  for (i = 0; i < 188; ++i) {
    recd[67 + i] = data_in[i];
  }
  for (i = 0; i < 255; i++)
    recd[i] = index_of[recd[i]];
  decode_rs();
  for (i = 0; i < 188; ++i) {
    data_out[i] = recd[67 + i];
  }
}
void rsenc_204(unsigned char *data_out, unsigned char *data_in) {
  int i;
  if (!inited) {
    generate_gf();
    gen_poly();
    inited = 1;
  }
  for (i = 0; i < 51; ++i) {
    data[i] = 0;
  }
  for (i = 0; i < 188; ++i) {
    data[51 + i] = data_in[i];
  }
  encode_rs();
  for (i = 0; i < 188; ++i) {
    data_out[i] = data_in[i];
  }
  for (i = 0; i < 16; ++i) {
    data_out[188 + i] = bb[i];
  }
}
int main(void) {
  unsigned char rs_in[204], rs_out[204];
  int i, j, k;
  for (i = 0; i < 150000; ++i) {
    for (j = 0; j < 188; ++j) {
      rs_in[j] = (random() & 255LL);
    }
    rsenc_204(rs_out, rs_in);
    k = random() & 127LL;
    for (j = 0; j < k; ++j) {
      rs_out[random() % 204LL] = (random() & 255LL);
    }
    rsdec_204(rs_in, rs_out);
  }
  return 0;
}
