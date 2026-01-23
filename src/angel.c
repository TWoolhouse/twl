#include "angel.h"
#include "vec.h"
#include "hashtable.h"
#include "book.h"
#include <stdlib.h>

struct tw_angel_ctx {
	tw_mm_allocator allocator;
	/* `tw_angel_type_record` */
	tw_vec types;
	/* `tw_angel_types_key` -> `tw_angel_archetype`
	 * `tw_hashtable_priv()` -> `tw_angel_ctx` */
	tw_hashtable archetypes;
	/* `tw_angel_types_key` -> `tw_angel_query`
	 * `tw_hashtable_priv()` -> `tw_angel_ctx` */
	tw_hashtable queries;
	/* `tw_angel_entity_record` */
	tw_book entities;
};

typedef struct {
	tw_angel_id id;
	size_t size;
	char* name;
} tw_angel_type_record;

typedef struct {
	size_t count;
	tw_angel_type* types;
} tw_angel_types_key;

typedef struct tw_angel_entity_record {
	tw_angel_id book_idx;
	struct tw_angel_archetype* arch;
	size_t idx;
} tw_angel_entity_record;

typedef struct {
	size_t size;
	size_t offset;
} tw_angel_archetype_component_layout;

typedef struct {
	tw_angel_entity_record* record;
	tw_flex_arr(uint8_t, components);
} tw_angel_archetype_element;

typedef struct tw_angel_archetype {
	tw_vec elements; /* `tw_angel_archetype_element` */
	tw_angel_types_key key;
	tw_flex_arr(tw_angel_archetype_component_layout, layout);
} tw_angel_archetype;

typedef struct {
	tw_angel_archetype* arch;
	tw_flex_arr(size_t, offsets);
} tw_angel_query_archetype;

struct tw_angel_query {
	tw_vec archetypes; /* `tw_angel_query_archetype` */
	tw_angel_types_key key;
};

/* === fwd decls ============================================================ */

tw_hashtable_hash _tw_angel_types_fn_hash(tw_hashtable_key k, void* priv);
bool _tw_angel_types_fn_comp(tw_hashtable_key a, tw_hashtable_key b, void* priv);

void _tw_angel_archetype_fn_free(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc);
void _tw_angel_query_fn_free(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc);

bool _tw_angel_query_add_archetype(tw_angel_query* query, tw_angel_archetype* arch);

/* === tw_angel_ctx ========================================================= */

static tw_err tw_angel_ctx_init(tw_mm_allocator allocator, tw_angel_ctx* ctx) {
	tw_err err;
	ctx->allocator = allocator;

	err = tw_vec_init(1, sizeof(tw_angel_type_record), ctx->allocator, "tw_angel_ctx::types", tw_location, &ctx->types);
	tw_cf_return_with_err_if_err_log(err, tw_bark_lvl_err);

	err = tw_hashtable_init(_tw_angel_types_fn_hash, _tw_angel_types_fn_comp, ctx->allocator, 32, ctx,
							"tw_angel_ctx::archetypes", tw_location, &ctx->archetypes);
	tw_cf_goto_if_err_log(err_types_fini_, err, tw_bark_lvl_err);

	err = tw_hashtable_init(_tw_angel_types_fn_hash, _tw_angel_types_fn_comp, ctx->allocator, 32, ctx,
							"tw_angel_ctx::queries", tw_location, &ctx->queries);
	tw_cf_goto_if_err_log(err_archetypes_fini_, err, tw_bark_lvl_err);

	err = tw_book_init(sizeof(tw_angel_entity_record), 6, 1, ctx->allocator, "tw_angel_ctx::entities", tw_location,
					   &ctx->entities);
	tw_cf_goto_if_err_log(err_queries_fini_, err, tw_bark_lvl_err);

	return tw_err_ok;

err_queries_fini_:
	tw_hashtable_fini(&ctx->queries, _tw_angel_query_fn_free, tw_location);
err_archetypes_fini_:
	tw_hashtable_fini(&ctx->archetypes, _tw_angel_archetype_fn_free, tw_location);
err_types_fini_:
	tw_vec_fini(&ctx->types, tw_location);
	return err;
}

