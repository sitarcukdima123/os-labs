// pingpong.c - two processes exchange one byte through two pipes.
// pingpong      -> one round, as in the handout
// pingpong N    -> N rounds without printing, then the speed (optional part)
#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int p2c[2], c2p[2];          // parent -> child, child -> parent
  int rounds = (argc > 1) ? atoi(argv[1]) : 1;
  char b;

  if(pipe(p2c) < 0 || pipe(c2p) < 0){
    fprintf(2, "pingpong: pipe failed\n");
    exit(1);
  }

  int pid = fork();
  if(pid < 0){
    fprintf(2, "pingpong: fork failed\n");
    exit(1);
  }
  if(pid == 0){                               // child
    close(p2c[1]);
    close(c2p[0]);
    for(int i = 0; i < rounds; i++){
      if(read(p2c[0], &b, 1) != 1)
        exit(1);
      if(rounds == 1)
        printf("%d: received ping\n", getpid());
      write(c2p[1], &b, 1);
    }
    exit(0);
  }

  close(p2c[0]);                              // parent
  close(c2p[1]);
  int start = uptime();
  b = 'x';
  for(int i = 0; i < rounds; i++){
    write(p2c[1], &b, 1);
    if(read(c2p[0], &b, 1) != 1){
      fprintf(2, "pingpong: read failed\n");
      exit(1);
    }
  }
  int ticks = uptime() - start;
  if(rounds == 1)
    printf("%d: received pong\n", getpid());
  else
    printf("%d round trips in %d ticks\n", rounds, ticks);
  wait(0);
  exit(0);
}
