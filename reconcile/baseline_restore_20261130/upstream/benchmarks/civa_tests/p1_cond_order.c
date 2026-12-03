// EXPECT: NO RACE — producer writes msg before signaling, consumer reads after wait
#include <pthread.h>
#include "drace_c.h"

int msg = 0;
int ready = 0;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cv = PTHREAD_COND_INITIALIZER;

void *producer(void *arg) {
    (void)arg;
    drace_write(&msg, 1, 0, 11);
    msg = 42;  // OUTSIDE the mutex — ordered only by cond signal/wait
    pthread_mutex_lock(&m);
    drace_write(&ready, 1, 0, 14);
    ready = 1;
    pthread_cond_signal(&cv);
    pthread_mutex_unlock(&m);
    return NULL;
}

void *consumer(void *arg) {
    (void)arg;
    pthread_mutex_lock(&m);
    while (1) {
        drace_read(&ready, 2, 0, 24);
        if (ready) break;
        pthread_cond_wait(&cv, &m);
    }
    pthread_mutex_unlock(&m);
    drace_read(&msg, 2, 0, 29);
    int v = msg;  // OUTSIDE mutex — safe because after cond_wait returned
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