static void tw_angel_ctx_fini(tw_angel_ctx* ctx) {
	tw_book_fini(&ctx->entities, tw_location);
	tw_hashtable_fini(&ctx->queries, _tw_angel_query_fn_free, tw_location);
	tw_hashtable_fini(&ctx->archetypes, _tw_angel_archetype_fn_free, tw_location);
	tw_vec_fini(&ctx->types, tw_location);
}

tw_angel_ctx* tw_angel_ctx_new(tw_mm_allocator allocator) {
	tw_angel_ctx* ctx = tw_mm_alloc_obj(ctx, tw_mm_flag_none, allocator, tw_location);
	tw_cf_return_with_if_null_log(NULL, ctx, tw_bark_lvl_err, tw_err_nomem);

	tw_err err = tw_angel_ctx_init(allocator, ctx);
	tw_cf_goto_if_err_log(err_ctx_free_, err, tw_bark_lvl_err);

	return ctx;

err_ctx_free_:
	tw_mm_free(ctx, tw_mm_flag_none, allocator, tw_location);
	return NULL;
}

void tw_angel_ctx_del(tw_angel_ctx* ctx) {
	tw_angel_ctx_fini(ctx);
	tw_mm_free(ctx, tw_mm_flag_none, ctx->allocator, tw_location);
}

/* === tw_angel_type ======================================================== */

tw_angel_type _tw_angel_type_register(tw_angel_ctx* ctx, char* name, size_t size, const tw_loc loc) tw_fatr_nodsicard {
	tw_angel_type_record* rec = tw_vec_push(&ctx->types);
	tw_cf_return_with_if_null_log_at(tw_angel_type_invalid, rec, tw_bark_lvl_err, tw_err_nomem, loc);

	/* A component type's ID is it's position in this vector */
	rec->id = tw_vec_idx(&ctx->types, rec);
	rec->size = size;
	rec->name = name;

	tw_angel_type comp = { .id = rec->id };
	return comp;
}

static tw_angel_type_record* _tw_angel_type_get(tw_angel_ctx* ctx, tw_angel_type type) {
	return tw_vec_at(&ctx->types, type.id);
}

static int _tw_angel_type_cmp(const void* a, const void* b) {
	const tw_angel_type* type_a = a;
	const tw_angel_type* type_b = b;
	return tw_cast(int, type_a->id - type_b->id);
}

static void _tw_angel_type_sort(size_t count, tw_angel_type* types) {
	qsort(types, count, sizeof(*types), _tw_angel_type_cmp);
}

/* === tw_angel_archetype =================================================== */

static void _tw_angel_archetype_register_with_queries(tw_angel_ctx* ctx, tw_angel_archetype* arch) {
	tw_hashtable_iter(&ctx->queries, entry, {
		tw_angel_query* query = (void*) entry->value;
		_tw_angel_query_add_archetype(query, arch);
	});
}

static tw_angel_archetype* tw_angel_archetype_new(tw_angel_ctx* ctx, size_t count, tw_angel_type* types,
												  const tw_loc loc) {
	tw_err err;
	tw_angel_archetype* arch;
	const size_t size_arch = sizeof(tw_angel_archetype) + count * sizeof(*arch->layout);
	const size_t size_key = count * sizeof(*arch->key.types);
	size_t size_comps = 0;

	arch = tw_mm_alloc(size_key + size_arch, tw_mm_flag_none, ctx->allocator, loc);
	tw_cf_return_with_if_null_log_at(NULL, arch, tw_bark_lvl_err, tw_err_nomem, loc);

	arch->key.types = tw_addr_rel(arch, size_arch);

	for (size_t i = 0; i < count; i++) {
		arch->key.types[i] = types[i];
		arch->layout[i].size = _tw_angel_type_get(ctx, types[i])->size;
		arch->layout[i].offset = size_comps;
		size_comps += arch->layout[i].size;
	}

	err = tw_vec_init(1, sizeof(tw_angel_archetype_element) + size_comps, ctx->allocator,
					  "tw_angel_archetype::elements", loc, &arch->elements);
	tw_cf_goto_if_err_log_at(err_arch_free_, err, tw_bark_lvl_err, loc);

	arch->key.count = count;

	tw_hashtable_entry* entry =
		tw_hashtable_entry_set(&ctx->archetypes, (tw_hashtable_key) &arch->key, (tw_hashtable_value) arch);
	tw_cf_goto_if_null_log_at(err_elements_fini_, entry, tw_bark_lvl_err, tw_err_nomem, loc);

	_tw_angel_archetype_register_with_queries(ctx, arch);

	return arch;

err_elements_fini_:
	tw_vec_fini(&arch->elements, loc);
err_arch_free_:
	tw_mm_free(arch, tw_mm_flag_none, ctx->allocator, loc);
	return NULL;
}

