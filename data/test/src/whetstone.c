#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
void POUT(long N, long J, long K, double X1, double X2, double X3, double X4);
void PA(double E[]);
void P0(void);
void P3(double X, double Y, double *Z);
double T, T1, T2, E1[5];
int J, K, L;
int main(int argc, char *argv[]) {
  long I;
  long N1, N2, N3, N4, N6, N7, N8, N9, N10, N11;
  double X1, X2, X3, X4, X, Y, Z;
  long LOOP;
  int II, JJ;
  long loopstart;
  long startsec, finisec;
  float KIPS;
  int continuous;
  loopstart = 100000LL;
  continuous = 0;
  II = 1;
  while (II < argc) {
    if (strncmp(argv[II], "-c", 2ULL) == 0 || argv[II][0] == 99) {
      continuous = 1;
    } else if (atol(argv[II]) > 0LL) {
      loopstart = atol(argv[II]);
    } else {
      fwrite("usage: whetdc [-c] [loops]\n", 1ULL, 27ULL, stderr);
      return 1;
    }
    II++;
  }
LCONT:
  startsec = time(0);
  T = 0.499975;
  T1 = 0.50024999999999997;
  T2 = 2.;
  LOOP = loopstart;
  II = 1;
  JJ = 1;
IILOOP:
  N1 = 0LL;
  N2 = 12LL * LOOP;
  N3 = 14LL * LOOP;
  N4 = 345LL * LOOP;
  N6 = 210LL * LOOP;
  N7 = 32LL * LOOP;
  N8 = 899LL * LOOP;
  N9 = 616LL * LOOP;
  N10 = 0LL;
  N11 = 93LL * LOOP;
  X1 = 1.;
  X2 = -1.;
  X3 = -1.;
  X4 = -1.;
  for (I = 1LL; I <= N1; I++) {
    X1 = (X1 + X2 + X3 - X4) * T;
    X2 = (X1 + X2 - X3 + X4) * T;
    X3 = (X1 - X2 + X3 + X4) * T;
    X4 = (X2 - X1 + X3 + X4) * T;
  }
  if (JJ == II)
    POUT(N1, N1, N1, X1, X2, X3, X4);
  E1[1] = 1.;
  E1[2] = -1.;
  E1[3] = -1.;
  E1[4] = -1.;
  for (I = 1LL; I <= N2; I++) {
    E1[1] = (E1[1] + E1[2] + E1[3] - E1[4]) * T;
    E1[2] = (E1[1] + E1[2] - E1[3] + E1[4]) * T;
    E1[3] = (E1[1] - E1[2] + E1[3] + E1[4]) * T;
    E1[4] = (E1[2] - E1[1] + E1[3] + E1[4]) * T;
  }
  if (JJ == II)
    POUT(N2, N3, N2, E1[1], E1[2], E1[3], E1[4]);
  for (I = 1LL; I <= N3; I++)
    PA(E1);
  if (JJ == II)
    POUT(N3, N2, N2, E1[1], E1[2], E1[3], E1[4]);
  J = 1;
  for (I = 1LL; I <= N4; I++) {
    if (J == 1)
      J = 2;
    else
      J = 3;
    if (J > 2)
      J = 0;
    else
      J = 1;
    if (J < 1)
      J = 1;
    else
      J = 0;
  }
  if (JJ == II)
    POUT(N4, J, J, X1, X2, X3, X4);
  J = 1;
  K = 2;
  L = 3;
  for (I = 1LL; I <= N6; I++) {
    J = J * (K - J) * (L - K);
    K = L * K - (L - J) * K;
    L = (L - K) * (K + J);
    E1[L - 1] = J + K + L;
    E1[K - 1] = J * K * L;
  }
  if (JJ == II)
    POUT(N6, J, K, E1[1], E1[2], E1[3], E1[4]);
  X = 0.5;
  Y = 0.5;
  for (I = 1LL; I <= N7; I++) {
    X = T * atan(T2 * sin(X) * cos(X) / (cos(X + Y) - 1. + cos(X - Y)));
    Y = T * atan(T2 * sin(Y) * cos(Y) / (cos(X + Y) - 1. + cos(X - Y)));
  }
  if (JJ == II)
    POUT(N7, J, K, X, X, Y, Y);
  X = 1.;
  Y = 1.;
  Z = 1.;
  for (I = 1LL; I <= N8; I++)
    P3(X, Y, &Z);
  if (JJ == II)
    POUT(N8, J, K, X, Y, Z, Z);
  J = 1;
  K = 2;
  L = 3;
  E1[1] = 1.;
  E1[2] = 2.;
  E1[3] = 3.;
  for (I = 1LL; I <= N9; I++)
    P0();
  if (JJ == II)
    POUT(N9, J, K, E1[1], E1[2], E1[3], E1[4]);
  J = 2;
  K = 3;
  for (I = 1LL; I <= N10; I++) {
    J = J + K;
    K = J + K;
    J = K - J;
    K = K - J - J;
  }
  if (JJ == II)
    POUT(N10, J, K, X1, X2, X3, X4);
  X = 0.75;
  for (I = 1LL; I <= N11; I++)
    X = sqrt(exp(log(X) / T1));
  if (JJ == II)
    POUT(N11, J, K, X, X, X, X);
  if (++JJ <= II)
    goto IILOOP;
  finisec = time(0);
  putchar(10);
  if (continuous)
    goto LCONT;
  return 0;
}
void PA(double E[]) {
  J = 0;
L10:
  E[1] = (E[1] + E[2] + E[3] - E[4]) * T;
  E[2] = (E[1] + E[2] - E[3] + E[4]) * T;
  E[3] = (E[1] - E[2] + E[3] + E[4]) * T;
  E[4] = (E[2] - E[1] + E[3] + E[4]) / T2;
  J += 1;
  if (J < 6)
    goto L10;
}
void P0(void) {
  E1[J] = E1[K];
  E1[K] = E1[L];
  E1[L] = E1[J];
}
void P3(double X, double Y, double *Z) {
  double X1, Y1;
  X1 = X;
  Y1 = Y;
  X1 = T * (X1 + Y1);
  Y1 = T * (X1 + Y1);
  *Z = (X1 + Y1) / T2;
}
void POUT(long N, long J, long K, double X1, double X2, double X3, double X4) {
  printf("%7ld %7ld %7ld %12.4e %12.4e %12.4e %12.4e\n", N, J, K, X1, X2, X3, X4);
}
