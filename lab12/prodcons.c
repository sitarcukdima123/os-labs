/* prodcons.c - producer and consumer around a buffer of SIZE slots.
 * empty = free slots (starts at SIZE), full = filled slots (starts at 0),
 * mutex = protects the buffer itself.
 * Build with -DSWAPPED to lock the mutex BEFORE sem_wait(&empty) (deadlock). */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define SIZE  4
#define ITEMS 8

int buf[SIZE];
int in = 0, out = 0, count = 0;          /* count only for printing */
sem_t empty, full;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= ITEMS; i++) {
#ifdef SWAPPED
        pthread_mutex_lock(&lock);       /* WRONG order */
        sem_wait(&empty);
#else
        sem_wait(&empty);                /* wait for a free slot */
        pthread_mutex_lock(&lock);
#endif
        buf[in] = i;
        in = (in + 1) % SIZE;
        count++;
        printf("put  %d   (items in buffer: %d)\n", i, count);
        fflush(stdout);
        pthread_mutex_unlock(&lock);
        sem_post(&full);                 /* one more filled slot */
    }
    return NULL;
}

void *consumer(void *arg)
{
    (void)arg;
    for (int i = 1; i <= ITEMS; i++) {
        sem_wait(&full);                 /* wait for an item */
        pthread_mutex_lock(&lock);
        int x = buf[out];
        out = (out + 1) % SIZE;
        count--;
        printf("      take %d   (items in buffer: %d)\n", x, count);
        fflush(stdout);
        pthread_mutex_unlock(&lock);
        sem_post(&empty);                /* one more free slot */
        usleep(300000);                  /* the consumer is slow */
    }
    return NULL;
}

int main(void)
{
    pthread_t p, c;
    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    pthread_create(&c, NULL, consumer, NULL);   /* the consumer starts first */
    pthread_create(&p, NULL, producer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    return 0;
}
