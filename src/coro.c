#include "coro.h"
#include "coro.backend.h"

/*** Scheduler ***/

// FIXME: Global, urgh.
// TODO: Thread-local?
// I don't want to pass the scheduler around as it makes coroutines contagious to use?
// Thread local as only a single scheduler can really be active but what about nested schedulers.
// Should that even be a thing? I like the idea of multiple schedulers but is there a use case? Probs not.
tw_coro_scheduler* ___tw_coro_scheduler_global;

tw_coro_scheduler* __tw_coro_scheduler_global(void) {
	return ___tw_coro_scheduler_global;
}

tw_coro __tw_coro_schedule(tw_coro_scheduler* scheduler, tw_coro_fn fn, void* arg) {
	tw_coro handle = { .id = tw_book_push(&scheduler->coroutines) };
	__tw_coro_launcher(tw_book_at(&scheduler->coroutines, handle.id), fn, arg);
	*tw_cast(tw_coro_id*, tw_vec_push(&scheduler->active)) = handle.id;
	return handle;
}

void tw_coro_scheduler_init(tw_coro_scheduler* scheduler) {
	scheduler->current = 0;
	const tw_shift capacity = 4;
	// TODO: Expose allocator
	// TODO: Error handling
	tw_book_init(__tw_coro_size(), capacity, 1, tw_mm_std, "tw_coro_scheduler::coroutines", tw_location,
				 &scheduler->coroutines);
	tw_vec_init(tw_bit_shift(capacity), sizeof(tw_coro_id), tw_mm_std, "tw_coro_scheduler::active", tw_location,
				&scheduler->active);
	*tw_cast(tw_coro_id*, tw_vec_push(&scheduler->active)) = tw_book_push(&scheduler->coroutines);
	___tw_coro_scheduler_global = scheduler;
}

tw_coro tw_coro_now(void) {
	tw_coro_scheduler* scheduler = __tw_coro_scheduler_global();
	tw_assert(scheduler != NULL, "No scheduler");
	return (tw_coro) {
		.id = *(tw_coro_id*) tw_vec_at(&scheduler->active, scheduler->current),
	};
}

size_t tw_coro_scheduler_active(tw_coro_scheduler* scheduler) {
	return tw_vec_size(&scheduler->active);
}

void tw_coro_scheduler_loop(tw_coro_scheduler* scheduler) {
	___tw_coro_scheduler_global = scheduler;
	while (tw_coro_scheduler_active(scheduler) > 1) {
		tw_coro_yield();
	}
}

void tw_coro_scheduler_loop_once(tw_coro_scheduler* scheduler) {
	tw_assert(tw_coro_scheduler_active(scheduler) > 1, "No coroutines");
	___tw_coro_scheduler_global = scheduler;
	tw_coro_yield();
}

void tw_coro_scheduler_fini(tw_coro_scheduler* scheduler) {
	tw_vec_fini(&scheduler->active, tw_location);
	tw_book_fini(&scheduler->coroutines, tw_location);
}

__tw_coro* __tw_coro_scheduler_now(tw_coro_scheduler* scheduler) {
	return tw_book_at(&scheduler->coroutines, *(tw_coro_id*) tw_vec_at(&scheduler->active, scheduler->current));
}

__tw_coro* __tw_coro_scheduler_pick(tw_coro_scheduler* scheduler) {
	scheduler->current = (scheduler->current + 1) % tw_coro_scheduler_active(scheduler);
	tw_coro_id id = *(tw_coro_id*) tw_vec_at(&scheduler->active, scheduler->current);
	return tw_book_at(&scheduler->coroutines, id);
}

void __tw_coro_scheduler_drop(tw_coro_scheduler* scheduler, size_t idx) {
	tw_coro_id id = *(tw_coro_id*) tw_vec_at(&scheduler->active, idx);
	tw_vec_remswap(&scheduler->active, idx);
	tw_book_pop(&scheduler->coroutines, id);
}

tw_coro tw_coro_schedule(tw_coro_fn fn, void* arg) {
	tw_assert(__tw_coro_scheduler_global() != NULL, "No scheduler");
	return __tw_coro_schedule(__tw_coro_scheduler_global(), fn, arg);
}
