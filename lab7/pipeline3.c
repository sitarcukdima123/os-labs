/* pipeline3.c - the shell command   ls /usr/bin | grep x | wc -l   (optional task) */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static int a[2], b[2];

static void close_all(void) { close(a[0]); close(a[1]); close(b[0]); close(b[1]); }

int main(void)
{
    if (pipe(a) < 0 || pipe(b) < 0) { perror("pipe"); return 1; }

    if (fork() == 0) {                   /* ls /usr/bin  -> a */
        dup2(a[1], 1); close_all();
        execlp("ls", "ls", "/usr/bin", (char *)NULL);
        perror("exec ls"); exit(127);
    }
    if (fork() == 0) {                   /* a -> grep x -> b */
        dup2(a[0], 0); dup2(b[1], 1); close_all();
        execlp("grep", "grep", "x", (char *)NULL);
        perror("exec grep"); exit(127);
    }
    if (fork() == 0) {                   /* b -> wc -l */
        dup2(b[0], 0); close_all();
        execlp("wc", "wc", "-l", (char *)NULL);
        perror("exec wc"); exit(127);
    }
    close_all();
    for (int i = 0; i < 3; i++)
        wait(NULL);
    return 0;
}
