#include <stdio.h>
#include <stdlib.h>
struct packet {
  struct packet *p_link;
  int p_id;
  int p_kind;
  int p_a1;
  char p_a2[4];
};
struct task {
  struct task *t_link;
  int t_id;
  int t_pri;
  struct packet *t_wkq;
  int t_state;
  struct task *(*t_fn)(struct packet *);
  long t_v1;
  long t_v2;
};
char alphabet[28] = "0ABCDEFGHIJKLMNOPQRSTUVWXYZ";
struct task *tasktab[11] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
struct task *tasklist = 0;
struct task *tcb;
long taskid;
long v1;
long v2;
int qpktcount = 0;
int holdcount = 0;
int tracing = 1;
int layout = 0;
void append(struct packet *pkt, struct packet *ptr);
void createtask(int id, int pri, struct packet *wkq, int state, struct task *(*fn)(struct packet *), long v1, long v2) {
  struct task *t = (struct task *)malloc(56ULL);
  tasktab[id] = t;
  t->t_link = tasklist;
  t->t_id = id;
  t->t_pri = pri;
  t->t_wkq = wkq;
  t->t_state = state;
  t->t_fn = fn;
  t->t_v1 = v1;
  t->t_v2 = v2;
  tasklist = t;
}
struct packet *pkt(struct packet *link, int id, int kind) {
  int i;
  struct packet *p = (struct packet *)malloc(24ULL);
  for (i = 0; i <= 3; i++)
    p->p_a2[i] = '\000';
  p->p_link = link;
  p->p_id = id;
  p->p_kind = kind;
  p->p_a1 = 0;
  return (p);
}
void trace(char a) {
  if (--layout <= 0) {
    putchar(10);
    layout = 50;
  }
  putchar(a);
}
void schedule() {
  while (tcb != 0) {
    struct packet *pkt;
    struct task *newtcb;
    pkt = 0;
    switch (tcb->t_state) {
    case 3:
      pkt = tcb->t_wkq;
      tcb->t_wkq = pkt->p_link;
      tcb->t_state = tcb->t_wkq == 0 ? 0 : 1;
    case 0:
    case 1:
      taskid = tcb->t_id;
      v1 = tcb->t_v1;
      v2 = tcb->t_v2;
      if (tracing == 1)
        trace(48LL + taskid);
      newtcb = (*(tcb->t_fn))(pkt);
      tcb->t_v1 = v1;
      tcb->t_v2 = v2;
      tcb = newtcb;
      break;
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
      tcb = tcb->t_link;
      break;
    default:
      return;
    }
  }
}
struct task *Wait(void) {
  tcb->t_state |= 2;
  return (tcb);
}
struct task *holdself(void) {
  ++holdcount;
  tcb->t_state |= 4;
  return (tcb->t_link);
}
struct task *findtcb(int id) {
  struct task *t = 0;
  if (1 <= id && id <= 10LL)
    t = tasktab[id];
  if (t == 0)
    printf("\nBad task id %d\n", id);
  return (t);
}
struct task *release(int id) {
  struct task *t;
  t = findtcb(id);
  if (t == 0)
    return 0;
  t->t_state &= 65531;
  if (t->t_pri > tcb->t_pri)
    return (t);
  return (tcb);
}
struct task *qpkt(struct packet *pkt) {
  struct task *t;
  t = findtcb(pkt->p_id);
  if (t == 0)
    return (t);
  qpktcount++;
  pkt->p_link = 0;
  pkt->p_id = taskid;
  if (t->t_wkq == 0) {
    t->t_wkq = pkt;
    t->t_state |= 1;
    if (t->t_pri > tcb->t_pri)
      return (t);
  } else {
    append(pkt, (struct packet *)&(t->t_wkq));
  }
  return (tcb);
}
struct task *idlefn(struct packet *pkt) {
  --v2;
  if (v2 == 0LL)
    return (holdself());
  if ((v1 & 1LL) == 0LL) {
    v1 = (v1 >> 1) & 32767LL;
    return (release(5));
  } else {
    v1 = ((v1 >> 1) & 32767LL) ^ 53256LL;
    return (release(6));
  }
}
struct task *workfn(struct packet *pkt) {
  if (pkt == 0)
    return (Wait());
  else {
    int i;
    v1 = 7LL - v1;
    pkt->p_id = v1;
    pkt->p_a1 = 0;
    for (i = 0; i <= 3; i++) {
      v2++;
      if (v2 > 26LL)
        v2 = 1LL;
      (pkt->p_a2)[i] = alphabet[v2];
    }
    return (qpkt(pkt));
  }
}
struct task *handlerfn(struct packet *pkt) {
  if (pkt != 0)
    append(pkt, (struct packet *)(pkt->p_kind == 1001 ? &v1 : &v2));
  if (v1 != 0LL) {
    int count;
    struct packet *workpkt = (struct packet *)v1;
    count = workpkt->p_a1;
    if (count > 3) {
      v1 = (long)(((struct packet *)v1)->p_link);
      return (qpkt(workpkt));
    }
    if (v2 != 0LL) {
      struct packet *devpkt;
      devpkt = (struct packet *)v2;
      v2 = (long)(((struct packet *)v2)->p_link);
      devpkt->p_a1 = workpkt->p_a2[count];
      workpkt->p_a1 = 1 + count;
      return (qpkt(devpkt));
    }
  }
  return (Wait());
}
struct task *devfn(struct packet *pkt) {
  if (pkt == 0) {
    if (v1 == 0LL)
      return (Wait());
    pkt = (struct packet *)v1;
    v1 = 0LL;
    return (qpkt(pkt));
  } else {
    v1 = (long)pkt;
    if (tracing == 1)
      trace(pkt->p_a1);
    return (holdself());
  }
}
void append(struct packet *pkt, struct packet *ptr) {
  pkt->p_link = 0;
  while (ptr->p_link)
    ptr = ptr->p_link;
  ptr->p_link = pkt;
}
int main() {
  struct packet *wkq = 0;
  int retval;
  puts("Bench mark starting");
  createtask(1, 0, wkq, 0, idlefn, 1LL, 10000000LL);
  wkq = pkt(0, 0, 1001);
  wkq = pkt(wkq, 0, 1001);
  createtask(2, 1000, wkq, 3, workfn, 3LL, 0LL);
  wkq = pkt(0, 5, 1000);
  wkq = pkt(wkq, 5, 1000);
  wkq = pkt(wkq, 5, 1000);
  createtask(3, 2000, wkq, 3, handlerfn, 0LL, 0LL);
  wkq = pkt(0, 6, 1000);
  wkq = pkt(wkq, 6, 1000);
  wkq = pkt(wkq, 6, 1000);
  createtask(4, 3000, wkq, 3, handlerfn, 0LL, 0LL);
  wkq = 0;
  createtask(5, 4000, wkq, 2, devfn, 0LL, 0LL);
  createtask(6, 5000, wkq, 2, devfn, 0LL, 0LL);
  tcb = tasklist;
  qpktcount = holdcount = 0;
  puts("Starting");
  tracing = 0;
  layout = 0;
  schedule();
  puts("finished");
  printf("qpkt count = %d  holdcount = %d\n", qpktcount, holdcount);
  printf("These results are ");
  if (qpktcount == 23263894 && holdcount == 9305557) {
    printf("correct");
    retval = 0;
  } else {
    printf("incorrect");
    retval = 1;
  }
  puts("\nend of run");
  return retval;
}
