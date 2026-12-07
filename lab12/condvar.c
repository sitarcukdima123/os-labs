/* condvar.c - the problem of order solved with a condition variable.
 * A puts messages; B and C each wait for one message and take it.
 * The state is the ordinary variable "messages", protected by a mutex.
 * Build with -DUSE_IF to replace "while" by "if" in the waiting loop. */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t changed = PTHREAD_COND_INITIALIZER;
int messages = 0;

void *taker(void *arg)
{
    char name = *(char *)arg;
    pthread_mutex_lock(&m);
#ifdef USE_IF
    if (messages == 0)
#else
    while (messages == 0)
#endif
        pthread_cond_wait(&changed, &m);   /* unlock, sleep, lock again */
    messages--;
    printf("%c: took a message, messages left: %d\n", name, messages);
    pthread_mutex_unlock(&m);
    return NULL;
}

void *putter(void *arg)
{
    (void)arg;
    for (int i = 0; i < 2; i++) {
        sleep(1);
        pthread_mutex_lock(&m);
        messages++;
        printf("A: put message %d\n", i + 1);
        pthread_cond_broadcast(&changed);  /* wake everybody who waits */
        pthread_mutex_unlock(&m);
    }
    return NULL;
}

int main(void)
{
    pthread_t a, b, c;
    char nb = 'B', nc = 'C';
    pthread_create(&b, NULL, taker, &nb);
    pthread_create(&c, NULL, taker, &nc);
    pthread_create(&a, NULL, putter, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    pthread_join(c, NULL);
    printf("main: messages at the end: %d\n", messages);
    return 0;
}
