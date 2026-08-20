#include <stdio.h>
#include <stdlib.h>
static long fannkuch(int n) {
  int *perm;
  int *perm1;
  int *count;
  long flips;
  long flipsMax;
  int r;
  int i;
  int k;
  int didpr;
  const int n1 = n - 1;
  if (n < 1)
    return 0LL;
  perm = calloc(n, 4ULL);
  perm1 = calloc(n, 4ULL);
  count = calloc(n, 4ULL);
  for (i = 0; i < n; ++i)
    perm1[i] = i;
  r = n;
  didpr = 0;
  flipsMax = 0LL;
  for (;;) {
    if (didpr < 30) {
      for (i = 0; i < n; ++i)
        printf("%d", (int)(1 + perm1[i]));
      putchar(10);
      ++didpr;
    }
    for (; r != 1; --r) {
      count[r - 1] = r;
    }
    if (!(perm1[0] == 0 || perm1[n1] == n1)) {
      flips = 0LL;
      for (i = 1; i < n; ++i) {
        perm[i] = perm1[i];
      }
      k = perm1[0];
      do {
        int j;
        for (i = 1, j = k - 1; i < j; ++i, --j) {
          {
            int t_mp;
            t_mp = (perm[i]);
            (perm[i]) = (perm[j]);
            (perm[j]) = t_mp;
          }
        }
        ++flips;
        j = perm[k];
        perm[k] = k;
        k = j;
      } while (k);
      if (flipsMax < flips) {
        flipsMax = flips;
      }
    }
    for (;;) {
      if (r == n) {
        return flipsMax;
      }
      {
        int perm0 = perm1[0];
        i = 0;
        while (i < r) {
          k = 1 + i;
          perm1[i] = perm1[k];
          i = k;
        }
        perm1[r] = perm0;
      }
      if ((count[r] -= 1) > 0) {
        break;
      }
      ++r;
    }
  }
}
int main(int argc, char *argv[]) {
  int n = 11;
  printf("Pfannkuchen(%d) = %ld\n", n, fannkuch(n));
  return 0;
}
