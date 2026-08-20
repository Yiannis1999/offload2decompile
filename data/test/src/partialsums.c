#include <math.h>
#include <stdio.h>
typedef double v2df __attribute__((vector_size(16)));
v2df make_vec(double a, double b) {
  v2df v;
  double *tmp;
  tmp = (double *)&v;
  *(tmp) = a;
  *(tmp + 1) = b;
  return v;
}
double sum_vec(v2df x) {
  double *tmp = (double *)&x;
  return *(tmp) + *(tmp + 1);
}
int main(int argc, char *argv[]) {
  double twoThrd = 0., sqrts = 0., Flint = 0., Cookson = 0.;
  v2df Harmonic, zeta, poly, alt, Gregory;
  v2df zero, one, two, init, m_one, kv, av;
  double k, k3, s, c;
  int n;
  n = 2500000;
  zero = make_vec(0., 0.);
  one = make_vec(1., 1.);
  two = make_vec(2., 2.);
  m_one = make_vec(-1., -1.);
  init = make_vec(1., 2.);
  av = make_vec(1., -1.);
  Harmonic = zeta = poly = alt = Gregory = zero;
  for (k = 1.; k <= n; k++) {
    twoThrd += pow(0.66666666666666663, k - 1.);
    sqrts += 1. / sqrt(k);
    k3 = k * k * k;
    s = sin(k);
    c = cos(k);
    Flint += 1. / (k3 * s * s);
    Cookson += 1. / (k3 * c * c);
  }
  for (kv = init; *(double *)(&kv) <= n; kv += two) {
    poly += one / (kv * (kv + one));
    Harmonic += one / kv;
    zeta += one / (kv * kv);
    alt += av / kv;
    Gregory += av / (two * kv - one);
  }
  printf("%.9f\t%s\n", twoThrd, "(2/3)^k");
  printf("%.9f\t%s\n", sqrts, "k^-0.5");
  printf("%.9f\t%s\n", sum_vec(poly), "1/k(k+1)");
  printf("%.9f\t%s\n", Flint, "Flint Hills");
  printf("%.9f\t%s\n", Cookson, "Cookson Hills");
  printf("%.9f\t%s\n", sum_vec(Harmonic), "Harmonic");
  printf("%.9f\t%s\n", sum_vec(zeta), "Riemann Zeta");
  printf("%.9f\t%s\n", sum_vec(alt), "Alternating Harmonic");
  printf("%.9f\t%s\n", sum_vec(Gregory), "Gregory");
  return 0;
}
