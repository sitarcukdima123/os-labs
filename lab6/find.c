// find.c - find <dir> <name> [-i] : print every path under <dir> whose
// last component is <name>. With -i also print the inode number.
#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int show_inode = 0;

void
find(char *path, char *name)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "find: cannot open %s\n", path);
    return;
  }
  if(fstat(fd, &st) < 0 || st.type != T_DIR){
    close(fd);
    return;
  }
  if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
    fprintf(2, "find: path too long\n");
    close(fd);
    return;
  }
  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';

  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0)                       // free slot
      continue;
    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;                         // 14-char names have no '\0'
    if(strcmp(p, ".") == 0 || strcmp(p, "..") == 0)
      continue;                            // never go up or loop on itself
    if(stat(buf, &st) < 0){
      fprintf(2, "find: cannot stat %s\n", buf);
      continue;
    }
    if(strcmp(p, name) == 0){
      if(show_inode)
        printf("%s  [inode %d]\n", buf, st.ino);
      else
        printf("%s\n", buf);
    }
    if(st.type == T_DIR)
      find(buf, name);                     // recursion into subdirectory
  }
  close(fd);                               // only 16 open files per process
}

int
main(int argc, char *argv[])
{
  if(argc < 3 || argc > 4){
    fprintf(2, "usage: find <dir> <name> [-i]\n");
    exit(1);
  }
  if(argc == 4){
    if(strcmp(argv[3], "-i") != 0){
      fprintf(2, "usage: find <dir> <name> [-i]\n");
      exit(1);
    }
    show_inode = 1;
  }
  find(argv[1], argv[2]);
  exit(0);
}
