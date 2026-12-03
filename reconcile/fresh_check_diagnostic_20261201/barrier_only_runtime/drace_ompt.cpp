// OMPT tool part of libdrace: the OpenMP runtime reports tasks and task
// synchronization here, and drace turns them into happens-before edges
// (see the "Contexts and happens-before" comment in drace.hpp).
//
// libomp finds ompt_start_tool in libdrace automatically (libdrace is linked
// into the instrumented program), so no environment variable is needed.

#include <omp-tools.h>
#include "drace.hpp"

namespace {

struct DraceParallel {
    DraceCtx *enc = nullptr;              // task that started the parallel region
    DraceCtx snap;                        // its vc at the fork
    std::vector<DraceCtx *> implicit;     // implicit tasks of the region
};

inline DraceCtx *ctx_of(ompt_data_t *d) { return d ? (DraceCtx *)d->ptr : nullptr; }

// libomp's initial task_data may have expired before a Pthreads TLS destructor
// reports its end. Contexts are retained by drace, so keep that pointer ourselves.
thread_local DraceCtx *initial_ctx = nullptr;

struct Locked {   // spin lock for the duration of a callback
    Locked() { drace_in_runtime++; Drace::lock(); }
    ~Locked() { Drace::unlock(); drace_in_runtime--; }
};

void on_parallel_begin(ompt_data_t *encountering_task_data, const ompt_frame_t *,
                       ompt_data_t *parallel_data, unsigned int, int, const void *) {
    Locked g;
    DraceParallel *p = new DraceParallel();
    p->enc = ctx_of(encountering_task_data);
    if (!p->enc) p->enc = drace_cur;
    if (p->enc) { p->snap.vc = p->enc->vc; p->enc->tick(); }
    parallel_data->ptr = p;
}

void on_parallel_end(ompt_data_t *parallel_data, ompt_data_t *encountering_task_data, int,
                     const void *) {
    Locked g;
    DraceParallel *p = parallel_data ? (DraceParallel *)parallel_data->ptr : nullptr;
    DraceCtx *enc = ctx_of(encountering_task_data);
    if (!p) return;
    if (!enc) enc = p->enc;
    if (enc) {
        for (DraceCtx *c : p->implicit) {
            std::vector<DraceCtx *> descendants{c};
            for (size_t i=0; i<descendants.size(); ++i)
                for (DraceCtx *child : descendants[i]->children)
                    if (child->complete) descendants.push_back(child);
            for (auto it=descendants.rbegin(); it!=descendants.rend(); ++it)
                if (*it!=c && (*it)->parent) drace_lazy_join((*it)->parent,*it);
            enc->join(c);
        }
        enc->tick();
        drace_cur = enc;
    }
}

void on_implicit_task(ompt_scope_endpoint_t endpoint, ompt_data_t *parallel_data,
                      ompt_data_t *task_data, unsigned int, unsigned int, int flags) {
    Locked g;
    if (endpoint == ompt_scope_begin) {
        DraceCtx *c;
        if (flags & ompt_task_initial) {
            // initial task: continue from this thread's earlier (pre-OpenMP) context
            c = drace_new_ctx(drace_thread_ctx);
            initial_ctx = c;
        } else {
            DraceParallel *p = parallel_data ? (DraceParallel *)parallel_data->ptr : nullptr;
            c = drace_new_ctx(p ? &p->snap : nullptr);
            if (p) p->implicit.push_back(c);
        }
        c->flags = flags;
        c->started = true;
        task_data->ptr = c;
        drace_cur = c;
    } else {
        DraceCtx *c = (flags & ompt_task_initial) ? initial_ctx : ctx_of(task_data);
        if (c) c->complete = true;
        drace_cur = nullptr;
    }
}

void on_task_create(ompt_data_t *encountering_task_data, const ompt_frame_t *,
                    ompt_data_t *new_task_data, int flags, int, const void *) {
    // explicit tasks, and the pseudo task libomp creates for "taskwait depend(...)"
    if (!(flags & (ompt_task_explicit | ompt_task_taskwait))) return;
    Locked g;
    DraceCtx *parent = ctx_of(encountering_task_data);
    if (!parent) parent = drace_cur;
    DraceCtx *c = drace_new_ctx(parent);   // child sees everything the parent did so far
    c->parent = parent;
    c->flags = flags;
    // The parent really waits for the task only for if(0) tasks and for tasks created
    // inside a final task (included tasks). libomp also marks tasks "undeferred" when it
    // simply runs them right away (e.g. a team of one thread); those stay concurrent.
    c->included = drace_if0_pending || (parent && (parent->flags & ompt_task_final));
    if (parent) {
        parent->tick();                    // parent's later accesses are concurrent with the child
        parent->children.push_back(c);
        c->groups = parent->groups;        // taskgroups apply to all descendants
        c->groups.insert(c->groups.end(), parent->open_groups.begin(), parent->open_groups.end());
        for (auto *grp : c->groups) grp->push_back(c);
    }
    new_task_data->ptr = c;
}

void on_task_schedule(ompt_data_t *prior_task_data, ompt_task_status_t prior_task_status,
                      ompt_data_t *next_task_data) {
    Locked g;
    DraceCtx *prior = ctx_of(prior_task_data);
    DraceCtx *next = ctx_of(next_task_data);
    // mutexinoutset tasks hold their group's pseudo lock while they run
    if (prior) for (void *k : prior->mutex_keys) Drace::on_unlock(k, true);
    if (next) for (void *k : next->mutex_keys) Drace::on_lock(k, true);
    // frames below this callback on this thread are dead (stack reuse)
    Drace::purge_dead_stack((uintptr_t)__builtin_frame_address(0));
    if (prior && (prior_task_status == ompt_task_complete || prior_task_status == ompt_task_cancel ||
                  prior_task_status == ompt_task_late_fulfill)) {
        prior->complete = true;
        // if(0) / included tasks: the parent waited for them to finish
        if (prior->parent && prior->included)
            drace_lazy_join(prior->parent, prior);
    }
    // "taskwait depend(...)" finished: the waiting task is now after the tasks it depended on
    if (prior && prior_task_status == ompt_taskwait_complete) {
        prior->complete = true;
        if (prior->parent)
            for (DraceCtx *pred : prior->preds) prior->parent->after.push_back(pred);
    }
    if (next) {
        if (!next->started) {
            next->started = true;
            // depend: after its predecessors (searched lazily in hb, no vc copy)
            for (DraceCtx *pred : next->preds) next->after.push_back(pred);
        }
        drace_cur = next;
    }
}

void on_task_dependence(ompt_data_t *src_task_data, ompt_data_t *sink_task_data) {
    Locked g;
    DraceCtx *src = ctx_of(src_task_data), *sink = ctx_of(sink_task_data);
    if (src && sink) sink->preds.push_back(src);
}

// The runtime reports dependence edges (on_task_dependence) only to tasks that
// have not finished yet. A task that already finished is still ordered before
// the new task, so drace also derives the edges itself from the depend list:
//   in        : after the last out/inout task(s) and the current inoutset group
//   inoutset  : after the last out/inout task(s) and the in tasks since then
//               (tasks of the same inoutset group are not ordered with each other)
//   out/inout : after everything before it (out/inout, in, inoutset, mutexinoutset)
//   mutexinoutset: like inoutset (tasks of one group are not ordered with each
//               other: libomp runs them in any order), but they never run at the
//               same time, so each task of the group holds a pseudo lock
//               (the group's key) while it runs
// The pseudo task of "taskwait depend" only waits; it does not change the state.
void on_dependences(ompt_data_t *task_data, const ompt_dependence_t *deps, int ndeps) {
    Locked g;
    DraceCtx *t = ctx_of(task_data);
    if (!t || !t->parent) return;
    bool waitOnly = (t->flags & ompt_task_taskwait) != 0;
    auto add = [&](const std::vector<DraceCtx *> &v) {
        for (DraceCtx *p : v) if (p != t) t->preds.push_back(p);
    };
    for (int i = 0; i < ndeps; i++) {
        DraceDepState &st = t->parent->deps[deps[i].variable.ptr];
        switch (deps[i].dependence_type) {
        case ompt_dependence_type_in:
            add(st.writers); add(st.set); add(st.mset);
            if (!waitOnly) st.readers.push_back(t);
            break;
        case ompt_dependence_type_inoutset:
            if (!st.set.empty() && st.readers.empty() && st.writers.empty()) {
                add(st.set_preds);                       // joins the current group
            } else {
                std::vector<DraceCtx *> before = st.writers;
                before.insert(before.end(), st.readers.begin(), st.readers.end());
                before.insert(before.end(), st.set.begin(), st.set.end());
                before.insert(before.end(), st.mset.begin(), st.mset.end());
                add(before);
                if (!waitOnly) { st.set_preds = before; st.set.clear(); st.mset.clear(); st.writers.clear(); st.readers.clear(); }
            }
            if (!waitOnly) st.set.push_back(t);
            break;
        case ompt_dependence_type_mutexinoutset:
            if (!st.mset.empty() && st.readers.empty() && st.writers.empty() && st.set.empty()) {
                add(st.mset_preds);                      // joins the current group
            } else {
                std::vector<DraceCtx *> before = st.writers;
                before.insert(before.end(), st.readers.begin(), st.readers.end());
                before.insert(before.end(), st.set.begin(), st.set.end());
                before.insert(before.end(), st.mset.begin(), st.mset.end());
                add(before);
                if (!waitOnly) { st.mset_preds = before; st.mset.clear(); st.set.clear(); st.writers.clear(); st.readers.clear(); }
            }
            if (!waitOnly) { st.mset.push_back(t); t->mutex_keys.push_back(&st.mkey); }
            break;
        case ompt_dependence_type_out:
        case ompt_dependence_type_inout:
            add(st.writers); add(st.readers); add(st.set); add(st.mset);
            if (!waitOnly) { st.writers.assign(1, t); st.readers.clear(); st.set.clear(); st.set_preds.clear();
                             st.mset.clear(); st.mset_preds.clear(); }
            break;
        default:
            break;   // source / sink (doacross) and others: not handled
        }
    }
}

void on_sync_region(ompt_sync_region_t kind, ompt_scope_endpoint_t endpoint,
                    ompt_data_t *, ompt_data_t *task_data, const void *) {
    Locked g;
    DraceCtx *c = ctx_of(task_data);
    if (!c) c = drace_cur;
    if (!c) return;
    if (kind == ompt_sync_region_taskwait && endpoint == ompt_scope_end) {
        std::vector<DraceCtx *> left;
        for (DraceCtx *ch : c->children) {
            if (ch->complete) drace_lazy_join(c, ch);   // taskwait: after all finished children
            else left.push_back(ch);
        }
        c->children.swap(left);
    } else if (kind == ompt_sync_region_taskgroup) {
        if (endpoint == ompt_scope_begin) {
            c->open_groups.push_back(new std::vector<DraceCtx *>());
        } else if (!c->open_groups.empty()) {
            std::vector<DraceCtx *> *grp = c->open_groups.back();
            c->open_groups.pop_back();
            for (DraceCtx *t : *grp)
                if (t->complete) drace_lazy_join(c, t);   // taskgroup end: after all tasks of the group
        }
    }
    // barriers: handled by the phase ids
}

int initialize(ompt_function_lookup_t lookup, int, ompt_data_t *) {
    auto set_cb = (ompt_set_callback_t)lookup("ompt_set_callback");
    if (!set_cb) return 0;
    set_cb(ompt_callback_parallel_begin, (ompt_callback_t)on_parallel_begin);
    set_cb(ompt_callback_parallel_end, (ompt_callback_t)on_parallel_end);
    set_cb(ompt_callback_implicit_task, (ompt_callback_t)on_implicit_task);
    set_cb(ompt_callback_task_create, (ompt_callback_t)on_task_create);
    set_cb(ompt_callback_task_schedule, (ompt_callback_t)on_task_schedule);
    set_cb(ompt_callback_task_dependence, (ompt_callback_t)on_task_dependence);
    set_cb(ompt_callback_dependences, (ompt_callback_t)on_dependences);
    set_cb(ompt_callback_sync_region, (ompt_callback_t)on_sync_region);
    return 1;
}
void finalize(ompt_data_t *) {}

}  // namespace

extern "C" ompt_start_tool_result_t *ompt_start_tool(unsigned int, const char *) {
    static ompt_start_tool_result_t result = {&initialize, &finalize, {0}};
    return &result;
}

// libomp only searches for ompt_start_tool in libraries loaded after itself,
// but libdrace must be loaded before libomp (for the lock wrappers). So point
// OMP_TOOL_LIBRARIES at libdrace itself before the OpenMP runtime starts
// (unless the user already set it).
#include <dlfcn.h>
#include <stdlib.h>
__attribute__((constructor)) static void drace_register_ompt_tool() {
    if (getenv("OMP_TOOL_LIBRARIES")) return;
    Dl_info info;
    if (dladdr((void *)&ompt_start_tool, &info) && info.dli_fname)
        setenv("OMP_TOOL_LIBRARIES", info.dli_fname, 0);
}

