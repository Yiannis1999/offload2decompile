#include <stdio.h>
#include <stdlib.h>
typedef struct {
  int operand1, operand2;
  int operation;
} Comb;
static int goal;
static int listLength;
static int *workList;
static Comb *combList;
static Comb *solution;
static int best = 0;
static int dmax;
static int stopSearch;
static int bestDepth = 0;
static int nbNodes;
int *newWorkList(int length) {
  int *newList = (int *)calloc(length, 4ULL);
  if (newList)
    return newList;
  else {
    fwrite("Out of memory for work list\n", 1ULL, 28ULL, stderr);
    exit(1);
  }
}
Comb *newCombList(int length) {
  Comb *newList = (Comb *)calloc(length, 12ULL);
  if (newList)
    return newList;
  else {
    fwrite("Out of memory for combination list\n", 1ULL, 35ULL, stderr);
    exit(1);
  }
}
void initWorkList(int *workList, int *givenList, int length) {
  int i;
  for (i = 0; i < length; i++)
    workList[i] = givenList[i];
}
void initCombList(Comb *combList, int length) {
  int i;
  for (i = 0; i < length; i++)
    combList[i].operation = 0;
}
void saveSolution(Comb *sol, Comb *combList, int length) {
  int i;
  for (i = 0; i < length; i++) {
    sol[i].operand1 = combList[i].operand1;
    sol[i].operand2 = combList[i].operand2;
    sol[i].operation = combList[i].operation;
  }
  sol[length].operation = 0;
}
int calculate(Comb *comb) {
  switch (comb->operation) {
  case 1:
    return comb->operand1 + comb->operand2;
  case 2:
    return comb->operand1 - comb->operand2;
  case 3:
    return comb->operand1 * comb->operand2;
  case 4:
    return comb->operand1 / comb->operand2;
  default:
    return 0;
  }
}
void printSolution(Comb *combList, int length) {
  int i;
  for (i = 0; i < length; i++) {
    printf("%d", combList[i].operand1);
    switch (combList[i].operation) {
    case 0:
      putchar(32);
      break;
    case 1:
      putchar(43);
      break;
    case 2:
      putchar(45);
      break;
    case 3:
      putchar(42);
      break;
    case 4:
      putchar(58);
      break;
    default:
      printf(" d%d ", combList[i].operation);
    }
    printf("%d=%d", combList[i].operand2, calculate(&combList[i]));
    if (i < length - 1)
      printf("; ");
    else
      puts(".");
  }
  putchar(10);
}
void printList(int *list, int length, int mask) {
  int i;
  for (i = 0; i < length; i++) {
    if ((1 << i) & mask)
      continue;
    printf("%d ", list[i]);
  }
  putchar(10);
}
void recSearch(int searchDepth, int usedMask) {
  int currOp;
  int newMask;
  int operand1;
  int operand2;
  if (stopSearch)
    return;
  nbNodes++;
  if (searchDepth == dmax) {
    if (abs(workList[listLength - 1 + searchDepth] - goal) < abs(best - goal)) {
      best = workList[listLength - 1 + searchDepth];
      bestDepth = searchDepth;
      saveSolution(solution, combList, searchDepth);
      if (best == goal) {
        printSolution(combList, searchDepth);
        stopSearch = 1;
      }
    }
  } else {
    int working1, working2;
    int temp;
    for (currOp = 1; currOp <= 4; currOp++) {
      for (operand1 = 0; operand1 < listLength + searchDepth; operand1++) {
        if ((1 << operand1) & usedMask)
          continue;
        for (operand2 = 0; operand2 < operand1; operand2++) {
          if ((1 << operand2) & usedMask)
            continue;
          working1 = workList[operand1];
          working2 = workList[operand2];
          if ((currOp == 3 || currOp == 4) && (working1 == 1 || working2 == 1))
            continue;
          if (working1 == 0 || working2 == 0)
            continue;
          if (currOp == 4 && (working1 % working2))
            continue;
          if ((currOp == 4 || currOp == 2) && (working1 < working2)) {
            temp = working1;
            working1 = working2;
            working2 = temp;
          }
          newMask = usedMask | (1 << operand1) | (1 << operand2);
          combList[searchDepth].operand1 = working1;
          combList[searchDepth].operand2 = working2;
          combList[searchDepth].operation = currOp;
          workList[listLength + searchDepth] = calculate(&combList[searchDepth]);
          recSearch(1 + searchDepth, newMask);
        }
      }
    }
  }
}
void doSearch(void) {
  int i;
  for (i = 0; i < listLength; i++)
    if (abs(workList[i] - goal) < abs(best - goal)) {
      best = workList[i];
    }
  if (best == goal) {
    puts(".");
    return;
  }
  for (dmax = 1; dmax < listLength; dmax++) {
    recSearch(0, 0);
    if (stopSearch)
      break;
  }
  if (stopSearch == 0)
    printSolution(solution, bestDepth);
}
int getInput(void) {
  int nums[16];
  int i = 0;
  int c;
  nums[0] = 13;
  nums[1] = 32;
  nums[2] = 14;
  nums[3] = 1412;
  while ((c = getchar()) != 10 && c != -1) {
    ungetc(c, stdin);
    fscanf(stdin, "%d", &nums[i]);
    i++;
  }
  if (i == 0)
    i = 4;
  listLength = i - 1;
  goal = nums[listLength];
  workList = newWorkList(2 * listLength);
  combList = newCombList(listLength);
  solution = newCombList(listLength);
  initWorkList(workList, nums, listLength);
  initCombList(combList, listLength);
  initCombList(solution, listLength);
  return (listLength);
}
void search(void) {
  stopSearch = 0;
  nbNodes = 0;
  doSearch();
}
int main(int argc, char *argv[]) {
  if (getInput())
    search();
  return 0;
}
