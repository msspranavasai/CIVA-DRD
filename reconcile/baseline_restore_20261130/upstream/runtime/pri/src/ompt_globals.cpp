#include "ompt_globals.hpp"

#ifdef __APPLE__
ConcurrentUnorderedMap<int, std::string> event_map;
#else
Dwfl *dwfl = nullptr;
tbb::concurrent_unordered_map<int, std::string> event_map;
#endif
ompt_get_thread_data_t get_thread_data = nullptr;
FILE *log_file = nullptr;
ompt_get_parallel_info_t get_parallel_info = nullptr;
ompt_get_unique_id_t get_unique_id = nullptr;

