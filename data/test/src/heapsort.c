#include <math.h>
#include <stdio.h>
#include <stdlib.h>
double gen_random(double max) {
  static long last = 42LL;
  return (max * (last = (29573LL + 3877LL * last) % 139968LL) / 139968.);
}
void benchmark_heapsort(int n, double *ra) {
  int i, j;
  int ir = n;
  int l = 1 + (n >> 1);
  double rra;
  for (;;) {
    if (l > 1) {
      rra = ra[--l];
    } else {
      rra = ra[ir];
      ra[ir] = ra[1];
      if (--ir == 1) {
        ra[1] = rra;
        return;
      }
    }
    i = l;
    j = l << 1;
    while (j <= ir) {
      if (j < ir && ra[j] < ra[1 + j]) {
        ++j;
      }
      if (rra < ra[j]) {
        ra[i] = ra[j];
        j += (i = j);
      } else {
        j = 1 + ir;
      }
    }
    ra[i] = rra;
  }
}
int main(int argc, char *argv[]) {
  int N = ((argc == 2) ? atoi(argv[1]) : 8000000);
  double *ary;
  int i;
  ary = (double *)malloc(8ULL * (1 + N));
  for (i = 1; i <= N; i++) {
    ary[i] = gen_random(1.);
  }
  benchmark_heapsort(N, ary);
  printf("%f\n", ary[N]);
  free(ary);
  return 0;
}
