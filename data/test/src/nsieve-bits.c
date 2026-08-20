#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char **argv) {
  unsigned int m, sz = 40960000U;
  unsigned int *primes = (unsigned int *)malloc((4ULL + ((sz) / 8U)));
  if (!primes)
    return 1;
  for (m = 0U; m <= 2U; m++) {
    unsigned int i, j, count = 0U, n = sz >> m;
    memset(primes, 255, (4ULL + ((n) / 8U)));
    for (i = 2U; i <= n; i++)
      if (((primes)[(i) / 32ULL] & (1 << ((i) % 32ULL)))) {
        count++;
        for (j = i + i; j <= n; j += i)
          if (((primes)[(j) / 32ULL] & (1 << ((j) % 32ULL))))
            (primes)[(j) / 32ULL] ^= (1 << ((j) % 32ULL));
      }
    printf("Primes up to %8d %8d\n", n, count);
  }
  free(primes);
  return 0;
}
