// EXPECT: RACE (threads use DIFFERENT locks m1 vs m2)
#include "common.h"

int shared_x = 0;
volatile int ready = 0;
pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t m2 = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    long tid = (long)arg;
    spin_all(&ready);
    pthread_mutex_t *m = (tid % 2 == 0) ? &m1 : &m2;
    pthread_mutex_lock(m);
    drace_write(&shared_x, tid, 0, 15);
    shared_x = (int)tid;
    pthread_mutex_unlock(m);
    return NULL;
}

int main() {
    pthread_t th[NT];
    for (long i = 0; i < NT; i++) pthread_create(&th[i], NULL, worker, (void *)i);
    for (int i = 0; i < NT; i++) pthread_join(th[i], NULL);
    return 0;
}

