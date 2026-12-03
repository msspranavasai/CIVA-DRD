#include <pthread.h>
#include <stdio.h>

int shared_val = 0;

void *worker(void *arg) {
    (void)arg;
    int v = shared_val;
    shared_val = v + 5;
    return NULL;
}

int main() {
    pthread_t th;
    shared_val = 10;
    pthread_create(&th, NULL, worker, NULL);
    pthread_join(th, NULL);
    int final_v = shared_val;
    printf("final=%d\n", final_v);
    return 0;
}

