// EXPECT: NO RACE — thread i writes a[i], barrier, thread i reads a[(i+1)%4]
#include <pthread.h>
#include "drace_c.h"

int a[4];
pthread_barrier_t bar;

void *worker(void *arg) {
    long i = (long)arg;
    drace_write(&a[i], i + 1, 0, 10);
    a[i] = i;
    pthread_barrier_wait(&bar);
    drace_read(&a[(i + 1) % 4], i + 1, 0, 13);
    int v = a[(i + 1) % 4];
    (void)v;
    return NULL;
}

int main() {
    pthread_t th[4];
    pthread_barrier_init(&bar, NULL, 4);
    for (long i = 0; i < 4; i++) pthread_create(&th[i], NULL, worker, (void *)i);
    for (int i = 0; i < 4; i++) pthread_join(th[i], NULL);
    pthread_barrier_destroy(&bar);
    return 0;
}

