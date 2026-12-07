/* order.c - a semaphore as a signal: B must read the message only after A wrote it.
 * The semaphore starts at START (0 by default; build with -DSTART=1 to break it). */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#ifndef START
#define START 0
#endif

char message[32] = "";
sem_t ready;

void *writer(void *arg)
{
    (void)arg;
    sleep(1);                         /* A is slow on purpose */
    strcpy(message, "hello");
    printf("A: I wrote \"%s\"\n", message);
    sem_post(&ready);                 /* open the door for B */
    return NULL;
}

void *reader(void *arg)
{
    (void)arg;
    printf("B: waiting for the message\n");
    sem_wait(&ready);                 /* at 0: sleep until A posts */
    printf("B: I read \"%s\"\n", message);
    return NULL;
}

int main(void)
{
    pthread_t a, b;
    sem_init(&ready, 0, START);
    pthread_create(&b, NULL, reader, NULL);   /* B is started first, on purpose */
    pthread_create(&a, NULL, writer, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    return 0;
}
