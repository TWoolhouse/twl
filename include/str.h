#ifndef _TW_STR_H_
#define _TW_STR_H_

#include "twdef.h"
#include "buf.h"

typedef struct {
	char* ptr;
	size_t size;
} tw_str;

typedef struct {
	tw_buf buf;
} tw_strb;

static inline void tw_str_init_cstr(tw_str* str, char* cstr) {
	str->ptr = (char*) cstr;
	str->size = strlen(cstr);
}
static inline void tw_str_init_build(tw_str* str, tw_strb* sb) {
	str->ptr = (char*) sb->buf.data;
	str->size = sb->buf.size;
}

static inline tw_str tw_str_new_cstr(char* cstr) {
	tw_str str;
	tw_str_init_cstr(&str, cstr);
	return str;
}
#define tw_str_new_build(sb) tw_strb_str(sb)
static inline tw_str tw_strb_str(tw_strb* sb) {
	tw_str str;
	tw_str_init_build(&str, sb);
	return str;
}
static inline char* tw_strb_cstr(tw_strb* sb) {
	return (char*) sb->buf.data;
}

static inline tw_err tw_strb_init(size_t capcity, tw_mm_allocator allocator, char* name, const tw_loc loc,
								  tw_strb* strb) {
	return tw_buf_init(capcity, allocator, name, loc, &strb->buf);
}
static inline void tw_strb_fini(tw_strb* strb) {
	tw_buf_fini(&strb->buf, tw_location);
}

static tw_strb* tw_strb_new(size_t capcity, tw_mm_allocator allocator, char* name, const tw_loc loc) {
	tw_strb* strb = tw_mm_alloc_obj(strb, tw_mm_flag_none, allocator, loc);
	tw_cf_goto_if_null_log(exit_, strb, tw_bark_lvl_err, tw_err_nomem);
	tw_err err = tw_strb_init(capcity, allocator, name, loc, strb);
	tw_cf_goto_if_err_log(err_free_strb_, err, tw_bark_lvl_err);

	tw_cf_goto(exit_);

err_free_strb_:
	tw_mm_free(strb, tw_mm_flag_none, allocator, loc);
	strb = NULL;
exit_:
	return strb;
}

static inline void tw_strb_del(tw_strb* strb) {
	tw_strb_fini(strb);
	tw_mm_free(strb, tw_mm_flag_none, strb->buf.allocator, tw_location);
}

static inline void tw_strb_push_str(tw_strb* sb, const tw_str str) {
	memcpy(tw_buf_push(&sb->buf, str.size), str.ptr, str.size);
}
static inline void tw_strb_push_char(tw_strb* sb, char c) {
	*tw_cast(char*, tw_buf_push(&sb->buf, sizeof(char))) = c;
}
static inline void tw_strb_push_cstr(tw_strb* sb, const char* cstr) {
	tw_str str = tw_str_new_cstr((char*) cstr);
	tw_strb_push_str(sb, str);
}
static inline void tw_strb_merge(tw_strb* sb, tw_strb* other) {
	memcpy(tw_buf_push(&sb->buf, other->buf.size), other->buf.data, other->buf.size);
}

static inline void tw_strb_null(tw_strb* sb) {
	tw_strb_push_char(sb, '\0');
}

static inline char* tw_strb_cstr_s(tw_strb* sb) {
	if (tw_buf_at(&sb->buf, tw_buf_size(&sb->buf) - 1) != '\0') {
		tw_strb_null(sb);
	}
	return tw_strb_cstr(sb);
}

#endif /* _TW_STR_H_ */
