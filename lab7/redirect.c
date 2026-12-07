/* redirect.c - the shell command   ls -l > out.txt   done by hand */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void)
{
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        close(1);                                        /* free descriptor 1 */
        int fd = open("out.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd < 0) { perror("open"); exit(1); }
        fprintf(stderr, "child: open returned descriptor %d\n", fd);
        execlp("ls", "ls", "-l", (char *)NULL);          /* ls writes to fd 1 = out.txt */
        perror("exec");
        exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    printf("parent: ls finished with status %d, see out.txt\n", WEXITSTATUS(status));
    return 0;
}
