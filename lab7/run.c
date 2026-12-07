/* run.c - the three steps of a shell for one command: fork, exec, wait.
 * ./run            -> child runs "ls -l"
 * ./run prog args  -> child runs "prog args" (to test date / nosuchprog)
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[])
{
    printf("parent: my PID is %d\n", getpid());
    fflush(stdout);                      /* do not duplicate the buffer in fork */

    pid_t pid = fork();                  /* step 1: copy myself */
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        printf("child: my PID is %d, my parent is %d\n", getpid(), getppid());
        fflush(stdout);
        if (argc > 1)
            execvp(argv[1], &argv[1]);   /* step 2: become another program */
        else
            execlp("ls", "ls", "-l", (char *)NULL);
        perror("exec");                  /* reached only if exec failed */
        exit(127);
    }

    int status;
    waitpid(pid, &status, 0);            /* step 3: wait for the child */
    if (WIFEXITED(status))
        printf("parent: child %d finished, exit status %d\n", pid, WEXITSTATUS(status));
    return 0;
}
