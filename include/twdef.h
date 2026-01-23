#ifndef _TW_DEF_H_
#define _TW_DEF_H_

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdalign.h>

#define tw_expr(...) \
	do {             \
		__VA_ARGS__; \
	} while (0)
#define tw_expand(...) __VA_ARGS__
#define tw_unused(x) (void) (x)
#define _tw_quote(x) #x
#define tw_quote(x) _tw_quote(x)
#define _tw_concat(x, y) x##y
#define tw_concat(x, y) _tw_concat(x, y)
#define tw_counter() __COUNTER__
#define tw_unique(x) tw_concat(x, tw_counter())
#define tw_dummy_member uint8_t tw_unique(_dummy_member_)

#define tw_arr_len(arr) (sizeof(arr) / sizeof((arr)[0]))

#define tw_addr_rel(ptr, offset) ((void*) ((uintptr_t) (ptr) + (offset)))
#define tw_addr_dist(lower, upper) ((uintptr_t) (upper) - (uintptr_t) (lower))

#define tw_offset_of(type, member) offsetof(type, member)
#define tw_container_of(ptr, type, member) ((type*) ((char*) (ptr) - tw_offset_of(type, member)))
#define tw_member_of(ptr, type, member, is) ((is*) ((char*) (ptr) + tw_offset_of(type, member)))
#define tw_sizeof_member(type, member) sizeof(((type*) 0)->member)

#define tw_def(config) config##__on

#ifndef __INTELLISENSE__
#define _TW_TYPEOF
#else
#undef _TW_TYPEOF
#endif /* __INTELLISENSE__ */

#ifdef _TW_TYPEOF
#define tw_typeof(x) __typeof__(x)
#else
#define tw_typeof(x)
#endif /* _TW_TYPEOF */

/* TODO: Add attrs if C23 else platform specific */
/* Ensure the return value is consumed */
#define tw_fatr_nodsicard
/* Declare the return value is never null */
#define tw_fatr_nonnull
/* Returns a unique pointer that no other existing pointer aliases */
#define tw_fatr_alloc
/* Function does not return */
#define tw_fatr_noreturn

#define tw_likely(condition) (condition)
#define tw_unlikely(condition) (condition)

#define tw_cast(type, obj) ((type) (obj))
#ifdef _TW_TYPEOF
#define tw_cast_typeof(into, obj) tw_cast(tw_typeof(into), obj)
#else
#define tw_cast_typeof(into, obj) (obj)
#endif /* _TW_TYPEOF */

#define tw_max(a, b) ((a) > (b) ? (a) : (b))
#define tw_min(a, b) ((a) < (b) ? (a) : (b))

#define tw_static_assert(cond, msg) static_assert(cond, msg)

#define tw_todo(...) tw_assert(false, "TODO: " __VA_ARGS__)
/* TODO: Pretty sure there is a builtin to mark to the compiler this is unreachable. */
#define tw_unreachable(...) tw_assert(false, "UNREACHABLE: " __VA_ARGS__)

#define tw_flex_arr(type, name) type name[]
#define tw_flex_arr_elem_size(arr) sizeof((arr)[0])
#define tw_flex_arr_size(arr, len) (tw_flex_arr_elem_size(arr) * (len))

#define tw_dyn_arr_decl(type, name, default) \
	type _tw_dyn_arr__##name[default];       \
	type* name = _tw_dyn_arr__##name
#define tw_dyn_arr_init(name, len, allocator, err)                                  \
	if (len > tw_arr_len(_tw_dyn_arr__##name)) {                                    \
		name = tw_mm_alloc_arr(name, len, tw_mm_flag_none, allocator, tw_location); \
		err;                                                                        \
	}

#define tw_dyn_arr_fini(name, allocator) \
	if (name != _tw_dyn_arr__##name)     \
	tw_mm_free(name, tw_mm_flag_none, allocator, tw_location)

#endif /* _TW_DEF_H_ */
