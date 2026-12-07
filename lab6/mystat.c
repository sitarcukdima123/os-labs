// mystat.c - print what stat() returns for each argument
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static char *
kind(short t)
{
  switch(t){
  case T_DIR:    return "dir";
  case T_FILE:   return "file";
  case T_DEVICE: return "device";
  }
  return "unknown";
}

int
main(int argc, char *argv[])
{
  struct stat st;

  if(argc < 2){
    fprintf(2, "usage: mystat <path>...\n");
    exit(1);
  }
  for(int i = 1; i < argc; i++){
    if(stat(argv[i], &st) < 0){
      fprintf(2, "mystat: cannot stat %s\n", argv[i]);
      continue;
    }
    printf("%s: type=%s ino=%d nlink=%d size=%d\n",
           argv[i], kind(st.type), st.ino, st.nlink, (int)st.size);
  }
  exit(0);
}
