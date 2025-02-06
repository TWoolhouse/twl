#include "angel.h"
#include "ut.h"

TW_UT_SUITE(angel);

typedef struct {
	uint32_t x;
} component_a;
typedef struct {
	uint32_t x;
	uint32_t y;
} component_b;
typedef struct {
	uint32_t x;
	uint32_t y;
	uint32_t z;
} component_c;

TW_UT_CASE(angel, test) {
	tw_angel_ctx* ctx;
	// tw_err err;

	ctx = tw_angel_ctx_new(tw_mm_std);
	tw_ut_assert_not_null(ctx);

	tw_angel_type comp_a = tw_angel_type_register(ctx, component_a);
	tw_ut_assert_ne(comp_a.id, tw_angel_type_invalid.id);
	tw_angel_type comp_b = tw_angel_type_register(ctx, component_b);
	tw_ut_assert_ne(comp_b.id, tw_angel_type_invalid.id);
	tw_angel_type comp_c = tw_angel_type_register(ctx, component_c);
	tw_ut_assert_ne(comp_c.id, tw_angel_type_invalid.id);

	{
		component_a a = { .x = 1 };
		component_b b = { .x = 2, .y = 3 };
		tw_angel_component comps[] = {
			{ .type = comp_a, .data = &a },
			{ .type = comp_b, .data = &b },
		};
		tw_angel_entity_new(ctx, tw_arr_len(comps), comps);
	}

	{
		tw_angel_entity entity;
		{
			component_b b = { .x = 4, .y = 5 };
			tw_angel_component comps[] = {
				{ .type = comp_b, .data = &b },
			};
			entity = tw_angel_entity_new(ctx, tw_arr_len(comps), comps);
		}
		{
			component_a a = { .x = 55 };
			component_c c = { .x = 56, .y = 57, .z = 58 };
			tw_angel_component comps[] = {
				{ .type = comp_a, .data = &a },
				{ .type = comp_c, .data = &c },
			};
			tw_angel_entity_add(ctx, entity, tw_arr_len(comps), comps);
		}
		{
			tw_angel_type types[] = { comp_c };
			tw_angel_entity_rem(ctx, entity, tw_arr_len(types), types);
		}
	}

	{
		component_b b = { .x = 7, .y = 8 };
		tw_angel_component comps[] = {
			{ .type = comp_b, .data = &b },
		};
		tw_angel_entity_new(ctx, tw_arr_len(comps), comps);
	}

	tw_angel_query* query;
	{
		tw_angel_type types[] = {
			comp_b,
		};
		query = tw_angel_query_new(ctx, tw_arr_len(types), types);
	}

	{
		tw_angel_query_it it = tw_angel_query_it_new(query);
		while (tw_angel_query_it_next(&it)) {
			tw_angel_entity entity = tw_angel_query_it_entity(&it);
			component_b* b = tw_angel_query_it_component(&it, 0);
			tw_bark_dbg("b: " tw_angel_entity_fmt_spec " %u %u", tw_angel_entity_fmt_args(entity), b->x, b->y);
		}
		tw_angel_query_it_del(&it);
	}

	{
		component_b b = { .x = 12, .y = 13 };
		component_c c = { .x = 14, .y = 15, .z = 16 };
		tw_angel_component comps[] = {
			{ .type = comp_b, .data = &b },
			{ .type = comp_c, .data = &c },
		};
		tw_angel_entity_new(ctx, tw_arr_len(comps), comps);
	}

	tw_bark_dbg("Query again");
	tw_angel_query_iter(query, it, {
		tw_angel_entity entity = tw_angel_query_it_entity(&it);
		component_b* b = tw_angel_query_it_component(&it, 0);
		tw_bark_dbg("b: " tw_angel_entity_fmt_spec " %u %u", tw_angel_entity_fmt_args(entity), b->x, b->y);
	});

	tw_angel_query_del(ctx, query, tw_location);

	tw_angel_ctx_fini(ctx);

	return tw_err_ok;
}

void angel_test_c(void) {
	tw_ut_test tests[] = {
		angel_test,
	};
	tw_ut_tests_register(tests, tw_arr_len(tests));
}
