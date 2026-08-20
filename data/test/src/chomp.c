#include <stdio.h>
#include <stdlib.h>
struct _list {
  int *data;
  struct _list *next;
} *wanted;
struct _play {
  int value;
  int *state;
  struct _list *first;
  struct _play *next;
} *game_tree;
int nrow, ncol;
int *copy_data(data)
int *data;
{
  int *new = (int *)malloc(4ULL * ncol);
  int counter = ncol;
  while (counter--)
    new[counter] = data[counter];
  return new;
}
int next_data(int *data) {
  int counter = 0;
  int valid = 0;
  while ((counter != ncol) && (!valid)) {
    if (data[counter] == nrow) {
      data[counter] = 0;
      counter++;
    } else {
      data[counter]++;
      valid = 1;
    }
  }
  return valid;
}
void melt_data(int *data1, int *data2) {
  int counter = ncol;
  while (counter--) {
    if (data1[counter] > data2[counter])
      data1[counter] = data2[counter];
  }
}
int equal_data(int *data1, int *data2) {
  int counter = ncol;
  while ((counter--) && (data1[counter] == data2[counter]))
    ;
  return (counter < 0);
}
int valid_data(int *data) {
  int low;
  int counter = 0;
  low = nrow;
  while (counter != ncol) {
    if (data[counter] > low)
      break;
    low = data[counter];
    counter++;
  }
  return (counter == ncol);
}
void dump_list(struct _list *list) {
  if (list != ((void *)0)) {
    dump_list(list->next);
    free(list->data);
    free(list);
  }
}
void dump_play(play) struct _play *play;
{
  if (play != ((void *)0)) {
    dump_play(play->next);
    dump_list(play->first);
    free(play->state);
    free(play);
  }
}
int get_value(int *data) {
  struct _play *search;
  search = game_tree;
  while (!equal_data(search->state, data))
    search = search->next;
  return search->value;
}
void show_data(int *data) {
  int counter = 0;
  while (counter != ncol) {
    printf("%d", data[counter++]);
    if (counter != ncol)
      putchar(44);
  }
}
void show_move(int *data) {
  putchar(40);
  show_data(data);
  puts(")");
}
void show_list(struct _list *list) {
  while (list != ((void *)0)) {
    show_move(list->data);
    list = list->next;
  }
}
void show_play(struct _play *play) {
  while (play != ((void *)0)) {
    puts("For state :");
    show_data(play->state);
    printf("  value = %d\n", play->value);
    puts("We get, in order :");
    show_list(play->first);
    play = play->next;
  }
}
int in_wanted(int *data) {
  struct _list *current;
  current = wanted;
  while (current != ((void *)0)) {
    if (equal_data(current->data, data))
      break;
    current = current->next;
  }
  if (current == ((void *)0))
    return 0;
  return 1;
}
int *make_data(int row, int col) {
  int count;
  int *new = (int *)malloc(4ULL * ncol);
  for (count = 0; count != col; count++)
    new[count] = nrow;
  for (; count != ncol; count++)
    new[count] = row;
  return new;
}
struct _list *make_list(int *data, int *value, int *all) {
  int row, col;
  int *temp;
  struct _list *head, *current;
  *value = 1;
  head = (struct _list *)malloc(16ULL);
  head->next = ((void *)0);
  current = head;
  for (row = 0; row != nrow; row++) {
    for (col = 0; col != ncol; col++) {
      temp = make_data(row, col);
      melt_data(temp, data);
      if (!equal_data(temp, data)) {
        current->next = (struct _list *)malloc(16ULL);
        current->next->data = copy_data(temp);
        current->next->next = ((void *)0);
        current = current->next;
        if (*value == 1)
          *value = get_value(temp);
        if ((!*all) && (*value == 0)) {
          col = ncol - 1;
          row = nrow - 1;
          if (in_wanted(temp))
            *all = 2;
        }
      } else {
        if (col == 0)
          row = nrow - 1;
        col = ncol - 1;
      }
      free(temp);
    }
  }
  current = head->next;
  free(head);
  if (current != ((void *)0))
    *value = 1 - *value;
  return current;
}
struct _play *make_play(int all) {
  int val;
  int *temp;
  struct _play *head, *current;
  head = (struct _play *)malloc(32ULL);
  current = head;
  game_tree = ((void *)0);
  temp = make_data(0, 0);
  temp[0]--;
  while (next_data(temp)) {
    if (valid_data(temp)) {
      current->next = (struct _play *)malloc(32ULL);
      if (game_tree == ((void *)0))
        game_tree = current->next;
      current->next->state = copy_data(temp);
      current->next->first = make_list(temp, &val, &all);
      current->next->value = val;
      current->next->next = ((void *)0);
      current = current->next;
      if (all == 2) {
        free(temp);
        temp = make_data(nrow, ncol);
      }
    }
  }
  current = head->next;
  free(head);
  return current;
}
void make_wanted(int *data) {
  int row, col;
  int *temp;
  struct _list *head, *current;
  head = (struct _list *)malloc(16ULL);
  head->next = ((void *)0);
  current = head;
  for (row = 0; row != nrow; row++) {
    for (col = 0; col != ncol; col++) {
      temp = make_data(row, col);
      melt_data(temp, data);
      if (!equal_data(temp, data)) {
        current->next = (struct _list *)malloc(16ULL);
        current->next->data = copy_data(temp);
        current->next->next = ((void *)0);
        current = current->next;
      } else {
        if (col == 0)
          row = nrow - 1;
        col = ncol - 1;
      }
      free(temp);
    }
  }
  current = head->next;
  free(head);
  wanted = current;
}
int *get_good_move(struct _list *list) {
  if (list == ((void *)0))
    return ((void *)0);
  while ((list->next != ((void *)0)) && (get_value(list->data)))
    list = list->next;
  return copy_data(list->data);
}
int *get_winning_move(struct _play *play) {
  int *temp;
  while (play->next != ((void *)0))
    play = play->next;
  temp = get_good_move(play->first);
  return temp;
}
struct _list *where(int *data, struct _play *play) {
  while (!equal_data(play->state, data))
    play = play->next;
  return play->first;
}
void get_real_move(int *data1, int *data2, int *row, int *col) {
  *col = 0;
  while (data1[*col] == data2[*col])
    (*col)++;
  *row = data1[*col];
}
int main(void) {
  int row, col, maxrow, player;
  int *win, *current, *temp;
  struct _play *tree, *look;
  puts("Mode : 1 -> multiple first moves");
  puts("       2 -> report game");
  puts("       3 -> good positions");
  printf(" Selection : ");
  row = 2;
  switch (row) {
  case 1:
    printf("Enter number of Columns       : ");
    scanf("%d", &ncol);
    printf("Enter Initial number of Rows : ");
    scanf("%d", &nrow);
    printf("Enter Maximum number of Rows : ");
    scanf("%d", &maxrow);
    for (; nrow <= maxrow; nrow++) {
      make_wanted(make_data(nrow, ncol));
      tree = make_play(0);
      win = get_winning_move(tree);
      get_real_move(win, make_data(nrow, ncol), &row, &col);
      printf("The winning initial move for %d x %d CHOMP is (%d,%d)\n", nrow, ncol, row, col);
      dump_play(tree);
      dump_list(wanted);
    }
    break;
  case 2:
    printf("Enter number of Columns : ");
    ncol = 7;
    printf("Enter number of Rows    : ");
    nrow = 8;
    tree = make_play(1);
    player = 0;
    current = make_data(nrow, ncol);
    while (current != ((void *)0)) {
      temp = get_good_move(where(current, tree));
      if (temp != ((void *)0)) {
        get_real_move(temp, current, &row, &col);
        printf("player %d plays at (%d,%d)\n", player, row, col);
        player = 1 - player;
        free(current);
      }
      current = temp;
    }
    dump_play(tree);
    printf("player %d loses\n", 1 - player);
    break;
  case 3:
    printf("Enter number of Columns : ");
    scanf("%d", &ncol);
    printf("Enter number of Rows    : ");
    scanf("%d", &nrow);
    puts("ATTENTION : representation is as in a _data structure");
    tree = make_play(1);
    look = tree;
    while (look != ((void *)0)) {
      if (look->value == 0)
        show_move(look->state);
      look = look->next;
    }
    dump_play(tree);
    break;
  }
  return 0;
}
