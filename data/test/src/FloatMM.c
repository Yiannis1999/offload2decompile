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
void rInitmatrix(float m[41][41]) {
  int temp, i, j;
  for (i = 1; i <= 40; i++)
    for (j = 1; j <= 40; j++) {
      temp = Rand();
      m[i][j] = (float)(temp - 60 - 120 * (temp / 120)) / 3.F;
    }
}
void rInnerproduct(float *result, float a[41][41], float b[41][41], int row, int column) {
  int i;
  *result = 0.F;
  for (i = 1; i <= 40; i++)
    *result = *result + a[row][i] * b[i][column];
}
void Mm(int run) {
  int i, j;
  Initrand();
  rInitmatrix(rma);
  rInitmatrix(rmb);
  for (i = 1; i <= 40; i++)
    for (j = 1; j <= 40; j++)
      rInnerproduct(&rmr[i][j], rma, rmb, i, j);
  if (run < 40)
    printf("%f\n", rmr[1 + run][1 + run]);
}
int main() {
  int i;
  for (i = 0; i < 5000; i++)
    Mm(i);
  return 0;
}
