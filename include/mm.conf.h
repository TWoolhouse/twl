#ifndef _TW_MM_CONF_H_
#define _TW_MM_CONF_H_

#ifdef tw_autoconf_opts
// Size of the guard in bytes
// tw_autoconf: value
#define TW_MM_CONF_GUARD_SIZE 8
// Enable the guard bytes flag
// Provides protection against buffer overflows
// tw_autoconf: bool
// tw_autoconf depends: TW_MM_CONF_GUARD_SIZE
#define TW_MM_CONF_GUARD 0
// Flag all allocations with guard bytes
// tw_autoconf: bool
// tw_autoconf depends: TW_MM_CONF_GUARD
#define TW_MM_CONF_GUARD_ALL 0
// Assert that downcasts from allocators are type safe.
// tw_autoconf: bool
#define TW_MM_CONF_ASSERT_DOWNCAST 1
// The value to posion memory with on tw_mm_flag_posion
// tw_autoconf: value
#define TW_MM_CONF_POSION_VALUE 0x5A
// Enable location tracking allocations to debug memory leaks
// tw_autoconf: bool
#define TW_MM_CONF_TRACK 1
// Enable location tracking for allocations indiscriminately
// tw_autoconf: bool
// tw_autoconf depends: TW_MM_CONF_TRACK
#define TW_MM_CONF_TRACK_ALL 1
// Track the total number of active allocations from individual allocators
// tw_autoconf: bool
#define TW_MM_CONF_BOOKEND 1
// Assert bookend is zero for arena allocators
// Requireing the allocator to be empty before deletion can be counter productive for arena allocators
// tw_autoconf: bool
// tw_autoconf depends: TW_MM_CONF_BOOKEND
#define TW_MM_CONF_ARENA_BOOKEND 1

#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ========================= TW_MM_CONF_GUARD_SIZE ========================== */
#ifdef TW_MM_CONF_GUARD_SIZE
#define TW_MM_CONF_GUARD_SIZE__user 1
#define TW_MM_CONF_GUARD_SIZE__on 1
#else /* TW_MM_CONF_GUARD_SIZE */
// Size of the guard in bytes
#define TW_MM_CONF_GUARD_SIZE 8
#define TW_MM_CONF_GUARD_SIZE__on 1
#endif /* TW_MM_CONF_GUARD_SIZE */
/* ========================= TW_MM_CONF_GUARD_SIZE ========================== */

/* ============================ TW_MM_CONF_GUARD ============================ */
#ifdef TW_MM_CONF_GUARD
#define TW_MM_CONF_GUARD__user 1
#if TW_MM_CONF_GUARD == 0
#undef TW_MM_CONF_GUARD
// #define TW_MM_CONF_GUARD
#define TW_MM_CONF_GUARD__on 0
#else /* TW_MM_CONF_GUARD == 0 */
#undef TW_MM_CONF_GUARD
// Enable the guard bytes flag
// Provides protection against buffer overflows
#define TW_MM_CONF_GUARD 1
#define TW_MM_CONF_GUARD__on 1
#endif /* TW_MM_CONF_GUARD == 0 */
#else /* TW_MM_CONF_GUARD */
// #define TW_MM_CONF_GUARD
#define TW_MM_CONF_GUARD__on 0
#endif /* TW_MM_CONF_GUARD */

// Dependencies
#if TW_MM_CONF_GUARD__on == 1
#if (TW_MM_CONF_GUARD_SIZE__on != 1) && defined(TW_MM_CONF_GUARD_SIZE__user)
#error TW_MM_CONF_GUARD depends on TW_MM_CONF_GUARD_SIZE!
#endif /* (TW_MM_CONF_GUARD_SIZE__on != 1) && defined(TW_MM_CONF_GUARD_SIZE__user) */
#endif /* TW_MM_CONF_GUARD__on == 1 */
/* ============================ TW_MM_CONF_GUARD ============================ */

