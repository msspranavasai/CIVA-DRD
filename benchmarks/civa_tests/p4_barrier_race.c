// EXPECT: RACE — thread i writes a[i] and reads a[(i+1)%4] with NO barrier between
#include <pthread.h>
#include "drace_c.h"

int a[4];

void *worker(void *arg) {
    long i = (long)arg;
    drace_write(&a[i], i + 1, 0, 9);
    a[i] = i;
    drace_read(&a[(i + 1) % 4], i + 1, 0, 11);
    int v = a[(i + 1) % 4];
    (void)v;
    return NULL;
}

int main() {
    pthread_t th[4];
    for (long i = 0; i < 4; i++) pthread_create(&th[i], NULL, worker, (void *)i);
    for (int i = 0; i < 4; i++) pthread_join(th[i], NULL);
    return 0;
}

