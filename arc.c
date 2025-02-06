#include "arc.h"
#include "bark.h"

/* === API - INTERNAL =========================================================================== */

tw_rc_count _tw_arc_get(const tw_arc* const arc);
void _tw_arc_set(tw_arc* arc, const tw_rc_count value);
bool _tw_arc_set_if(tw_arc* arc, tw_rc_count when, const tw_rc_count to);
tw_rc_count __tw_arc_inc(tw_arc* arc);
tw_rc_count __tw_arc_dec(tw_arc* arc);
tw_rc_try _tw_arc_try_inc(tw_arc* arc);
tw_rc_try _tw_arc_try_dec(tw_arc* arc);

/* === IMPL - INTERNAL ========================================================================== */

#define _tw_arc_assert(loc, arc, cond, fmt, ...) \
	tw_assert_at(loc, cond, tw_arc_fmt_spec " " fmt, tw_arc_fmt_args(arc), ##__VA_ARGS__)

#define _tw_rc_try(_err, _count) ((tw_rc_try){ .err = _err, .count = _count })

tw_rc_count _tw_arc_get(const tw_arc* const arc) {
	return atomic_load(&arc->references);
}
void _tw_arc_set(tw_arc* arc, const tw_rc_count value) {
	atomic_store(&arc->references, value);
}
bool _tw_arc_set_if(tw_arc* arc, tw_rc_count when, const tw_rc_count to) {
	return atomic_compare_exchange_strong(&arc->references, &when, to);
}

tw_rc_count __tw_arc_inc(tw_arc* arc) {
	return atomic_fetch_add(&arc->references, 1);
}
tw_rc_count __tw_arc_dec(tw_arc* arc) {
	return atomic_fetch_sub(&arc->references, 1);
}
tw_rc_try _tw_arc_try_inc(tw_arc* arc) {
	tw_rc_count count = _tw_arc_get(arc);
	do {
		if (count == TW_RC_COUNT_DEAD) {
			return _tw_rc_try(tw_rc_err_dead, TW_RC_COUNT_DEAD);
		}
		if (count == TW_RC_COUNT_MAX) {
			return _tw_rc_try(tw_rc_err_overflow, TW_RC_COUNT_MAX);
		}
	} while (!atomic_compare_exchange_strong(&arc->references, &count, count + 1));
	return _tw_rc_try(tw_rc_err_ok, count + 1);
}
tw_rc_try _tw_arc_try_dec(tw_arc* arc) {
	tw_rc_count count = _tw_arc_get(arc);
	do {
		if (count == TW_RC_COUNT_DEAD) {
			return _tw_rc_try(tw_rc_err_dead, TW_RC_COUNT_DEAD);
		}
		if (count == 0) {
			return _tw_rc_try(tw_rc_err_underflow, 0);
		}
	} while (!atomic_compare_exchange_strong(&arc->references, &count, count - 1));
	return _tw_rc_try(tw_rc_err_ok, count - 1);
}

/* === IMPL - VALIDATION ======================================================================== */

#ifdef TW_RC_CONF_ASSERT_DEATH
#define _tw_arc_check_alive(arc, loc) _tw_arc_assert(loc, arc, !tw_arc_dead(arc), "is dead")
#define _tw_arc_check_not_alive(arc, loc) _tw_arc_assert(loc, arc, tw_arc_dead(arc), "is alive")
#else
#define _tw_arc_check_alive(arc, loc)
#define _tw_arc_check_not_alive(arc, loc)
#endif

#ifdef TW_RC_CONF_ASSERT_OVERFLOW
#define _tw_arc_check_overflow(arc, loc) \
	_tw_arc_assert(loc, arc, _tw_arc_get(arc) != TW_RC_COUNT_MAX, "is about to overflow")
#define _tw_arc_check_underflow(arc, loc) _tw_arc_assert(loc, arc, _tw_arc_get(arc) != 0, "is about to underflow")
#else
#define _tw_arc_check_overflow(arc, loc)
#define _tw_arc_check_underflow(arc, loc)
#endif

#define _tw_arc_check_set_valid(arc, count, loc) \
	_tw_arc_assert(loc, arc, count != TW_RC_COUNT_DEAD, "setting invalid count: %u", count)

/* === IMPL - EXTERNAL ========================================================================== */

tw_arc tw_arc_new(const char* const name) {
	tw_unused(name);
	return (tw_arc){
		.references = 0,
#ifdef TW_RC_CONF_NAME
		.name = name,
#endif
	};
}
void tw_arc_init(tw_arc* arc, const char* const name) {
	*arc = tw_arc_new(name);
}

tw_rc_count tw_arc_get(const tw_arc* const arc) {
	_tw_arc_check_alive(arc, tw_location);
	return _tw_arc_get(arc);
}
void tw_arc_set(tw_arc* arc, const tw_rc_count value) {
	_tw_arc_check_alive(arc, tw_location);
	_tw_arc_check_set_valid(arc, value, tw_location);
	_tw_arc_set(arc, value);
}

tw_rc_count _tw_arc_inc(tw_arc* arc, const tw_loc loc) {
	_tw_arc_check_alive(arc, loc);
	_tw_arc_check_overflow(arc, loc);
	return __tw_arc_inc(arc);
}
tw_rc_count _tw_arc_dec(tw_arc* arc, const tw_loc loc) {
	_tw_arc_check_alive(arc, loc);
	_tw_arc_check_underflow(arc, loc);
	return __tw_arc_dec(arc);
}
tw_rc_try tw_arc_try_inc(tw_arc* arc) {
	return _tw_arc_try_inc(arc);
}
tw_rc_try tw_arc_try_dec(tw_arc* arc) {
	return _tw_arc_try_dec(arc);
}

void tw_arc_die(tw_arc* arc) {
	_tw_arc_check_alive(arc, tw_location);
	_tw_arc_set(arc, TW_RC_COUNT_DEAD);
}
bool tw_arc_dead(const tw_arc* const arc) {
	return _tw_arc_get(arc) == TW_RC_COUNT_DEAD;
}
void tw_arc_revive(tw_arc* arc, const tw_rc_count count) {
	_tw_arc_check_not_alive(arc, tw_location);
	_tw_arc_check_set_valid(arc, count, tw_location);
	_tw_arc_set(arc, count);
}

tw_rc_count tw_arc_dec_and_die(tw_arc* arc, const tw_rc_count when) {
	_tw_arc_check_set_valid(arc, when, tw_location);
	tw_rc_count count = _tw_arc_dec(arc, tw_location);
	if (_tw_arc_set_if(arc, when, TW_RC_COUNT_DEAD))
		return TW_RC_COUNT_DEAD;
	return count;
}

tw_rc_try tw_arc_try_dec_and_die(tw_arc* arc, const tw_rc_count when) {
	_tw_arc_check_set_valid(arc, when, tw_location);
	tw_rc_try try = tw_arc_try_dec(arc);
	if (!tw_rc_ok(try)) {
		return try;
	}
	if (_tw_arc_set_if(arc, when, TW_RC_COUNT_DEAD))
		return _tw_rc_try(tw_rc_err_ok, TW_RC_COUNT_DEAD);
	return try;
}
