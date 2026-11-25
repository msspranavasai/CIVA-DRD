#include "ompt_callbacks.hpp"
#include "ompt_globals.hpp"
#include "ompt_util.hpp"
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <mutex>
#include <unordered_set>

static std::mutex &seen_events_mtx = *new std::mutex();
static std::unordered_set<std::string> &seen_events = *new std::unordered_set<std::string>();

static void record_ompt_event(int tid, const char *tag, int line) {
    if (line <= 0) return;
    std::string key = "T" + std::to_string(tid) + "-" + tag + std::to_string(line);
    {
        std::lock_guard<std::mutex> lock(seen_events_mtx);
        if (!seen_events.insert(key).second) {
            return;
        }
    }
    event_map[tid] += key + ",";
}

void on_sync_region(
    ompt_sync_region_t kind,
    ompt_scope_endpoint_t endpoint,
    ompt_data_t *parallel_data,
    ompt_data_t *task_data,
    const void *codeptr_ra)
{
    (void)endpoint;
    (void)parallel_data;
    (void)task_data;
    int tid = omp_get_thread_num();
    int line = resolve_line_info(codeptr_ra);
    if (line <= 0) return;

    // Match CIVA_latest/parallel_region_identifier/src/ompt_callbacks.cpp:
    // taskwait, taskgroup, and reduction are not barriers and must not split phases.
    const char *tag = "IB";
    if (kind == ompt_sync_region_barrier_explicit) {
        tag = "EB";
    } else if (kind == ompt_sync_region_taskwait) {
        tag = "TW";
    } else if (kind == ompt_sync_region_taskgroup) {
        tag = "TG";
    } else if (kind == ompt_sync_region_reduction) {
        tag = "RD";
    }
    record_ompt_event(tid, tag, line);
}

void on_sync_region_wait(
    ompt_sync_region_t kind,
    ompt_scope_endpoint_t endpoint,
    ompt_data_t *parallel_data,
    ompt_data_t *task_data,
    const void *codeptr_ra)
{
    (void)kind;
    (void)endpoint;
    (void)parallel_data;
    (void)task_data;
    (void)codeptr_ra;
}

void on_mutex(
    ompt_mutex_t kind,
    unsigned int hint,
    unsigned int impl,
    ompt_wait_id_t wait_id,
    const void *codeptr_ra)
{
    (void)hint;
    (void)impl;
    (void)wait_id;
    int tid = omp_get_thread_num();
    int line = resolve_line_info(codeptr_ra);
    if (line <= 0) return;
    if (kind == ompt_mutex_critical) {
        record_ompt_event(tid, "CR", line);
    } else if (kind == ompt_mutex_atomic) {
        record_ompt_event(tid, "AT", line);
    }
}

void on_callback_implicit_task(
    ompt_scope_endpoint_t endpoint,
    ompt_data_t *parallel_data,
    ompt_data_t *task_data,
    unsigned int team_size,
    unsigned int thread_num,
    int flags)
{
    (void)endpoint;
    (void)parallel_data;
    (void)task_data;
    (void)team_size;
    (void)thread_num;
    (void)flags;
}

void on_parallel_begin(
    ompt_data_t *encountering_task_data,
    const ompt_frame_t *encountering_task_frame,
    ompt_data_t *parallel_data,
    unsigned int requested_parallelism,
    int flags,
    const void *codeptr_ra)
{
    (void)encountering_task_data;
    (void)encountering_task_frame;
    (void)parallel_data;
    (void)requested_parallelism;
    (void)flags;
    int tid = omp_get_thread_num();
    int line = resolve_line_info(codeptr_ra);
    record_ompt_event(tid, "PS", line);
}

void on_parallel_end(
    ompt_data_t *parallel_data,
    ompt_data_t *encountering_task_data,
    int flags,
    const void *codeptr_ra)
{
    (void)parallel_data;
    (void)encountering_task_data;
    (void)flags;
    int tid = omp_get_thread_num();
    int line = resolve_line_info(codeptr_ra);
    record_ompt_event(tid, "PE", line);
}

void on_work(
    ompt_work_t wstype,
    ompt_scope_endpoint_t endpoint,
    ompt_data_t *parallel_data,
    ompt_data_t *task_data,
    uint64_t count,
    const void *codeptr_ra)
{
    (void)wstype;
    (void)parallel_data;
    (void)task_data;
    (void)count;
    int tid = omp_get_thread_num();
    int line = resolve_line_info(codeptr_ra);
    const char *tag = (endpoint == ompt_scope_begin) ? "WS" : "WE";
    record_ompt_event(tid, tag, line);
}
