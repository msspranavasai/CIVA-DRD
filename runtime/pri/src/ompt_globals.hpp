#ifndef OMPT_GLOBALS_H
#define OMPT_GLOBALS_H

#include <omp-tools.h>
#include <string>
#include <stdio.h>

#ifdef __APPLE__
#include <unordered_map>
#include <mutex>

template <typename K, typename V>
class ConcurrentUnorderedMap {
private:
    mutable std::unordered_map<K, V> *map_;
    mutable std::mutex *mtx_;
    void ensure() const {
        if (! mtx_) {
            mtx_ = new std::mutex();
            map_ = new std::unordered_map<K, V>();
        }
    }
public:
    ConcurrentUnorderedMap() : map_(new std::unordered_map<K, V>()), mtx_(new std::mutex()) {}
    ~ConcurrentUnorderedMap() = default; // Intentionally leak on process exit so destructor order never races fini_pri
    V& operator[](const K& key) {
        ensure();
        std::lock_guard<std::mutex> lock(*mtx_);
        return (*map_)[key];
    }
    auto begin() { ensure(); return map_->begin(); }
    auto end() { ensure(); return map_->end(); }
    auto begin() const { ensure(); return map_->begin(); }
    auto end() const { ensure(); return map_->end(); }
};
extern ConcurrentUnorderedMap<int, std::string> event_map;
#else
#include <elfutils/libdwfl.h>
#include "tbb/concurrent_unordered_map.h"
extern Dwfl *dwfl;
extern tbb::concurrent_unordered_map<int, std::string> event_map;
#endif

extern ompt_get_thread_data_t get_thread_data;
extern FILE *log_file;
extern ompt_get_parallel_info_t get_parallel_info;
extern ompt_get_unique_id_t get_unique_id;

#endif
