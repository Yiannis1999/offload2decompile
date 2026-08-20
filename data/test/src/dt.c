#include <math.h>
#include <stdio.h>
#include <stdlib.h>
enum { ITERATIONS = 131072,
       size = 2048 };
static inline void double_array_divs_variable(double *restrict dvec1, double *restrict dvec2) {
  long i, j;
  for (j = 0LL; j < 131072LL; j++)
    for (i = 0LL; i < 2048LL; i++)
      dvec1[i] /= dvec2[i];
}
int main(int argc, char *argv[]) {
  double *dvec1, *dvec2;
  long i;
  posix_memalign((void **)&dvec1, 16ULL, 16384ULL);
  posix_memalign((void **)&dvec2, 16ULL, 16384ULL);
  printf(" %i iterations of each test. ", 131072);
  printf(" inner loop / array size %i.\n", 2048);
  for (i = 0LL; i < 2048LL; i++) {
    dvec1[i] = 1.0000001000000001 * cosf((float)(2048LL - i));
    dvec2[i] = 1. + 1.0E-10 * sinf((float)i);
  }
  double_array_divs_variable(dvec1, dvec2);
  printf("%f\n", dvec1[0]);
  return 0;
}
