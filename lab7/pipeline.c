/* pipeline.c - the shell command   ls /etc | wc -l   done by hand.
 * Compile with -DBROKEN to forget close(p[1]) in the parent. */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    int p[2];
    if (pipe(p) < 0) { perror("pipe"); return 1; }

    if (fork() == 0) {                   /* left side: ls /etc */
        close(1);
        dup(p[1]);                       /* fd 1 = write end of the pipe */
        close(p[0]); close(p[1]);
        execlp("ls", "ls", "/etc", (char *)NULL);
        perror("exec ls");
        exit(127);
    }
    if (fork() == 0) {                   /* right side: wc -l */
        close(0);
        dup(p[0]);                       /* fd 0 = read end of the pipe */
        close(p[0]); close(p[1]);
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("exec wc");
        exit(127);
    }
    close(p[0]);
#ifndef BROKEN
    close(p[1]);                         /* without this wc never sees EOF */
#endif
    wait(NULL);
    wait(NULL);
    return 0;
}
