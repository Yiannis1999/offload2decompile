#include <math.h>
#include <stdio.h>
double nulltime, TimeArray[3];
double TLimit;
double T[36];
double sa, sb, sc, sd, one, two, three;
double four, five, piref, piprg;
double scale, pierr;
double A0 = 1.;
double A1 = -0.1666666666671334;
double A2 = 0.0083333333380906701;
double A3 = 1.9841271555128299E-4;
double A4 = 2.7557589750761998E-6;
double A5 = 2.5070598762070001E-8;
double A6 = 1.6410598668299999E-10;
double B0 = 1.;
double B1 = -0.4999999999982;
double B2 = 0.041666666646510003;
double B3 = -0.0013888888057550001;
double B4 = 2.4801428034E-5;
double B5 = -2.7542133240000001E-7;
double B6 = 2.0189404999999998E-9;
double C0 = 1.;
double C1 = 0.99999999667999995;
double C2 = 0.49999995173;
double C3 = 0.16666704243;
double C4 = 0.04166685027;
double C5 = 0.0083267263500000008;
double C6 = 0.00140836136;
double C7 = 1.7358267000000001E-4;
double C8 = 3.9316829999999998E-5;
double D1 = 0.039999999464050001;
double D2 = 9.6000000000000002E-4;
double D3 = 1.2331530000000001E-6;
double E2 = 4.8000000000000001E-4;
double E3 = 4.1105099999999999E-7;
int main() {
  double s, u, v, w, x;
  long loops, NLimit;
  register long i, m, n;
  putchar(10);
  puts("   FLOPS C Program (Double Precision), V2.0 18 Dec 1992\n");
  loops = 15625LL;
  TLimit = 1.;
  NLimit = 512000000LL;
  piref = 3.1415926535897931;
  one = 1.;
  two = 2.;
  three = 3.;
  four = 4.;
  five = 5.;
  scale = one;
  puts("   Module     Error        RunTime      MFLOPS");
  puts("                            (usec)");
  m = 10000LL * loops;
  s = -five;
  sa = -one;
  for (i = 1LL; i <= m; i++) {
    s = -s;
    sa = sa + s;
  }
  sc = (double)m;
  u = sa;
  v = 0.;
  w = 0.;
  x = 0.;
  for (i = 1LL; i <= m; i++) {
    s = -s;
    sa = sa + s;
    u = u + two;
    x = x + (s - u);
    v = v - s * u;
    w = w + s / u;
  }
  m = (long)(sa * x / sc);
  sa = four * w / five;
  sb = sa + five / v;
  sc = 31.25;
  piprg = sb - sc / (v * v * v);
  pierr = piprg - piref;
  printf("     2   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * pierr, 0, 0);
  return 0;
}
