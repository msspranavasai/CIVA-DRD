#include <pthread.h>
#include <stdio.h>

int shared_counter = 0;
volatile int ready = 0;

void *worker(void *arg) {
    long tid = (long)arg;
    (void)tid;
    __sync_fetch_and_add(&ready, 1);
    while (ready < 4) { }
    int v = shared_counter;
    shared_counter = v + 1;
    return NULL;
}

int main() {
    pthread_t th[4];
    for (long i = 0; i < 4; i++) {
        pthread_create(&th[i], NULL, worker, (void *)i);
    }
    for (int i = 0; i < 4; i++) {
        pthread_join(th[i], NULL);
    }
    printf("counter=%d\n", shared_counter);
    return 0;
}

