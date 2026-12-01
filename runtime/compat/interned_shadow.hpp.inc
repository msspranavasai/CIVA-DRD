// Immutable, interned event histories. Addresses retain exact independent slot
// IDs. Equal histories can share storage, but every update is copy-on-write.
// Reference counts include address slots and a bounded per-thread transition
// cache; unused histories are reclaimed, rather than accumulating snapshots.
struct DraceV4Node { accessRecord value; size_t refs = 0, hash = 0; };
// Factor ordering history from source-location history. Unrolled accesses have
// different source lines but identical ordering facts; both histories remain
// exact, independently interned and reference counted.
struct DraceV4Slot { uint32_t order = 0, locations = 0; };
struct DraceV4Page { DraceV4Slot slots[512]; };
inline std::vector<DraceV4Node *> *drace_v4_nodes = nullptr;
inline std::vector<uint32_t> *drace_v4_free_ids = nullptr;
inline std::unordered_multimap<size_t, uint32_t> *drace_v4_states = nullptr;
inline std::unordered_map<uintptr_t, DraceV4Page *> *drace_v4_pages = nullptr;
inline std::unordered_map<void *, DraceV4Slot> *drace_v4_odd = nullptr;
inline thread_local uintptr_t drace_v4_last_key = ~(uintptr_t)0;
inline thread_local DraceV4Page *drace_v4_last_page = nullptr;
inline thread_local accessRecord *drace_v4_scratch = nullptr;

inline size_t drace_v4_mix(size_t seed, size_t value) {
    return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
}
inline void drace_v4_copy(accessRecord &to, const accessRecord &from) {
    to.clear(); to.pid = from.pid;
    for (const auto &event : from) to.push_back(event);
}
inline bool drace_v4_equal(const accessRecord &a, const accessRecord &b) {
    if (a.pid != b.pid || a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        const auto &x = a.begin()[i], &y = b.begin()[i];
        if (x.ctx != y.ctx || x.clk != y.clk || x.ls != y.ls || x.write != y.write || x.line != y.line)
            return false;
    }
    return true;
}
inline uint32_t drace_v4_intern(const accessRecord &value) {
    if (!drace_v4_nodes) {
        drace_v4_nodes = new std::vector<DraceV4Node *>(1, nullptr);
        drace_v4_free_ids = new std::vector<uint32_t>();
        drace_v4_states = new std::unordered_multimap<size_t, uint32_t>();
    }
    size_t hash = drace_v4_mix((size_t)value.pid, value.size());
    for (const auto &event : value) {
        hash = drace_v4_mix(hash, event.ctx); hash = drace_v4_mix(hash, event.clk);
        hash = drace_v4_mix(hash, event.ls); hash = drace_v4_mix(hash, event.write);
        hash = drace_v4_mix(hash, event.line);
    }
    auto range = drace_v4_states->equal_range(hash);
    for (auto it = range.first; it != range.second; ++it)
        if (drace_v4_equal(drace_v4_nodes->at(it->second)->value, value)) return it->second;
    uint32_t id;
    if (drace_v4_free_ids->empty()) {
        if (drace_v4_nodes->size() >= UINT32_MAX) std::abort();
        id = (uint32_t)drace_v4_nodes->size();
        drace_v4_nodes->push_back(nullptr);
    } else { id = drace_v4_free_ids->back(); drace_v4_free_ids->pop_back(); }
    auto *node = new DraceV4Node();
    drace_v4_copy(node->value, value); node->hash = hash;
    (*drace_v4_nodes)[id] = node;
    drace_v4_states->emplace(hash, id);
    return id;
}
inline void drace_v4_retain(uint32_t id) { if (id) ++(*drace_v4_nodes)[id]->refs; }
inline void drace_v4_release(uint32_t id) {
    if (!id) return;
    auto *node = (*drace_v4_nodes)[id];
    if (--node->refs) return;
    auto range = drace_v4_states->equal_range(node->hash);
    for (auto it = range.first; it != range.second; ++it)
        if (it->second == id) { drace_v4_states->erase(it); break; }
    delete node; (*drace_v4_nodes)[id] = nullptr; drace_v4_free_ids->push_back(id);
}
inline DraceV4Slot &drace_v4_slot(void *address) {
    uintptr_t value = (uintptr_t)address;
    if (value & 7) {
        if (!drace_v4_odd) drace_v4_odd = new std::unordered_map<void *, DraceV4Slot>();
        return (*drace_v4_odd)[address];
    }
    uintptr_t key = value >> 12;
    if (key != drace_v4_last_key) {
        if (!drace_v4_pages) drace_v4_pages = new std::unordered_map<uintptr_t, DraceV4Page *>();
        auto *&page = (*drace_v4_pages)[key];
        if (!page) page = new DraceV4Page();
        drace_v4_last_key = key; drace_v4_last_page = page;
    }
    return drace_v4_last_page->slots[(value & 4095) >> 3];
}
inline void drace_v4_restore(accessRecord &value, DraceV4Slot ids, int phase) {
    if (!ids.order) { value.clear(); value.pid = phase; return; }
    drace_v4_copy(value, (*drace_v4_nodes)[ids.order]->value);
    const auto &lines = (*drace_v4_nodes)[ids.locations]->value;
    if (value.size() != lines.size()) std::abort();
    for (size_t i = 0; i < value.size(); ++i) value.begin()[i].line = lines.begin()[i].line;
}
inline const accessRecord *drace_v4_state(void *address) {
    auto ids = drace_v4_slot(address);
    if (!ids.order) return nullptr;
    static thread_local accessRecord *snapshot = nullptr;
    if (!snapshot) snapshot = new accessRecord();
    drace_v4_restore(*snapshot, ids, 0);
    return snapshot;
}
inline accessRecord *drace_v4_record(void *address, int phase) {
    if (!drace_v4_scratch) drace_v4_scratch = new accessRecord();
    drace_v4_restore(*drace_v4_scratch, drace_v4_slot(address), phase);
    return drace_v4_scratch;
}
inline void drace_v4_retain_slot(DraceV4Slot ids) {
    drace_v4_retain(ids.order); drace_v4_retain(ids.locations);
}
inline void drace_v4_release_slot(DraceV4Slot ids) {
    drace_v4_release(ids.order); drace_v4_release(ids.locations);
}
inline DraceV4Slot drace_v4_factor(const accessRecord &value) {
    accessRecord order, locations;
    order.pid = value.pid;
    for (auto event : value) {
        locations.push_back({0,0,0,false,event.line});
        event.line = 0; order.push_back(event);
    }
    DraceV4Slot ids;
    ids.order = drace_v4_intern(order); drace_v4_retain(ids.order);
    ids.locations = drace_v4_intern(locations); drace_v4_retain(ids.locations);
    return ids; // owns one reference to each component
}
inline void drace_v4_assign_id(void *address, DraceV4Slot ids) {
    auto &slot = drace_v4_slot(address); auto old = slot;
    drace_v4_retain_slot(ids); slot = ids; drace_v4_release_slot(old);
}
inline void drace_v4_assign(void *address, const accessRecord &value) {
    auto ids = drace_v4_factor(value);
    drace_v4_assign_id(address, ids); drace_v4_release_slot(ids);
}
inline void drace_v4_forget(void *address) {
    if ((uintptr_t)address & 7) {
        if (!drace_v4_odd) return;
        auto it = drace_v4_odd->find(address);
        if (it != drace_v4_odd->end()) { drace_v4_release_slot(it->second); drace_v4_odd->erase(it); }
    } else if (drace_v4_pages) {
        auto it = drace_v4_pages->find((uintptr_t)address >> 12);
        if (it != drace_v4_pages->end()) {
            auto &slot = it->second->slots[((uintptr_t)address & 4095) >> 3];
            auto old = slot; slot = {}; drace_v4_release_slot(old);
        }
    }
}

