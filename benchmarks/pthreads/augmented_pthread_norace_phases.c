#include <pthread.h>
#include <stdio.h>

int shared_val = 0;

void *worker(void *arg) { //phase id:2
    (void)arg; //phase id:2
    int v = shared_val; //phase id:2
    shared_val = v + 5; //phase id:2
    return NULL; //phase id:2
} //phase id:2

int main() { //phase id:1
    pthread_t th; //phase id:1
    shared_val = 10; //phase id:1
    pthread_create(&th, NULL, worker, NULL); //phase id:2
    pthread_join(th, NULL); //phase id:2
    int final_v = shared_val; //phase id:3
    printf("final=%d\n", final_v); //phase id:3
    return 0; //phase id:3
} //phase id:3

