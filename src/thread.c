#include "thread.h"

#if TW_THREAD_CONF_BACKEND == TW_THREAD_CONF_BACKEND_STD

static inline tw_thread_err __tw_thread_thrd_as_err(int err) tw_fatr_nodsicard {
	switch (err) {
	case thrd_success:
		return tw_thread_err_ok;
	case thrd_nomem:
		return tw_thread_err_nomem;
	default:
		return tw_thread_err_failed;
	}
}

inline bool tw_thread_eq(tw_thread a, tw_thread b) tw_fatr_nodsicard {
	return thrd_equal(a.thread, b.thread);
}

inline tw_thread tw_thread_current(void) {
	return (tw_thread) { .thread = thrd_current() };
}

inline void tw_thread_yield(void) {
	thrd_yield();
}

tw_thread_err tw_thread_spawn(tw_thread_fn fn, void* data, tw_thread* thread) {
	return __tw_thread_thrd_as_err(thrd_create(&thread->thread, (thrd_start_t) fn, data));
}

tw_thread_err tw_thread_join(tw_thread thread, tw_err* result) {
	return __tw_thread_thrd_as_err(thrd_join(thread.thread, (int*) result));
}

#elif TW_THREAD_CONF_BACKEND == TW_THREAD_BACKEND_PTHREAD
#include <pthread.h>

struct __tw_thread {
	pthread_t thread;
};

#endif /* TW_THREAD_CONF_BACKEND == * */
