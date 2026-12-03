// EXPECT: RACE (thread 0 locks, thread 1 does NOT lock)
#include "common.h"

int shared_x = 0;
volatile int ready = 0;
pthread_mutex_t mtx = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    long tid = (long)arg;
    spin_all(&ready);
    if (tid == 0) pthread_mutex_lock(&mtx);
    drace_write(&shared_x, tid, 0, 13);
    shared_x = (int)tid;
    if (tid == 0) pthread_mutex_unlock(&mtx);
    return NULL;
}

int main() {
    pthread_t th[NT];
    for (long i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, (void *)i);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    return 0;
}

