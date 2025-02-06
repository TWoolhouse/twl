#include "rc.h"
#include "bark.h"

/* === API - INTERNAL =========================================================================== */

tw_rc_count _tw_rc_get(const tw_rc* const rc);
void _tw_rc_set(tw_rc* rc, const tw_rc_count value);
bool _tw_rc_set_if(tw_rc* rc, const tw_rc_count when, const tw_rc_count to);
tw_rc_count __tw_rc_inc(tw_rc* rc);
tw_rc_count __tw_rc_dec(tw_rc* rc);
tw_rc_try _tw_rc_try_inc(tw_rc* rc);
tw_rc_try _tw_rc_try_dec(tw_rc* rc);

/* === IMPL - INTERNAL ========================================================================== */

#define _tw_rc_assert(loc, rc, cond, fmt, ...) \
	tw_assert_at(loc, cond, tw_rc_fmt_spec " " fmt, tw_rc_fmt_args(rc), ##__VA_ARGS__)

#define _tw_rc_try(_err, _count) ((tw_rc_try){ .err = _err, .count = _count })

tw_rc_count _tw_rc_get(const tw_rc* const rc) {
	return rc->references;
}
void _tw_rc_set(tw_rc* rc, const tw_rc_count value) {
	rc->references = value;
}
bool _tw_rc_set_if(tw_rc* rc, const tw_rc_count when, const tw_rc_count to) {
	if (rc->references == when) {
		rc->references = to;
		return true;
	}
	return false;
}

tw_rc_count __tw_rc_inc(tw_rc* rc) {
	return ++rc->references;
}
tw_rc_count __tw_rc_dec(tw_rc* rc) {
	return --rc->references;
}
tw_rc_try _tw_rc_try_inc(tw_rc* rc) {
	if (rc->references == TW_RC_COUNT_DEAD) {
		return _tw_rc_try(tw_rc_err_dead, TW_RC_COUNT_DEAD);
	}
	if (rc->references == TW_RC_COUNT_MAX) {
		return _tw_rc_try(tw_rc_err_overflow, TW_RC_COUNT_MAX);
	};
	return _tw_rc_try(tw_rc_err_ok, ++rc->references);
}
tw_rc_try _tw_rc_try_dec(tw_rc* rc) {
	if (rc->references == TW_RC_COUNT_DEAD) {
		return _tw_rc_try(tw_rc_err_dead, TW_RC_COUNT_DEAD);
	}
	if (rc->references == 0) {
		return _tw_rc_try(tw_rc_err_underflow, 0);
	}
	return _tw_rc_try(tw_rc_err_ok, --rc->references);
}

/* === IMPL - VALIDATION ======================================================================== */

#ifdef TW_RC_CONF_ASSERT_DEATH
#define _tw_rc_check_alive(rc, loc) _tw_rc_assert(loc, rc, !tw_rc_dead(rc), "is dead")
#define _tw_rc_check_not_alive(rc, loc) _tw_rc_assert(loc, rc, tw_rc_dead(rc), "is alive")
#else
#define _tw_rc_check_alive(rc, loc)
#define _tw_rc_check_not_alive(rc, loc)
#endif

#ifdef TW_RC_CONF_ASSERT_OVERFLOW
#define _tw_rc_check_overflow(rc, loc) _tw_rc_assert(loc, rc, _tw_rc_get(rc) != TW_RC_COUNT_MAX, "is about to overflow")
#define _tw_rc_check_underflow(rc, loc) _tw_rc_assert(loc, rc, _tw_rc_get(rc) != 0, "is about to underflow")
#else
#define _tw_rc_check_overflow(rc, loc)
#define _tw_rc_check_underflow(rc, loc)
#endif

#define _tw_rc_check_set_valid(rc, count, loc) \
	_tw_rc_assert(loc, rc, count != TW_RC_COUNT_DEAD, "setting invalid count: %u", count)

/* === IMPL - EXTERNAL ========================================================================== */

tw_rc tw_rc_new(const char* const name) {
	tw_unused(name);
	return (tw_rc){
		.references = 0,
#ifdef TW_RC_CONF_NAME
		.name = name,
#endif
	};
}
void tw_rc_init(tw_rc* rc, const char* const name) {
	*rc = tw_rc_new(name);
}

tw_rc_count tw_rc_get(const tw_rc* const rc) {
	_tw_rc_check_alive(rc, tw_location);
	return _tw_rc_get(rc);
}
void tw_rc_set(tw_rc* rc, const tw_rc_count value) {
	_tw_rc_check_alive(rc, tw_location);
	_tw_rc_check_set_valid(rc, value, tw_location);
	_tw_rc_set(rc, value);
}

tw_rc_count _tw_rc_inc(tw_rc* rc, const tw_loc loc) {
	_tw_rc_check_alive(rc, loc);
	_tw_rc_check_overflow(rc, loc);
	return __tw_rc_inc(rc);
}
tw_rc_count _tw_rc_dec(tw_rc* rc, const tw_loc loc) {
	_tw_rc_check_alive(rc, loc);
	_tw_rc_check_underflow(rc, loc);
	return __tw_rc_dec(rc);
}
tw_rc_try tw_rc_try_inc(tw_rc* rc) {
	return _tw_rc_try_inc(rc);
}
tw_rc_try tw_rc_try_dec(tw_rc* rc) {
	return _tw_rc_try_dec(rc);
}

void tw_rc_die(tw_rc* rc) {
	_tw_rc_check_alive(rc, tw_location);
	_tw_rc_set(rc, TW_RC_COUNT_DEAD);
}
bool tw_rc_dead(const tw_rc* const rc) {
	return _tw_rc_get(rc) == TW_RC_COUNT_DEAD;
}
void tw_rc_revive(tw_rc* rc, const tw_rc_count count) {
	_tw_rc_check_not_alive(rc, tw_location);
	_tw_rc_check_set_valid(rc, count, tw_location);
	_tw_rc_set(rc, count);
}

tw_rc_count tw_rc_dec_and_die(tw_rc* rc, const tw_rc_count when) {
	_tw_rc_check_set_valid(rc, when, tw_location);
	tw_rc_count count = _tw_rc_dec(rc, tw_location);
	if (_tw_rc_set_if(rc, when, TW_RC_COUNT_DEAD))
		return TW_RC_COUNT_DEAD;
	return count;
}

tw_rc_try tw_rc_try_dec_and_die(tw_rc* rc, const tw_rc_count when) {
	_tw_rc_check_set_valid(rc, when, tw_location);
	tw_rc_try try = tw_rc_try_dec(rc);
	if (!tw_rc_ok(try)) {
		return try;
	}
	if (_tw_rc_set_if(rc, when, TW_RC_COUNT_DEAD))
		return _tw_rc_try(tw_rc_err_ok, TW_RC_COUNT_DEAD);
	return try;
}
