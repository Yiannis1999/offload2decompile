char Version[] = "1.1";
typedef char String30[31];
typedef double Array1Dim[51];
typedef double Array2Dim[51][51];
struct Record {
  struct Record *PtrComp;
  unsigned int Discr;
  unsigned int EnumComp;
  double IntComp;
  String30 StringComp;
};
typedef struct Record RecordType;
typedef RecordType *RecordPtr;
extern unsigned int Func1();
extern int Func2();
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int Proc0();
int Proc1();
int Proc2();
int Proc3();
int Proc4();
int Proc5();
int Proc6();
int Proc7();
int Proc8();
int main(argc, argv)
int argc;
char **argv;
{
  printf("calculate floating dhrystones using doubles size %d\n", 8ULL);
  Proc0();
  return 0;
}
double IntGlob;
int BoolGlob;
char Char1Glob;
char Char2Glob;
Array1Dim Array1Glob;
Array2Dim Array2Glob;
RecordPtr PtrGlb;
RecordPtr PtrGlbNext;
int Proc0() {
  double IntLoc1;
  double IntLoc2;
  double IntLoc3;
  char CharLoc;
  char CharIndex;
  unsigned int EnumLoc;
  String30 String1Loc;
  String30 String2Loc;
  register unsigned int i;
  long starttime;
  long benchtime;
  long nulltime;
  starttime = clock();
  for (i = 0U; i < 100000000U; ++i)
    ;
  nulltime = clock() - starttime;
  PtrGlbNext = (RecordPtr)malloc(56ULL);
  PtrGlb = (RecordPtr)malloc(56ULL);
  PtrGlb->PtrComp = PtrGlbNext;
  PtrGlb->Discr = 0U;
  PtrGlb->EnumComp = 10001U;
  PtrGlb->IntComp = 40.;
  strcpy(PtrGlb->StringComp, "DHRYSTONE PROGRAM, SOME STRING");
  strcpy(String1Loc, "DHRYSTONE PROGRAM, 1'ST STRING");
  Array2Glob[8][7] = 10.;
  starttime = clock();
  for (i = 0U; i < 100000000U; ++i) {
    Proc5();
    Proc4();
    IntLoc1 = 2.;
    IntLoc2 = 3.;
    strcpy(String2Loc, "DHRYSTONE PROGRAM, 2'ND STRING");
    EnumLoc = 10000U;
    BoolGlob = !Func2(String1Loc, String2Loc);
    while (IntLoc1 < IntLoc2) {
      IntLoc3 = 5. * IntLoc1 - IntLoc2;
      Proc7(IntLoc1, IntLoc2, &IntLoc3);
      ++IntLoc1;
    }
    Proc8(Array1Glob, Array2Glob, IntLoc1, IntLoc3);
    Proc1(PtrGlb);
    for (CharIndex = 'A'; CharIndex <= Char2Glob; ++CharIndex)
      if (EnumLoc == Func1(CharIndex, 67))
        Proc6(0, &EnumLoc);
    IntLoc3 = IntLoc2 * IntLoc1;
    IntLoc2 = IntLoc3 / IntLoc1;
    IntLoc2 = 7. * (IntLoc3 - IntLoc2) - IntLoc1;
    Proc2(&IntLoc1);
  }
}
int Proc1(PtrParIn)
RecordPtr PtrParIn;
{
  PtrParIn->IntComp = 5.;
  (*(PtrParIn->PtrComp)).IntComp = PtrParIn->IntComp;
  (*(PtrParIn->PtrComp)).PtrComp = PtrParIn->PtrComp;
}
int Proc2(IntParIO)
double *IntParIO;
{
  double IntLoc;
  unsigned int EnumLoc;
  IntLoc = 10. + *IntParIO;
  for (;;) {
    if (Char1Glob == 65) {
      --IntLoc;
      *IntParIO = IntLoc - IntGlob;
      EnumLoc = 0U;
    }
    if (EnumLoc == 0U)
      break;
  }
}
int Proc3(PtrParOut)
RecordPtr *PtrParOut;
{
  if (PtrGlb != ((void *)0))
    *PtrParOut = PtrGlb->PtrComp;
  else
    IntGlob = 100.;
  Proc7(10, IntGlob, &PtrGlb->IntComp);
}
int Proc4() {
  int BoolLoc;
  BoolLoc = Char1Glob == 65;
  BoolLoc |= BoolGlob;
  Char2Glob = 'B';
}
int Proc5() {
  Char1Glob = 'A';
  BoolGlob = 0;
}
extern int Func3();
int Proc6(EnumParIn, EnumParOut)
unsigned int EnumParIn;
unsigned int *EnumParOut;
{
  *EnumParOut = EnumParIn;
  if (!Func3(EnumParIn))
    *EnumParOut = 10002U;
  switch (EnumParIn) {
  case 0U:
    *EnumParOut = 0U;
    break;
  case 10000U:
    if (IntGlob > 100.)
      *EnumParOut = 0U;
    else
      *EnumParOut = 10002U;
    break;
  case 10001U:
    *EnumParOut = 10000U;
    break;
  case 10002U:
    break;
  case 10003U:
    *EnumParOut = 10001U;
  }
}
int Proc7(IntParI1, IntParI2, IntParOut)
double IntParI1;
double IntParI2;
double *IntParOut;
{
  double IntLoc;
  IntLoc = 2. + IntParI1;
  *IntParOut = IntParI2 + IntLoc;
}
int Proc8(Array1Par, Array2Par, IntParI1, IntParI2)
Array1Dim Array1Par;
Array2Dim Array2Par;
double IntParI1;
double IntParI2;
{
  double IntLoc;
  double IntIndex;
  IntLoc = 5. + IntParI1;
  Array1Par[(int)IntLoc] = IntParI2;
  Array1Par[1 + (int)IntLoc] = Array1Par[(int)IntLoc];
  Array1Par[30 + (int)IntLoc] = IntLoc;
  for (IntIndex = IntLoc; IntIndex <= (1. + IntLoc); ++IntIndex)
    Array2Par[(int)IntLoc][(int)IntIndex] = IntLoc;
  ++Array2Par[(int)IntLoc][(int)IntLoc - 1];
  Array2Par[20 + (int)IntLoc][(int)IntLoc] = Array1Par[(int)IntLoc];
  IntGlob = 5.;
}
unsigned int Func1(CharPar1, CharPar2)
char CharPar1;
char CharPar2;
{
  char CharLoc1;
  char CharLoc2;
  CharLoc1 = CharPar1;
  CharLoc2 = CharLoc1;
  if (CharLoc2 != CharPar2)
    return 0U;
  else
    return 10000U;
}
int Func2(StrParI1, StrParI2)
String30 StrParI1;
String30 StrParI2;
{
  double IntLoc;
  char CharLoc;
  IntLoc = 1.;
  while (IntLoc <= 1.)
    if (Func1(StrParI1[(int)IntLoc], StrParI2[1 + (int)IntLoc]) == 0U) {
      CharLoc = 'A';
      ++IntLoc;
    }
  if (CharLoc >= 87 && CharLoc <= 90)
    IntLoc = 7.;
  if (CharLoc == 88)
    return 1;
  else {
    if (strcmp(StrParI1, StrParI2) > 0) {
      IntLoc += 7.;
      return 1;
    } else
      return 0;
  }
}
int Func3(EnumParIn)
unsigned int EnumParIn;
{
  unsigned int EnumLoc;
  EnumLoc = EnumParIn;
  if (EnumLoc == 10001U)
    return 1;
  return 0;
}
