// mix.c - two processes print 5 lines each, ONE LETTER PER write().
//   mix       : no lock, the letters of the two processes can mix
//   mix lock  : semaphore 3 (start value 1) is a lock around each line
#include "kernel/types.h"
#include "user/user.h"

void
print_lines(char *line, int uselock)
{
  for(int k = 0; k < 5; k++){
    if(uselock)
      sem_down(3);                 // enter: only one process prints a line
    for(char *c = line; *c; c++)
      write(1, c, 1);
    if(uselock)
      sem_up(3);                   // leave: the other may print
  }
}

int
main(int argc, char *argv[])
{
  int uselock = (argc > 1 && strcmp(argv[1], "lock") == 0);
  sem_init(3, 1);
  if(fork() == 0){
    print_lines("xxxxxxxxxxxxxxxxxxxxxxxxx\n", uselock);
    exit(0);
  }
  print_lines("OOOOOOOOOOOOOOOOOOOOOOOOO\n", uselock);
  wait(0);
  exit(0);
}
