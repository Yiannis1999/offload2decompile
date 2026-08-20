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
void Initmatrix(int m[41][41]) {
  int temp, i, j;
  for (i = 1; i <= 40; i++)
    for (j = 1; j <= 40; j++) {
      temp = Rand();
      m[i][j] = temp - 60 - 120 * (temp / 120);
    }
}
void Innerproduct(int *result, int a[41][41], int b[41][41], int row, int column) {
  int i;
  *result = 0;
  for (i = 1; i <= 40; i++)
    *result = *result + a[row][i] * b[i][column];
}
void Intmm(int run) {
  int i, j;
  Initrand();
  Initmatrix(ima);
  Initmatrix(imb);
  for (i = 1; i <= 40; i++)
    for (j = 1; j <= 40; j++)
      Innerproduct(&imr[i][j], ima, imb, i, j);
  printf("%d\n", imr[1 + run][1 + run]);
}
int main() {
  int i;
  for (i = 0; i < 10; i++)
    Intmm(i);
  return 0;
}
