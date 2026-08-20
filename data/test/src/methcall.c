#include <stdio.h>
#include <stdlib.h>
enum { false,
       true };
typedef struct Toggle {
  char state;
  char (*value)(struct Toggle *);
  struct Toggle *(*activate)(struct Toggle *);
} Toggle;
char toggle_value(Toggle *this) {
  return (this->state);
}
Toggle *toggle_activate(Toggle *this) {
  this->state = !this->state;
  return (this);
}
Toggle *init_Toggle(Toggle *this, char start_state) {
  this->state = start_state;
  this->value = toggle_value;
  this->activate = toggle_activate;
  return (this);
}
Toggle *new_Toggle(char start_state) {
  Toggle *this = (Toggle *)malloc(24ULL);
  return (init_Toggle(this, start_state));
}
typedef struct NthToggle {
  char state;
  char (*value)(struct Toggle *);
  struct Toggle *(*activate)(struct Toggle *);
  int count_max;
  int counter;
} NthToggle;
NthToggle *nth_toggle_activate(NthToggle *this) {
  if (++this->counter >= this->count_max) {
    this->state = !this->state;
    this->counter = 0;
  }
  return (this);
}
NthToggle *init_NthToggle(NthToggle *this, int max_count) {
  this->count_max = max_count;
  this->counter = 0;
  this->activate = (Toggle * (*)(Toggle *)) nth_toggle_activate;
  return (this);
}
NthToggle *new_NthToggle(char start_state, int max_count) {
  NthToggle *this = (NthToggle *)malloc(32ULL);
  this = (NthToggle *)init_Toggle((Toggle *)this, start_state);
  return (init_NthToggle(this, max_count));
}
int main(int argc, char *argv[]) {
  int i, n = ((argc == 2) ? atoi(argv[1]) : 500000000);
  Toggle *tog;
  NthToggle *ntog;
  char val = '\001';
  tog = new_Toggle('\001');
  for (i = 0; i < n; i++) {
    val = tog->activate(tog)->value(tog);
  }
  puts(val ? "true\n" : "false\n");
  free(tog);
  val = '\001';
  ntog = new_NthToggle(val, 3);
  for (i = 0; i < n; i++) {
    val = ntog->activate(ntog)->value(ntog);
  }
  puts(val ? "true\n" : "false\n");
  free(ntog);
  return 0;
}
