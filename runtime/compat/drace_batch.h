#ifndef CIVA_DRACE_BATCH_H
#define CIVA_DRACE_BATCH_H
typedef struct {
    void *address;
    int phase;
    int line;
    int write;
} civa_memory_event;
#ifdef __cplusplus
extern "C" {
#endif
void civa_batch_events(const civa_memory_event *events, int count);
#ifdef __cplusplus
}
#endif
#endif
