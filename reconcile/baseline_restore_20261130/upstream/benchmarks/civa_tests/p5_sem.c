// EXPECT: NO RACE — producer writes msg, sem_post; consumer sem_wait, reads msg
#include <pthread.h>
#include <semaphore.h>
#include "drace_c.h"

int msg = 0;
sem_t sem;

void *producer(void *arg) {
    (void)arg;
    drace_write(&msg, 1, 0, 10);
    msg = 99;
    sem_post(&sem);
    return NULL;
}

void *consumer(void *arg) {
    (void)arg;
    sem_wait(&sem);
    drace_read(&msg, 2, 0, 19);
    int v = msg;
    (void)v;
    return NULL;
}

int main() {
    pthread_t p, c;
    sem_init(&sem, 0, 0);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_create(&p, NULL, producer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    return 0;
}

