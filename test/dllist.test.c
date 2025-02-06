#include "dllist.h"
#include "ut.h"

TW_UT_SUITE(dllist);

TW_UT_CASE(dllist, init_empty) {
	tw_dllist list;
	tw_dllist_init(&list);

	tw_ut_assert(tw_dllist_is_empty(&list));

	return tw_err_ok;
}

static void dllist_test_c(void) {
	tw_ut_test tests[] = {
		dllist_init_empty,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
