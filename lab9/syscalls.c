/* syscalls.c - work with a file using only system calls:
 * open, write, close, open, read, close. printf only reports the results. */
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    const char *msg = "hello, kernel\n";
    char buf[64];

    int fd = open("note.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) { perror("open for writing"); return 1; }
    ssize_t w = write(fd, msg, strlen(msg));
    close(fd);
    printf("open gave fd %d, write returned %zd\n", fd, w);

    fd = open("note.txt", O_RDONLY);
    if (fd < 0) { perror("open for reading"); return 1; }
    ssize_t r = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (r < 0) { perror("read"); return 1; }
    buf[r] = '\0';
    printf("open gave fd %d, read returned %zd: %s", fd, r, buf);
    return 0;
}
