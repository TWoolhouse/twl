#ifndef _TW_CF_H_
#define _TW_CF_H_

#include "bark.h"

/* tw_cf_[goto|return]_[with]_[if_[null]]_[log_[at]_[why]]
 *        label,        var, val, cond, lvl, err, loc, fmt, ...
 */

#define _tw_cf_log_at(lvl, err, loc) tw_bark_lvl_at(loc, lvl, tw_err_fmt_spec, tw_err_fmt_args(err))
#define _tw_cf_log_at_why(lvl, err, loc, fmt, ...) \
	tw_bark_lvl_at(loc, lvl, tw_err_fmt_spec " " fmt, tw_err_fmt_args(err), ##__VA_ARGS__)

#include "cf.api.h"

#endif /* _TW_CF_H_ */
