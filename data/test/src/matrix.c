#include <stdio.h>
#include <stdlib.h>
int **mkmatrix(int rows, int cols) {
  int i, j, count = 1;
  int **m = (int **)malloc(8ULL * rows);
  for (i = 0; i < rows; i++) {
    m[i] = (int *)malloc(4ULL * cols);
    for (j = 0; j < cols; j++) {
      m[i][j] = count++;
    }
  }
  return (m);
}
void zeromatrix(int rows, int cols, int **m) {
  int i, j;
  for (i = 0; i < rows; i++)
    for (j = 0; j < cols; j++)
      m[i][j] = 0;
}
void freematrix(int rows, int **m) {
  while (--rows > -1) {
    free(m[rows]);
  }
  free(m);
}
int **mmult(int rows, int cols, int **m1, int **m2, int **m3) {
  int i, j, k, val;
  for (i = 0; i < rows; i++) {
    for (j = 0; j < cols; j++) {
      val = 0;
      for (k = 0; k < cols; k++) {
        val += m1[i][k] * m2[k][j];
      }
      m3[i][j] = val;
    }
  }
  return (m3);
}
int main(int argc, char *argv[]) {
  int i, n = ((argc == 2) ? atoi(argv[1]) : 3000000);
  int **m1 = mkmatrix(10, 10);
  int **m2 = mkmatrix(10, 10);
  int **mm = mkmatrix(10, 10);
  for (i = 0; i < n; i++) {
    mm = mmult(10, 10, m1, m2, mm);
  }
  printf("%d %d %d %d\n", mm[0][0], mm[2][3], mm[3][2], mm[4][4]);
  freematrix(10, m1);
  freematrix(10, m2);
  freematrix(10, mm);
  return 0;
}
