#ifndef _TW_HASHTABLE_CONF_H_
#define _TW_HASHTABLE_CONF_H_

#ifdef tw_autoconf_opts
// Store the name of the hashtable for debugging
// tw_autoconf: bool
#define TW_HASHTABLE_CONF_NAME 1
// Prevent the hashtable from being modified during iteration
// tw_autoconf: bool
#define TW_HASHTABLE_CONF_IT_SAFETY 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ========================= TW_HASHTABLE_CONF_NAME ========================= */
#ifdef TW_HASHTABLE_CONF_NAME
#define TW_HASHTABLE_CONF_NAME__user 1
#if TW_HASHTABLE_CONF_NAME == 0
#undef TW_HASHTABLE_CONF_NAME
// #define TW_HASHTABLE_CONF_NAME
#define TW_HASHTABLE_CONF_NAME__on 0
#else /* TW_HASHTABLE_CONF_NAME == 0 */
#undef TW_HASHTABLE_CONF_NAME
#define TW_HASHTABLE_CONF_NAME 1
#define TW_HASHTABLE_CONF_NAME__on 1
#endif /* TW_HASHTABLE_CONF_NAME == 0 */
#else /* TW_HASHTABLE_CONF_NAME */
// Store the name of the hashtable for debugging
#define TW_HASHTABLE_CONF_NAME 1
#define TW_HASHTABLE_CONF_NAME__on 1
#endif /* TW_HASHTABLE_CONF_NAME */
/* ========================= TW_HASHTABLE_CONF_NAME ========================= */

/* ====================== TW_HASHTABLE_CONF_IT_SAFETY ======================= */
#ifdef TW_HASHTABLE_CONF_IT_SAFETY
#define TW_HASHTABLE_CONF_IT_SAFETY__user 1
#if TW_HASHTABLE_CONF_IT_SAFETY == 0
#undef TW_HASHTABLE_CONF_IT_SAFETY
// #define TW_HASHTABLE_CONF_IT_SAFETY
#define TW_HASHTABLE_CONF_IT_SAFETY__on 0
#else /* TW_HASHTABLE_CONF_IT_SAFETY == 0 */
#undef TW_HASHTABLE_CONF_IT_SAFETY
#define TW_HASHTABLE_CONF_IT_SAFETY 1
#define TW_HASHTABLE_CONF_IT_SAFETY__on 1
#endif /* TW_HASHTABLE_CONF_IT_SAFETY == 0 */
#else /* TW_HASHTABLE_CONF_IT_SAFETY */
// Prevent the hashtable from being modified during iteration
#define TW_HASHTABLE_CONF_IT_SAFETY 1
#define TW_HASHTABLE_CONF_IT_SAFETY__on 1
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */
/* ====================== TW_HASHTABLE_CONF_IT_SAFETY ======================= */

#endif /* tw_autoconfig */

#endif /* _TW_HASHTABLE_CONF_H_ */
