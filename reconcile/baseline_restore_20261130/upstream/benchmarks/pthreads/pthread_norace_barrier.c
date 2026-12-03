#include <pthread.h>
#include <stdio.h>
#include "drace_c.h"

int arr[4];
int res[4];
pthread_barrier_t bar;

void *worker(void *arg) {
    long i = (long)arg;
    arr[i] = (int)(i + 1);
    pthread_barrier_wait(&bar);
    res[i] = arr[(i + 1) % 4];
    return NULL;
}

int main() {
    pthread_t th[4];
    pthread_barrier_init(&bar, NULL, 4);
    for (long i = 0; i < 4; i++) {
        pthread_create(&th[i], NULL, worker, (void *)i);
    }
    for (int i = 0; i < 4; i++) {
        pthread_join(th[i], NULL);
    }
    pthread_barrier_destroy(&bar);
    printf("res[0]=%d\n", res[0]);
    return 0;
}

