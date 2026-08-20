#include <stdio.h>
#include <stdlib.h>
struct node {
  struct node *left, *right;
  int val;
};
struct element {
  int discsize;
  int next;
};
struct complex {
  float rp, ip;
};
float value, fixed, floated;
long seed;
int permarray[11];
unsigned int pctr;
struct node *tree;
int stack[4];
struct element cellspace[19];
int freelist, movesdone;
int ima[41][41], imb[41][41], imr[41][41];
float rma[41][41], rmb[41][41], rmr[41][41];
int piececount[4], class[13], piecemax[13];
int puzzl[512], p[13][512], n, kount;
int sortlist[5001], biggest, littlest, top;
struct complex z[257], w[257], e[130];
float zr, zi;
void Initrand() {
  seed = 74755LL;
}
int Rand() {
  seed = (13849LL + 1309LL * seed) & 65535LL;
  return ((int)seed);
}
float Cos(float x) {
  int i, factor;
  float result, power;
  result = 1.F;
  factor = 1;
  power = x;
  for (i = 2; i <= 10; i++) {
    factor = factor * i;
    power = power * x;
    if ((i & 1) == 0) {
      if ((i & 3) == 0)
        result = result + power / factor;
      else
        result = result - power / factor;
    }
  }
  return (result);
}
int Min0(int arg1, int arg2) {
  if (arg1 < arg2)
    return (arg1);
  else
    return (arg2);
}
void Printcomplex(struct complex zarray[], int start, int finish, int increment) {
  int i;
  putchar(10);
  i = start;
  do {
    printf("  %15.3f%15.3f", zarray[i].rp, zarray[i].ip);
    i = i + increment;
    printf("  %15.3f%15.3f", zarray[i].rp, zarray[i].ip);
    putchar(10);
    i = i + increment;
  } while (i <= finish);
}
void Uniform11(int *iy, float *yfl) {
  *iy = (1731 + 4855 * *iy) & 8191;
  *yfl = *iy / 8192.F;
}
void Exptab(int n, struct complex e[]) {
  float theta, divisor, h[26];
  int i, j, k, l, m;
  theta = 3.14159274F;
  divisor = 4.F;
  for (i = 1; i <= 25; i++) {
    h[i] = 1.F / (2.F * Cos(theta / divisor));
    divisor = divisor + divisor;
  }
  m = n / 2;
  l = m / 2;
  j = 1;
  e[1].rp = 1.F;
  e[1].ip = 0.F;
  e[1 + l].rp = 0.F;
  e[1 + l].ip = 1.F;
  e[1 + m].rp = -1.F;
  e[1 + m].ip = 0.F;
  do {
    i = l / 2;
    k = i;
    do {
      e[1 + k].rp = h[j] * (e[1 + k + i].rp + e[1 + k - i].rp);
      e[1 + k].ip = h[j] * (e[1 + k + i].ip + e[1 + k - i].ip);
      k = k + l;
    } while (k <= m);
    j = Min0(1 + j, 25);
    l = i;
  } while (l > 1);
}
void Fft(int n, struct complex z[], struct complex w[], struct complex e[], float sqrinv) {
  int i, j, k, l, m, index;
  m = n / 2;
  l = 1;
  do {
    k = 0;
    j = l;
    i = 1;
    do {
      do {
        w[i + k].rp = z[i].rp + z[m + i].rp;
        w[i + k].ip = z[i].ip + z[m + i].ip;
        w[i + j].rp = e[1 + k].rp * (z[i].rp - z[i + m].rp) - e[1 + k].ip * (z[i].ip - z[i + m].ip);
        w[i + j].ip = e[1 + k].rp * (z[i].ip - z[i + m].ip) + e[1 + k].ip * (z[i].rp - z[i + m].rp);
        i = 1 + i;
      } while (i <= j);
      k = j;
      j = k + l;
    } while (j <= m);
    index = 1;
    do {
      z[index] = w[index];
      index = 1 + index;
    } while (index <= n);
    l = l + l;
  } while (l <= m);
  for (i = 1; i <= n; i++) {
    z[i].rp = sqrinv * z[i].rp;
    z[i].ip = -sqrinv * z[i].ip;
  }
}
void Oscar() {
  int i;
  Exptab(256, e);
  seed = 5767LL;
  for (i = 1; i <= 256; i++) {
    int s = seed;
    Uniform11(&s, &zr);
    seed = s;
    Uniform11(&s, &zi);
    seed = s;
    z[i].rp = 20.F * zr - 10.F;
    z[i].ip = 20.F * zi - 10.F;
  }
  for (i = 1; i <= 20; i++) {
    Fft(256, z, w, e, 0.0625F);
  }
  Printcomplex(z, 1, 256, 17);
}
int main() {
  int i;
  for (i = 0; i < 10; i++)
    Oscar();
  return 0;
}
