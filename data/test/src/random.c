#include <math.h>
#include <stdio.h>
#include <stdlib.h>
static double gen_random(double max) {
  static long last = 42LL;
  last = (29573LL + 3877LL * last) % 139968LL;
  return (max * last / 139968.);
}
int main(int argc, char *argv[]) {
  int N = ((argc == 2) ? atoi(argv[1]) : 400000000) - 1;
  while (N--) {
    gen_random(100.);
  }
  printf("%.9f\n", gen_random(100.));
  return 0;
}