/* ========================== TW_MM_CONF_GUARD_ALL ========================== */
#ifdef TW_MM_CONF_GUARD_ALL
#define TW_MM_CONF_GUARD_ALL__user 1
#if TW_MM_CONF_GUARD_ALL == 0
#undef TW_MM_CONF_GUARD_ALL
// #define TW_MM_CONF_GUARD_ALL
#define TW_MM_CONF_GUARD_ALL__on 0
#else /* TW_MM_CONF_GUARD_ALL == 0 */
#undef TW_MM_CONF_GUARD_ALL
// Flag all allocations with guard bytes
#define TW_MM_CONF_GUARD_ALL 1
#define TW_MM_CONF_GUARD_ALL__on 1
#endif /* TW_MM_CONF_GUARD_ALL == 0 */
#else /* TW_MM_CONF_GUARD_ALL */
// #define TW_MM_CONF_GUARD_ALL
#define TW_MM_CONF_GUARD_ALL__on 0
#endif /* TW_MM_CONF_GUARD_ALL */

// Dependencies
#if TW_MM_CONF_GUARD_ALL__on == 1
#if (TW_MM_CONF_GUARD__on != 1) && defined(TW_MM_CONF_GUARD__user)
#error TW_MM_CONF_GUARD_ALL depends on TW_MM_CONF_GUARD!
#endif /* (TW_MM_CONF_GUARD__on != 1) && defined(TW_MM_CONF_GUARD__user) */
#endif /* TW_MM_CONF_GUARD_ALL__on == 1 */
/* ========================== TW_MM_CONF_GUARD_ALL ========================== */

/* ======================= TW_MM_CONF_ASSERT_DOWNCAST ======================= */
#ifdef TW_MM_CONF_ASSERT_DOWNCAST
#define TW_MM_CONF_ASSERT_DOWNCAST__user 1
#if TW_MM_CONF_ASSERT_DOWNCAST == 0
#undef TW_MM_CONF_ASSERT_DOWNCAST
// #define TW_MM_CONF_ASSERT_DOWNCAST
#define TW_MM_CONF_ASSERT_DOWNCAST__on 0
#else /* TW_MM_CONF_ASSERT_DOWNCAST == 0 */
#undef TW_MM_CONF_ASSERT_DOWNCAST
#define TW_MM_CONF_ASSERT_DOWNCAST 1
#define TW_MM_CONF_ASSERT_DOWNCAST__on 1
#endif /* TW_MM_CONF_ASSERT_DOWNCAST == 0 */
#else /* TW_MM_CONF_ASSERT_DOWNCAST */
// Assert that downcasts from allocators are type safe.
#define TW_MM_CONF_ASSERT_DOWNCAST 1
#define TW_MM_CONF_ASSERT_DOWNCAST__on 1
#endif /* TW_MM_CONF_ASSERT_DOWNCAST */
/* ======================= TW_MM_CONF_ASSERT_DOWNCAST ======================= */

/* ======================== TW_MM_CONF_POSION_VALUE ========================= */
#ifdef TW_MM_CONF_POSION_VALUE
#define TW_MM_CONF_POSION_VALUE__user 1
#define TW_MM_CONF_POSION_VALUE__on 1
#else /* TW_MM_CONF_POSION_VALUE */
// The value to posion memory with on tw_mm_flag_posion
#define TW_MM_CONF_POSION_VALUE 0x5A
#define TW_MM_CONF_POSION_VALUE__on 1
#endif /* TW_MM_CONF_POSION_VALUE */
/* ======================== TW_MM_CONF_POSION_VALUE ========================= */

/* ============================ TW_MM_CONF_TRACK ============================ */
#ifdef TW_MM_CONF_TRACK
#define TW_MM_CONF_TRACK__user 1
#if TW_MM_CONF_TRACK == 0
#undef TW_MM_CONF_TRACK
// #define TW_MM_CONF_TRACK
#define TW_MM_CONF_TRACK__on 0
#else /* TW_MM_CONF_TRACK == 0 */
#undef TW_MM_CONF_TRACK
#define TW_MM_CONF_TRACK 1
#define TW_MM_CONF_TRACK__on 1
#endif /* TW_MM_CONF_TRACK == 0 */
#else /* TW_MM_CONF_TRACK */
// Enable location tracking allocations to debug memory leaks
#define TW_MM_CONF_TRACK 1
#define TW_MM_CONF_TRACK__on 1
#endif /* TW_MM_CONF_TRACK */
/* ============================ TW_MM_CONF_TRACK ============================ */

