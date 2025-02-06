#ifndef _TW_ASYNC_API_H_
#define _TW_ASYNC_API_H_

#include "coro.h"
#include "loc.h"
#include "vec.h"
#include "mm.h"

typedef struct __tw_coro_backend __tw_coro;
const size_t __tw_coro_size(void);
tw_coro_scheduler* __tw_coro_scheduler_global(void);
__tw_coro* __tw_coro_scheduler_now(tw_coro_scheduler* scheduler);
__tw_coro* __tw_coro_scheduler_pick(tw_coro_scheduler* scheduler);
void __tw_coro_scheduler_drop(tw_coro_scheduler* scheduler, tw_coro_id idx);
void __tw_coro_launcher(__tw_coro* coro, tw_coro_fn fn, void* arg);

#endif /* _TW_ASYNC_API_H_ */
