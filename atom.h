#ifndef _TW_ATOM_H_
#define _TW_ATOM_H_

#include "twdef.h"

#ifndef __INTELLISENSE__
#include <stdatomic.h>
#else /* __INTELLISENSE__ */
#define atomic_bool bool
#define atomic_char char
#define atomic_schar schar
#define atomic_uchar uchar
#define atomic_short short
#define atomic_ushort ushort
#define atomic_int int
#define atomic_uint uint
#define atomic_long long
#define atomic_ulong ulong
#define atomic_llong llong
#define atomic_ullong ullong
#define atomic_char16_t char16_t
#define atomic_char32_t char32_t
#define atomic_wchar_t wchar_t
#define atomic_int_least8_t int_least8_t
#define atomic_uint_least8_t uint_least8_t
#define atomic_int_least16_t int_least16_t
#define atomic_uint_least16_t uint_least16_t
#define atomic_int_least32_t int_least32_t
#define atomic_uint_least32_t uint_least32_t
#define atomic_int_least64_t int_least64_t
#define atomic_uint_least64_t uint_least64_t
#define atomic_int_fast8_t int_fast8_t
#define atomic_uint_fast8_t uint_fast8_t
#define atomic_int_fast16_t int_fast16_t
#define atomic_uint_fast16_t uint_fast16_t
#define atomic_int_fast32_t int_fast32_t
#define atomic_uint_fast32_t uint_fast32_t
#define atomic_int_fast64_t int_fast64_t
#define atomic_uint_fast64_t uint_fast64_t
#define atomic_intptr_t intptr_t
#define atomic_uintptr_t uintptr_t
#define atomic_size_t size_t
#define atomic_ptrdiff_t ptrdiff_t
#define atomic_intmax_t intmax_t
#define atomic_uintmax_t uintmax_t

static inline void atomic_init(void* atom, uintmax_t value) {
	tw_unused(atom);
	tw_unused(value);
}
static inline void atomic_store(void* atom, uintmax_t value) {
	tw_unused(atom);
	tw_unused(value);
}
#define atomic_load(atom) tw_cast_typeof(*(atom), _atomic_load(atom))
static inline uintmax_t _atomic_load(void* atom) {
	tw_unused(atom);
	return 0;
}
#define atomic_exchange(atom, value) tw_cast_typeof(*(atom), _atomic_exchange(atom, value))
static inline uintmax_t _atomic_exchange(void* atom, uintmax_t value) {
	tw_unused(atom);
	tw_unused(value);
	return 0;
}
static inline bool atomic_compare_exchange_strong(void* atom, uintmax_t* expected, uintmax_t desired) {
	tw_unused(atom);
	tw_unused(expected);
	tw_unused(desired);
	return false;
}
#define atomic_fetch_add(atom, value) tw_cast_typeof(*(atom), _atomic_fetch_add(atom, value))
static inline uintmax_t _atomic_fetch_add(void* atom, uintmax_t value) {
	tw_unused(atom);
	tw_unused(value);
	return 0;
}
#define atomic_fetch_sub(atom, value) tw_cast_typeof(*(atom), _atomic_fetch_sub(atom, value))
static inline uintmax_t _atomic_fetch_sub(void* atom, uintmax_t value) {
	tw_unused(atom);
	tw_unused(value);
	return 0;
}

#endif /* __INTELLISENSE__ */

#define tw_atomic_bool atomic_bool
#define tw_atomic_char atomic_char
#define tw_atomic_schar atomic_schar
#define tw_atomic_uchar atomic_uchar
#define tw_atomic_short atomic_short
#define tw_atomic_ushort atomic_ushort
#define tw_atomic_int atomic_int
#define tw_atomic_uint atomic_uint
#define tw_atomic_long atomic_long
#define tw_atomic_ulong atomic_ulong
#define tw_atomic_llong atomic_llong
#define tw_atomic_ullong atomic_ullong
#define tw_atomic_char16_t atomic_char16_t
#define tw_atomic_char32_t atomic_char32_t
#define tw_atomic_wchar_t atomic_wchar_t
#define tw_atomic_int_least8_t atomic_int_least8_t
#define tw_atomic_uint_least8_t atomic_uint_least8_t
#define tw_atomic_int_least16_t atomic_int_least16_t
#define tw_atomic_uint_least16_t atomic_uint_least16_t
#define tw_atomic_int_least32_t atomic_int_least32_t
#define tw_atomic_uint_least32_t atomic_uint_least32_t
#define tw_atomic_int_least64_t atomic_int_least64_t
#define tw_atomic_uint_least64_t atomic_uint_least64_t
#define tw_atomic_int_fast8_t atomic_int_fast8_t
#define tw_atomic_uint_fast8_t atomic_uint_fast8_t
#define tw_atomic_int_fast16_t atomic_int_fast16_t
#define tw_atomic_uint_fast16_t atomic_uint_fast16_t
#define tw_atomic_int_fast32_t atomic_int_fast32_t
#define tw_atomic_uint_fast32_t atomic_uint_fast32_t
#define tw_atomic_int_fast64_t atomic_int_fast64_t
#define tw_atomic_uint_fast64_t atomic_uint_fast64_t
#define tw_atomic_intptr_t atomic_intptr_t
#define tw_atomic_uintptr_t atomic_uintptr_t
#define tw_atomic_size_t atomic_size_t
#define tw_atomic_ptrdiff_t atomic_ptrdiff_t
#define tw_atomic_intmax_t atomic_intmax_t
#define tw_atomic_uintmax_t atomic_uintmax_t

/* Initialise the `atom` to a new `value`. */
#define tw_atomic_init(atom, value) atomic_init(atom, value)
/* Store `value` in the `atom`. */
#define tw_atomic_store(atom, value) atomic_store(atom, value)
/* Return the value of the `atom`. */
#define tw_atomic_load(atom) atomic_load(atom)
/* Store the `value` and return the old value from `atom`. */
#define tw_atomic_exchange(atom, value) atomic_exchange(atom, value)
/* Return if `old` == `*expected`, if true store `desired` else `*expected = old` */
#define tw_atomic_compare_exchange(atom, expected, desired) atomic_compare_exchange_strong(atom, expected, desired)
/* Add `value` to the `atom`. */
#define tw_atomic_add(atom, value) tw_unused(tw_atomic_fetch_add(atom, value))
/* Add `value` to the `atom` and return the new value. */
#define tw_atomic_fetch_add(atom, value) atomic_fetch_add(atom, value)
/* Subtract `value` from the `atom`. */
#define tw_atomic_sub(atom, value) tw_unused(tw_atomic_fetch_sub(atom, value))
/* Subtract `value` from the `atom` and return the new value. */
#define tw_atomic_fetch_sub(atom, value) atomic_fetch_sub(atom, value)

#endif /* _TW_ATOM_H_ */
