int atoi(char *);
#include <stdio.h>
unsigned long fib(unsigned long n) {
  if (n < 2ULL)
    return 1ULL;
  else
    return (fib(n - 2ULL) + fib(n - 1ULL));
}
int main(int argc, char *argv[]) {
  int N = ((argc == 2) ? atoi(argv[1]) : 43);
  printf("%ld\n", fib(N));
  return 0;
}