struct DraceV4Key {
    DraceV4Slot before;
    uint32_t clock = 0;
    int ctx = 0, held = 0, phase = 0, line = 0;
    bool write = false, openmp = false;
    bool operator==(const DraceV4Key &o) const {
        return before.order == o.before.order && before.locations == o.before.locations && clock == o.clock && ctx == o.ctx && held == o.held &&
               phase == o.phase && line == o.line && write == o.write && openmp == o.openmp;
    }
};
struct DraceV4Transition { DraceV4Key key; DraceV4Slot after; bool occupied = false; };
inline thread_local DraceV4Transition *drace_v4_transitions = nullptr;
inline thread_local DraceV4Key drace_v4_pending;
inline thread_local size_t drace_v4_pending_index = 0;
inline bool drace_v4_cached(void *address, int ctx, uint32_t clock, int held,
                             int phase, bool write, int line, bool openmp) {
    if (!drace_v4_transitions) drace_v4_transitions = new DraceV4Transition[64];
    DraceV4Key key{drace_v4_slot(address), clock, ctx, held, phase, line, write, openmp};
    size_t hash = drace_v4_mix(drace_v4_mix(drace_v4_mix(key.before.order, key.before.locations), ctx), clock);
    hash = drace_v4_mix(hash, held);
    hash = drace_v4_mix(drace_v4_mix(hash, phase), line);
    hash = drace_v4_mix(hash, (write ? 1 : 0) | (openmp ? 2 : 0));
    drace_v4_pending = key; drace_v4_pending_index = hash & 63;
    auto &entry = drace_v4_transitions[drace_v4_pending_index];
    if (!entry.occupied || !(entry.key == key)) return false;
    // Ordering knowledge only increases within a context epoch. A cached
    // successful transition cannot conceal a new conflict. It may retain extra
    // dominated history when a join increased knowledge without ticking.
    drace_v4_assign_id(address, entry.after);
    return true;
}
inline void drace_v4_commit(void *address, const accessRecord &value) {
    auto &entry = drace_v4_transitions[drace_v4_pending_index];
    // Hold the old ID before replacing the address slot: IDs cannot be reused
    // while present in either a slot or a cached transition (no ABA aliasing).
    drace_v4_retain_slot(drace_v4_pending.before);
    auto ids = drace_v4_factor(value);
    drace_v4_assign_id(address, ids);
    if (entry.occupied) { drace_v4_release_slot(entry.key.before); drace_v4_release_slot(entry.after); }
    entry.key = drace_v4_pending; entry.after = ids; entry.occupied = true;
}
