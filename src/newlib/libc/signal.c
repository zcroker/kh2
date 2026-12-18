/* signal.c: newlib libc (libc/signal/signal.c), the copy the game links from the toolchain's libc.a.
 * Linked unit 0x2feac0-0x2fed98. Third-party code notice: rebuilt to match; not covered by this project's
 * MIT License. Simulated signals, written by Cygnus Support for newlib. */
/*
 * System overview: newlib libc rebuild, reentrant (_r) routines that take the reent struct:
 *   __sigtramp, __sigtramp_r, _init_signal, _init_signal_r, _raise_r, _signal_r, raise, signal.
 */
#include "newlib.h"
#define NSIG 32
#define EINVAL 22
typedef void (*_sig_func_ptr)(int);
#define SIG_DFL ((_sig_func_ptr)0)
#define SIG_IGN ((_sig_func_ptr)1)
#define SIG_ERR ((_sig_func_ptr)-1)
void *_malloc_r(struct _reent *, size_t);
int _kill_r(struct _reent *, int, int);
int _getpid_r(struct _reent *);

int _init_signal_r(struct _reent *ptr)
{
    int i;

    if (ptr->_sig_func == NULL) {
        ptr->_sig_func = (_sig_func_ptr *)_malloc_r(ptr, sizeof(_sig_func_ptr) * NSIG);
        if (ptr->_sig_func == NULL)
            return -1;

        for (i = 0; i < NSIG; i++)
            ptr->_sig_func[i] = SIG_DFL;
    }

    return 0;
}

_sig_func_ptr _signal_r(struct _reent *ptr, int sig, _sig_func_ptr func)
{
    _sig_func_ptr old_func;

    if (sig < 0 || sig >= NSIG) {
        ptr->_errno = EINVAL;
        return SIG_ERR;
    }

    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0)
        return SIG_ERR;

    old_func = ptr->_sig_func[sig];
    ptr->_sig_func[sig] = func;

    return old_func;
}

int _raise_r(struct _reent *ptr, int sig)
{
    _sig_func_ptr func;

    if (sig < 0 || sig >= NSIG) {
        ptr->_errno = EINVAL;
        return -1;
    }

    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0)
        return -1;

    func = ptr->_sig_func[sig];
    if (func == SIG_DFL)
        return _kill_r(ptr, _getpid_r(ptr), sig);
    else if (func == SIG_IGN)
        return 0;
    else if (func == SIG_ERR) {
        ptr->_errno = EINVAL;
        return 1;
    } else {
        ptr->_sig_func[sig] = SIG_DFL;
        func(sig);
        return 0;
    }
}

int __sigtramp_r(struct _reent *ptr, int sig)
{
    _sig_func_ptr func;

    if (sig < 0 || sig >= NSIG)
        return -1;

    if (ptr->_sig_func == NULL && _init_signal_r(ptr) != 0)
        return -1;

    func = ptr->_sig_func[sig];
    if (func == SIG_DFL)
        return 1;
    else if (func == SIG_ERR)
        return 2;
    else if (func == SIG_IGN)
        return 3;
    else {
        ptr->_sig_func[sig] = SIG_DFL;
        func(sig);
        return 0;
    }
}

int raise(int sig)
{
    return _raise_r(_impure_ptr, sig);
}

_sig_func_ptr signal(int sig, _sig_func_ptr func)
{
    return _signal_r(_impure_ptr, sig, func);
}

int _init_signal(void)
{
    return _init_signal_r(_impure_ptr);
}

int __sigtramp(int sig)
{
    return __sigtramp_r(_impure_ptr, sig);
}
