#ifndef _TW_ERR_H_
#define _TW_ERR_H_

#define _TW_ERR_LIST_ \
	X(ok)             \
	X(os)             \
	X(null)           \
	X(dead)           \
	X(skip)           \
	X(failed)         \
	X(nomem)          \
	X(invalid)        \
	X(pending)        \
	X(overflow)       \
	X(underflow)      \
	X(not_found)      \
	X(in_use)         \
	X(unsupported)

typedef enum {
#define X(name) tw_err_##name,
	_TW_ERR_LIST_
#undef X
		tw_err_count,
	tw_ok = tw_err_ok,
} tw_err;

#define tw_err_fmt_spec "err<%d>(%s)"
#define tw_err_fmt_args(err) err, tw_err_str_name(err)

const char* tw_err_str_name(tw_err err);

#endif /* _TW_ERR_H_ */
