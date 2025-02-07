#include "coro.h"
#include "coro.backend.h"

#if TW_TC_COMPILER == TW_TC_COMPILER_MSVC
#include "mm.horizon.h"
#include <intrin.h>

typedef struct {
	uint64_t rsp;
	uint64_t rbp;
	uint64_t rcx;
	uint64_t rbx;
	uint64_t rsi;
	uint64_t rdi;
	uint64_t r15;
	uint64_t r14;
	uint64_t r13;
	uint64_t r12;

	__m128 xmm6;
	__m128 xmm7;
	__m128 xmm8;
	__m128 xmm9;
	__m128 xmm10;
	__m128 xmm11;
	__m128 xmm12;
	__m128 xmm13;
	__m128 xmm14;
	__m128 xmm15;
} __tw_coro_reg;

struct __tw_coro_backend {
	__tw_coro_reg registers;
	void* stack_base;
};

const size_t __tw_coro_size(void) {
	return sizeof(__tw_coro);
}

/* coro_msvc64.asm */
extern void tw_coro_yield(void);
extern void __tw_coro_resume(__tw_coro_reg* registers);

__tw_coro_reg* __tw_coro_scheduler_now_reg(void) {
	tw_assert(__tw_coro_scheduler_global() != NULL, "No scheduler");
	return &__tw_coro_scheduler_now(__tw_coro_scheduler_global())->registers;
}

__tw_coro_reg* __tw_coro_scheduler_pick_reg(void) {
	tw_assert(__tw_coro_scheduler_global() != NULL, "No scheduler");
	return &__tw_coro_scheduler_pick(__tw_coro_scheduler_global())->registers;
}

/* Called when a coroutine has exited. */
void __tw_coro_guard(void) {
	tw_assert(__tw_coro_scheduler_global() != NULL, "No scheduler");
	tw_coro_scheduler* scheduler = __tw_coro_scheduler_global();

	__tw_coro_scheduler_drop(scheduler, scheduler->current);
	__tw_coro* coro = __tw_coro_scheduler_pick(scheduler);
	__tw_coro_resume(&coro->registers);
	tw_unreachable("Should have resumed the coroutine?");
}

void __tw_coro_launcher(__tw_coro* coro, tw_coro_fn fn, void* arg) {
	coro->registers = (__tw_coro_reg) { 0 };
	// TODO: Allocate growing stack w/ `mmap` etc
	const size_t STACK = 0x4000;
	coro->stack_base = tw_mm_alloc(STACK, tw_mm_flag_none, tw_mm_std, tw_location);
	void** stack_top = tw_addr_rel(coro->stack_base, STACK);

	// Setup the stack frame.
	// The guard function is called when the coroutine returns.
	*--stack_top = tw_cast(void*, __tw_coro_guard);
	// The coroutine function is called with the argument.
	*--stack_top = tw_cast(void*, fn);
	coro->registers.rcx = tw_cast(uint64_t, arg);
	// Give the coroutine a stack.
	coro->registers.rsp = tw_cast(uint64_t, stack_top);
}

#endif /* TW_TC_COMPILER */
