#ifndef _TW_THREAD_CONF_H_
#define _TW_THREAD_CONF_H_

#ifdef tw_autoconf_opts
// The backend to use for threads.
// tw_autoconf: enum
// tw_autoconf flag: req
// tw_autoconf variants: std=The standard library, pthread=The POSIX threads library
#define TW_THREAD_CONF_BACKEND std

#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ========================= TW_THREAD_CONF_BACKEND ========================= */
// The standard library
#define TW_THREAD_CONF_BACKEND_STD 0
// The POSIX threads library
#define TW_THREAD_CONF_BACKEND_PTHREAD 1
// Number of TW_THREAD_CONF_BACKEND_* variants
#define TW_THREAD_CONF_BACKEND__count 2

#ifdef TW_THREAD_CONF_BACKEND
#define TW_THREAD_CONF_BACKEND__user 1
#define TW_THREAD_CONF_BACKEND__on 1
#else /* TW_THREAD_CONF_BACKEND */
// The backend to use for threads.
#define TW_THREAD_CONF_BACKEND TW_THREAD_CONF_BACKEND_STD
#define TW_THREAD_CONF_BACKEND__on 1
#endif /* TW_THREAD_CONF_BACKEND */

#if (TW_THREAD_CONF_BACKEND < 0) || (TW_THREAD_CONF_BACKEND >= TW_THREAD_CONF_BACKEND__count)
#error TW_THREAD_CONF_BACKEND is not a valid TW_THREAD_CONF_BACKEND_* value
#endif /* TW_THREAD_CONF_BACKEND */
/* ========================= TW_THREAD_CONF_BACKEND ========================= */

#endif /* tw_autoconfig */

#endif /* _TW_THREAD_CONF_H_ */
