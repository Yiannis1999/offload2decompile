#include <math.h>
#include <memory.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
static long seed = 1325LL;
static const long IA = 16807LL;
static const long IM = 2147483647LL;
static const long IQ = 127773LL;
static const long IR = 2836LL;
static const long MASK = 123459876LL;
static unsigned long random4() {
  long k;
  unsigned long result;
  seed ^= MASK;
  k = seed / IQ;
  seed = IA * (seed - IQ * k) - IR * k;
  if (seed < 0LL)
    seed += IM;
  result = (unsigned long)(seed % 32LL);
  seed ^= MASK;
  return result;
}
static const int NUM_LOOPS = 30;
static const int TEST_SIZE = 10000000;
unsigned char *generate_test_data(unsigned long n) {
  char *codes = "ABCDEFGHIJKLMNOPQRSTUVWXYZ012345";
  unsigned char *result = (unsigned char *)malloc(n);
  unsigned char *ptr = result;
  int i;
  for (i = 0; i < n; ++i) {
    *ptr = (unsigned char)codes[random4()];
    ++ptr;
  }
  return result;
}
static void heap_adjust(unsigned long *freq, unsigned long *heap, int n, int k) {
  int j;
  int v = heap[k - 1];
  while (k <= (n / 2)) {
    j = k + k;
    if ((j < n) && (freq[heap[j - 1]] > freq[heap[j]]))
      ++j;
    if (freq[v] < freq[heap[j - 1]])
      break;
    heap[k - 1] = heap[j - 1];
    k = j;
  }
  heap[k - 1] = v;
}
void compdecomp(unsigned char *data, unsigned long data_len) {
  unsigned long i, j, n, mask;
  unsigned long k, t;
  unsigned char c;
  unsigned char *cptr;
  unsigned char *dptr = data;
  unsigned char *comp = (unsigned char *)malloc(1ULL + data_len);
  unsigned long freq[512];
  unsigned long heap[256];
  int link[512];
  unsigned long code[256];
  unsigned char clen[256];
  memset(comp, 0, (1ULL + data_len));
  memset(freq, 0, 4096ULL);
  memset(heap, 0, 2048ULL);
  memset(link, 0, 2048ULL);
  memset(code, 0, 2048ULL);
  memset(clen, 0, 256ULL);
  for (i = 0ULL; i < data_len; ++i) {
    ++freq[(unsigned long)(*dptr)];
    ++dptr;
  }
  n = 0ULL;
  for (i = 0ULL; i < 256ULL; ++i) {
    if (freq[i]) {
      heap[n] = i;
      ++n;
    }
  }
  for (i = n; i > 0ULL; --i)
    heap_adjust(freq, heap, n, i);
  unsigned long temp;
  while (n > 1ULL) {
    --n;
    temp = heap[0];
    heap[0] = heap[n];
    heap_adjust(freq, heap, n, 1);
    freq[256ULL + n] = freq[heap[0]] + freq[temp];
    link[temp] = 256ULL + n;
    link[heap[0]] = 18446744073709551360ULL - n;
    heap[0] = 256ULL + n;
    heap_adjust(freq, heap, n, 1);
  }
  link[256ULL + n] = 0;
  unsigned long m, x, maxx = 0ULL, maxi = 0ULL;
  int l;
  for (m = 0ULL; m < 256ULL; ++m) {
    if (!freq[m]) {
      code[m] = 0ULL;
      clen[m] = '\000';
    } else {
      i = 0ULL;
      j = 1ULL;
      x = 0ULL;
      l = link[m];
      while (l) {
        if (l < 0) {
          x += j;
          l = -l;
        }
        l = link[l];
        j <<= 1;
        ++i;
      }
      code[m] = (unsigned long)x;
      clen[m] = (unsigned char)i;
      if (x > maxx)
        maxx = x;
      if (i > maxi)
        maxi = i;
    }
  }
  if (maxi > 64ULL) {
    fwrite("error: bit code overflow\n", 1ULL, 25ULL, stderr);
    exit(1);
  }
  unsigned long comp_len = 0ULL;
  char bout = '\000';
  int bit = -1;
  dptr = data;
  if (maxx == 0ULL) {
    fwrite("error: file has only one value!\n", 1ULL, 32ULL, stderr);
    exit(1);
  }
  for (j = 0ULL; j < data_len; ++j) {
    mask = 1 << (clen[(*dptr)] - 1);
    for (i = 0ULL; i < clen[(*dptr)]; ++i) {
      if (bit == 7) {
        comp[comp_len] = bout;
        ++comp_len;
        if (comp_len == data_len) {
          fwrite("error: no compression\n", 1ULL, 22ULL, stderr);
          exit(1);
        }
        bit = 0;
        bout = '\000';
      } else {
        ++bit;
        bout <<= 1;
      }
      if (code[(*dptr)] & mask)
        bout |= 1;
      mask >>= 1;
    }
    ++dptr;
  }
  bout <<= (7 - bit);
  comp[comp_len] = bout;
  ++comp_len;
  unsigned long heap2[256];
  char outc[256];
  memset(heap2, 0, 2048ULL);
  char *optr = outc;
  for (j = 0ULL; j < 256ULL; ++j) {
    (*optr) = (char)j;
    ++optr;
    if (code[j] | clen[j]) {
      k = 0ULL;
      mask = 1 << (clen[j] - 1);
      for (i = 0ULL; i < clen[j]; ++i) {
        k = 1ULL + 2ULL * k;
        if (code[j] & mask)
          ++k;
        mask >>= 1;
      }
      heap2[j] = k;
    }
  }
  for (i = 1ULL; i < 256ULL; ++i) {
    t = heap2[i];
    c = outc[i];
    j = i;
    while ((j) && (heap2[j - 1ULL] > t)) {
      heap2[j] = heap2[j - 1ULL];
      outc[j] = outc[j - 1ULL];
      --j;
    }
    heap2[j] = t;
    outc[j] = c;
  }
  for (j = 0ULL; heap2[j] == 0ULL; ++j)
    ;
  k = 0ULL;
  i = j;
  mask = 128ULL;
  n = 0ULL;
  cptr = comp;
  dptr = data;
  while (n < data_len) {
    k = 1ULL + 2ULL * k;
    if ((*cptr) & mask)
      ++k;
    while (heap2[i] < k)
      ++i;
    if (k == heap2[i]) {
      (*dptr) = outc[i];
      ++dptr;
      ++n;
      k = 0ULL;
      i = j;
    }
    if (mask > 1ULL)
      mask >>= 1;
    else {
      mask = 128ULL;
      ++cptr;
    }
  }
  free(comp);
}
int main(int argc, char **argv) {
  int i;
  char ga_testing = '\000';
  if (argc > 1) {
    for (i = 1; i < argc; ++i) {
      if (!strcmp(argv[1], "-ga")) {
        ga_testing = '\001';
        break;
      }
    }
  }
  unsigned char *test_data = generate_test_data(TEST_SIZE);
  for (i = 0; i < NUM_LOOPS; ++i)
    compdecomp(test_data, TEST_SIZE);
  double run_time = 0.;
  free(test_data);
  if (ga_testing)
    fprintf(stdout, "%f", run_time);
  else
    fprintf(stdout, "\nhuffbench (Std. C) run time: %f\n\n", run_time);
  fflush(stdout);
  return 0;
}
