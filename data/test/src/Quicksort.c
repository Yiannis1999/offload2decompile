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
void Initarr() {
  int i;
  long temp;
  Initrand();
  biggest = 0;
  littlest = 0;
  for (i = 1; i <= 5000; i++) {
    temp = Rand();
    sortlist[i] = (int)(temp - 50000LL - 100000LL * (temp / 100000LL));
    if (sortlist[i] > biggest)
      biggest = sortlist[i];
    else if (sortlist[i] < littlest)
      littlest = sortlist[i];
  }
}
void Quicksort(int a[], int l, int r) {
  int i, j, x, w;
  i = l;
  j = r;
  x = a[(l + r) / 2];
  do {
    while (a[i] < x)
      i = 1 + i;
    while (x < a[j])
      j = j - 1;
    if (i <= j) {
      w = a[i];
      a[i] = a[j];
      a[j] = w;
      i = 1 + i;
      j = j - 1;
    }
  } while (i <= j);
  if (l < j)
    Quicksort(a, l, j);
  if (i < r)
    Quicksort(a, i, r);
}
void Quick(int run) {
  Initarr();
  Quicksort(sortlist, 1, 5000);
  if ((sortlist[1] != littlest) || (sortlist[5000] != biggest))
    puts(" Error in Quick.");
  printf("%d\n", sortlist[1 + run]);
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Quick(i);
  return 0;
}
