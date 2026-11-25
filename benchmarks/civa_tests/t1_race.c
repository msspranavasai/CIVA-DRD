// EXPECT: RACE on shared_x at phase 0
#include "common.h"

int shared_x = 0;
volatile int ready = 0;

void *worker(void *arg) {
    long tid = (long)arg;
    spin_all(&ready);
    drace_read(&shared_x, tid, 0, 12);
    int v = shared_x;
    drace_write(&shared_x, tid, 0, 14);
    shared_x = v + 1;
    return NULL;
}

int main() {
    pthread_t th[NT];
    for (long i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, (void *)i);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    return 0;
}

