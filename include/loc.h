#ifndef _TW_LOC_H_
#define _TW_LOC_H_

#include "twdef.h"
#include "loc.conf.h"
#include <string.h>

#if !defined(TW_LOC_CONF_FILE) && !defined(TW_LOC_CONF_LINE) && !defined(TW_LOC_CONF_FUNC)
#undef TW_LOC_ON
#else
#define TW_LOC_ON 1
#endif

typedef struct {
#ifdef TW_LOC_ON
	char* file;
	int line;
	char* func;
#else /* TW_LOC_ON */
	tw_dummy_member;
#endif /* TW_LOC_ON */
} tw_loc;

#ifdef TW_LOC_ON
#define tw_location ((tw_loc){ _tw_location_file _tw_location_line _tw_location_func })
#define tw_loc_null ((tw_loc){ _tw_loc_null_file _tw_loc_null_line _tw_loc_null_func })
#define tw_location_global { _tw_location_file _tw_location_line }
#define tw_loc_fmt_spec _tw_loc_fmt_spec
#define tw_loc_fmt_args(loc_) _tw_loc_fmt_args(loc_)
#define tw_loc_eq(loc1, loc2) _tw_loc_eq(loc1, loc2)

#ifdef TW_LOC_CONF_FILE
#define _tw_location_file .file = __FILE__,
#define _tw_loc_null_file .file = NULL,
#define _tw_loc_eq_file(loc1, loc2) \
	(loc1.file == loc2.file || (loc1.file && loc2.file && strcmp(loc1.file, loc2.file) == 0))
#else
#define _tw_location_file
#define _tw_loc_null_file
#endif

#ifdef TW_LOC_CONF_LINE
#define _tw_location_line .line = __LINE__,
#define _tw_loc_null_line .line = 0,
#define _tw_loc_eq_line(loc1, loc2) (loc1.line == loc2.line)
#else
#define _tw_location_line
#define _tw_loc_null_line
#endif

#ifdef TW_LOC_CONF_FUNC
#define _tw_location_func .func = __func__,
#define _tw_loc_null_func .func = NULL,
#define _tw_loc_eq_func(loc1, loc2) \
	(loc1.func == loc2.func || (loc1.func && loc2.func && strcmp(loc1.func, loc2.func) == 0))
#else
#define _tw_location_func
#define _tw_loc_null_func
#endif

#if defined(TW_LOC_CONF_FILE) && defined(TW_LOC_CONF_LINE) && defined(TW_LOC_CONF_FUNC)
#define _tw_loc_fmt_spec "[%s:%d] @%s()"
#define _tw_loc_fmt_args(loc_) loc_.file, loc_.line, loc_.func
#define _tw_loc_eq(loc1, loc2) (_tw_loc_eq_file(loc1, loc2) && _tw_loc_eq_line(loc1, loc2))
#elif defined(TW_LOC_CONF_FILE) && defined(TW_LOC_CONF_LINE)
#define _tw_loc_fmt_spec "[%s:%d]"
#define _tw_loc_fmt_args(loc_) loc_.file, loc_.line
#define _tw_loc_eq(loc1, loc2) (_tw_loc_eq_file(loc1, loc2) && _tw_loc_eq_line(loc1, loc2))
#elif defined(TW_LOC_CONF_FILE) && defined(TW_LOC_CONF_FUNC)
#define _tw_loc_fmt_spec "[%s] @%s()"
#define _tw_loc_fmt_args(loc_) loc_.file, loc_.func
#define _tw_loc_eq(loc1, loc2) (_tw_loc_eq_file(loc1, loc2) && _tw_loc_eq_func(loc1, loc2))
#elif defined(TW_LOC_CONF_LINE) && defined(TW_LOC_CONF_FUNC)
#define _tw_loc_fmt_spec "[:%d] @%s()"
#define _tw_loc_fmt_args(loc_) loc_.line, loc_.func
#define _tw_loc_eq(loc1, loc2) (_tw_loc_eq_line(loc1, loc2) && _tw_loc_eq_func(loc1, loc2))
#elif defined(TW_LOC_CONF_FILE)
#define _tw_loc_fmt_spec "[%s]"
#define _tw_loc_fmt_args(loc_) loc_.file
#define _tw_loc_eq(loc1, loc2) _tw_loc_eq_file(loc1, loc2)
#elif defined(TW_LOC_CONF_LINE)
#define _tw_loc_fmt_spec "[:%d]"
#define _tw_loc_fmt_args(loc_) loc_.line
#define _tw_loc_eq(loc1, loc2) _tw_loc_eq_line(loc1, loc2)
#elif defined(TW_LOC_CONF_FUNC)
#define _tw_loc_fmt_spec "@%s()"
#define _tw_loc_fmt_args(loc_) loc_.func
#define _tw_loc_eq(loc1, loc2) _tw_loc_eq_func(loc1, loc2)
#else
#error "Missing Case"
#endif

#else /* TW_LOC_ON */
#define tw_loc_null ((tw_loc){ 0 })
#define tw_location tw_loc_null
#define tw_loc_fmt_spec "%s"
#define tw_loc_fmt_args(loc_) ""
#define tw_loc_eq(loc1, loc2) (true)
#endif /* TW_LOC_ON */

#endif /* _TW_LOC_H_ */
