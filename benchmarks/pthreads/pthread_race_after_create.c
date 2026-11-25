#include <pthread.h>
#include <stdio.h>

int shared_val = 0;

void *worker(void *arg) {
    (void)arg;
    shared_val = 2;
    return NULL;
}

int main() {
    pthread_t th;
    pthread_create(&th, NULL, worker, NULL);
    shared_val = 1;
    pthread_join(th, NULL);
    printf("val=%d\n", shared_val);
    return 0;
}

