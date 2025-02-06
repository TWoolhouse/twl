#ifndef _TW_ANGEL_CONF_H_
#define _TW_ANGEL_CONF_H_

#ifdef tw_autoconf_opts
// The component array passed in to `tw_angel_entity_new` & `tw_angel_entity_add`
// mutate the input array and therefore it cannot be used afterwards. This will zero
// the array after the call to prevent accidental reuse. This does NOT zero the
// components themselves.
// tw_autoconf: bool
#define TW_ANGEL_CONF_COMP_ZERO_INPUT 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ===================== TW_ANGEL_CONF_COMP_ZERO_INPUT ====================== */
#ifdef TW_ANGEL_CONF_COMP_ZERO_INPUT
#define TW_ANGEL_CONF_COMP_ZERO_INPUT__user 1
#if TW_ANGEL_CONF_COMP_ZERO_INPUT == 0
#undef TW_ANGEL_CONF_COMP_ZERO_INPUT
// #define TW_ANGEL_CONF_COMP_ZERO_INPUT
#define TW_ANGEL_CONF_COMP_ZERO_INPUT__on 0
#else /* TW_ANGEL_CONF_COMP_ZERO_INPUT == 0 */
#undef TW_ANGEL_CONF_COMP_ZERO_INPUT
#define TW_ANGEL_CONF_COMP_ZERO_INPUT 1
#define TW_ANGEL_CONF_COMP_ZERO_INPUT__on 1
#endif /* TW_ANGEL_CONF_COMP_ZERO_INPUT == 0 */
#else /* TW_ANGEL_CONF_COMP_ZERO_INPUT */
// The component array passed in to `tw_angel_entity_new` & `tw_angel_entity_add`
// mutate the input array and therefore it cannot be used afterwards. This will zero
// the array after the call to prevent accidental reuse. This does NOT zero the
// components themselves.
#define TW_ANGEL_CONF_COMP_ZERO_INPUT 1
#define TW_ANGEL_CONF_COMP_ZERO_INPUT__on 1
#endif /* TW_ANGEL_CONF_COMP_ZERO_INPUT */
/* ===================== TW_ANGEL_CONF_COMP_ZERO_INPUT ====================== */

#endif /* tw_autoconfig */

#endif /* _TW_ANGEL_CONF_H_ */
