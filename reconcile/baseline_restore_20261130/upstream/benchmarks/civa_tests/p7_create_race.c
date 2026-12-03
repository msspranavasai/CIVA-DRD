// EXPECT: RACE — parent writes AFTER create (concurrent with child), same phase id
#include <pthread.h>
#include "drace_c.h"

int x = 0;

void *worker(void *arg) {
    (void)arg;
    drace_write(&x, 1, 0, 9);
    x = 2;
    return NULL;
}

int main() {
    pthread_t th;
    pthread_create(&th, NULL, worker, NULL);
    drace_write(&x, 0, 0, 17);
    x = 1;  // AFTER create, BEFORE join — races with child
    pthread_join(th, NULL);
    return 0;
}

