#ifndef _TW_UT_CASE_H_
#define _TW_UT_CASE_H_

#include "twdef.h"
#include "err.h"
#include "loc.h"
#include "bark.h"
#include "cf.h"

typedef tw_err tw_ut_result;

typedef tw_ut_result (*tw_ut_fn_case)(void);
typedef tw_ut_result (*tw_ut_fn_case_s)(void* suite);
typedef tw_ut_result (*tw_ut_fn_case_f)(void* fixture);
typedef tw_ut_result (*tw_ut_fn_case_sf)(void* suite, void* fixture);

typedef tw_ut_result (*tw_ut_fn_fixture)(void* parent, void* priv);

typedef struct {
	const char* name;
	tw_loc loc;
	tw_ut_fn_fixture setup;
	tw_ut_fn_fixture teardown;
	size_t size;
	void* priv;
} tw_ut_fixture;

typedef struct tw_ut_case {
	const char* name;
	tw_loc loc;
	tw_ut_fixture* fixture;
	enum {
		_TW_UT_FN_TYPE_case_,
		_TW_UT_FN_TYPE_case_s,
		_TW_UT_FN_TYPE_case_f,
		_TW_UT_FN_TYPE_case_sf,
	} type;
	union {
		tw_ut_fn_case case_;
		tw_ut_fn_case_s case_s;
		tw_ut_fn_case_f case_f;
		tw_ut_fn_case_sf case_sf;
	} fn;
	union {
		struct tw_ut_suite* suite;
		struct tw_ut_case* next;
	};
	size_t order;
} tw_ut_case;

typedef struct tw_ut_suite {
	const char* name;
	tw_loc loc;
	tw_ut_fixture* fixture;
	size_t count;
	tw_ut_case* cases;
	struct tw_ut_suite* next;
} tw_ut_suite;

typedef tw_ut_case* (*tw_ut_test)(void);

typedef void _tw_ut_type__void;
#define TW_UT_FIXTURE(name_, type, setup_, teardown_)                                \
	static tw_ut_result _tw_ut_fixture_setup__##name_(void* parent, type* priv) {    \
		tw_ut_result (*func)(type*) = (setup_);                                      \
		tw_unused(parent);                                                           \
		if (func)                                                                    \
			return func(priv);                                                       \
		return tw_err_ok;                                                            \
	}                                                                                \
	static tw_ut_result _tw_ut_fixture_teardown__##name_(void* parent, type* priv) { \
		tw_ut_result (*func)(type*) = (teardown_);                                   \
		tw_unused(parent);                                                           \
		if (func)                                                                    \
			return func(priv);                                                       \
		return tw_err_ok;                                                            \
	}                                                                                \
	_TW_UT_FIXTURE(name_, type, _tw_ut_fixture_setup__##name_, _tw_ut_fixture_teardown__##name_, void)

#define TW_UT_FIXTURE_P(name_, type, setup_, teardown_, parent_) _TW_UT_FIXTURE(name_, type, setup_, teardown_, parent_)

#define TW_UT_SUITE(name_)             \
	typedef void _tw_ut_type__##name_; \
	_TW_UT_SUITE(name_, NULL)
#define TW_UT_SUITE_F(name_, fixture_)                    \
	typedef _tw_ut_type__##fixture_ _tw_ut_type__##name_; \
	_TW_UT_SUITE(name_, &_tw_ut_fixture__##fixture_.fixture)

#define TW_UT_CASE(suite, name) _TW_UT_CASE(suite, NULL, case_, name, void)
#define TW_UT_CASE_S(suite, name, suite_ctx) _TW_UT_CASE(suite, NULL, case_s, name, _tw_ut_type__##suite* suite_ctx)
#define TW_UT_CASE_F(suite, name, fixture) \
	_TW_UT_CASE(suite, &_tw_ut_fixture__##fixture_.fixture, case_f, name, _tw_ut_type__##fixture* fixture)
#define TW_UT_CASE_SF(suite, name, suite_ctx, fixture)                                                      \
	_TW_UT_CASE(suite, &_tw_ut_fixture__##fixture_.fixture, case_sf, name, _tw_ut_type__##suite* suite_ctx, \
				_tw_ut_type__##fixture* fixture)

void tw_ut_tests_register(tw_ut_test* tests, size_t count);
tw_ut_result tw_ut_tests_run(void);

/* === INTERNAL ============================================================= */

#define _TW_UT_SUITE(name_, fixture_)            \
	static tw_ut_suite _tw_ut_suite__##name_ = { \
		.name = #name_,                          \
		.loc = tw_location_global,               \
		.fixture = fixture_,                     \
	}

#define _TW_UT_FIXTURE(name_, type_, setup_, teardown_, parent_)                               \
	typedef type_ _tw_ut_type__##name_;                                                        \
	static struct {                                                                            \
		tw_ut_fixture fixture;                                                                 \
		/* Type Safety */                                                                      \
		tw_ut_result (*setup)(_tw_ut_type__##parent_ * parent, _tw_ut_type__##name_* priv);    \
		tw_ut_result (*teardown)(_tw_ut_type__##parent_ * parent, _tw_ut_type__##name_* priv); \
		_tw_ut_type__##name_ priv;                                                             \
	} _tw_ut_fixture__##name_ = {                                                              \
		.fixture = { .name = #name_,                                                           \
					 .loc = tw_location_global,                                                \
					 .setup = (tw_ut_fn_fixture) (setup_),                                     \
					 .teardown = (tw_ut_fn_fixture) (teardown_),                               \
					 .size = sizeof(_tw_ut_type__##name_),                                     \
					 .priv = &_tw_ut_fixture__##name_.priv },                                  \
		.setup = (setup_),                                                                     \
		.teardown = (teardown_),                                                               \
	};

#define _TW_UT_CASE(suite_, fixture_, fn_, name_, ...)       \
	tw_ut_result _tw_ut_fn__##suite_##_##name_(__VA_ARGS__); \
	static tw_ut_case _tw_ut_case__##suite_##_##name_ = {    \
		.name = #name_,                                      \
		.loc = tw_location_global,                           \
		.fixture = fixture_,                                 \
		.type = _TW_UT_FN_TYPE_##fn_,                        \
		.fn = { .fn_ = &_tw_ut_fn__##suite_##_##name_ },     \
		.suite = &_tw_ut_suite__##suite_,                    \
		.order = tw_counter(),                               \
	};                                                       \
	static tw_ut_case* suite_##_##name_(void) {              \
		return &_tw_ut_case__##suite_##_##name_;             \
	}                                                        \
	tw_ut_result _tw_ut_fn__##suite_##_##name_(__VA_ARGS__)

#endif /* _TW_UT_CASE_H_ */
