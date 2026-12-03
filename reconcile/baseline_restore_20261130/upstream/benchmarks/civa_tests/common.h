#pragma once
#include <pthread.h>
#include <unistd.h>
#include "drace_c.h"

#define NT 4

static void spin_all(volatile int *ready) {
    __sync_fetch_and_add(ready, 1);
    while (*ready < NT) { }
}

