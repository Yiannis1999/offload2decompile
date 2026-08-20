#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum { ht_num_primes = 28 };
static unsigned long ht_prime_list[28] = {53ULL, 97ULL, 193ULL, 389ULL, 769ULL, 1543ULL, 3079ULL, 6151ULL, 12289ULL, 24593ULL, 49157ULL, 98317ULL, 196613ULL, 393241ULL, 786433ULL, 1572869ULL, 3145739ULL, 6291469ULL, 12582917ULL, 25165843ULL, 50331653ULL, 100663319ULL, 201326611ULL, 402653189ULL, 805306457ULL, 1610612741ULL, 3221225473ULL, 4294967291ULL};
struct ht_node {
  char *key;
  int val;
  struct ht_node *next;
};
struct ht_ht {
  int size;
  struct ht_node **tbl;
  int iter_index;
  struct ht_node *iter_next;
  int items;
};
static int ht_val(struct ht_node *node) {
  return (node->val);
}
static char *ht_key(struct ht_node *node) {
  return (node->key);
}
static int ht_hashcode(struct ht_ht *ht, char *key) {
  unsigned long val = 0ULL;
  for (; *key; ++key)
    val = 5ULL * val + *key;
  return (val % ht->size);
}
struct ht_node *ht_node_create(char *key) {
  char *newkey;
  struct ht_node *node;
  if ((node = (struct ht_node *)malloc(24ULL)) == 0) {
    perror("malloc ht_node");
    exit(1);
  }
  if ((newkey = (char *)strdup(key)) == 0) {
    perror("strdup newkey");
    exit(1);
  }
  node->key = newkey;
  node->val = 0;
  node->next = (struct ht_node *)((void *)0);
  return (node);
}
struct ht_ht *ht_create(int size) {
  int i = 0;
  struct ht_ht *ht = (struct ht_ht *)malloc(40ULL);
  while (ht_prime_list[i] < size) {
    i++;
  }
  ht->size = ht_prime_list[i];
  ht->tbl = (struct ht_node **)calloc(ht->size, 8ULL);
  ht->iter_index = 0;
  ht->iter_next = 0;
  ht->items = 0;
  return (ht);
}
void ht_destroy(struct ht_ht *ht) {
  struct ht_node *cur, *next;
  int i;
  for (i = 0; i < ht->size; i++) {
    next = ht->tbl[i];
    while (next) {
      cur = next;
      next = next->next;
      free(cur->key);
      free(cur);
    }
  }
  free(ht->tbl);
  free(ht);
}
static struct ht_node *ht_find(struct ht_ht *ht, char *key) {
  int hash_code = ht_hashcode(ht, key);
  struct ht_node *node = ht->tbl[hash_code];
  while (node) {
    if (strcmp(key, node->key) == 0)
      return (node);
    node = node->next;
  }
  return ((struct ht_node *)((void *)0));
}
static struct ht_node *ht_find_new(struct ht_ht *ht, char *key) {
  int hash_code = ht_hashcode(ht, key);
  struct ht_node *prev = 0, *node = ht->tbl[hash_code];
  while (node) {
    if (strcmp(key, node->key) == 0)
      return (node);
    prev = node;
    node = node->next;
  }
  ht->items++;
  if (prev) {
    return (prev->next = ht_node_create(key));
  } else {
    return (ht->tbl[hash_code] = ht_node_create(key));
  }
}
static struct ht_node *ht_next(struct ht_ht *ht) {
  unsigned long index;
  struct ht_node *node = ht->iter_next;
  if (node) {
    ht->iter_next = node->next;
    return (node);
  } else {
    while (ht->iter_index < ht->size) {
      index = ht->iter_index++;
      if (ht->tbl[index]) {
        ht->iter_next = ht->tbl[index]->next;
        return (ht->tbl[index]);
      }
    }
  }
  return ((struct ht_node *)((void *)0));
}
static struct ht_node *ht_first(struct ht_ht *ht) {
  ht->iter_index = 0;
  ht->iter_next = (struct ht_node *)((void *)0);
  return (ht_next(ht));
}
static int ht_count(struct ht_ht *ht) {
  return (ht->items);
}
int main(int argc, char *argv[]) {
  int i, c = 0, n = ((argc == 2) ? atoi(argv[1]) : 3500000);
  char buf[32];
  struct ht_ht *ht = ht_create(n);
  for (i = 1; i <= n; i++) {
    sprintf(buf, "%x", i);
    (ht_find_new(ht, buf))->val = i;
  }
  for (i = n; i > 0; i--) {
    sprintf(buf, "%d", i);
    if (ht_find(ht, buf))
      c++;
  }
  ht_destroy(ht);
  printf("%d\n", c);
  return 0;
}
