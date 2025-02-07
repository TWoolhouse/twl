#ifndef _TW_IDLLIST_CONF_H_
#define _TW_IDLLIST_CONF_H_

#ifdef tw_autoconf_opts
// Embed a control block inside of every idllist node which is used to validate the state of the list
// before and after every operation.
// tw_autoconf: bool
#define TW_IDLLIST_CONF_CHECK 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ========================= TW_IDLLIST_CONF_CHECK ========================== */
#ifdef TW_IDLLIST_CONF_CHECK
#define TW_IDLLIST_CONF_CHECK__user 1
#if TW_IDLLIST_CONF_CHECK == 0
#undef TW_IDLLIST_CONF_CHECK
// #define TW_IDLLIST_CONF_CHECK
#define TW_IDLLIST_CONF_CHECK__on 0
#else /* TW_IDLLIST_CONF_CHECK == 0 */
#undef TW_IDLLIST_CONF_CHECK
#define TW_IDLLIST_CONF_CHECK 1
#define TW_IDLLIST_CONF_CHECK__on 1
#endif /* TW_IDLLIST_CONF_CHECK == 0 */
#else /* TW_IDLLIST_CONF_CHECK */
// Embed a control block inside of every idllist node which is used to validate the state of the list
// before and after every operation.
#define TW_IDLLIST_CONF_CHECK 1
#define TW_IDLLIST_CONF_CHECK__on 1
#endif /* TW_IDLLIST_CONF_CHECK */
/* ========================= TW_IDLLIST_CONF_CHECK ========================== */

#endif /* tw_autoconfig */

#endif /* _TW_IDLLIST_CONF_H_ */
