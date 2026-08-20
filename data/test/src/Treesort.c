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
void tInitarr() {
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
void CreateNode(struct node **t, int n) {
  *t = (struct node *)malloc(24ULL);
  (*t)->left = 0;
  (*t)->right = 0;
  (*t)->val = n;
}
void Insert(int n, struct node *t) {
  if (n > t->val)
    if (t->left == 0)
      CreateNode(&t->left, n);
    else
      Insert(n, t->left);
  else if (n < t->val)
    if (t->right == 0)
      CreateNode(&t->right, n);
    else
      Insert(n, t->right);
}
int Checktree(struct node *p) {
  int result;
  result = 1;
  if (p->left != 0)
    if (p->left->val <= p->val)
      result = 0;
    else
      result = Checktree(p->left) && result;
  if (p->right != 0)
    if (p->right->val >= p->val)
      result = 0;
    else
      result = Checktree(p->right) && result;
  return (result);
}
void Trees(int run) {
  int i;
  tInitarr();
  tree = (struct node *)malloc(24ULL);
  tree->left = 0;
  tree->right = 0;
  tree->val = sortlist[1];
  for (i = 2; i <= 5000; i++)
    Insert(sortlist[i], tree);
  printf("%d\n", sortlist[2 + run]);
  if (!Checktree(tree))
    puts(" Error in Tree.");
}
int main() {
  int i;
  for (i = 0; i < 100; i++)
    Trees(i);
  return 0;
}
