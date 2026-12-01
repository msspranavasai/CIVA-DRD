// Aligned addresses have an exact slot in a sparse page. Other byte addresses
// retain the original hash table. An 8-byte slot is NOT a monitored byte range:
// only exactly aligned addresses use it; addr+1/addr+4 have separate records.
struct DraceV4Page { accessRecord slots[512]; };
inline std::unordered_map<uintptr_t, DraceV4Page *> *drace_v4_pages = nullptr;
inline thread_local uintptr_t drace_v4_last_key = ~(uintptr_t)0;
inline thread_local DraceV4Page *drace_v4_last_page = nullptr;
inline accessRecord *drace_v4_record(void *address, int phase) { // caller holds lock
    uintptr_t value = (uintptr_t)address;
    if (value & 7) {
        auto *&record = (*drace_table_p)[address];
        if (!record) { record = new accessRecord(); record->pid = phase; }
        return record;
    }
    uintptr_t key = value >> 12;
    if (key != drace_v4_last_key) {
        if (!drace_v4_pages) drace_v4_pages = new std::unordered_map<uintptr_t, DraceV4Page *>();
        auto *&page = (*drace_v4_pages)[key];
        if (!page) page = new DraceV4Page();
        drace_v4_last_key = key;
        drace_v4_last_page = page;
    }
    auto *record = &drace_v4_last_page->slots[(value & 4095) >> 3];
    if (record->mode == 0) record->pid = phase;
    return record;
}
inline void drace_v4_forget(void *address) { // caller holds lock
    uintptr_t value = (uintptr_t)address;
    if (value & 7) {
        auto it = drace_table_p->find(address);
        if (it != drace_table_p->end()) { delete it->second; drace_table_p->erase(it); }
    } else if (drace_v4_pages) {
        auto it = drace_v4_pages->find(value >> 12);
        if (it != drace_v4_pages->end()) {
            auto &record = it->second->slots[(value & 4095) >> 3];
            record.clear(); record.pid = 0;
        }
    }
}
