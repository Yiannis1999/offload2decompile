#include <err.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
  float p;
  char c;
} aminoacid_t;
static inline float myrandom(float max) {
  const unsigned long IM = 139968ULL;
  const unsigned long IA = 3877ULL;
  const unsigned long IC = 29573ULL;
  static unsigned long last = 42ULL;
  last = (IC + IA * last) % IM;
  return max * (long)last / IM;
}
static inline void accumulate_probabilities(aminoacid_t *genelist, unsigned long len) {
  float cp = 0.F;
  unsigned long i;
  for (i = 0ULL; i < len; i++) {
    cp += genelist[i].p;
    genelist[i].p = cp;
  }
}
static void repeat_fasta(const char *s, unsigned long count) {
  unsigned long pos = 0ULL;
  unsigned long len = strlen(s);
  char *s2 = malloc(60ULL + len);
  memcpy(s2, s, len);
  memcpy(s2 + len, s, 60ULL);
  do {
    unsigned long line = (60ULL <= (count) ? 60ULL : (count));
    fwrite(s2 + pos, 1ULL, line, stdout);
    putchar(10);
    pos += line;
    if (pos >= len)
      pos -= len;
    count -= line;
  } while (count);
  free(s2);
}
static void random_fasta(const aminoacid_t *genelist, unsigned long count) {
  do {
    unsigned long line = (60ULL <= (count) ? 60ULL : (count));
    unsigned long pos = 0ULL;
    char buf[61];
    do {
      float r = myrandom(1.F);
      unsigned long i = 0ULL;
      while (genelist[i].p < r)
        ++i;
      buf[pos++] = genelist[i].c;
    } while (pos < line);
    buf[line] = '\n';
    fwrite(buf, 1ULL, 1ULL + line, stdout);
    count -= line;
  } while (count);
}
int main(int argc, char **argv) {
  unsigned long n = 5000000ULL;
  static aminoacid_t iub[] = {{0.270000011F, 'a'}, {0.119999997F, 'c'}, {0.119999997F, 'g'}, {0.270000011F, 't'}, {0.0199999996F, 'B'}, {0.0199999996F, 'D'}, {0.0199999996F, 'H'}, {0.0199999996F, 'K'}, {0.0199999996F, 'M'}, {0.0199999996F, 'N'}, {0.0199999996F, 'R'}, {0.0199999996F, 'S'}, {0.0199999996F, 'V'}, {0.0199999996F, 'W'}, {0.0199999996F, 'Y'}};
  static aminoacid_t homosapiens[] = {{0.302954942F, 'a'}, {0.197988302F, 'c'}, {0.197547302F, 'g'}, {0.30150944F, 't'}};
  accumulate_probabilities(iub, 15ULL);
  accumulate_probabilities(homosapiens, 4ULL);
  static const char *const alu = "GGCCGGGCGCGGTGGCTCACGCCTGTAATCCCAGCACTTTGGGAGGCCGAGGCGGGCGGATCACCTGAGGTCAGGAGTTCGAGACCAGCCTGGCCAACATGGTGAAACCCCGTCTCTACTAAAAATACAAAAATTAGCCGGGCGTGGTGGCGCGCGCCTGTAATCCCAGCTACTCGGGAGGCTGAGGCAGGAGAATCGCTTGAACCCGGGAGGCGGAGGTTGCAGTGAGCCGAGATCGCGCCACTGCACTCCAGCCTGGGCGACAGAGCGAGACTCCGTCTCAAAAA";
  puts(">ONE Homo sapiens alu");
  repeat_fasta(alu, 2ULL * n);
  puts(">TWO IUB ambiguity codes");
  random_fasta(iub, 3ULL * n);
  puts(">THREE Homo sapiens frequency");
  random_fasta(homosapiens, 5ULL * n);
  return 0;
}
