#include <stdio.h>
#include <stdlib.h>
double loop(float *x, float *y, long length) {
  long i;
  double accumulator = 0.;
  for (i = 0LL; i < length; ++i) {
    accumulator += (double)x[i] * (double)y[i];
  }
  return accumulator;
}
int main(int argc, char *argv[]) {
  int i, j;
  float x[2048];
  float y[2048];
  double total = 0.;
  float a = 0.F;
  float b = 1.F;
  for (i = 0; i < 500000; ++i) {
    if (i % 10) {
      a = 0.F;
      b = 1.F;
    } else {
      a += 0.100000001F;
      b += 0.200000003F;
    }
    for (j = 0; j < 2048; ++j) {
      x[j] = a + (float)j;
      y[j] = b + (float)j;
    }
    total += loop(x, y, 2048LL);
  }
  printf("Total is %g\n", total);
  return 0;
}
