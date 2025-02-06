#include "ut.h"

static tw_ut_result _tw_ut_run_fixture_setup(tw_ut_fixture* fixture, void* parent) {
	memset(fixture->priv, 0, fixture->size);
	if (fixture->setup) {
		return fixture->setup(parent, fixture->priv);
	}
	return tw_err_ok;
}
static tw_ut_result _tw_ut_run_fixture_teardown(tw_ut_fixture* fixture, void* parent) {
	if (fixture->teardown) {
		return fixture->teardown(parent, fixture->priv);
	}
	return tw_err_ok;
}

static tw_ut_result _tw_ut_run_case(tw_ut_suite* suite, tw_ut_case* c) {
	tw_ut_result res = tw_err_ok;
	tw_ut_result ires;
	void* parent = suite->fixture ? suite->fixture->priv : NULL;
	void* fixture = c->fixture ? c->fixture->priv : NULL;

	tw_bark_info("Case(%s::%s)", suite->name, c->name);

	if (c->fixture) {
		ires = _tw_ut_run_fixture_setup(c->fixture, parent);
		tw_cf_return_with_err_if_err_log_at_why(ires, tw_bark_lvl_err, c->fixture->loc, "Fixture(%s) Setup",
												c->fixture->name);
	}

	switch (c->type) {
	case _TW_UT_FN_TYPE_case_:
		res = c->fn.case_();
		break;
	case _TW_UT_FN_TYPE_case_s:
		res = c->fn.case_s(parent);
		break;
	case _TW_UT_FN_TYPE_case_f:
		res = c->fn.case_f(fixture);
		break;
	case _TW_UT_FN_TYPE_case_sf:
		res = c->fn.case_sf(parent, fixture);
		break;
	default:
		res = tw_err_invalid;
		break;
	}

	if (c->fixture) {
		ires = _tw_ut_run_fixture_teardown(c->fixture, parent);
		tw_cf_return_with_err_if_err_log_at_why(ires, tw_bark_lvl_err, c->fixture->loc, "Fixture(%s) Teardown",
												c->fixture->name);
	}
	return res;
}

static tw_ut_result _tw_ut_run_suite(tw_ut_suite* suite) {
	tw_ut_result res;

	for (tw_ut_case* c = suite->cases; c; c = c->next) {
		res = _tw_ut_run_case(suite, c);
		tw_cf_if_err_log_at_why(res, tw_bark_lvl_err, c->loc, "Case(%s::%s)", suite->name, c->name);
	}
	return tw_err_ok;
}

static tw_ut_suite* g_suite_head = NULL;

void tw_ut_tests_register(tw_ut_test* tests, size_t count) {
	for (size_t i = 0; i < count; ++i) {
		tw_ut_case* c = tests[i]();
		tw_ut_suite* suite = c->suite;
		c->next = suite->cases;
		suite->cases = c;
		suite->count++;
		if (suite->next == NULL && g_suite_head != suite) {
			suite->next = g_suite_head;
			g_suite_head = suite;
		}
	}
}

tw_ut_result tw_ut_tests_run(void) {
	tw_ut_result res, ires;

	for (tw_ut_suite* suite = g_suite_head; suite; suite = suite->next) {
		if (suite->fixture) {
			ires = _tw_ut_run_fixture_setup(suite->fixture, NULL);
			tw_cf_return_with_err_if_err_log_at_why(ires, tw_bark_lvl_err, suite->fixture->loc, "Fixture(%s) Setup",
													suite->fixture->name);
		}

		res = _tw_ut_run_suite(suite);

		if (suite->fixture) {
			ires = _tw_ut_run_fixture_teardown(suite->fixture, NULL);
			tw_cf_return_with_err_if_err_log_at_why(ires, tw_bark_lvl_err, suite->fixture->loc, "Fixture(%s) Teardown",
													suite->fixture->name);
		}

		tw_cf_if_err_log_at_why(res, tw_bark_lvl_err, suite->loc, "Suite(%s)", suite->name);
	}
	return tw_err_ok;
}
