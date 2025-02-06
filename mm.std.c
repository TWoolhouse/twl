#include "mm.h"
#include "mm.std.h"
#include "mm.meta.h"
#include "bark.h"
#include "cf.h"
#include "loc.h"

#include <stdlib.h>

typedef struct {
	_tw_mm_allocator self;
} _tw_mm_allocator_std;

void* tw_mm_std_alloc(size_t size, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc) {
	_tw_mm_allocator_std* std = _tw_mm_meta_opaque_into_type(allocator, _tw_mm_allocator_std, self, _tw_mm_std_mark);
	tw_unused(std);

	void* ptr = malloc(size);
	_tw_mm_meta_goto_fail(err_return_, ptr == NULL, size, flags, allocator, loc, "");
	_tw_mm_meta_bookend_inc(allocator, loc);
	_tw_mm_meta_memset(ptr, size, flags);

	return ptr;

err_return_:
	return NULL;
}
void tw_mm_std_free(void* ptr, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc) {
	_tw_mm_allocator_std* std = _tw_mm_meta_opaque_into_type(allocator, _tw_mm_allocator_std, self, _tw_mm_std_mark);
	tw_unused(std);
	tw_unused(flags);
	tw_unused(loc);

	_tw_mm_meta_bookend_dec(allocator, loc);
	free(ptr);
}
