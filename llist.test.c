#include "llist.h"
#include "ut.h"

TW_UT_SUITE(llist);

typedef struct block {
	int x;
	struct block* next;
} block;

typedef struct {
	block* blocks;
} free_list;

TW_UT_CASE(llist, what) {
	free_list fl;
	block b1 = { 1, NULL };
	block b2 = { 2, NULL };
	block b3 = { 3, NULL };
	block b4 = { 4, NULL };

	block* bp;

	tw_llist_init(&fl.blocks);
	tw_llist_add_head(fl.blocks, &b3, next);
	tw_llist_add_head(fl.blocks, &b2, next);
	tw_llist_add_head(fl.blocks, &b1, next);
	tw_llist_add_tail(fl.blocks, &b4, block, next);

	tw_llist_pop_head(fl.blocks, next, bp);
	tw_llist_pop_after(&b2, next, bp);

	tw_llist_iter_prev(fl.blocks, block, b, p, next, {
		if (b->x == 2) {
			tw_llist_pop_head(*p, next, bp);
		}
	});

	// tw_llist_iter(fl.blocks, block, b, next, tw_bark_dbg("%d", b->x));

	return tw_err_ok;
}

static void llist_test_c(void) {
	tw_ut_test tests[] = {
		llist_what,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
