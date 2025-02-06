#include "idllist.h"
#include "ut.h"

TW_UT_SUITE(idllist);

TW_UT_CASE(idllist, init) {
	tw_idllist_node node;
	tw_idllist_init(&node);

	tw_ut_assert_eq(node.next, &node);
	tw_ut_assert_eq(node.next, node.prev);

	return tw_err_ok;
}

TW_UT_CASE(idllist, add_before) {
	tw_idllist_node list;
	tw_idllist_node node;

	tw_idllist_init(&list);
	tw_idllist_init(&node);

	tw_idllist_add_before(&list, &node);
	tw_ut_assert_eq(list.next, &node);
	tw_ut_assert_eq(list.prev, &node);
	tw_ut_assert_eq(node.next, &list);
	tw_ut_assert_eq(node.prev, &list);

	return tw_err_ok;
}

TW_UT_CASE(idllist, add_after) {
	tw_idllist_node list;
	tw_idllist_node node;

	tw_idllist_init(&list);
	tw_idllist_init(&node);

	tw_idllist_add_after(&list, &node);
	tw_ut_assert_eq(list.next, &node);
	tw_ut_assert_eq(list.prev, &node);
	tw_ut_assert_eq(node.next, &list);
	tw_ut_assert_eq(node.prev, &list);

	return tw_err_ok;
}

TW_UT_CASE(idllist, split) {
	tw_idllist_node nodes[10] = { 0 };
	for (size_t i = 0; i < tw_arr_len(nodes); i++) {
		if (i == 0) {
			tw_idllist_init(&nodes[i]);
		} else {
			tw_idllist_add_tail(&nodes[i - 1], &nodes[i]);
		}
	}

	tw_idllist_node* a = &nodes[0];
	tw_idllist_node* b = &nodes[5];

	tw_idllist_split(a, b);

	tw_ut_assert_eq(a->prev, &nodes[4]);
	tw_ut_assert_eq(a->prev->next, a);
	tw_ut_assert_eq(b->prev, &nodes[9]);
	tw_ut_assert_eq(b->prev->next, b);

	return tw_err_ok;
}

TW_UT_CASE(idllist, join) {
	tw_idllist_node nodes[5 * 2] = { 0 };
	for (size_t i = 0; i < tw_arr_len(nodes) / 2; i++) {
		size_t j = i + tw_arr_len(nodes) / 2;
		if (i == 0) {
			tw_idllist_init(&nodes[i]);
			tw_idllist_init(&nodes[j]);
		} else {
			tw_idllist_add_tail(&nodes[i - 1], &nodes[i]);
			tw_idllist_add_tail(&nodes[j - 1], &nodes[j]);
		}
	}

	tw_idllist_node* a = &nodes[0];
	tw_idllist_node* b = &nodes[tw_arr_len(nodes) / 2];

	tw_idllist_join_tail(a, b);

	tw_ut_assert_eq(a->prev, &nodes[9]);
	tw_ut_assert_eq(a->prev->next, a);
	tw_ut_assert_eq(b->prev, &nodes[4]);
	tw_ut_assert_eq(b->prev->next, b);

	return tw_err_ok;
}

static void idllist_test_c(void) {
	tw_ut_test tests[] = {
		idllist_init, idllist_add_before, idllist_add_after, idllist_split, idllist_join,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
