#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int reg_len;
typedef struct cells {
  int f_free;
  int faulty;
  struct cells *next;
} misr_type;
int simulate(int iterations, misr_type *present, double prob, char *structure);
void init(misr_type *present);
void kill_list(misr_type *present);
void create_link_list(misr_type *cell_array);
int main(int argc, char *argv[]) {
  misr_type cell_array;
  int num_vect, num_times, num_true, i;
  double prob;
  char structure[100];
  unsigned short seed[3];
  if (0) {
    puts("Usage: MISR fileout reg_len #_vectors prob #_times [structure] [seed] [seed] [seed]");
    return 1;
  }
  reg_len = num_vect = 10;
  prob = 0.25;
  num_times = 100000;
  if (argc > 6)
    strcpy(structure, argv[6]);
  else {
    for (i = 1; i < reg_len; i++)
      structure[i] = '0';
    structure[0] = '1';
    structure[reg_len] = '\000';
  }
  if (argc > 7)
    sscanf(argv[7], "%hu", &seed[0]);
  else
    seed[0] = (unsigned short)1;
  if (argc > 8)
    sscanf(argv[8], "%hu", &seed[1]);
  else
    seed[1] = (unsigned short)0;
  if (argc > 9)
    sscanf(argv[9], "%hu", &seed[2]);
  else
    seed[2] = (unsigned short)0;
  if (reg_len > 100) {
    printf("Register too long; Max. = %d\n", 100);
    return 2;
  }
  if ((prob > 1.) || (prob < 0.)) {
    puts("Prob. out of range 0=<Prob>=1");
    return 3;
  }
  if (strlen(structure) != reg_len) {
    puts("Structure does not match Register length:");
    return 4;
  }
  seed48(seed);
  create_link_list(&cell_array);
  num_true = 0;
  if (num_vect != 0) {
    for (i = 0; i < num_times; i++) {
      init(&cell_array);
      num_true += simulate(num_vect, &cell_array, prob, structure);
    }
  } else {
    init(&cell_array);
    simulate(10000, &cell_array, prob, structure);
    for (i = 0; i < num_times; i++) {
      num_true += simulate(1, &cell_array, prob, structure);
    }
  }
  printf("reg_len\t#_vect\tprob      #_tms\tstruct\tseed1\tseed2\tseed3\tProb same output\n ");
  printf("%d\t%d\t%.3e %d\t%s\t%d\t%d\t%d\t%.8e\n", reg_len, num_vect, prob, num_times, structure, seed[0], seed[1], seed[2], (double)(num_times - num_true) / (double)num_times);
  return 0;
}
void create_link_list(misr_type *cell_array) {
  int i;
  misr_type *temp, *present;
  memset(cell_array, 0, 16ULL);
  present = cell_array;
  for (i = 0; i < 1 + reg_len; i++) {
    temp = (misr_type *)malloc(16ULL);
    temp->f_free = 1;
    temp->faulty = 1;
    temp->next = ((void *)0);
    present->next = temp;
    present = present->next;
  }
}
void kill_list(misr_type *present) {
  misr_type *temp;
  while (present) {
    temp = present->next;
    free(present);
    present = temp;
  }
  return;
}
void init(misr_type *present) {
  while (present->next != ((void *)0)) {
    present->faulty = present->f_free;
    present = present->next;
  }
}
int simulate(int iterations, misr_type *present, double prob, char *structure) {
  misr_type *temp;
  int different, savef_free, savefaulty;
  int rem, quot, h, i, j;
  long randv;
  double randprob;
  different = 0;
  quot = (reg_len - 1) / 31;
  rem = (reg_len - 1) % 31;
  temp = present;
  for (h = 0; h < iterations; h++) {
    savef_free = 0;
    savefaulty = 0;
    for (i = 0; i < quot; i++) {
      randv = lrand48();
      for (j = 0; j < 31; j++) {
        if (structure[31 * i + j] == 49) {
          savef_free += temp->f_free;
          savefaulty += temp->faulty;
        }
        temp->f_free = ((temp->next->f_free + randv) & 1LL);
        randprob = ((double)(lrand48() % 1000LL) / 1000.);
        if (prob > randprob)
          randv ^= 1LL;
        temp->faulty = ((temp->next->faulty + randv) & 1LL);
        temp = temp->next;
        randv >>= 1;
      }
    }
    randv = lrand48();
    for (j = 0; j < rem; j++) {
      if (structure[31 * quot + j] == 49) {
        savef_free += temp->f_free;
        savefaulty += temp->faulty;
      }
      temp->f_free = ((temp->next->f_free + randv) & 1LL);
      randprob = ((double)(lrand48() % 1000LL) / 1000.);
      if (prob > randprob)
        randv ^= 1LL;
      temp->faulty = ((temp->next->faulty + randv) & 1LL);
      temp = temp->next;
      randv >>= 1;
    }
    randv = lrand48();
    if (structure[reg_len - 1] == 49) {
      savef_free += temp->f_free;
      savefaulty += temp->faulty;
    }
    temp->f_free = ((savef_free + randv) & 1LL);
    randprob = ((double)(lrand48() % 10000LL) / 1.0E+4);
    if (prob > randprob)
      randv ^= 1LL;
    temp->faulty = ((savefaulty + randv) & 1LL);
    temp = present;
  }
  for (i = 0; i < reg_len; i++) {
    if (temp->f_free != temp->faulty)
      different = 1;
    temp = temp->next;
  }
  return different;
}
