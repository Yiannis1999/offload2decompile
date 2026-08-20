#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
  int n = ((argc == 2) ? atoi(argv[1]) : 1500000);
  int i, k, *x, *y;
  x = (int *)calloc(n, 4ULL);
  y = (int *)calloc(n, 4ULL);
  for (i = 0; i < n; i++) {
    x[i] = 1 + i;
  }
  for (k = 0; k < 1000; k++) {
    for (i = n - 1; i >= 0; i--) {
      y[i] += x[i];
    }
  }
  printf("%d %d\n", y[0], y[n - 1]);
  free(x);
  free(y);
  return 0;
}
