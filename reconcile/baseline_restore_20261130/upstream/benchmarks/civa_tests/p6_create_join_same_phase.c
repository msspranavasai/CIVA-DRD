// EXPECT: NO RACE — parent writes before create, child mutates, parent reads after join.
#include <pthread.h>
#include "drace_c.h"

int x = 0;

void *worker(void *arg) {
    (void)arg;
    drace_read(&x, 1, 0, 10);
    drace_write(&x, 1, 0, 11);
    x += 5;
    return NULL;
}

int main() {
    pthread_t th;
    drace_write(&x, 0, 0, 18);
    x = 10;
    pthread_create(&th, NULL, worker, NULL);
    pthread_join(th, NULL);
    drace_read(&x, 0, 0, 22);
    int v = x;
    (void)v;
    return 0;
}

