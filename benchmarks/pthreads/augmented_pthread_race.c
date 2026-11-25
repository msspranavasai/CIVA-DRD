#include <pthread.h>
#include <stdio.h>

int shared_counter = 0;
volatile int ready = 0;

void *worker(void *arg) { //phase id:2
    long tid = (long)arg; //phase id:2
    (void)tid; //phase id:2
    __sync_fetch_and_add(&ready, 1); //phase id:2
    while (ready < 4) { } //phase id:2
    int v = shared_counter; //phase id:2
    shared_counter = v + 1; //phase id:2
    return NULL; //phase id:2
} //phase id:2

int main() { //phase id:1
    pthread_t th[4]; //phase id:1
    for (long i = 0; i < 4; i++) { //phase id:1
        pthread_create(&th[i], NULL, worker, (void *)i); //phase id:2
    } //phase id:2
    for (int i = 0; i < 4; i++) { //phase id:2
        pthread_join(th[i], NULL); //phase id:2
    } //phase id:3
    printf("counter=%d\n", shared_counter); //phase id:3
    return 0; //phase id:3
} //phase id:3

