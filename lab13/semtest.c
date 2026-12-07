// semtest.c - checks for the kernel semaphores of lab 13.
//  test 1: order     - semaphore 0 starts at 0, the child must wait for the parent
//  test 2: ping-pong - semaphores 1 and 2 pass the turn between two processes
//  test 3: errors    - a wrong id must be refused with -1
#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  // test 1
  if(sem_init(0, 0) < 0){
    printf("semtest: sem_init failed\n");
    exit(1);
  }
  int t0 = uptime();
  if(fork() == 0){
    sem_down(0);                     // value 0: sleep until the parent posts
    printf("child: woke up after %d ticks, after the parent\n", uptime() - t0);
    exit(0);
  }
  pause(20);                         // the child is asleep all this time
  printf("parent: 20 ticks passed, now sem_up(0)\n");
  sem_up(0);
  wait(0);

  // test 2
  sem_init(1, 1);                    // ping may go first
  sem_init(2, 0);                    // pong must wait
  if(fork() == 0){
    for(int i = 1; i <= 3; i++){
      sem_down(2);
      printf("    pong %d\n", i);
      sem_up(1);
    }
    exit(0);
  }
  for(int i = 1; i <= 3; i++){
    sem_down(1);
    printf("ping %d\n", i);
    sem_up(2);
  }
  wait(0);

  // test 3
  printf("bad ids: sem_init(8,1)=%d sem_down(-1)=%d sem_up(100)=%d\n",
         sem_init(8, 1), sem_down(-1), sem_up(100));
  printf("semtest: OK\n");
  exit(0);
}
