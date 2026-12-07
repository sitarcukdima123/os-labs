// run.c - fork + exec + wait inside xv6.
// run            -> the child becomes "echo hello from the child"
// run prog args  -> the child becomes "prog args"
#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *def[] = { "echo", "hello", "from", "the", "child", 0 };
  char **args = (argc > 1) ? &argv[1] : def;

  printf("parent: my pid is %d\n", getpid());
  int pid = fork();                        // step 1: copy myself
  if(pid < 0){
    fprintf(2, "run: fork failed\n");
    exit(1);
  }
  if(pid == 0){
    printf("child: my pid is %d\n", getpid());
    exec(args[0], args);                   // step 2: become another program
    fprintf(2, "run: exec %s failed\n", args[0]);   // only if exec failed
    exit(127);
  }
  int status;
  wait(&status);                           // step 3: wait for the child
  printf("parent: child %d exited with status %d\n", pid, status);
  exit(0);
}
