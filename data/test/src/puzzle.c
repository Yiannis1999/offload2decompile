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
int Fit(int i, int j) {
  int k;
  for (k = 0; k <= piecemax[i]; k++)
    if (p[i][k])
      if (puzzl[j + k])
        return 0;
  return 1;
}
int Place(int i, int j) {
  int k;
  for (k = 0; k <= piecemax[i]; k++)
    if (p[i][k])
      puzzl[j + k] = 1;
  piececount[class[i]] = piececount[class[i]] - 1;
  for (k = j; k <= 511; k++)
    if (!puzzl[k])
      return (k);
  return 0;
}
void Remove(int i, int j) {
  int k;
  for (k = 0; k <= piecemax[i]; k++)
    if (p[i][k])
      puzzl[j + k] = 0;
  piececount[class[i]] = 1 + piececount[class[i]];
}
int Trial(int j) {
  int i, k;
  kount = 1 + kount;
  for (i = 0; i <= 12; i++)
    if (piececount[class[i]] != 0)
      if (Fit(i, j)) {
        k = Place(i, j);
        if (Trial(k) || (k == 0))
          return 1;
        else
          Remove(i, j);
      }
  return 0;
}
void Puzzle() {
  int i, j, k, m;
  for (m = 0; m <= 511; m++)
    puzzl[m] = 1;
  for (i = 1; i <= 5; i++)
    for (j = 1; j <= 5; j++)
      for (k = 1; k <= 5; k++)
        puzzl[i + 8 * (j + 8 * k)] = 0;
  for (i = 0; i <= 12; i++)
    for (m = 0; m <= 511; m++)
      p[i][m] = 0;
  for (i = 0; i <= 3; i++)
    for (j = 0; j <= 1; j++)
      for (k = 0; k <= 0; k++)
        p[0][i + 8 * (j + 8 * k)] = 1;
  class[0] = 0;
  piecemax[0] = 11;
  for (i = 0; i <= 1; i++)
    for (j = 0; j <= 0; j++)
      for (k = 0; k <= 3; k++)
        p[1][i + 8 * (j + 8 * k)] = 1;
  class[1] = 0;
  piecemax[1] = 193;
  for (i = 0; i <= 0; i++)
    for (j = 0; j <= 3; j++)
      for (k = 0; k <= 1; k++)
        p[2][i + 8 * (j + 8 * k)] = 1;
  class[2] = 0;
  piecemax[2] = 88;
  for (i = 0; i <= 1; i++)
    for (j = 0; j <= 3; j++)
      for (k = 0; k <= 0; k++)
        p[3][i + 8 * (j + 8 * k)] = 1;
  class[3] = 0;
  piecemax[3] = 25;
  for (i = 0; i <= 3; i++)
    for (j = 0; j <= 0; j++)
      for (k = 0; k <= 1; k++)
        p[4][i + 8 * (j + 8 * k)] = 1;
  class[4] = 0;
  piecemax[4] = 67;
  for (i = 0; i <= 0; i++)
    for (j = 0; j <= 1; j++)
      for (k = 0; k <= 3; k++)
        p[5][i + 8 * (j + 8 * k)] = 1;
  class[5] = 0;
  piecemax[5] = 200;
  for (i = 0; i <= 2; i++)
    for (j = 0; j <= 0; j++)
      for (k = 0; k <= 0; k++)
        p[6][i + 8 * (j + 8 * k)] = 1;
  class[6] = 1;
  piecemax[6] = 2;
  for (i = 0; i <= 0; i++)
    for (j = 0; j <= 2; j++)
      for (k = 0; k <= 0; k++)
        p[7][i + 8 * (j + 8 * k)] = 1;
  class[7] = 1;
  piecemax[7] = 16;
  for (i = 0; i <= 0; i++)
    for (j = 0; j <= 0; j++)
      for (k = 0; k <= 2; k++)
        p[8][i + 8 * (j + 8 * k)] = 1;
  class[8] = 1;
  piecemax[8] = 128;
  for (i = 0; i <= 1; i++)
    for (j = 0; j <= 1; j++)
      for (k = 0; k <= 0; k++)
        p[9][i + 8 * (j + 8 * k)] = 1;
  class[9] = 2;
  piecemax[9] = 9;
  for (i = 0; i <= 1; i++)
    for (j = 0; j <= 0; j++)
      for (k = 0; k <= 1; k++)
        p[10][i + 8 * (j + 8 * k)] = 1;
  class[10] = 2;
  piecemax[10] = 65;
  for (i = 0; i <= 0; i++)
    for (j = 0; j <= 1; j++)
      for (k = 0; k <= 1; k++)
        p[11][i + 8 * (j + 8 * k)] = 1;
  class[11] = 2;
  piecemax[11] = 72;
  for (i = 0; i <= 1; i++)
    for (j = 0; j <= 1; j++)
      for (k = 0; k <= 1; k++)
        p[12][i + 8 * (j + 8 * k)] = 1;
  class[12] = 3;
  piecemax[12] = 73;
  piececount[0] = 13;
  piececount[1] = 3;
  piececount[2] = 1;
  piececount[3] = 1;
  m = 73;
  kount = 0;
  if (Fit(0, m))
    n = Place(0, m);
  else
    puts("Error1 in Puzzle");
  if (!Trial(n))
    puts("Error2 in Puzzle.");
  else if (kount != 2005)
    puts("Error3 in Puzzle.");
  printf("%d\n", n);
  printf("%d\n", kount);
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Puzzle();
  return 0;
}
