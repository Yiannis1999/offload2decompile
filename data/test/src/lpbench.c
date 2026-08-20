#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static long seed = 1325LL;
static const long IA = 16807LL;
static const long IM = 2147483647LL;
static const double AM = 4.65661287525E-10;
static const long IQ = 127773LL;
static const long IR = 2836LL;
static const long MASK = 123459876LL;
static double random_double() {
  long k;
  double result;
  seed ^= MASK;
  k = seed / IQ;
  seed = IA * (seed - IQ * k) - IR * k;
  if (seed < 0LL)
    seed += IM;
  result = AM * seed;
  seed ^= MASK;
  return result;
}
static const int N = 2000;
static const int NM1 = 1999;
static const int NP1 = 2001;
void matgen(double **a, double *b) {
  int i, j;
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++)
      a[j][i] = random_double();
  for (i = 0; i < N; i++)
    b[i] = 0.;
  for (j = 0; j < N; j++)
    for (i = 0; i < N; i++)
      b[i] += a[j][i];
}
int idamax(int n, double *dx, int dx_off, int incx) {
  double dmax, dtemp;
  int i, ix, itemp = 0;
  if (n < 1)
    itemp = -1;
  else {
    if (n == 1)
      itemp = 0;
    else {
      if (incx != 1) {
        dmax = fabs(dx[dx_off]);
        ix = 1 + incx;
        for (i = 1; i < n; i++) {
          dtemp = fabs(dx[ix + dx_off]);
          if (dtemp > dmax) {
            itemp = i;
            dmax = dtemp;
          }
          ix += incx;
        }
      } else {
        itemp = 0;
        dmax = fabs(dx[dx_off]);
        for (i = 1; i < n; i++) {
          dtemp = fabs(dx[i + dx_off]);
          if (dtemp > dmax) {
            itemp = i;
            dmax = dtemp;
          }
        }
      }
    }
  }
  return itemp;
}
static double ddot(int n, double *dx, int dx_off, int incx, double *dy, int dy_off, int incy) {
  int i;
  double dtemp = 0.;
  if (n > 0) {
    if (incx != 1 || incy != 1) {
      int ix = 0;
      int iy = 0;
      if (incx < 0)
        ix = (1 + -n) * incx;
      if (incy < 0)
        iy = (1 + -n) * incy;
      for (i = 0; i < n; i++) {
        dtemp += dx[ix + dx_off] * dy[iy + dy_off];
        ix += incx;
        iy += incy;
      }
    } else {
      for (i = 0; i < n; i++)
        dtemp += dx[i + dx_off] * dy[i + dy_off];
    }
  }
  return (dtemp);
}
void dscal(int n, double da, double *dx, int dx_off, int incx) {
  int i;
  if (n > 0) {
    if (incx != 1) {
      int nincx = n * incx;
      for (i = 0; i < nincx; i += incx)
        dx[i + dx_off] *= da;
    } else {
      for (i = 0; i < n; i++)
        dx[i + dx_off] *= da;
    }
  }
}
void daxpy(int n, double da, double *dx, int dx_off, int incx, double *dy, int dy_off, int incy) {
  int i;
  if ((n > 0) && (da != 0.)) {
    if (incx != 1 || incy != 1) {
      int ix = 0;
      int iy = 0;
      if (incx < 0)
        ix = (1 - n) * incx;
      if (incy < 0)
        iy = (1 - n) * incy;
      for (i = 0; i < n; i++) {
        dy[iy + dy_off] += da * dx[ix + dx_off];
        ix += incx;
        iy += incy;
      }
      return;
    } else {
      for (i = 0; i < n; i++)
        dy[i + dy_off] += da * dx[i + dx_off];
    }
  }
}
void dgefa(double **a, int *ipvt) {
  double temp;
  int k, j;
  for (k = 0; k < NM1; k++) {
    double *col_k = a[k];
    int kp1 = 1 + k;
    int l = idamax(N - k, col_k, k, 1) + k;
    ipvt[k] = l;
    if (col_k[l] != 0.) {
      if (l != k) {
        temp = col_k[l];
        col_k[l] = col_k[k];
        col_k[k] = temp;
      }
      temp = -1. / col_k[k];
      dscal(N - kp1, temp, col_k, kp1, 1);
      for (j = kp1; j < N; j++) {
        double *col_j = a[j];
        temp = col_j[l];
        if (l != k) {
          col_j[l] = col_j[k];
          col_j[k] = temp;
        }
        daxpy(N - kp1, temp, col_k, kp1, 1, col_j, kp1, 1);
      }
    }
  }
  ipvt[N - 1] = N - 1;
}
void dgesl(double **a, int *ipvt, double *b) {
  double t;
  int k, kb;
  for (k = 0; k < NM1; k++) {
    int l = ipvt[k];
    t = b[l];
    if (l != k) {
      b[l] = b[k];
      b[k] = t;
    }
    int kp1 = 1 + k;
    daxpy(N - kp1, t, a[k], kp1, 1, b, kp1, 1);
  }
  for (kb = 0; kb < N; kb++) {
    k = N - (1 + kb);
    b[k] /= a[k][k];
    t = -b[k];
    daxpy(k, t, a[k], 0, 1, b, 0, 1);
  }
}
int main(int argc, char **argv) {
  int i;
  char ga_testing = '\000';
  if (argc > 1) {
    for (i = 1; i < argc; ++i) {
      if (!strcmp(argv[1], "-ga")) {
        ga_testing = '\001';
        break;
      }
    }
  }
  double **a = (double **)malloc(8ULL * N);
  for (i = 0; i < N; ++i)
    a[i] = (double *)malloc(8ULL * NP1);
  double *b = (double *)malloc(8ULL * N);
  double *x = (double *)malloc(8ULL * N);
  int *ipvt = (int *)malloc(4ULL * N);
  double ops = (2. * ((double)N * N * N)) / 3. + 2. * ((double)N * N);
  matgen(a, b);
  dgefa(a, ipvt);
  dgesl(a, ipvt, b);
  double run_time = 0.;
  free(ipvt);
  free(x);
  free(b);
  for (i = 0; i < N; ++i)
    free(a[i]);
  free(a);
  if (ga_testing)
    fprintf(stdout, "%f", run_time);
  else
    fprintf(stdout, "\nlpbench (Std. C) run time: %f\n\n", run_time);
  fflush(stdout);
  return 0;
}
