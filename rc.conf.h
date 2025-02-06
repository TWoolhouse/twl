#ifndef _TW_RC_CONF_H_
#define _TW_RC_CONF_H_

#ifdef tw_autoconf_opts
// Label every RC with a name
// The max length of the name
// tw_autoconf: value
// tw_autoconf flag: nullable
#define TW_RC_CONF_NAME 16
// Check for death on every RC operation.
// tw_autoconf: bool
#define TW_RC_CONF_ASSERT_DEATH 1
// Check for overflow on every RC operation.
// tw_autoconf: bool
#define TW_RC_CONF_ASSERT_OVERFLOW 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ============================ TW_RC_CONF_NAME ============================= */
#ifdef TW_RC_CONF_NAME
#define TW_RC_CONF_NAME__user 1
#if TW_RC_CONF_NAME == 0
#undef TW_RC_CONF_NAME
// #define TW_RC_CONF_NAME
#define TW_RC_CONF_NAME__on 0
#else /* TW_RC_CONF_NAME == 0 */
#define TW_RC_CONF_NAME__on 1
#endif /* TW_RC_CONF_NAME == 0 */
#else /* TW_RC_CONF_NAME */
// Label every RC with a name
// The max length of the name
#define TW_RC_CONF_NAME 16
#define TW_RC_CONF_NAME__on 1
#endif /* TW_RC_CONF_NAME */
/* ============================ TW_RC_CONF_NAME ============================= */

/* ======================== TW_RC_CONF_ASSERT_DEATH ========================= */
#ifdef TW_RC_CONF_ASSERT_DEATH
#define TW_RC_CONF_ASSERT_DEATH__user 1
#if TW_RC_CONF_ASSERT_DEATH == 0
#undef TW_RC_CONF_ASSERT_DEATH
// #define TW_RC_CONF_ASSERT_DEATH
#define TW_RC_CONF_ASSERT_DEATH__on 0
#else /* TW_RC_CONF_ASSERT_DEATH == 0 */
#undef TW_RC_CONF_ASSERT_DEATH
#define TW_RC_CONF_ASSERT_DEATH 1
#define TW_RC_CONF_ASSERT_DEATH__on 1
#endif /* TW_RC_CONF_ASSERT_DEATH == 0 */
#else /* TW_RC_CONF_ASSERT_DEATH */
// Check for death on every RC operation.
#define TW_RC_CONF_ASSERT_DEATH 1
#define TW_RC_CONF_ASSERT_DEATH__on 1
#endif /* TW_RC_CONF_ASSERT_DEATH */
/* ======================== TW_RC_CONF_ASSERT_DEATH ========================= */

/* ======================= TW_RC_CONF_ASSERT_OVERFLOW ======================= */
#ifdef TW_RC_CONF_ASSERT_OVERFLOW
#define TW_RC_CONF_ASSERT_OVERFLOW__user 1
#if TW_RC_CONF_ASSERT_OVERFLOW == 0
#undef TW_RC_CONF_ASSERT_OVERFLOW
// #define TW_RC_CONF_ASSERT_OVERFLOW
#define TW_RC_CONF_ASSERT_OVERFLOW__on 0
#else /* TW_RC_CONF_ASSERT_OVERFLOW == 0 */
#undef TW_RC_CONF_ASSERT_OVERFLOW
#define TW_RC_CONF_ASSERT_OVERFLOW 1
#define TW_RC_CONF_ASSERT_OVERFLOW__on 1
#endif /* TW_RC_CONF_ASSERT_OVERFLOW == 0 */
#else /* TW_RC_CONF_ASSERT_OVERFLOW */
// Check for overflow on every RC operation.
#define TW_RC_CONF_ASSERT_OVERFLOW 1
#define TW_RC_CONF_ASSERT_OVERFLOW__on 1
#endif /* TW_RC_CONF_ASSERT_OVERFLOW */
/* ======================= TW_RC_CONF_ASSERT_OVERFLOW ======================= */

#endif /* tw_autoconfig */

#endif /* _TW_RC_CONF_H_ */
