#ifndef _BARK_H_
#define _BARK_H_

#include "bark.conf.h"
#include "twdef.h"
#include "loc.h"

typedef enum {
	tw_bark_lvl_fatal = 0,
	tw_bark_lvl_err = 1,
	tw_bark_lvl_warn = 2,
	tw_bark_lvl_info = 3,
	tw_bark_lvl_dbg = 4,
} tw_bark_lvl;

#ifdef _MSC_VER
#define _tw_assert_trigger(cond, fmt, ...) __debugbreak()
#else
#include <signal.h>
#define _tw_assert_trigger(cond, fmt, ...) raise(SIGTRAP)
#endif

#ifdef TW_BARK_CONF_ASSERT_CODE_SHOW
#define _tw_assert_code(cond) tw_quote(cond)
#else
#define _tw_assert_code(cond) "failed"
#endif

#define tw_assert(cond, fmt, ...) tw_assert_at(tw_location, cond, fmt, ##__VA_ARGS__)
#define tw_assert_at(loc, cond, fmt, ...)                                                   \
	tw_expr({                                                                               \
		bool _condition = cond;                                                             \
		if (tw_unlikely(!_condition)) {                                                     \
			tw_bark_fatal_at(loc, "ASSERT(%s) " fmt, _tw_assert_code(cond), ##__VA_ARGS__); \
			_flushall(); /* TODO: Move this? */                                             \
			_tw_assert_trigger(_condition, fmt, ##__VA_ARGS__);                             \
		}                                                                                   \
	})
#define tw_bark_fatal(fmt, ...) tw_bark_fatal_at(tw_location, fmt, ##__VA_ARGS__)
#ifdef TW_BARK_CONF_LVL_FATAL
#define tw_bark_fatal_at(loc, fmt, ...) tw_bark_lvl_at(loc, tw_bark_lvl_fatal, fmt, ##__VA_ARGS__)
#else
#define tw_bark_fatal_at(locc, fmt, ...) tw_unused(fmt)
#endif /* TW_BARK_CONF_LVL_FATAL */

#define tw_bark_err(fmt, ...) tw_bark_err_at(tw_location, fmt, ##__VA_ARGS__)
#ifdef TW_BARK_CONF_LVL_ERR
#define tw_bark_err_at(loc, fmt, ...) tw_bark_lvl_at(loc, tw_bark_lvl_err, fmt, ##__VA_ARGS__)
#else
#define tw_bark_err_at(locc, fmt, ...) tw_unused(fmt)
#endif /* TW_BARK_CONF_LVL_ERR */

#define tw_bark_warn(fmt, ...) tw_bark_warn_at(tw_location, fmt, ##__VA_ARGS__)
#ifdef TW_BARK_CONF_LVL_WARN
#define tw_bark_warn_at(loc, fmt, ...) tw_bark_lvl_at(loc, tw_bark_lvl_warn, fmt, ##__VA_ARGS__)
#else
#define tw_bark_warn_at(locc, fmt, ...) tw_unused(fmt)
#endif /* TW_BARK_CONF_LVL_WARN */

#define tw_bark_info(fmt, ...) tw_bark_info_at(tw_location, fmt, ##__VA_ARGS__)
#ifdef TW_BARK_CONF_LVL_INFO
#define tw_bark_info_at(loc, fmt, ...) tw_bark_lvl_at(loc, tw_bark_lvl_info, fmt, ##__VA_ARGS__)
#else
#define tw_bark_info_at(locc, fmt, ...) tw_unused(fmt)
#endif /* TW_BARK_CONF_LVL_INFO */

#define tw_bark_dbg(fmt, ...) tw_bark_dbg_at(tw_location, fmt, ##__VA_ARGS__)
#ifdef TW_BARK_CONF_LVL_DBG
#define tw_bark_dbg_at(loc, fmt, ...) tw_bark_lvl_at(loc, tw_bark_lvl_dbg, fmt, ##__VA_ARGS__)
#else
#define tw_bark_dbg_at(locc, fmt, ...) tw_unused(fmt)
#endif /* TW_BARK_CONF_LVL_DBG */

#define tw_bark_lvl_at(loc, lvl, fmt, ...) _tw_bark_lvl_at(tw_location, loc, lvl, fmt, ##__VA_ARGS__)
void _tw_bark_lvl_at(const tw_loc loc, const tw_loc locc, tw_bark_lvl lvl, const char* fmt, ...);

const char* tw_bark_lvl_str(tw_bark_lvl lvl);

#endif /* _BARK_H_ */
