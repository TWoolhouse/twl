#ifndef _TW_MM_ALK_H_
#define _TW_MM_ALK_H_

#include "twdef.h"
#include "mm.api.h"
#include "bark.h"
#include "cf.h"
#include "arc.h"

#define _tw_mm_meta_assert(loc, allocator, cond, fmt, ...) \
	tw_assert_at(loc, cond, tw_mm_allocator_fmt_spec " " fmt, tw_mm_allocator_fmt_args(allocator), ##__VA_ARGS__)

#define _tw_mm_meta_opaque_from_type(allocator, member, mark) __tw_mm_meta_opaque_from_type(&allocator->member, mark)
#define _tw_mm_meta_opaque_into_type(allocator, type, member, mark) \
	((type*) __tw_mm_meta_opaque_into_type(allocator, tw_offset_of(type, member), mark, tw_location))

static inline tw_mm_allocator __tw_mm_meta_opaque_from_type(tw_mm_allocator allocator, const char* const mark) {
#ifdef TW_MM_CONF_ASSERT_DOWNCAST
	allocator->meta.magic = mark;
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
	return allocator;
}
static inline void* __tw_mm_meta_opaque_into_type(tw_mm_allocator allocator, size_t offset, const char* const mark,
												  const tw_loc loc) {
#ifdef TW_MM_CONF_ASSERT_DOWNCAST
	_tw_mm_meta_assert(loc, allocator, allocator->meta.magic == mark, "Allocator is incorrect type! '%s' != '%s'", mark,
					   allocator->meta.magic);
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
	return tw_addr_rel(allocator, -(intptr_t) offset);
}

#define _tw_mm_meta_goto_fail(label, cond, size, flags, allocator, loc, fmt, ...)                         \
	tw_cf_goto_if_then(label, tw_unlikely(cond), {                                                        \
		tw_cf_if_log_at_why(tw_likely(!(flags & tw_mm_flag_silence)), tw_bark_lvl_err, tw_err_nomem, loc, \
							tw_mm_allocator_fmt_spec " Failed to allocate %zu bytes! " fmt,               \
							tw_mm_allocator_fmt_args(allocator), size, ##__VA_ARGS__);                    \
	});

static void _tw_mm_meta_memset(void* ptr, size_t size, tw_mm_flag flags) {
	if (flags & tw_mm_flag_zero) {
		memset(ptr, 0, size);
	} else if (flags & tw_mm_flag_posion) {
		memset(ptr, TW_MM_CONF_POSION_VALUE, size);
	}
}

static inline void _tw_mm_meta_bookend_inc(tw_mm_allocator allocator, const tw_loc loc) {
#ifdef TW_MM_CONF_BOOKEND
	_tw_arc_inc(&allocator->meta.allocations, loc);
#endif /* TW_MM_CONF_BOOKEND */
}
static inline void _tw_mm_meta_bookend_dec(tw_mm_allocator allocator, const tw_loc loc) {
#ifdef TW_MM_CONF_BOOKEND
	tw_rc_try try = tw_arc_try_dec(&allocator->meta.allocations);
	_tw_mm_meta_assert(loc, allocator, try.err != tw_rc_err_underflow, "double free detected!");
#endif /* TW_MM_CONF_BOOKEND */
}
#define _tw_mm_meta_bookend_assert(loc, allocator) \
	_tw_mm_meta_assert(loc, allocator, tw_arc_get(&(allocator)->meta.allocations) == 0, "has memory leaks!")

#endif /* _TW_MM_ALK_H_ */
