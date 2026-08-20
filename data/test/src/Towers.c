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
void Error(char *emsg) {
  printf(" Error in Towers: %s\n", emsg);
}
void Makenull(int s) {
  stack[s] = 0;
}
int Getelement() {
  int temp = 0;
  if (freelist > 0) {
    temp = freelist;
    freelist = cellspace[freelist].next;
  } else
    Error("out of space   ");
  return (temp);
}
void Push(int i, int s) {
  int errorfound, localel;
  errorfound = 0;
  if (stack[s] > 0)
    if (cellspace[stack[s]].discsize <= i) {
      errorfound = 1;
      Error("disc size error");
    }
  if (!errorfound) {
    localel = Getelement();
    cellspace[localel].next = stack[s];
    stack[s] = localel;
    cellspace[localel].discsize = i;
  }
}
void Init(int s, int n) {
  int discctr;
  Makenull(s);
  for (discctr = n; discctr >= 1; discctr--)
    Push(discctr, s);
}
int Pop(int s) {
  int temp, temp1;
  if (stack[s] > 0) {
    temp1 = cellspace[stack[s]].discsize;
    temp = cellspace[stack[s]].next;
    cellspace[stack[s]].next = freelist;
    freelist = stack[s];
    stack[s] = temp;
    return (temp1);
  } else
    Error("nothing to pop ");
  return 0;
}
void Move(int s1, int s2) {
  Push(Pop(s1), s2);
  movesdone = 1 + movesdone;
}
void tower(int i, int j, int k) {
  int other;
  if (k == 1)
    Move(i, j);
  else {
    other = 6 - i - j;
    tower(i, other, k - 1);
    Move(i, j);
    tower(other, j, k - 1);
  }
}
void Towers() {
  int i;
  for (i = 1; i <= 18; i++)
    cellspace[i].next = i - 1;
  freelist = 18;
  Init(1, 14);
  Makenull(2);
  Makenull(3);
  movesdone = 0;
  tower(1, 2, 14);
  if (movesdone != 16383)
    puts(" Error in Towers.");
  printf("%d\n", movesdone);
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Towers();
  return 0;
}
