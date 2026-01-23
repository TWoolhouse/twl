#ifndef _TW_BUF_H_
#define _TW_BUF_H_

#include "twdef.h"
#include "cf.h"
#include "mm.h"

typedef struct {
	uint8_t* data;
	size_t size;
	size_t capacity;
	tw_mm_allocator allocator;

#ifdef TW_BUF_CONF_NAME
	char* name;
#endif /* TW_BUF_CONF_NAME */
} tw_buf;

#define tw_buf_fmt_spec "tw_buf<%p>" _tw_buf_name_fmt_spec "[%zu/%zu][" tw_mm_allocator_fmt_spec "]"
#define tw_buf_fmt_args(buf) \
	buf, buf->size _tw_buf_name_fmt_args(buf), buf -> capacity, tw_mm_allocator_fmt_args(buf->allocator)

#ifdef TW_BUF_CONF_NAME
#define _tw_buf_name_fmt_spec "[%s]"
#define _tw_buf_name_fmt_args(buf) , buf->name
#else /* TW_BUF_CONF_NAME */
#define _tw_buf_name_fmt_spec ""
#define _tw_buf_name_fmt_args(buf)
#endif /* TW_BUF_CONF_NAME */

static tw_err tw_buf_init(size_t capacity, tw_mm_allocator allocator, char* name, const tw_loc loc, tw_buf* buf) {
	buf->data = tw_mm_alloc(capacity, tw_mm_flag_none, allocator, loc);
	tw_cf_return_with_err_if_null_log(tw_err_nomem, buf->data, tw_bark_lvl_err);
	buf->size = 0;
	buf->capacity = capacity;
	buf->allocator = allocator;

#ifdef TW_BUF_CONF_NAME
	buf->name = name;
#else /* TW_BUF_CONF_NAME */
	tw_unused(name);
#endif /* TW_BUF_CONF_NAME */

	return tw_err_ok;
}
static inline void tw_buf_fini(tw_buf* buf, const tw_loc loc) {
	tw_mm_free(buf->data, tw_mm_flag_none, buf->allocator, loc);
}

static tw_buf* tw_buf_new(size_t capacity, tw_mm_allocator allocator, char* name, const tw_loc loc) {
	tw_buf* buf = tw_mm_alloc_obj(buf, tw_mm_flag_none, allocator, loc);
	tw_cf_goto_if_null_log(exit_, buf, tw_bark_lvl_err, tw_err_nomem);
	tw_err err = tw_buf_init(capacity, allocator, name, loc, buf);
	tw_cf_goto_if_err_log(err_free_buf_, err, tw_bark_lvl_err);

	tw_cf_goto(exit_);

err_free_buf_:
	tw_mm_free(buf, tw_mm_flag_none, allocator, loc);
	buf = NULL;
exit_:
	return buf;
}

static inline void tw_buf_del(tw_buf* buf, const tw_loc loc) {
	tw_buf_fini(buf, loc);
	tw_mm_free(buf, tw_mm_flag_none, buf->allocator, loc);
}

static inline void* tw_buf_ptr(tw_buf* buf) {
	return buf->data;
}

static inline size_t tw_buf_size(tw_buf* buf) {
	return buf->size;
}

static tw_err __tw_buf_resize(tw_buf* buf, size_t new_capacity, const tw_loc loc) {
	void* new_data = tw_mm_alloc(new_capacity, tw_mm_flag_none, buf->allocator, loc);
	tw_cf_return_with_err_if_null_log_at_why(tw_err_nomem, new_data, tw_bark_lvl_err, loc,
											 tw_buf_fmt_spec " Unable to resize buffer", tw_buf_fmt_args(buf));
	memcpy(new_data, buf->data, buf->size);
	tw_mm_free(buf->data, tw_mm_flag_none, buf->allocator, loc);
	buf->data = new_data;
	buf->capacity = new_capacity;

	return tw_err_ok;
}

static inline tw_err _tw_buf_resize_grow(tw_buf* buf, size_t new_capacity, const tw_loc loc) {
	return __tw_buf_resize(buf, new_capacity, loc);
}
static inline tw_err _tw_buf_resize_shrink(tw_buf* buf, size_t new_capacity, const tw_loc loc) {
	return __tw_buf_resize(buf, new_capacity, loc);
}

static tw_err tw_buf_resize(tw_buf* buf, size_t new_capacity) {
	if (new_capacity > buf->capacity) {
		return _tw_buf_resize_grow(buf, new_capacity, tw_location);
	} else if (new_capacity < buf->capacity) {
		return _tw_buf_resize_shrink(buf, new_capacity, tw_location);
	}
	return tw_err_ok;
}

static inline void* tw_buf_at(tw_buf* buf, size_t offset) {
	tw_assert(offset < buf->size, "Buffer overflow");
	return buf->data + offset;
}
static inline size_t tw_buf_idx(tw_buf* buf, void* ptr) {
	tw_assert((ptr >= (void*) buf->data) && (ptr < (void*) (buf->data + buf->size)), "Pointer out of bounds");
	return tw_addr_dist(buf->data, ptr);
}

static void* tw_buf_push(tw_buf* buf, size_t size) {
	size_t required = buf->size + size;
	if (required > buf->capacity) {
		size_t new_cap = tw_max(required, buf->capacity * 2);
		tw_err err = _tw_buf_resize_grow(buf, new_cap, tw_location);
		tw_cf_return_with_if_err_log_why(NULL, err, tw_bark_lvl_err,
										 tw_buf_fmt_spec "Unable to grow buffer to %zu bytes", tw_buf_fmt_args(buf),
										 new_cap);
	}
	void* ptr = buf->data + buf->size;
	buf->size += size;
	return ptr;
}

static inline void* tw_buf_pop(tw_buf* buf, size_t size) {
	tw_assert(size <= buf->size, "Buffer underflow");
	buf->size -= size;
	return buf->data + buf->size;
}

static void* tw_buf_insert(tw_buf* buf, size_t offset, size_t size) {
	tw_assert(offset > buf->size, "Buffer overflow");
	/* TODO: 2 memcpy instead of 1 memcpy & 1 memmove */
	size_t required = buf->size + size;
	if (required > buf->capacity) {
		size_t new_cap = tw_max(required, buf->capacity * 2);
		tw_err err = _tw_buf_resize_grow(buf, new_cap, tw_location);
		tw_cf_return_with_if_err_log_why(NULL, err, tw_bark_lvl_err,
										 tw_buf_fmt_spec "Unable to grow buffer to %zu bytes", tw_buf_fmt_args(buf),
										 new_cap);
	}
	memmove(buf->data + offset + size, buf->data + offset, buf->size - offset);
	buf->size += size;
	return buf->data + offset;
}

static inline void tw_buf_remove(tw_buf* buf, size_t offset, size_t size) {
	tw_assert(offset + size < buf->size, "Buffer underflow");
	memmove(buf->data + offset, buf->data + offset + size, buf->size - offset - size);
	buf->size -= size;
}

static inline void tw_buf_remswap(tw_buf* buf, size_t offset, size_t size) {
	tw_assert(offset + size <= buf->size, "Buffer underflow");
	memmove(buf->data + offset, buf->data + buf->size - size, size);
	buf->size -= size;
}

static inline void tw_buf_clear(tw_buf* buf) {
	buf->size = 0;
}

#endif /* _TW_BUF_H_ */
