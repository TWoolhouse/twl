#ifndef _TW_THREAD_H_
#define _TW_THREAD_H_

#include "twdef.h"
#include "thread.conf.h"
#include "err.h"
#include "tc.h"

#define _TW_THREAD_ERR_LIST_ \
	X(ok)                    \
	X(nomem)                 \
	X(failed)

typedef enum {
#define X(name) tw_thread_err_##name = tw_err_##name,
	_TW_THREAD_ERR_LIST_
#undef X
} tw_thread_err;

#define tw_thread_fmt_spec _tw_thread_fmt_spec
#define tw_thread_fmt_args(thread) _tw_thread_fmt_args(thread)

typedef struct __tw_thread tw_thread;
typedef tw_err (*tw_thread_fn)(void* data);

tw_thread tw_thread_current(void);
void tw_thread_yield(void);
bool tw_thread_eq(tw_thread a, tw_thread b) tw_fatr_nodsicard;
tw_thread_err tw_thread_spawn(tw_thread_fn fn, void* data, tw_thread* thread);
tw_thread_err tw_thread_join(tw_thread thread, tw_err* result);
tw_thread_err tw_thread_detach(tw_thread thread);

#if TW_THREAD_CONF_BACKEND == TW_THREAD_CONF_BACKEND_STD
#include <threads.h>

struct __tw_thread {
	thrd_t thread;
};

#if TW_TC_COMPILER == TW_TC_COMPILER_MSVC
#define _tw_thread_fmt_spec "%u"
#define _tw_thread_fmt_args(thread_) (thread_).thread._Tid
#else
#error "Unsupported compiler"
#endif /* TW_TC_COMPILER */

#elif TW_THREAD_CONF_BACKEND == TW_THREAD_BACKEND_PTHREAD
#include <pthread.h>

struct __tw_thread {
	pthread_t thread;
};

#endif /* TW_THREAD_CONF_BACKEND == * */

#endif /* _TW_THREAD_H_ */
