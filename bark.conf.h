#ifndef _TW_BARK_CONF_H_
#define _TW_BARK_CONF_H_

#ifdef tw_autoconf_opts
// tw_autoconf: bool
#define TW_BARK_CONF_LVL_FATAL 1
// tw_autoconf: bool
#define TW_BARK_CONF_LVL_ERR 1
// tw_autoconf: bool
#define TW_BARK_CONF_LVL_WARN 1
// tw_autoconf: bool
#define TW_BARK_CONF_LVL_INFO 1
// tw_autoconf: bool
#define TW_BARK_CONF_LVL_DBG 1
// Show the code of the assert in the log.
// tw_autoconf: bool
#define TW_BARK_CONF_ASSERT_CODE_SHOW 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ========================= TW_BARK_CONF_LVL_FATAL ========================= */
#ifdef TW_BARK_CONF_LVL_FATAL
#define TW_BARK_CONF_LVL_FATAL__user 1
#if TW_BARK_CONF_LVL_FATAL == 0
#undef TW_BARK_CONF_LVL_FATAL
// #define TW_BARK_CONF_LVL_FATAL
#define TW_BARK_CONF_LVL_FATAL__on 0
#else /* TW_BARK_CONF_LVL_FATAL == 0 */
#undef TW_BARK_CONF_LVL_FATAL
#define TW_BARK_CONF_LVL_FATAL 1
#define TW_BARK_CONF_LVL_FATAL__on 1
#endif /* TW_BARK_CONF_LVL_FATAL == 0 */
#else /* TW_BARK_CONF_LVL_FATAL */
#define TW_BARK_CONF_LVL_FATAL 1
#define TW_BARK_CONF_LVL_FATAL__on 1
#endif /* TW_BARK_CONF_LVL_FATAL */
/* ========================= TW_BARK_CONF_LVL_FATAL ========================= */

/* ========================== TW_BARK_CONF_LVL_ERR ========================== */
#ifdef TW_BARK_CONF_LVL_ERR
#define TW_BARK_CONF_LVL_ERR__user 1
#if TW_BARK_CONF_LVL_ERR == 0
#undef TW_BARK_CONF_LVL_ERR
// #define TW_BARK_CONF_LVL_ERR
#define TW_BARK_CONF_LVL_ERR__on 0
#else /* TW_BARK_CONF_LVL_ERR == 0 */
#undef TW_BARK_CONF_LVL_ERR
#define TW_BARK_CONF_LVL_ERR 1
#define TW_BARK_CONF_LVL_ERR__on 1
#endif /* TW_BARK_CONF_LVL_ERR == 0 */
#else /* TW_BARK_CONF_LVL_ERR */
#define TW_BARK_CONF_LVL_ERR 1
#define TW_BARK_CONF_LVL_ERR__on 1
#endif /* TW_BARK_CONF_LVL_ERR */
/* ========================== TW_BARK_CONF_LVL_ERR ========================== */

/* ========================= TW_BARK_CONF_LVL_WARN ========================== */
#ifdef TW_BARK_CONF_LVL_WARN
#define TW_BARK_CONF_LVL_WARN__user 1
#if TW_BARK_CONF_LVL_WARN == 0
#undef TW_BARK_CONF_LVL_WARN
// #define TW_BARK_CONF_LVL_WARN
#define TW_BARK_CONF_LVL_WARN__on 0
#else /* TW_BARK_CONF_LVL_WARN == 0 */
#undef TW_BARK_CONF_LVL_WARN
#define TW_BARK_CONF_LVL_WARN 1
#define TW_BARK_CONF_LVL_WARN__on 1
#endif /* TW_BARK_CONF_LVL_WARN == 0 */
#else /* TW_BARK_CONF_LVL_WARN */
#define TW_BARK_CONF_LVL_WARN 1
#define TW_BARK_CONF_LVL_WARN__on 1
#endif /* TW_BARK_CONF_LVL_WARN */
/* ========================= TW_BARK_CONF_LVL_WARN ========================== */

/* ========================= TW_BARK_CONF_LVL_INFO ========================== */
#ifdef TW_BARK_CONF_LVL_INFO
#define TW_BARK_CONF_LVL_INFO__user 1
#if TW_BARK_CONF_LVL_INFO == 0
#undef TW_BARK_CONF_LVL_INFO
// #define TW_BARK_CONF_LVL_INFO
#define TW_BARK_CONF_LVL_INFO__on 0
#else /* TW_BARK_CONF_LVL_INFO == 0 */
#undef TW_BARK_CONF_LVL_INFO
#define TW_BARK_CONF_LVL_INFO 1
#define TW_BARK_CONF_LVL_INFO__on 1
#endif /* TW_BARK_CONF_LVL_INFO == 0 */
#else /* TW_BARK_CONF_LVL_INFO */
#define TW_BARK_CONF_LVL_INFO 1
#define TW_BARK_CONF_LVL_INFO__on 1
#endif /* TW_BARK_CONF_LVL_INFO */
/* ========================= TW_BARK_CONF_LVL_INFO ========================== */

/* ========================== TW_BARK_CONF_LVL_DBG ========================== */
#ifdef TW_BARK_CONF_LVL_DBG
#define TW_BARK_CONF_LVL_DBG__user 1
#if TW_BARK_CONF_LVL_DBG == 0
#undef TW_BARK_CONF_LVL_DBG
// #define TW_BARK_CONF_LVL_DBG
#define TW_BARK_CONF_LVL_DBG__on 0
#else /* TW_BARK_CONF_LVL_DBG == 0 */
#undef TW_BARK_CONF_LVL_DBG
#define TW_BARK_CONF_LVL_DBG 1
#define TW_BARK_CONF_LVL_DBG__on 1
#endif /* TW_BARK_CONF_LVL_DBG == 0 */
#else /* TW_BARK_CONF_LVL_DBG */
#define TW_BARK_CONF_LVL_DBG 1
#define TW_BARK_CONF_LVL_DBG__on 1
#endif /* TW_BARK_CONF_LVL_DBG */
/* ========================== TW_BARK_CONF_LVL_DBG ========================== */

/* ===================== TW_BARK_CONF_ASSERT_CODE_SHOW ====================== */
#ifdef TW_BARK_CONF_ASSERT_CODE_SHOW
#define TW_BARK_CONF_ASSERT_CODE_SHOW__user 1
#if TW_BARK_CONF_ASSERT_CODE_SHOW == 0
#undef TW_BARK_CONF_ASSERT_CODE_SHOW
// #define TW_BARK_CONF_ASSERT_CODE_SHOW
#define TW_BARK_CONF_ASSERT_CODE_SHOW__on 0
#else /* TW_BARK_CONF_ASSERT_CODE_SHOW == 0 */
#undef TW_BARK_CONF_ASSERT_CODE_SHOW
#define TW_BARK_CONF_ASSERT_CODE_SHOW 1
#define TW_BARK_CONF_ASSERT_CODE_SHOW__on 1
#endif /* TW_BARK_CONF_ASSERT_CODE_SHOW == 0 */
#else /* TW_BARK_CONF_ASSERT_CODE_SHOW */
// Show the code of the assert in the log.
#define TW_BARK_CONF_ASSERT_CODE_SHOW 1
#define TW_BARK_CONF_ASSERT_CODE_SHOW__on 1
#endif /* TW_BARK_CONF_ASSERT_CODE_SHOW */
/* ===================== TW_BARK_CONF_ASSERT_CODE_SHOW ====================== */

#endif /* tw_autoconfig */

#endif /* _TW_BARK_CONF_H_ */
