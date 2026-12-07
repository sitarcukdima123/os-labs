/* zombie.c - the child ends at once, the parent sleeps 20 s before waitpid,
 * so for 20 seconds the child is a zombie (state Z, <defunct>). */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        execlp("ls", "ls", "-l", (char *)NULL);
        perror("exec");
        exit(127);
    }
    printf("parent %d: child %d started, now sleeping 20 s without wait\n", getpid(), pid);
    fflush(stdout);
    sleep(20);                           /* the child is already dead here */
    int status;
    waitpid(pid, &status, 0);            /* this line removes the zombie */
    printf("parent: collected child %d, status %d\n", pid, WEXITSTATUS(status));
    return 0;
}