void tw_angel_archetype_del(tw_angel_ctx* ctx, tw_angel_archetype* arch, const tw_loc loc) {
	// `tw_hashtable_entry_del`
	// Archetypes are only destroyed when the context is destroyed
	// Therefore this is only called by the hashtable destructor so we don't need to
	// remove the archetype from the table nor the queries.
	tw_vec_fini(&arch->elements, loc);
	tw_mm_free(arch, tw_mm_flag_none, ctx->allocator, loc);
}

static tw_angel_archetype* tw_angel_archetype_get_or_new(tw_angel_ctx* ctx, size_t count, tw_angel_type* types) {
	tw_angel_types_key key = { .count = count, .types = types };
	tw_hashtable_entry* entry = tw_hashtable_entry_get(&ctx->archetypes, (tw_hashtable_key) &key);
	if (entry) {
		return (void*) entry->value;
	} else {
		return tw_angel_archetype_new(ctx, count, types, tw_location);
	}
}

static tw_err tw_angel_archetype_entity_add(tw_angel_archetype* arch, tw_angel_entity_record* entity,
											void** components) {
	tw_angel_archetype_element* elem = tw_vec_push(&arch->elements);
	tw_cf_return_with_err_if_null_log(tw_err_nomem, elem, tw_bark_lvl_err);

	elem->record = entity;
	for (size_t i = 0; i < arch->key.count; i++) {
		tw_angel_archetype_component_layout* type = &arch->layout[i];
		memcpy(elem->components + type->offset, components[i], type->size);
	}

	entity->arch = arch;
	entity->idx = tw_vec_idx(&arch->elements, elem);
	return tw_err_ok;
}

static void _tw_angel_archetype_entity_swap(tw_angel_archetype* arch, size_t idx) {
	tw_angel_archetype_element* to = tw_vec_at(&arch->elements, idx);
	tw_angel_archetype_element* elm = tw_vec_pop(&arch->elements);
	memcpy(to, elm, tw_vec_stride(&arch->elements));
	elm->record->idx = idx;
}

static tw_err tw_angel_archetype_entity_del(tw_angel_archetype* arch, tw_angel_entity_record* entity) {
	/* plug the hole left in the `arch` */
	_tw_angel_archetype_entity_swap(arch, entity->idx);

	entity->arch = NULL;
	entity->idx = 0;
	return tw_err_ok;
}

static tw_err tw_angel_archetype_entity_move(tw_angel_archetype* from, tw_angel_entity_record* entity,
											 tw_angel_archetype* to, size_t count, tw_angel_type* types,
											 void** components) {
	tw_angel_archetype_element* elm_from = tw_vec_at(&from->elements, entity->idx);
	tw_angel_archetype_element* elm_to = tw_vec_push(&to->elements);

	size_t idx_from = 0;
	size_t idx_new = 0;
	for (size_t idx_type = 0; idx_type < to->key.count; ++idx_type) {
		tw_angel_archetype_component_layout* layout = &to->layout[idx_type];
		if (to->key.types[idx_type].id == types[idx_new].id) {
			memcpy(elm_to->components + layout->offset, components[idx_new], layout->size);
			if (++idx_new == count) {
				/* this will never match again, which means copy all from the rest
				 * prevent read oob from types[idx_new] */
				idx_new = 0;
			}
		} else {
			tw_angel_archetype_component_layout* layout_from = &from->layout[idx_from++];
			memcpy(elm_to->components + layout->offset, elm_from->components + layout_from->offset, layout->size);
		}
	}

	/* plug the hole left in `from` */
	_tw_angel_archetype_entity_swap(from, entity->idx);

	elm_to->record = entity;
	entity->arch = to;
	entity->idx = tw_vec_idx(&to->elements, elm_to);

	return tw_err_ok;
}

