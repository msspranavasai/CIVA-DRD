#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
void helper_check(int c) { (void)c; }

#include<stdlib.h>
#include<pthread.h>

pthread_mutex_t queueMutex;
int threadLimit;

static void* fun(void* arg) {
    pthread_mutex_lock(&queueMutex);

    int z = 5;
    if(threadLimit == 0) {
        z = 8;
    } else {
        z = 5;
    }

    if(threadLimit == 0) {
        z = 8;
    } else {
        z = 5;
    }

    z = 9;

    while (threadLimit == 0) {
        z = 10;
    }

    pthread_mutex_unlock(&queueMutex);
    helper_check(1);
}

int main() {
    pthread_t thread;
    pthread_create(&thread, NULL, &fun, NULL);
    threadLimit = 10;

    pthread_join(thread, NULL); return 0;
}
