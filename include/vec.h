#ifndef _TW_VEC_H_
#define _TW_VEC_H_

#include "twdef.h"
#include "cf.h"
#include "mm.h"
#include "buf.h"

typedef struct {
	tw_buf buf;
	size_t stride;
} tw_vec;

static inline tw_err tw_vec_init(size_t capacity, size_t stride, tw_mm_allocator allocator, char* name,
								 const tw_loc loc, tw_vec* vec) {
	tw_err err = tw_buf_init(capacity * stride, allocator, name, loc, &vec->buf);
	tw_cf_return_with_err_if_err(err);
	vec->stride = stride;

	return tw_err_ok;
}

static inline void tw_vec_fini(tw_vec* vec, const tw_loc loc) {
	tw_buf_fini(&vec->buf, loc);
}

static tw_vec* tw_vec_new(size_t capacity, size_t stride, tw_mm_allocator allocator, char* name, const tw_loc loc) {
	tw_vec* vec = tw_mm_alloc_obj(vec, tw_mm_flag_none, allocator, loc);
	tw_cf_goto_if_null_log(exit_, vec, tw_bark_lvl_err, tw_err_nomem);
	tw_err err = tw_vec_init(capacity, stride, allocator, name, loc, vec);
	tw_cf_goto_if_err_log(err_free_vec_, err, tw_bark_lvl_err);

	tw_cf_goto(exit_);

err_free_vec_:
	tw_mm_free(vec, tw_mm_flag_none, allocator, loc);
	vec = NULL;
exit_:
	return vec;
}

static inline void tw_vec_del(tw_vec* vec, const tw_loc loc) {
	tw_vec_fini(vec, loc);
	tw_mm_free(vec, tw_mm_flag_none, vec->buf.allocator, loc);
}

static inline void* tw_vec_ptr(tw_vec* vec) {
	return tw_buf_ptr(&vec->buf);
}
static inline size_t tw_vec_size(tw_vec* vec) {
	return tw_buf_size(&vec->buf) / vec->stride;
}
static inline size_t tw_vec_stride(tw_vec* vec) {
	return vec->stride;
}

static inline void* tw_vec_push(tw_vec* vec) {
	return tw_buf_push(&vec->buf, vec->stride);
}
static inline void* tw_vec_pop(tw_vec* vec) {
	return tw_buf_pop(&vec->buf, vec->stride);
}
static inline void* tw_vec_insert(tw_vec* vec, size_t index) {
	return tw_buf_insert(&vec->buf, index * vec->stride, vec->stride);
}
static inline void tw_vec_remove(tw_vec* vec, size_t index) {
	tw_buf_remove(&vec->buf, index * vec->stride, vec->stride);
}
static inline void tw_vec_remswap(tw_vec* vec, size_t index) {
	tw_buf_remswap(&vec->buf, index * vec->stride, vec->stride);
}
static inline void* tw_vec_at(tw_vec* vec, size_t index) {
	return tw_buf_at(&vec->buf, index * vec->stride);
}
static inline size_t tw_vec_idx(tw_vec* vec, void* ptr) {
	return tw_buf_idx(&vec->buf, ptr) / vec->stride;
}

static inline void tw_vec_clear(tw_vec* vec) {
	tw_buf_clear(&vec->buf);
}

#endif /* _TW_VEC_H_ */