static void tw_angel_archetype_entity_remove(tw_angel_archetype* from, tw_angel_entity_record* entity,
											 tw_angel_archetype* to) {
	tw_angel_archetype_element* elm_from = tw_vec_at(&from->elements, entity->idx);
	tw_angel_archetype_element* elm_to = tw_vec_push(&to->elements);

	size_t idx_from = 0;
	for (size_t i = 0; i < to->key.count; ++i) {
		tw_angel_archetype_component_layout* layout_to = &to->layout[i];
		tw_angel_archetype_component_layout* layout_from;
		do {
			layout_from = &from->layout[idx_from];
		} while (from->key.types[idx_from++].id != to->key.types[i].id);
		memcpy(elm_to->components + layout_to->offset, elm_from->components + layout_from->offset, layout_to->size);
	}

	/* plug the hole left in `from` */
	_tw_angel_archetype_entity_swap(from, entity->idx);

	elm_to->record = entity;
	entity->arch = to;
	entity->idx = tw_vec_idx(&to->elements, elm_to);
}

tw_hashtable_hash _tw_angel_types_fn_hash(tw_hashtable_key k, void* priv) {
	tw_unused(priv);
	tw_angel_types_key* key = (void*) k;
	tw_hashtable_hash hash = 0;
	for (size_t i = 0; i < key->count; i++) {
		hash ^= key->types[i].id;
	}
	return hash;
}

bool _tw_angel_types_fn_comp(tw_hashtable_key a, tw_hashtable_key b, void* priv) {
	tw_unused(priv);
	tw_angel_types_key* key_a = (void*) a;
	tw_angel_types_key* key_b = (void*) b;
	if (key_a->count != key_b->count) {
		return false;
	}
	for (size_t i = 0; i < key_a->count; i++) {
		if (key_a->types[i].id != key_b->types[i].id) {
			return false;
		}
	}
	return true;
}

void _tw_angel_archetype_fn_free(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc) {
	tw_angel_ctx* ctx = tw_hashtable_priv(table);
	tw_angel_archetype* arch = (void*) entry->value;
	tw_angel_archetype_del(ctx, arch, loc);
}

/* === tw_angel_component =================================================== */

static int _tw_angel_component_cmp(const void* a, const void* b) {
	const tw_angel_component* type_ = a;
	const tw_angel_component* comp_b = b;
	return tw_cast(int, type_->type.id - comp_b->type.id);
}

static void _tw_angel_component_sort(size_t count, tw_angel_component* components) {
	qsort(components, count, sizeof(*components), _tw_angel_component_cmp);
}

static void _tw_angel_component_swivel(tw_angel_ctx* ctx, size_t count, tw_angel_component* components,
									   tw_angel_type* types, void*** data) {
	void** comps_data = tw_cast(void**, components);
	tw_static_assert(sizeof(components->data) <= sizeof(components), "tw_angel_type");
	for (size_t i = 0; i < count; ++i) {
		tw_angel_component* comp = &components[i];
		tw_assert(comp->data, "Component<%s>[%u]'s data is NULL", _tw_angel_type_get(ctx, comp->type)->name, i);
		types[i] = components[i].type;
		comps_data[i] = components[i].data;
	}
	*data = comps_data;
}

/* === tw_angel_entity ====================================================== */

tw_angel_entity_record* tw_angel_entity_record_new(tw_angel_ctx* ctx) {
	size_t id = tw_book_push(&ctx->entities);
	tw_angel_entity_record* entity = tw_book_at(&ctx->entities, id);

	entity->book_idx = id;
	entity->arch = NULL;
	entity->idx = 0;

	return entity;
}

void tw_angel_entity_record_del(tw_angel_ctx* ctx, tw_angel_entity_record* entity) {
	tw_book_pop(&ctx->entities, entity->book_idx);
}

tw_angel_entity tw_angel_entity_new(tw_angel_ctx* ctx, size_t count, tw_angel_component* components) {
	tw_dyn_arr_decl(tw_angel_type, types, 64);
	void** components_data;
	tw_angel_archetype* arch;

	_tw_angel_component_sort(count, components);

	tw_dyn_arr_init(types, count, ctx->allocator, tw_cf_goto_if_null_log(err_, types, tw_bark_lvl_err, tw_err_nomem));
	_tw_angel_component_swivel(ctx, count, components, types, &components_data);

	arch = tw_angel_archetype_get_or_new(ctx, count, types);
	tw_dyn_arr_fini(types, ctx->allocator);

	tw_angel_entity_record* entity = tw_angel_entity_record_new(ctx);
	tw_angel_archetype_entity_add(arch, entity, components_data);
	/* TODO: error path */

#ifdef TW_ANGEL_CONF_COMP_ZERO_INPUT
	memset(components, 0, count * sizeof(*components));
#endif /* TW_ANGEL_CONF_COMP_ZERO_INPUT */

	return entity;

err_:
	return tw_angel_entity_invalid;
}

