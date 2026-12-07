// sem.c - lab 13: counting semaphores in the kernel.
// NSEM semaphores, numbered 0..NSEM-1, shared by all processes.
// A semaphore is a number, a spinlock that protects it, and the
// sleep/wakeup functions of the kernel for the processes that wait.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

#define NSEM 8

struct sem {
  struct spinlock lock;
  int value;
};

static struct sem sems[NSEM];

void
seminit(void)
{
  for (int i = 0; i < NSEM; i++) {
    initlock(&sems[i].lock, "sem");
    sems[i].value = 0;
  }
}

static struct sem *
getsem(int id)
{
  if (id < 0 || id >= NSEM)
    return 0;
  return &sems[id];
}

// sem_init(id, value)
uint64
sys_sem_init(void)
{
  int id, value;
  struct sem *s;

  argint(0, &id);
  argint(1, &value);
  if ((s = getsem(id)) == 0 || value < 0)
    return -1;
  acquire(&s->lock);
  s->value = value;
  release(&s->lock);
  return 0;
}

// sem_down(id): take one unit; if there is none, sleep until sem_up.
uint64
sys_sem_down(void)
{
  int id;
  struct sem *s;

  argint(0, &id);
  if ((s = getsem(id)) == 0)
    return -1;
  acquire(&s->lock);
  while (s->value == 0) {        // while, not if: test again after waking up
    if (killed(myproc())) {
      release(&s->lock);
      return -1;
    }
    sleep_prepare(s);            // register the channel while holding the lock,
    release(&s->lock);           // so a sem_up in between is not lost,
    sleep();                     // then sleep without holding the spinlock
    acquire(&s->lock);
  }
  s->value--;
  release(&s->lock);
  return 0;
}

// sem_up(id): give one unit back and wake the processes that wait.
uint64
sys_sem_up(void)
{
  int id;
  struct sem *s;

  argint(0, &id);
  if ((s = getsem(id)) == 0)
    return -1;
  acquire(&s->lock);
  s->value++;
  wakeup(s);
  release(&s->lock);
  return 0;
}
