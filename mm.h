#ifndef _TW_MM_H_
#define _TW_MM_H_

#include "mm.api.h"
/* The default allocator */
#include "mm.std.h"

#define tw_alloc(size) tw_mm_alloc(size, tw_mm_flag_none, tw_mm_std, tw_location)
#define tw_free(ptr) tw_mm_free(ptr, tw_mm_flag_none, tw_mm_std, tw_location)

#define tw_alloc_obj(obj) tw_mm_alloc_obj(obj, tw_mm_flag_none, tw_mm_std, tw_location)
#define tw_alloc_struct(type) tw_mm_alloc_struct(type, tw_mm_flag_none, tw_mm_std, tw_location)
#define tw_alloc_arr(obj, count) tw_mm_alloc_arr(obj, count, tw_mm_flag_none, tw_mm_std, tw_location)

#endif /* _TW_MM_H_ */
