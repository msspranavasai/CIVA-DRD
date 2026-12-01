/* Opt-in POSIX AIO completion metadata adapter for Darwin's single-submission
 * SIGEV_SIGNAL subset. XNU delivers the signal but discards sigev_value and
 * SI_ASYNCIO (bsd/kern/kern_aio.c). The benchmark still submits a real async I/O
 * operation and runs its original handler on the actual completion signal.
 * No polling, manual event fulfilment or new user-program synchronization.
 */
#ifndef CIVA_AIO_SIGNAL_DARWIN_H
#define CIVA_AIO_SIGNAL_DARWIN_H
#ifdef __APPLE__
#include <aio.h>
#include <signal.h>
#include <errno.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <unistd.h>

static struct sigaction civa_aio_actions[NSIG];
static union sigval civa_aio_values[NSIG];
static struct aiocb *civa_aio_requests[NSIG];
static _Atomic int civa_aio_pending[NSIG];
static int civa_aio_wrapped[NSIG];

static void civa_aio_unsupported(void) {
    static const char message[] = "CIVA AIO compatibility: unsupported concurrent notification\n";
    write(2, message, sizeof(message)-1);
    abort();
}
static void civa_aio_dispatch(int sig, siginfo_t *info, void *context) {
    int pending = atomic_exchange_explicit(&civa_aio_pending[sig], 0, memory_order_acquire);
    if (pending == 1) {
        // A user-generated signal is indistinguishable from XNU's AIO signal.
        // Never manufacture completion while the real request is still pending.
        int saved_errno = errno;
        int status = aio_error(civa_aio_requests[sig]);
        errno = saved_errno;
        if (status == EINPROGRESS) {
            atomic_store_explicit(&civa_aio_pending[sig], 1, memory_order_release);
            civa_aio_actions[sig].sa_sigaction(sig, info, context);
            return;
        }
        siginfo_t fixed = *info;
        fixed.si_code = SI_ASYNCIO;
        fixed.si_value = civa_aio_values[sig];
        civa_aio_actions[sig].sa_sigaction(sig, &fixed, context);
    } else if (pending == 0) {
        civa_aio_actions[sig].sa_sigaction(sig, info, context);
    } else civa_aio_unsupported();
}
static int civa_aio_sigaction(int sig, const struct sigaction *action, struct sigaction *old) {
    if (sig <= 0 || sig >= NSIG) return sigaction(sig, action, old);
    struct sigaction previous = civa_aio_actions[sig];
    int wrapped = civa_aio_wrapped[sig];
    if (action && atomic_load_explicit(&civa_aio_pending[sig], memory_order_acquire))
        civa_aio_unsupported();
    int rc;
    if (action && (action->sa_flags & SA_SIGINFO)) {
        struct sigaction replacement = *action;
        civa_aio_actions[sig] = *action;
        replacement.sa_sigaction = civa_aio_dispatch;
        rc = sigaction(sig, &replacement, old);
        if (!rc) civa_aio_wrapped[sig] = 1;
    } else {
        rc = sigaction(sig, action, old);
        if (!rc && action) civa_aio_wrapped[sig] = 0;
    }
    if (!rc && old && wrapped) *old = previous;
    return rc;
}
static int civa_aio_write(struct aiocb *cb) {
    int sig = cb->aio_sigevent.sigev_signo;
    int adapt = cb->aio_sigevent.sigev_notify == SIGEV_SIGNAL && sig > 0 && sig < NSIG && civa_aio_wrapped[sig];
    if (adapt) {
        int expected = 0;
        if (!atomic_compare_exchange_strong_explicit(&civa_aio_pending[sig], &expected, -1,
                memory_order_acq_rel, memory_order_acquire)) civa_aio_unsupported();
        civa_aio_values[sig] = cb->aio_sigevent.sigev_value;
        civa_aio_requests[sig] = cb;
        atomic_store_explicit(&civa_aio_pending[sig], 1, memory_order_release);
    }
    int rc = aio_write(cb);
    if (rc && adapt) atomic_store_explicit(&civa_aio_pending[sig], 0, memory_order_release);
    return rc;
}
#define sigaction(...) civa_aio_sigaction(__VA_ARGS__)
#define aio_write(...) civa_aio_write(__VA_ARGS__)
#endif
#endif