/* ========================== TW_MM_CONF_TRACK_ALL ========================== */
#ifdef TW_MM_CONF_TRACK_ALL
#define TW_MM_CONF_TRACK_ALL__user 1
#if TW_MM_CONF_TRACK_ALL == 0
#undef TW_MM_CONF_TRACK_ALL
// #define TW_MM_CONF_TRACK_ALL
#define TW_MM_CONF_TRACK_ALL__on 0
#else /* TW_MM_CONF_TRACK_ALL == 0 */
#undef TW_MM_CONF_TRACK_ALL
#define TW_MM_CONF_TRACK_ALL 1
#define TW_MM_CONF_TRACK_ALL__on 1
#endif /* TW_MM_CONF_TRACK_ALL == 0 */
#else /* TW_MM_CONF_TRACK_ALL */
// Enable location tracking for allocations indiscriminately
#define TW_MM_CONF_TRACK_ALL 1
#define TW_MM_CONF_TRACK_ALL__on 1
#endif /* TW_MM_CONF_TRACK_ALL */

// Dependencies
#if TW_MM_CONF_TRACK_ALL__on == 1
#if (TW_MM_CONF_TRACK__on != 1) && defined(TW_MM_CONF_TRACK__user)
#error TW_MM_CONF_TRACK_ALL depends on TW_MM_CONF_TRACK!
#endif /* (TW_MM_CONF_TRACK__on != 1) && defined(TW_MM_CONF_TRACK__user) */
#endif /* TW_MM_CONF_TRACK_ALL__on == 1 */
/* ========================== TW_MM_CONF_TRACK_ALL ========================== */

/* =========================== TW_MM_CONF_BOOKEND =========================== */
#ifdef TW_MM_CONF_BOOKEND
#define TW_MM_CONF_BOOKEND__user 1
#if TW_MM_CONF_BOOKEND == 0
#undef TW_MM_CONF_BOOKEND
// #define TW_MM_CONF_BOOKEND
#define TW_MM_CONF_BOOKEND__on 0
#else /* TW_MM_CONF_BOOKEND == 0 */
#undef TW_MM_CONF_BOOKEND
#define TW_MM_CONF_BOOKEND 1
#define TW_MM_CONF_BOOKEND__on 1
#endif /* TW_MM_CONF_BOOKEND == 0 */
#else /* TW_MM_CONF_BOOKEND */
// Track the total number of active allocations from individual allocators
#define TW_MM_CONF_BOOKEND 1
#define TW_MM_CONF_BOOKEND__on 1
#endif /* TW_MM_CONF_BOOKEND */
/* =========================== TW_MM_CONF_BOOKEND =========================== */

/* ======================== TW_MM_CONF_ARENA_BOOKEND ======================== */
#ifdef TW_MM_CONF_ARENA_BOOKEND
#define TW_MM_CONF_ARENA_BOOKEND__user 1
#if TW_MM_CONF_ARENA_BOOKEND == 0
#undef TW_MM_CONF_ARENA_BOOKEND
// #define TW_MM_CONF_ARENA_BOOKEND
#define TW_MM_CONF_ARENA_BOOKEND__on 0
#else /* TW_MM_CONF_ARENA_BOOKEND == 0 */
#undef TW_MM_CONF_ARENA_BOOKEND
#define TW_MM_CONF_ARENA_BOOKEND 1
#define TW_MM_CONF_ARENA_BOOKEND__on 1
#endif /* TW_MM_CONF_ARENA_BOOKEND == 0 */
#else /* TW_MM_CONF_ARENA_BOOKEND */
// Assert bookend is zero for arena allocators
// Requireing the allocator to be empty before deletion can be counter productive for arena allocators
#define TW_MM_CONF_ARENA_BOOKEND 1
#define TW_MM_CONF_ARENA_BOOKEND__on 1
#endif /* TW_MM_CONF_ARENA_BOOKEND */

// Dependencies
#if TW_MM_CONF_ARENA_BOOKEND__on == 1
#if (TW_MM_CONF_BOOKEND__on != 1) && defined(TW_MM_CONF_BOOKEND__user)
#error TW_MM_CONF_ARENA_BOOKEND depends on TW_MM_CONF_BOOKEND!
#endif /* (TW_MM_CONF_BOOKEND__on != 1) && defined(TW_MM_CONF_BOOKEND__user) */
#endif /* TW_MM_CONF_ARENA_BOOKEND__on == 1 */
/* ======================== TW_MM_CONF_ARENA_BOOKEND ======================== */

#endif /* tw_autoconfig */

#endif /* _TW_MM_CONF_H_ */
