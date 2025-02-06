#ifndef _TW_MM_STD_H_
#define _TW_MM_STD_H_

#include "mm.api.h"

#define _tw_mm_std_mark ((const char*) NULL)

void* tw_mm_std_alloc(size_t size, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc);
void tw_mm_std_free(void* ptr, tw_mm_flag flags, tw_mm_allocator allocator, const tw_loc loc);

static _tw_mm_allocator _tw_mm_std = {
	/* This can be static as there is no priv data */
	.alloc = tw_mm_std_alloc,
	.free = tw_mm_std_free,
#ifdef TW_MM_CONF_ASSERT_DOWNCAST
	.meta.magic = _tw_mm_std_mark,
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
};
static tw_mm_allocator tw_mm_std = &_tw_mm_std;

#endif /* _TW_MM_STD_H_ */
