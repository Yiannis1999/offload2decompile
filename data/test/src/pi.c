#include <stdio.h>
void myadd(float *sum, float *addend) {
  *sum = *sum + *addend;
}
int main(int argc, char *argv[]) {
  float ztot, yran, ymult, ymod, x, y, z, pi, prod;
  long low, ixran, itot, j, iprod;
  puts("Starting PI...");
  ztot = 0.F;
  low = 1LL;
  ixran = 1907LL;
  yran = 5813.F;
  ymult = 1307.F;
  ymod = 5471.F;
  itot = 40000000LL;
  for (j = 1LL; j <= itot; j++) {
    iprod = 27611LL * ixran;
    ixran = iprod - 74383LL * (long)(iprod / 74383LL);
    x = (float)ixran / 74383.;
    prod = ymult * yran;
    yran = (prod - ymod * (long)(prod / ymod));
    y = yran / ymod;
    z = x * x + y * y;
    myadd(&ztot, &z);
    if (z <= 1.) {
      low = 1LL + low;
    }
  }
  printf(" x = %9.6f    y = %12.2f  low = %8d j = %7d\n", x, y, (int)low, (int)j);
  pi = 4. * (float)low / (float)itot;
  printf("Pi = %9.6f ztot = %12.2f itot = %8d\n", pi, 0., (int)itot);
  return 0;
}
