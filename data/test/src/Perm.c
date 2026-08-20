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
void Swap(int *a, int *b) {
  int t;
  t = *a;
  *a = *b;
  *b = t;
}
void Initialize() {
  int i;
  for (i = 1; i <= 7; i++) {
    permarray[i] = i - 1;
  }
}
void Permute(int n) {
  int k;
  pctr = 1U + pctr;
  if (n != 1) {
    Permute(n - 1);
    for (k = n - 1; k >= 1; k--) {
      Swap(&permarray[n], &permarray[k]);
      Permute(n - 1);
      Swap(&permarray[n], &permarray[k]);
    }
  }
}
void Perm() {
  int i;
  pctr = 0U;
  for (i = 1; i <= 5; i++) {
    Initialize();
    Permute(7);
  }
  if (pctr != 43300U)
    puts(" Error in Perm.");
  printf("%d\n", pctr);
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Perm();
  return 0;
}
