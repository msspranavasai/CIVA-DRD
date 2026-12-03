// EXPECT: RACE — consumer reads msg WITHOUT waiting on cv
#include <pthread.h>
#include "drace_c.h"

int msg = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

void *producer(void *arg) {
    (void)arg;
    drace_write(&msg, 1, 0, 10);
    msg = 42;
    pthread_mutex_lock(&m);
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&m);
    return NULL;
}

void *consumer(void *arg) {
    (void)arg;
    // BUG: never waits on cv
    drace_read(&msg, 2, 0, 21);
    int v = msg;
    (void)v;
    return NULL;
}

int main() {
    pthread_t p, c;
    pthread_create(&c, NULL, consumer, NULL);
    pthread_create(&p, NULL, producer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    return 0;
}

