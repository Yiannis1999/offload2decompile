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
void Try(int i, int *q, int a[], int b[], int c[], int x[]) {
  int j;
  j = 0;
  *q = 0;
  while ((!*q) && (j != 8)) {
    j = 1 + j;
    *q = 0;
    if (b[j] && a[i + j] && c[7 + i - j]) {
      x[i] = j;
      b[j] = 0;
      a[i + j] = 0;
      c[7 + i - j] = 0;
      if (i < 8) {
        Try(1 + i, q, a, b, c, x);
        if (!*q) {
          b[j] = 1;
          a[i + j] = 1;
          c[7 + i - j] = 1;
        }
      } else
        *q = 1;
    }
  }
}
void Doit() {
  int i, q;
  int a[9], b[17], c[15], x[9];
  i = -7;
  while (i <= 16) {
    if ((i >= 1) && (i <= 8))
      a[i] = 1;
    if (i >= 2)
      b[i] = 1;
    if (i <= 7)
      c[7 + i] = 1;
    i = 1 + i;
  }
  Try(1, &q, b, a, c, x);
  if (!q)
    puts(" Error in Queens.");
}
void Queens(int run) {
  int i;
  for (i = 1; i <= 50; i++)
    Doit();
  printf("%d\n", 1 + run);
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Queens(i);
  return 0;
}