void tw_angel_entity_del(tw_angel_ctx* ctx, tw_angel_entity entity) {
	tw_angel_archetype_entity_del(entity->arch, entity);
	tw_angel_entity_record_del(ctx, entity);
}

void tw_angel_entity_add(tw_angel_ctx* ctx, tw_angel_entity entity, size_t count, tw_angel_component* components) {
	tw_dyn_arr_decl(tw_angel_type, types, 64);
	void** components_data;
	tw_angel_archetype* arch;
	tw_angel_type* new_types;
	const size_t types_count = entity->arch->key.count + count;

	_tw_angel_component_sort(count, components);

	/* TODO: Filter out dupes */
	tw_dyn_arr_init(types, types_count + count, ctx->allocator,
					tw_cf_goto_if_null_log(err_, types, tw_bark_lvl_err, tw_err_nomem));
	new_types = types + types_count;
	_tw_angel_component_swivel(ctx, count, components, types, &components_data);

	memcpy(new_types, types, count * sizeof(*new_types));
	memcpy(types + count, entity->arch->key.types, entity->arch->key.count * sizeof(*types));
	_tw_angel_type_sort(types_count, types);

	arch = tw_angel_archetype_get_or_new(ctx, types_count, types);
	tw_angel_archetype_entity_move(entity->arch, entity, arch, count, new_types, components_data);
	/* TODO: error path */

	tw_dyn_arr_fini(types, ctx->allocator);

#ifdef TW_ANGEL_CONF_COMP_ZERO_INPUT
	memset(components, 0, count * sizeof(*components));
#endif /* TW_ANGEL_CONF_COMP_ZERO_INPUT */

err_:
	return;
}

void tw_angel_entity_rem(tw_angel_ctx* ctx, tw_angel_entity_record* entity, size_t count, tw_angel_type* types) {
	tw_dyn_arr_decl(tw_angel_type, types_arch, 64);

	tw_dyn_arr_init(types_arch, entity->arch->key.count, ctx->allocator,
					tw_cf_return_if_null_log(types_arch, tw_bark_lvl_err, tw_err_nomem));

	_tw_angel_type_sort(count, types);

	size_t idx_types = 0;
	size_t idx_types_arch = 0;
	for (size_t i = 0; i < entity->arch->key.count; ++i) {
		if (entity->arch->key.types[i].id == types[idx_types].id) {
			if (++idx_types == count)
				idx_types = 0;
			continue;
		}
		types_arch[idx_types_arch++] = entity->arch->key.types[i];
	}

	tw_angel_archetype* arch = tw_angel_archetype_get_or_new(ctx, idx_types_arch, types_arch);

	tw_angel_archetype_entity_remove(entity->arch, entity, arch);

	tw_dyn_arr_fini(types_arch, ctx->allocator);
}

void* tw_angel_entity_get(tw_angel_entity entity, tw_angel_type type) {
	tw_angel_archetype* arch = entity->arch;
	for (size_t i = 0; i < arch->key.count; ++i) {
		if (arch->key.types[i].id == type.id) {
			tw_angel_archetype_component_layout* layout = &arch->layout[i];
			tw_angel_archetype_element* elem = tw_vec_at(&arch->elements, entity->idx);
			return elem->components + layout->offset;
		}
	}
	return NULL;
}
/* === tw_angel_query ======================================================= */

bool _tw_angel_query_add_archetype(tw_angel_query* query, tw_angel_archetype* arch) {
	tw_angel_query_archetype* query_arch = tw_vec_push(&query->archetypes);
	tw_cf_return_with_if_null_log(false, query_arch, tw_bark_lvl_err, tw_err_nomem);

	for (size_t i = 0; i < query->key.count; ++i) {
		bool found = false;
		for (size_t j = 0; j < arch->key.count; ++j) {
			if (arch->key.types[j].id == query->key.types[i].id) {
				query_arch->arch = arch;
				query_arch->offsets[i] = arch->layout[j].offset;
				found = true;
				break;
			}
		}
		tw_cf_goto_if(err_query_pop_, !found);
	}
	return true;

err_query_pop_:
	tw_vec_pop(&query->archetypes);
	return false;
}

