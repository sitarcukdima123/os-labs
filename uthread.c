// uthread.c - lab 18: a tiny thread library in user space.
// A thread = its own stack + a saved set of registers (struct context).
// Switching = thread_switch() in uthread_switch.S. No kernel help at all:
// the kernel sees only ONE process.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define FREE      0x0
#define RUNNING   0x1
#define RUNNABLE  0x2

#define STACK_SIZE 8192
#define MAX_THREAD 4

// registers that must survive a call (RISC-V calling convention)
struct context {
  uint64 ra;      // offset 0: where thread_switch "returns" to
  uint64 sp;      // offset 8: the thread's own stack
  uint64 s0;      // offsets 16 .. 104: callee-saved registers
  uint64 s1;
  uint64 s2;
  uint64 s3;
  uint64 s4;
  uint64 s5;
  uint64 s6;
  uint64 s7;
  uint64 s8;
  uint64 s9;
  uint64 s10;
  uint64 s11;
};

struct thread {
  char stack[STACK_SIZE];
  int state;
  struct context ctx;
};

struct thread all_thread[MAX_THREAD];
struct thread *current_thread;
int switches = 0;                       // only for the report

extern void thread_switch(struct context *old, struct context *new);

void
thread_init(void)
{
  // main() becomes thread 0, it already has a stack (the process stack)
  current_thread = &all_thread[0];
  current_thread->state = RUNNING;
}

void
thread_schedule(void)
{
  struct thread *t, *next_thread = 0;

  // round robin: start looking after the current thread
  t = current_thread + 1;
  for(int i = 0; i < MAX_THREAD; i++){
    if(t >= all_thread + MAX_THREAD)
      t = all_thread;
    if(t->state == RUNNABLE){
      next_thread = t;
      break;
    }
    t = t + 1;
  }

  if(next_thread == 0){
    printf("thread_schedule: no runnable threads, %d switches done\n", switches);
    exit(0);
  }

  if(current_thread != next_thread){
    struct thread *old = current_thread;
    next_thread->state = RUNNING;
    current_thread = next_thread;
    switches++;
    thread_switch(&old->ctx, &next_thread->ctx);
    // we come back here when somebody switches to "old" again
  } else {
    next_thread = 0;
  }
}

void
thread_create(void (*func)())
{
  struct thread *t;

  for(t = all_thread; t < all_thread + MAX_THREAD; t++){
    if(t->state == FREE)
      break;
  }
  if(t == all_thread + MAX_THREAD){
    printf("thread_create: no free slot\n");
    return;
  }
  memset(&t->ctx, 0, sizeof(t->ctx));
  t->ctx.ra = (uint64)func;                   // first switch "returns" into func
  t->ctx.sp = (uint64)(t->stack + STACK_SIZE); // the stack grows down: start at the top
  t->state = RUNNABLE;
}

void
thread_yield(void)
{
  current_thread->state = RUNNABLE;
  thread_schedule();
}

volatile int a_started, b_started, c_started;
volatile int a_n, b_n, c_n;

void
thread_a(void)
{
  int i;
  printf("thread_a started (stack near %p)\n", &i);
  a_started = 1;
  while(b_started == 0 || c_started == 0)
    thread_yield();

  for(i = 0; i < 100; i++){
    printf("thread_a %d\n", i);
    a_n += 1;
    thread_yield();
  }
  printf("thread_a: exit after %d\n", a_n);
  current_thread->state = FREE;
  thread_schedule();
}

void
thread_b(void)
{
  int i;
  printf("thread_b started (stack near %p)\n", &i);
  b_started = 1;
  while(a_started == 0 || c_started == 0)
    thread_yield();

  for(i = 0; i < 100; i++){
    printf("thread_b %d\n", i);
    b_n += 1;
    thread_yield();
  }
  printf("thread_b: exit after %d\n", b_n);
  current_thread->state = FREE;
  thread_schedule();
}

void
thread_c(void)
{
  int i;
  printf("thread_c started (stack near %p)\n", &i);
  c_started = 1;
  while(a_started == 0 || b_started == 0)
    thread_yield();

  for(i = 0; i < 100; i++){
    printf("thread_c %d\n", i);
    c_n += 1;
    thread_yield();
  }
  printf("thread_c: exit after %d\n", c_n);
  current_thread->state = FREE;
  thread_schedule();
}

int
main(int argc, char *argv[])
{
  a_started = b_started = c_started = 0;
  a_n = b_n = c_n = 0;
  printf("uthread: pid %d, all threads live in this one process\n", getpid());
  thread_init();
  thread_create(thread_a);
  thread_create(thread_b);
  thread_create(thread_c);
  current_thread->state = FREE;   // main is done, only a, b, c remain
  thread_schedule();
  exit(0);
}
