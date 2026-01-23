#ifndef _TW_ASYNC_H_
#define _TW_ASYNC_H_

#include "twdef.h"
#include "book.h"

typedef size_t tw_coro_id;
typedef struct {
	tw_coro_id id;
} tw_coro;

typedef void (*tw_coro_fn)(void*);
void tw_coro_yield(void);
tw_coro tw_coro_schedule(tw_coro_fn fn, void* arg);

typedef struct {
	size_t current;
	/* `__tw_coro` */
	tw_book coroutines;
	/* `tw_coro_id` */
	tw_vec active;
} tw_coro_scheduler;

tw_coro tw_coro_now(void);
void tw_coro_scheduler_init(tw_coro_scheduler* scheduler);
void tw_coro_scheduler_fini(tw_coro_scheduler* scheduler);
size_t tw_coro_scheduler_active(tw_coro_scheduler* scheduler);

void tw_coro_scheduler_loop(tw_coro_scheduler* scheduler);
void tw_coro_scheduler_loop_once(tw_coro_scheduler* scheduler);

#endif /* _TW_ASYNC_H_ */
