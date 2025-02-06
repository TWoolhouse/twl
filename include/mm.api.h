#ifndef _TW_MM_API_H_
#define _TW_MM_API_H_

#include "mm.conf.h"
#include "twdef.h"
#include "bit.h"
#include "loc.h"
#include "arc.h"

typedef uint8_t align_t;

typedef enum {
	tw_mm_flag_none = 0,
	tw_mm_flag_zero = tw_bit_shift(0),
	tw_mm_flag_posion = tw_bit_shift(1),
	tw_mm_flag_guard = tw_bit_shifts(tw_def(TW_MM_CONF_GUARD), 2),
	tw_mm_flag_hidden = tw_bit_shifts(tw_def(TW_MM_CONF_TRACK), 3),
	tw_mm_flag_silence = tw_bit_shift(4),
} tw_mm_flag;

#define tw_mm_flag_fmt_spec "%02x"
#define tw_mm_flag_fmt_args(flags) flags

typedef struct __tw_mm_allocator* tw_mm_allocator;

typedef void* (*tw_mm_fn_alloc)(size_t size, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc);
typedef void (*tw_mm_fn_free)(void* ptr, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc);
typedef void* (*tw_mm_fn_realloc)(void* ptr, size_t size, tw_mm_flag flags, tw_mm_allocator allocator,
								  const tw_loc loc);

typedef struct {
#ifdef TW_MM_CONF_ASSERT_DOWNCAST
	const char* magic;
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
#ifdef TW_MM_CONF_BOOKEND
	tw_arc allocations;
#endif /* TW_MM_CONF_BOOKEND */
} _tw_mm_meta;

typedef struct __tw_mm_allocator {
	tw_mm_fn_alloc alloc;
	tw_mm_fn_free free;
	tw_mm_fn_realloc realloc;
	_tw_mm_meta meta;
} _tw_mm_allocator;

#define tw_mm_allocator_fmt_spec "Allocator<%p>" _tw_mm_allocator_fmt_spec_magic _tw_mm_allocator_fmt_spec_allocations
#define tw_mm_allocator_fmt_args(allocator) \
	(allocator) _tw_mm_allocator_fmt_args_magic(allocator) _tw_mm_allocator_fmt_args_allocations(allocator)

#ifdef TW_MM_CONF_ASSERT_DOWNCAST
#define _tw_mm_allocator_fmt_spec_magic "[%s]"
#define _tw_mm_allocator_fmt_args_magic(allocator) , ((allocator)->meta.magic)
#else /* TW_MM_CONF_ASSERT_DOWNCAST */
#define _tw_mm_allocator_fmt_spec_magic ""
#define _tw_mm_allocator_fmt_args_magic(allocator)
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
#ifdef TW_MM_CONF_BOOKEND
#define _tw_mm_allocator_fmt_spec_allocations "[+%zu]"
#define _tw_mm_allocator_fmt_args_allocations(allocator) , tw_arc_get(&(allocator)->meta.allocations)
#else /* TW_MM_CONF_BOOKEND */
#define _tw_mm_allocator_fmt_spec_allocations ""
#define _tw_mm_allocator_fmt_args_allocations(allocator)
#endif /* TW_MM_CONF_BOOKEND */

static inline void* tw_mm_alloc(size_t size, tw_mm_flag flags, tw_mm_allocator allocator,
								const tw_loc loc) tw_fatr_alloc tw_fatr_nodsicard {
	return allocator->alloc(size, flags, allocator, loc);
}
static inline void tw_mm_free(void* ptr, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc) {
	allocator->free(ptr, flags, allocator, loc);
}
static inline void* tw_mm_realloc(void* ptr, size_t size, tw_mm_flag flags, tw_mm_allocator allocator,
								  const tw_loc loc) tw_fatr_alloc tw_fatr_nodsicard {
	return allocator->realloc(ptr, size, flags, allocator, loc);
}

#define tw_mm_alloc_obj(obj_, flags_, allocator_, loc_) \
	tw_cast_typeof(obj_, tw_mm_alloc(sizeof(*(obj_)), flags_, allocator_, loc_))
#define tw_mm_alloc_struct(type_, flags_, allocator_, loc_) \
	tw_cast((type_)*, tw_mm_alloc(sizeof(type_), flags_, allocator_, loc_))
#define tw_mm_alloc_arr(obj_, count_, flags_, allocator_, loc_) \
	tw_cast_typeof(obj_, tw_mm_alloc(sizeof(*(obj_)) * count_, flags_, allocator_, loc_))

#endif /* _TW_MM_API_H_ */
