#include "coro.h"
#include "ut.h"

TW_UT_SUITE(coro);

TW_UT_CASE(coro, empty) {
	tw_coro_scheduler scheduler;
	tw_coro_scheduler_init(&scheduler);
	tw_coro_scheduler_fini(&scheduler);
	return tw_err_ok;
}

TW_UT_CASE(coro, loop_empty) {
	tw_coro_scheduler scheduler;
	tw_coro_scheduler_init(&scheduler);
	tw_coro_scheduler_loop(&scheduler);
	tw_coro_scheduler_fini(&scheduler);
	return tw_err_ok;
}

// typedef struct {
// 	tw_dummy_member;
// } coro_tracker;
// TW_UT_FIXTURE(coro_tracker_name, coro_tracker, NULL, NULL);

// TW_UT_CASE(coro, loop_empty) {
// 	tw_coro_scheduler scheduler;
// 	tw_coro_scheduler_init(&scheduler);
// 	tw_coro_scheduler_loop(&scheduler);
// 	tw_coro_scheduler_fini(&scheduler);
// 	return tw_err_ok;
// }

void coro_test_c(void) {
	tw_ut_test tests[] = {
		coro_empty,
		coro_loop_empty,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
