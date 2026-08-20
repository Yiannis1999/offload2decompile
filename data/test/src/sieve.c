#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[]) {
  int NUM = ((argc == 2) ? atoi(argv[1]) : 170000);
  static char flags[8193];
  long i, k;
  int count = 0;
  while (NUM--) {
    count = 0;
    for (i = 2LL; i <= 8192LL; i++) {
      flags[i] = '\001';
    }
    for (i = 2LL; i <= 8192LL; i++) {
      if (flags[i]) {
        for (k = i + i; k <= 8192LL; k += i) {
          flags[k] = '\000';
        }
        count++;
      }
    }
  }
  printf("Count: %d\n", count);
  return 0;
}
