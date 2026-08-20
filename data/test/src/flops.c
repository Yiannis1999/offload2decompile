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
int dtime();
int main() {
  double s, u, v, w, x;
  long loops, NLimit;
  register long i, m, n;
  putchar(10);
  puts("   FLOPS C Program (Double Precision), V2.0 18 Dec 1992\n");
  loops = 15625LL;
  T[1] = 1.0E+6 / (double)loops;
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
  dtime(TimeArray);
  dtime(TimeArray);
  n = loops;
  sa = 0.;
  while (sa < TLimit) {
    n = 2LL * n;
    x = one / (double)n;
    s = 0.;
    v = 0.;
    w = one;
    dtime(TimeArray);
    for (i = 1LL; i <= n - 1LL; i++) {
      v = v + w;
      u = v * x;
      s = s + (D1 + u * (D2 + u * D3)) / (w + u * (D1 + u * (E2 + u * E3)));
    }
    dtime(TimeArray);
    sa = TimeArray[1];
    if (n == NLimit)
      break;
  }
  scale = 0.015894999999999999;
  T[1] = scale;
  dtime(TimeArray);
  for (i = 1LL; i <= n - 1LL; i++) {
  }
  dtime(TimeArray);
  nulltime = T[1] * TimeArray[1];
  if (nulltime < 0.)
    nulltime = 0.;
  T[2] = T[1] * sa - nulltime;
  sa = (D1 + D2 + D3) / (one + D1 + E2 + E3);
  sb = D1;
  T[3] = T[2] / 14.;
  sa = x * (sa + sb + two * s) / two;
  sb = one / sa;
  n = (long)((double)(40000LL * (long)sb) / scale);
  sc = sb - 25.199999999999999;
  T[4] = one / T[3];
  printf("     1   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[2], 1.0000000000000001E-30 * T[4]);
  m = n;
  s = -five;
  sa = -one;
  dtime(TimeArray);
  for (i = 1LL; i <= m; i++) {
    s = -s;
    sa = sa + s;
  }
  dtime(TimeArray);
  T[5] = T[1] * TimeArray[1];
  if (T[5] < 0.)
    T[5] = 0.;
  sc = (double)m;
  u = sa;
  v = 0.;
  w = 0.;
  x = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m; i++) {
    s = -s;
    sa = sa + s;
    u = u + two;
    x = x + (s - u);
    v = v - s * u;
    w = w + s / u;
  }
  dtime(TimeArray);
  T[6] = T[1] * TimeArray[1];
  T[7] = (T[6] - T[5]) / 7.;
  m = (long)(sa * x / sc);
  sa = four * w / five;
  sb = sa + five / v;
  sc = 31.25;
  piprg = sb - sc / (v * v * v);
  pierr = piprg - piref;
  T[8] = one / T[7];
  printf("     2   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * pierr, 1.0000000000000001E-30 * (T[6] - T[5]), 1.0000000000000001E-30 * T[8]);
  x = piref / (three * (double)m);
  s = 0.;
  v = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    v = v + one;
    u = v * x;
    w = u * u;
    s = s + u * ((((((A6 * w - A5) * w + A4) * w - A3) * w + A2) * w + A1) * w + one);
  }
  dtime(TimeArray);
  T[9] = T[1] * TimeArray[1] - nulltime;
  u = piref / three;
  w = u * u;
  sa = u * ((((((A6 * w - A5) * w + A4) * w - A3) * w + A2) * w + A1) * w + one);
  T[10] = T[9] / 17.;
  sa = x * (sa + two * s) / two;
  sb = 0.5;
  sc = sa - sb;
  T[11] = one / T[10];
  printf("     3   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[9], 1.0000000000000001E-30 * T[11]);
  A3 = -A3;
  A5 = -A5;
  x = piref / (three * (double)m);
  s = 0.;
  v = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    u = (double)i * x;
    w = u * u;
    s = s + w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
  }
  dtime(TimeArray);
  T[12] = T[1] * TimeArray[1] - nulltime;
  u = piref / three;
  w = u * u;
  sa = w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
  T[13] = T[12] / 15.;
  sa = x * (sa + one + two * s) / two;
  u = piref / three;
  w = u * u;
  sb = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + A0);
  sc = sa - sb;
  T[14] = one / T[13];
  printf("     4   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[12], 1.0000000000000001E-30 * T[14]);
  x = piref / (three * (double)m);
  s = 0.;
  v = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    u = (double)i * x;
    w = u * u;
    v = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
    s = s + v / (w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one);
  }
  dtime(TimeArray);
  T[15] = T[1] * TimeArray[1] - nulltime;
  u = piref / three;
  w = u * u;
  sa = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
  sb = w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
  sa = sa / sb;
  T[16] = T[15] / 29.;
  sa = x * (sa + two * s) / two;
  sb = 0.69314718055994529;
  sc = sa - sb;
  T[17] = one / T[16];
  printf("     5   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[15], 1.0000000000000001E-30 * T[17]);
  x = piref / (four * (double)m);
  s = 0.;
  v = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    u = (double)i * x;
    w = u * u;
    v = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
    s = s + v * (w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one);
  }
  dtime(TimeArray);
  T[18] = T[1] * TimeArray[1] - nulltime;
  u = piref / four;
  w = u * u;
  sa = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
  sb = w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
  sa = sa * sb;
  T[19] = T[18] / 29.;
  sa = x * (sa + two * s) / two;
  sb = 0.25;
  sc = sa - sb;
  T[20] = one / T[19];
  printf("     6   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[18], 1.0000000000000001E-30 * T[20]);
  s = 0.;
  w = one;
  sa = 102.3321513995275;
  v = sa / (double)m;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    x = (double)i * v;
    u = x * x;
    s = s - w / (x + w) - x / (u + w) - u / (x * u + w);
  }
  dtime(TimeArray);
  T[21] = T[1] * TimeArray[1] - nulltime;
  T[22] = T[21] / 12.;
  x = sa;
  u = x * x;
  sa = -w - w / (x + w) - x / (u + w) - u / (x * u + w);
  sa = 18. * v * (sa + two * s);
  m = -2000LL * (long)sa;
  m = (long)((double)m / scale);
  sc = 500.19999999999999 + sa;
  T[23] = one / T[22];
  printf("     7   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[21], 1.0000000000000001E-30 * T[23]);
  x = piref / (three * (double)m);
  s = 0.;
  v = 0.;
  dtime(TimeArray);
  for (i = 1LL; i <= m - 1LL; i++) {
    u = (double)i * x;
    w = u * u;
    v = w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
    s = s + v * v * u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
  }
  dtime(TimeArray);
  T[24] = T[1] * TimeArray[1] - nulltime;
  u = piref / three;
  w = u * u;
  sa = u * ((((((A6 * w + A5) * w + A4) * w + A3) * w + A2) * w + A1) * w + one);
  sb = w * (w * (w * (w * (w * (B6 * w + B5) + B4) + B3) + B2) + B1) + one;
  sa = sa * sb * sb;
  T[25] = T[24] / 30.;
  sa = x * (sa + two * s) / two;
  sb = 0.29166666666666669;
  sc = sa - sb;
  T[26] = one / T[25];
  printf("     8   %13.4lf  %10.4lf  %10.4lf\n", 1.0000000000000001E-30 * sc, 1.0000000000000001E-30 * T[24], 1.0000000000000001E-30 * T[26]);
  T[27] = (five * (T[6] - T[5]) + T[9]) / 52.;
  T[28] = one / T[27];
  T[29] = T[2] + T[9] + T[12] + T[15] + T[18];
  T[29] = (T[29] + four * T[21]) / 152.;
  T[30] = one / T[29];
  T[31] = T[2] + T[9] + T[12] + T[15] + T[18];
  T[31] = (T[31] + T[21] + T[24]) / 146.;
  T[32] = one / T[31];
  T[33] = (T[9] + T[12] + T[18] + T[24]) / 91.;
  T[34] = one / T[33];
  putchar(10);
  printf("   Iterations      = %10ld\n", m);
  printf("   NullTime (usec) = %10.4lf\n", 1.0000000000000001E-30 * nulltime);
  printf("   MFLOPS(1)       = %10.4lf\n", 1.0000000000000001E-30 * T[28]);
  printf("   MFLOPS(2)       = %10.4lf\n", 1.0000000000000001E-30 * T[30]);
  printf("   MFLOPS(3)       = %10.4lf\n", 1.0000000000000001E-30 * T[32]);
  printf("   MFLOPS(4)       = %10.4lf\n\n", 1.0000000000000001E-30 * T[34]);
  return 0;
}
#include <sys/time.h>
struct timeval tnow;
int dtime(p)
double p[];
{
  double q;
  q = p[2];
  gettimeofday(&tnow, ((void *)0));
  p[2] = (double)tnow.tv_sec + 9.9999999999999995E-7 * (double)tnow.tv_usec;
  p[1] = p[2] - q;
  return 0;
}
