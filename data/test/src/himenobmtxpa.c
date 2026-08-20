#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
struct Mat {
  float *m;
  int mnums;
  int mrows;
  int mcols;
  int mdeps;
};
typedef struct Mat Matrix;
int newMat(Matrix *Mat, int mnums, int mrows, int mcols, int mdeps);
void clearMat(Matrix *Mat);
void set_param(int i[], char *size);
void mat_set(Matrix *Mat, int l, float z);
void mat_set_init(Matrix *Mat);
float jacobi(int n, Matrix *M1, Matrix *M2, Matrix *M3, Matrix *M4, Matrix *M5, Matrix *M6, Matrix *M7);
double fflop(int, int, int);
double mflops(int, double, double);
double second();
float omega = 0.800000011F;
Matrix a, b, c, p, bnd, wrk1, wrk2;
int main(int argc, char *argv[]) {
  int i, j, k, nn;
  int imax, jmax, kmax, mimax, mjmax, mkmax, msize[3];
  float gosa;
  double cpu0, cpu1, cpu, flop;
  msize[0] = 64;
  msize[1] = 64;
  msize[2] = 128;
  mimax = msize[0];
  mjmax = msize[1];
  mkmax = msize[2];
  imax = mimax - 1;
  jmax = mjmax - 1;
  kmax = mkmax - 1;
  printf("mimax = %d mjmax = %d mkmax = %d\n", mimax, mjmax, mkmax);
  printf("imax = %d jmax = %d kmax =%d\n", imax, jmax, kmax);
  newMat(&p, 1, mimax, mjmax, mkmax);
  newMat(&bnd, 1, mimax, mjmax, mkmax);
  newMat(&wrk1, 1, mimax, mjmax, mkmax);
  newMat(&wrk2, 1, mimax, mjmax, mkmax);
  newMat(&a, 4, mimax, mjmax, mkmax);
  newMat(&b, 3, mimax, mjmax, mkmax);
  newMat(&c, 3, mimax, mjmax, mkmax);
  mat_set_init(&p);
  mat_set(&bnd, 0, 1.F);
  mat_set(&wrk1, 0, 0.F);
  mat_set(&wrk2, 0, 0.F);
  mat_set(&a, 0, 1.F);
  mat_set(&a, 1, 1.F);
  mat_set(&a, 2, 1.F);
  mat_set(&a, 3, 0.166666672F);
  mat_set(&b, 0, 0.F);
  mat_set(&b, 1, 0.F);
  mat_set(&b, 2, 0.F);
  mat_set(&c, 0, 1.F);
  mat_set(&c, 1, 1.F);
  mat_set(&c, 2, 1.F);
  nn = 64;
  gosa = jacobi(nn, &a, &b, &c, &p, &bnd, &wrk1, &wrk2);
  printf(" Loop executed for %d times\n", nn);
  printf(" Gosa : %e \n", gosa);
  clearMat(&p);
  clearMat(&bnd);
  clearMat(&wrk1);
  clearMat(&wrk2);
  clearMat(&a);
  clearMat(&b);
  clearMat(&c);
  return 0;
}
double fflop(int mx, int my, int mz) {
  return (34. * (double)(mz - 2) * (double)(my - 2) * (double)(mx - 2));
}
double mflops(int nn, double cpu, double flop) {
  return (9.9999999999999995E-7 * flop / cpu * (double)nn);
}
void set_param(int is[], char *size) {
  if (!strcmp(size, "XS") || !strcmp(size, "xs")) {
    is[0] = 32;
    is[1] = 32;
    is[2] = 64;
    return;
  }
  if (!strcmp(size, "S") || !strcmp(size, "s")) {
    is[0] = 64;
    is[1] = 64;
    is[2] = 128;
    return;
  }
  if (!strcmp(size, "M") || !strcmp(size, "m")) {
    is[0] = 128;
    is[1] = 128;
    is[2] = 256;
    return;
  }
  if (!strcmp(size, "L") || !strcmp(size, "l")) {
    is[0] = 256;
    is[1] = 256;
    is[2] = 512;
    return;
  }
  if (!strcmp(size, "XL") || !strcmp(size, "xl")) {
    is[0] = 512;
    is[1] = 512;
    is[2] = 1024;
    return;
  } else {
    puts("Invalid input character !!");
    exit(6);
  }
}
int newMat(Matrix *Mat, int mnums, int mrows, int mcols, int mdeps) {
  Mat->mnums = mnums;
  Mat->mrows = mrows;
  Mat->mcols = mcols;
  Mat->mdeps = mdeps;
  Mat->m = ((void *)0);
  Mat->m = (float *)malloc(4ULL * mnums * mrows * mcols * mdeps);
  return (Mat->m != ((void *)0)) ? 1 : 0;
}
void clearMat(Matrix *Mat) {
  if (Mat->m)
    free(Mat->m);
  Mat->m = ((void *)0);
  Mat->mnums = 0;
  Mat->mcols = 0;
  Mat->mrows = 0;
  Mat->mdeps = 0;
}
void mat_set(Matrix *Mat, int l, float val) {
  int i, j, k;
  for (i = 0; i < Mat->mrows; i++)
    for (j = 0; j < Mat->mcols; j++)
      for (k = 0; k < Mat->mdeps; k++)
        Mat->m[(l)*Mat->mrows * Mat->mcols * Mat->mdeps + (i)*Mat->mcols * Mat->mdeps + (j)*Mat->mdeps + (k)] = val;
}
void mat_set_init(Matrix *Mat) {
  int i, j, k, l;
  float tt;
  for (i = 0; i < Mat->mrows; i++)
    for (j = 0; j < Mat->mcols; j++)
      for (k = 0; k < Mat->mdeps; k++)
        Mat->m[(i)*Mat->mcols * Mat->mdeps + (j)*Mat->mdeps + (k)] = (float)(i * i) / (float)((Mat->mrows - 1) * (Mat->mrows - 1));
}
float jacobi(int nn, Matrix *a, Matrix *b, Matrix *c, Matrix *p, Matrix *bnd, Matrix *wrk1, Matrix *wrk2) {
  int i, j, k, n, imax, jmax, kmax;
  float gosa, s0, ss;
  imax = p->mrows - 1;
  jmax = p->mcols - 1;
  kmax = p->mdeps - 1;
  for (n = 0; n < nn; n++) {
    gosa = 0.F;
    for (i = 1; i < imax; i++)
      for (j = 1; j < jmax; j++)
        for (k = 1; k < kmax; k++) {
          s0 = a->m[(i)*a->mcols * a->mdeps + (j)*a->mdeps + (k)] * p->m[(1 + i) * p->mcols * p->mdeps + (j)*p->mdeps + (k)] + a->m[a->mrows * a->mcols * a->mdeps + (i)*a->mcols * a->mdeps + (j)*a->mdeps + (k)] * p->m[(i)*p->mcols * p->mdeps + (1 + j) * p->mdeps + (k)] + a->m[2 * a->mrows * a->mcols * a->mdeps + (i)*a->mcols * a->mdeps + (j)*a->mdeps + (k)] * p->m[(i)*p->mcols * p->mdeps + (j)*p->mdeps + (1 + k)] + b->m[(i)*b->mcols * b->mdeps + (j)*b->mdeps + (k)] * (p->m[(1 + i) * p->mcols * p->mdeps + (1 + j) * p->mdeps + (k)] - p->m[(1 + i) * p->mcols * p->mdeps + (j - 1) * p->mdeps + (k)] - p->m[(i - 1) * p->mcols * p->mdeps + (1 + j) * p->mdeps + (k)] + p->m[(i - 1) * p->mcols * p->mdeps + (j - 1) * p->mdeps + (k)]) + b->m[b->mrows * b->mcols * b->mdeps + (i)*b->mcols * b->mdeps + (j)*b->mdeps + (k)] * (p->m[(i)*p->mcols * p->mdeps + (1 + j) * p->mdeps + (1 + k)] - p->m[(i)*p->mcols * p->mdeps + (j - 1) * p->mdeps + (1 + k)] - p->m[(i)*p->mcols * p->mdeps + (1 + j) * p->mdeps + (k - 1)] + p->m[(i)*p->mcols * p->mdeps + (j - 1) * p->mdeps + (k - 1)]) + b->m[2 * b->mrows * b->mcols * b->mdeps + (i)*b->mcols * b->mdeps + (j)*b->mdeps + (k)] * (p->m[(1 + i) * p->mcols * p->mdeps + (j)*p->mdeps + (1 + k)] - p->m[(i - 1) * p->mcols * p->mdeps + (j)*p->mdeps + (1 + k)] - p->m[(1 + i) * p->mcols * p->mdeps + (j)*p->mdeps + (k - 1)] + p->m[(i - 1) * p->mcols * p->mdeps + (j)*p->mdeps + (k - 1)]) + c->m[(i)*c->mcols * c->mdeps + (j)*c->mdeps + (k)] * p->m[(i - 1) * p->mcols * p->mdeps + (j)*p->mdeps + (k)] + c->m[c->mrows * c->mcols * c->mdeps + (i)*c->mcols * c->mdeps + (j)*c->mdeps + (k)] * p->m[(i)*p->mcols * p->mdeps + (j - 1) * p->mdeps + (k)] + c->m[2 * c->mrows * c->mcols * c->mdeps + (i)*c->mcols * c->mdeps + (j)*c->mdeps + (k)] * p->m[(i)*p->mcols * p->mdeps + (j)*p->mdeps + (k - 1)] + wrk1->m[(i)*wrk1->mcols * wrk1->mdeps + (j)*wrk1->mdeps + (k)];
          ss = (s0 * a->m[3 * a->mrows * a->mcols * a->mdeps + (i)*a->mcols * a->mdeps + (j)*a->mdeps + (k)] - p->m[(i)*p->mcols * p->mdeps + (j)*p->mdeps + (k)]) * bnd->m[(i)*bnd->mcols * bnd->mdeps + (j)*bnd->mdeps + (k)];
          gosa += ss * ss;
          wrk2->m[(i)*wrk2->mcols * wrk2->mdeps + (j)*wrk2->mdeps + (k)] = p->m[(i)*p->mcols * p->mdeps + (j)*p->mdeps + (k)] + omega * ss;
        }
    for (i = 1; i < imax; i++)
      for (j = 1; j < jmax; j++)
        for (k = 1; k < kmax; k++)
          p->m[(i)*p->mcols * p->mdeps + (j)*p->mdeps + (k)] = wrk2->m[(i)*wrk2->mcols * wrk2->mdeps + (j)*wrk2->mdeps + (k)];
  }
  return (gosa);
}
double second() {
  struct timeval tm;
  double t;
  static int base_sec = 0, base_usec = 0;
  gettimeofday(&tm, ((void *)0));
  if (base_sec == 0 && base_usec == 0) {
    base_sec = tm.tv_sec;
    base_usec = tm.tv_usec;
    t = 0.;
  } else {
    t = (double)(tm.tv_sec - base_sec) + ((double)(tm.tv_usec - base_usec)) / 1.0E+6;
  }
  return t;
}
