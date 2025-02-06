#ifndef _TW_ANGEL_H_
#define _TW_ANGEL_H_

#include "twdef.h"
#include "angel.conf.h"
#include "mm.h"

typedef size_t tw_angel_id;
#define tw_angel_id_invalid ((tw_angel_id) - 1)

typedef struct {
	tw_angel_id id;
} tw_angel_type;
static const tw_angel_type tw_angel_type_invalid = { .id = tw_angel_id_invalid };

typedef struct tw_angel_entity_record* tw_angel_entity;
static const tw_angel_entity tw_angel_entity_invalid = NULL;

#define tw_angel_entity_fmt_spec "%zu"
#define tw_angel_entity_fmt_args(entity) (*tw_cast(tw_angel_id*, entity))

typedef struct {
	tw_angel_type type;
	void* data;
} tw_angel_component;

typedef struct tw_angel_ctx tw_angel_ctx;
typedef struct tw_angel_query tw_angel_query;

typedef struct {
	tw_angel_query* query;
	size_t idx_arch;
	size_t idx_elem;
} tw_angel_query_it;

tw_angel_ctx* tw_angel_ctx_new(tw_mm_allocator allocator);
void tw_angel_ctx_del(tw_angel_ctx* ctx);

#define tw_angel_type_register(ctx, type) _tw_angel_type_register(ctx, #type, sizeof(type), tw_location)
tw_angel_type _tw_angel_type_register(tw_angel_ctx* ctx, char* name, size_t size, const tw_loc loc) tw_fatr_nodsicard;

tw_angel_entity tw_angel_entity_new(tw_angel_ctx* ctx, size_t count, tw_angel_component* components);
void tw_angel_entity_del(tw_angel_ctx* ctx, tw_angel_entity entity);
void tw_angel_entity_add(tw_angel_ctx* ctx, tw_angel_entity entity, size_t count, tw_angel_component* components);
void tw_angel_entity_rem(tw_angel_ctx* ctx, tw_angel_entity entity, size_t count, tw_angel_type* types);
void* tw_angel_entity_get(tw_angel_entity entity, tw_angel_type type);

tw_angel_query* tw_angel_query_new(tw_angel_ctx* ctx, size_t count, tw_angel_type* types);
void tw_angel_query_del(tw_angel_ctx* ctx, tw_angel_query* query, const tw_loc loc);

tw_angel_query_it tw_angel_query_it_new(tw_angel_query* query);
void tw_angel_query_it_del(tw_angel_query_it* it);
bool tw_angel_query_it_next(tw_angel_query_it* it);

#define tw_angel_query_iter(query_, it_, body_)                \
	tw_expr({                                                  \
		tw_angel_query_it it_ = tw_angel_query_it_new(query_); \
		while (tw_angel_query_it_next(&(it_))) {               \
			body_;                                             \
		}                                                      \
		tw_angel_query_it_del(&(it_));                         \
	})

tw_angel_entity tw_angel_query_it_entity(tw_angel_query_it* it);
void* tw_angel_query_it_component(tw_angel_query_it* it, size_t idx);

#endif /* _TW_ANGEL */
