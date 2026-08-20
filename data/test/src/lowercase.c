#include <stdio.h>
#include <string.h>
void *malloc(unsigned long);
static inline unsigned short toASCIILower(unsigned short c) {
  return c | ((c >= 65 && c <= 90) << 5);
}
static unsigned long lower_StringImp(const unsigned short *data, unsigned long m_length, unsigned short *output) __attribute__((noinline));
static unsigned long lower_StringImpl(const unsigned short *restrict data, unsigned long length, unsigned short *restrict output) {
  unsigned short ored = (unsigned short)0;
  unsigned long i;
  for (i = 0ULL; i < length; i++) {
    unsigned short c = data[i];
    ored |= c;
    output[i] = toASCIILower(c);
  }
  if (!(ored & -128))
    return 1ULL;
  return 0ULL;
}
static unsigned short staticData[] = {(unsigned short)72, (unsigned short)69, (unsigned short)76, (unsigned short)76, (unsigned short)79, (unsigned short)32, (unsigned short)87, (unsigned short)79, (unsigned short)82, (unsigned short)76, (unsigned short)68, (unsigned short)33, (unsigned short)72, (unsigned short)69, (unsigned short)76, (unsigned short)76};
static const unsigned long staticDataLength = 16ULL;
static void doTest(unsigned long numberOfIterations) {
  const unsigned long numberOfCharacters = numberOfIterations;
  const unsigned long testDataLength = staticDataLength * ((staticDataLength - 1ULL + numberOfCharacters) / staticDataLength);
  unsigned short *testData = malloc(2ULL * testDataLength);
  unsigned long i;
  for (i = 0ULL; i < testDataLength; i += staticDataLength)
    memcpy(testData + i, staticData, staticDataLength * 2ULL);
  unsigned short *result = malloc(2ULL * testDataLength);
  printf("iterations (%ld characters)\n", numberOfIterations, numberOfCharacters);
  memset(result, 0, 2ULL * testDataLength);
  for (i = 0ULL; i < 10000000ULL; i++)
    lower_StringImpl(testData, numberOfCharacters, result);
}
int main(int argc, char **argv) {
  unsigned long i;
  for (i = 0ULL; i < 32ULL; i++)
    doTest(i);
  return 0;
}
