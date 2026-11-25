#include "ompt_globals.hpp"
#include "ompt_callbacks.hpp"
#include "ompt_util.hpp"
#include <stdio.h>
#include <omp-tools.h>
#include <mutex>

static std::once_flag init_flag;
static std::once_flag fini_flag;

extern "C" void ensure_init() {
    std::call_once(init_flag, []() {
        log_file = fopen("output_log.txt", "a");
        if (!log_file) {
            perror("Failed to open output_log.txt");
            return;
        }
        init_dwfl();
    });
}

static void do_finalize() {
    std::call_once(fini_flag, []() {
        if (log_file) {
            for (const auto& pair : event_map) {
                fprintf(log_file, "Thread %d: %s\n", pair.first, pair.second.c_str());
            }
            fclose(log_file);
            log_file = nullptr;
        }
#ifndef __APPLE__
        if (dwfl) {
            dwfl_end(dwfl);
            dwfl = nullptr;
        }
#endif
    });
}

__attribute__((destructor))
static void fini_pri() {
    do_finalize();
}

int ompt_initialize(
    ompt_function_lookup_t lookup,
    int initial_device_num,
    ompt_data_t *tool_data)
{
    (void)initial_device_num;
    (void)tool_data;
    ensure_init();

    auto set_callback = (ompt_set_callback_t)lookup("ompt_set_callback");
    get_thread_data = (ompt_get_thread_data_t)lookup("ompt_get_thread_data");
    get_parallel_info = (ompt_get_parallel_info_t)lookup("ompt_get_parallel_info");
    get_unique_id = (ompt_get_unique_id_t)lookup("ompt_get_unique_id");
    if (!set_callback || !get_thread_data || !get_parallel_info || !get_unique_id) {
        if (log_file) fprintf(log_file, "Failed to get required OMPT functions\n");
        return 0;
    }

    set_callback(ompt_callback_parallel_begin, (ompt_callback_t)on_parallel_begin);
    set_callback(ompt_callback_parallel_end, (ompt_callback_t)on_parallel_end);
    set_callback(ompt_callback_work, (ompt_callback_t)on_work);
    set_callback(ompt_callback_sync_region, (ompt_callback_t)on_sync_region);
    set_callback(ompt_callback_sync_region_wait, (ompt_callback_t)on_sync_region_wait);
    set_callback(ompt_callback_mutex_acquired, (ompt_callback_t)on_mutex);
    set_callback(ompt_callback_mutex_released, (ompt_callback_t)on_mutex);
    set_callback(ompt_callback_implicit_task, (ompt_callback_t)on_callback_implicit_task);

    return 1;
}

void ompt_finalize(ompt_data_t *tool_data) {
    (void)tool_data;
    do_finalize();
}

extern "C" ompt_start_tool_result_t *ompt_start_tool(
    unsigned int omp_version,
    const char *runtime_version)
{
    (void)omp_version;
    (void)runtime_version;
    static ompt_start_tool_result_t ompt_start_tool_result = {
        &ompt_initialize,
        &ompt_finalize,
        {0}
    };
    return &ompt_start_tool_result;
}

