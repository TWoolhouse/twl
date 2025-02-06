#ifndef _TW_UT_ASSERT_H_
#define _TW_UT_ASSERT_H_

#include "twdef.h"
#include "err.h"
#include "loc.h"
#include "cf.h"

#define tw_ut_assert(cond) \
	tw_cf_return_with_err_if_log_why(tw_err_failed, !(cond), tw_bark_lvl_err, "assertion failed: %s", #cond)
#define tw_ut_assert_eq(actual_, expected_)                                                    \
	tw_cf_return_with_err_if_log_why(tw_err_failed, (actual_) != (expected_), tw_bark_lvl_err, \
									 "assertion failed: %s != %s", #actual_, #expected_)
#define tw_ut_assert_ne(actual_, expected_)                                                    \
	tw_cf_return_with_err_if_log_why(tw_err_failed, (actual_) == (expected_), tw_bark_lvl_err, \
									 "assertion failed: %s == %s", #actual_, #expected_)

#define tw_ut_assert_null(ptr)                                                                                     \
	tw_cf_return_with_err_if_null_log_why(tw_err_null, ptr, tw_bark_lvl_err, "assertion failed: %s == %p != NULL", \
										  #ptr, ptr)
#define tw_ut_assert_not_null(ptr) \
	tw_cf_return_with_err_if_null_log_why(tw_err_null, ptr, tw_bark_lvl_err, "assertion failed: %s == NULL", #ptr)

#define tw_ut_assert_err(actual_, expected_)                                                      \
	tw_cf_return_with_err_if_log_why(tw_err_failed, (actual_) != (expected_), tw_bark_lvl_err,    \
									 "assertion failed: " tw_err_fmt_spec " != " tw_err_fmt_spec, \
									 tw_err_fmt_args(actual_), tw_err_fmt_args(expected_))

#define tw_ut_assert_ok(actual_) tw_ut_assert_err(actual_, tw_err_ok)

#endif /* _TW_UT_ASSERT_H_ */
