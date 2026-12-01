// Exact event storage, with the common single event stored inline. Promotion
// keeps a contiguous vector, so the original event iteration/eviction policy
// and dominance pruning remain unchanged. No sampling or address coarsening.
struct accessRecord {
    int pid = 0;
    unsigned mode = 0; // 0 empty, 1 inline, 2 vector
    union Storage {
        DraceAccess one;
        std::vector<DraceAccess> *many;
        Storage() {}
    } data;
    ~accessRecord() { clear(); }
    size_t size() const { return mode == 2 ? data.many->size() : mode; }
    DraceAccess *begin() { return mode == 2 ? data.many->data() : &data.one; }
    DraceAccess *end() { return begin() + size(); }
    const DraceAccess *begin() const { return mode == 2 ? data.many->data() : &data.one; }
    const DraceAccess *end() const { return begin() + size(); }
    void clear() {
        if (mode == 2) delete data.many;
        mode = 0;
    }
    void push_back(DraceAccess value) {
        if (mode == 0) { data.one = value; mode = 1; }
        else if (mode == 1) {
            auto *many = new std::vector<DraceAccess>{data.one, value};
            data.many = many; mode = 2;
        } else data.many->push_back(value);
    }
    void erase(DraceAccess *first, DraceAccess *last) {
        size_t start = first - begin(), stop = last - begin();
        if (start == stop) return;
        if (mode == 1) { clear(); return; }
        data.many->erase(data.many->begin() + start, data.many->begin() + stop);
        if (data.many->empty()) clear();
        else if (data.many->size() == 1) {
            DraceAccess value = data.many->front();
            delete data.many; data.one = value; mode = 1;
        }
    }
    void erase(DraceAccess *position) { erase(position, position + 1); }
};
