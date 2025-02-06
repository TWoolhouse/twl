#include "book.h"
#include "ut.h"

tw_ut_result book_make_init(tw_book* book) {
	return tw_book_init(sizeof(uint16_t), 2, 1, tw_mm_std, "book", tw_location, book);
}
tw_ut_result book_make_fini(tw_book* book) {
	tw_book_fini(book, tw_location);
	return tw_err_ok;
}
TW_UT_FIXTURE(book_make, tw_book, book_make_init, book_make_fini);
TW_UT_SUITE_F(book, book_make);

TW_UT_CASE_S(book, push, book) {
	for (uint16_t i = 0; i < 45; i++) {
		size_t idx = tw_book_push(book);
		tw_ut_assert_ne(idx, tw_book_idx_bad);
		*tw_cast(uint16_t*, tw_book_at(book, idx)) = i * 2;
	}

	for (uint16_t i = 0; i < 45; i++) {
		tw_ut_assert_eq(*tw_cast(uint16_t*, tw_book_at(book, i)), i * 2);
	}

	return tw_err_ok;
}

TW_UT_CASE_S(book, removal, book) {
	for (uint16_t i = 0; i < 45; i++) {
		size_t idx = tw_book_push(book);
		tw_ut_assert_ne(idx, tw_book_idx_bad);
		*tw_cast(uint16_t*, tw_book_at(book, idx)) = i * 2;
	}

	tw_book_pop(book, 7);
	tw_ut_assert_eq(tw_book_push(book), 7);

	return tw_err_ok;
}

void book_test_c(void) {
	tw_ut_test tests[] = {
		book_push,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
