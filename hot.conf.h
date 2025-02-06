#ifndef _TW_HOT_CONF_H_
#define _TW_HOT_CONF_H_

#ifdef tw_autoconf_opts
// Store the name of the library to aid in debugging.
// tw_autoconf: bool
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ===================== TW_HOT_CONF_DEBUG_LIBRARY_NAME ===================== */
#ifdef TW_HOT_CONF_DEBUG_LIBRARY_NAME
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME__user 1
#if TW_HOT_CONF_DEBUG_LIBRARY_NAME == 0
#undef TW_HOT_CONF_DEBUG_LIBRARY_NAME
// #define TW_HOT_CONF_DEBUG_LIBRARY_NAME
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME__on 0
#else /* TW_HOT_CONF_DEBUG_LIBRARY_NAME == 0 */
#undef TW_HOT_CONF_DEBUG_LIBRARY_NAME
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME 1
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME__on 1
#endif /* TW_HOT_CONF_DEBUG_LIBRARY_NAME == 0 */
#else /* TW_HOT_CONF_DEBUG_LIBRARY_NAME */
// Store the name of the library to aid in debugging.
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME 1
#define TW_HOT_CONF_DEBUG_LIBRARY_NAME__on 1
#endif /* TW_HOT_CONF_DEBUG_LIBRARY_NAME */
/* ===================== TW_HOT_CONF_DEBUG_LIBRARY_NAME ===================== */

#endif /* tw_autoconfig */

#endif /* _TW_HOT_CONF_H_ */
