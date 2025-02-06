#ifndef _TW_LOC_CONF_H_
#define _TW_LOC_CONF_H_

#ifdef tw_autoconf_opts
// Add file information to every location object
// tw_autoconf: bool
#define TW_LOC_CONF_FILE 1
// Add line information to every location object
// tw_autoconf: bool
#define TW_LOC_CONF_LINE 1
// Add function information to every location object
// tw_autoconf: bool
#define TW_LOC_CONF_FUNC 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ============================ TW_LOC_CONF_FILE ============================ */
#ifdef TW_LOC_CONF_FILE
#define TW_LOC_CONF_FILE__user 1
#if TW_LOC_CONF_FILE == 0
#undef TW_LOC_CONF_FILE
// #define TW_LOC_CONF_FILE
#define TW_LOC_CONF_FILE__on 0
#else /* TW_LOC_CONF_FILE == 0 */
#undef TW_LOC_CONF_FILE
#define TW_LOC_CONF_FILE 1
#define TW_LOC_CONF_FILE__on 1
#endif /* TW_LOC_CONF_FILE == 0 */
#else /* TW_LOC_CONF_FILE */
// Add file information to every location object
#define TW_LOC_CONF_FILE 1
#define TW_LOC_CONF_FILE__on 1
#endif /* TW_LOC_CONF_FILE */
/* ============================ TW_LOC_CONF_FILE ============================ */

/* ============================ TW_LOC_CONF_LINE ============================ */
#ifdef TW_LOC_CONF_LINE
#define TW_LOC_CONF_LINE__user 1
#if TW_LOC_CONF_LINE == 0
#undef TW_LOC_CONF_LINE
// #define TW_LOC_CONF_LINE
#define TW_LOC_CONF_LINE__on 0
#else /* TW_LOC_CONF_LINE == 0 */
#undef TW_LOC_CONF_LINE
#define TW_LOC_CONF_LINE 1
#define TW_LOC_CONF_LINE__on 1
#endif /* TW_LOC_CONF_LINE == 0 */
#else /* TW_LOC_CONF_LINE */
// Add line information to every location object
#define TW_LOC_CONF_LINE 1
#define TW_LOC_CONF_LINE__on 1
#endif /* TW_LOC_CONF_LINE */
/* ============================ TW_LOC_CONF_LINE ============================ */

/* ============================ TW_LOC_CONF_FUNC ============================ */
#ifdef TW_LOC_CONF_FUNC
#define TW_LOC_CONF_FUNC__user 1
#if TW_LOC_CONF_FUNC == 0
#undef TW_LOC_CONF_FUNC
// #define TW_LOC_CONF_FUNC
#define TW_LOC_CONF_FUNC__on 0
#else /* TW_LOC_CONF_FUNC == 0 */
#undef TW_LOC_CONF_FUNC
#define TW_LOC_CONF_FUNC 1
#define TW_LOC_CONF_FUNC__on 1
#endif /* TW_LOC_CONF_FUNC == 0 */
#else /* TW_LOC_CONF_FUNC */
// Add function information to every location object
#define TW_LOC_CONF_FUNC 1
#define TW_LOC_CONF_FUNC__on 1
#endif /* TW_LOC_CONF_FUNC */
/* ============================ TW_LOC_CONF_FUNC ============================ */

#endif /* tw_autoconfig */

#endif /* _TW_LOC_CONF_H_ */
