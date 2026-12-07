// trace.c - trace <mask> <command> [args...]
// Sets the trace mask of this process and then becomes <command>.
// Bit N of the mask on = print every call of system call number N.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc < 3 || argv[1][0] < '0' || argv[1][0] > '9'){
    fprintf(2, "usage: trace <mask> <command> [args...]\n");
    exit(1);
  }
  if(trace(atoi(argv[1])) < 0){
    fprintf(2, "trace: the trace system call failed\n");
    exit(1);
  }
  exec(argv[2], &argv[2]);        // exec keeps the process, so it keeps the mask
  fprintf(2, "trace: exec %s failed\n", argv[2]);
  exit(1);
}