static void _tw_angel_query_build_list(tw_angel_ctx* ctx, tw_angel_query* query) {
	tw_hashtable_iter(&ctx->archetypes, entry, {
		tw_angel_archetype* arch = (void*) entry->value;
		_tw_angel_query_add_archetype(query, arch);
	});
}

tw_angel_query* tw_angel_query_new(tw_angel_ctx* ctx, size_t count, tw_angel_type* types) {
	tw_err err;
	tw_angel_query* query;
	const size_t size_key = sizeof(*query->key.types) * count;
	const size_t size_query = sizeof(*query);

	query = tw_mm_alloc(size_query + size_key, tw_mm_flag_none, ctx->allocator, tw_location);
	tw_cf_return_with_if_null_log(NULL, query, tw_bark_lvl_err, tw_err_nomem);

	err = tw_vec_init(1, sizeof(tw_angel_query_archetype) + count * sizeof(size_t), ctx->allocator,
					  "tw_angel_query::archetypes", tw_location, &query->archetypes);
	tw_cf_goto_if_err_log(err_query_free_, err, tw_bark_lvl_err);

	query->key.count = count;
	query->key.types = tw_addr_rel(query, size_query);
	memcpy(query->key.types, types, size_key);

	tw_hashtable_entry* entry =
		tw_hashtable_entry_set(&ctx->queries, (tw_hashtable_key) &query->key, (tw_hashtable_value) query);
	tw_cf_goto_if_null_log(err_vec_fini_, entry, tw_bark_lvl_err, tw_err_nomem);

	_tw_angel_query_build_list(ctx, query);

	return query;

err_vec_fini_:
	tw_vec_fini(&query->archetypes, tw_location);
err_query_free_:
	tw_mm_free(query, tw_mm_flag_none, ctx->allocator, tw_location);
	return NULL;
}

void tw_angel_query_del(tw_angel_ctx* ctx, tw_angel_query* query, const tw_loc loc) {
	tw_hashtable_entry_del(&ctx->queries, (tw_hashtable_key) &query->key);
	tw_vec_fini(&query->archetypes, loc);
	tw_mm_free(query, tw_mm_flag_none, ctx->allocator, loc);
}

void _tw_angel_query_fn_free(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc) {
	tw_angel_ctx* ctx = tw_hashtable_priv(table);
	tw_angel_query* query = (void*) entry->value;
	tw_angel_query_del(ctx, query, loc);
}

tw_angel_query_it tw_angel_query_it_new(tw_angel_query* query) {
	tw_angel_query_it it = { .query = query, .idx_arch = 0, .idx_elem = tw_cast(size_t, -1) };
	return it;
}

void tw_angel_query_it_del(tw_angel_query_it* it) {
	tw_unused(it);
}

bool tw_angel_query_it_next(tw_angel_query_it* it) {
	tw_angel_query* query = it->query;
	while (it->idx_arch < tw_vec_size(&query->archetypes)) {
		tw_angel_query_archetype* arch = tw_vec_at(&query->archetypes, it->idx_arch);
		if (++it->idx_elem < tw_vec_size(&arch->arch->elements)) {
			return true;
		}
		it->idx_elem = tw_cast(size_t, -1);
		++it->idx_arch;
	}
	return false;
}

tw_angel_entity tw_angel_query_it_entity(tw_angel_query_it* it) {
	tw_angel_query* query = it->query;
	tw_angel_query_archetype* arch = tw_vec_at(&query->archetypes, it->idx_arch);
	tw_angel_archetype_element* elem = tw_vec_at(&arch->arch->elements, it->idx_elem);
	return elem->record;
}

void* tw_angel_query_it_component(tw_angel_query_it* it, size_t idx) {
	tw_angel_query* query = it->query;
	tw_angel_query_archetype* arch = tw_vec_at(&query->archetypes, it->idx_arch);
	tw_angel_archetype_element* elem = tw_vec_at(&arch->arch->elements, it->idx_elem);
	return elem->components + arch->offsets[idx];
}
