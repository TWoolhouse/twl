#ifndef _TW_HASHTABLE_H_
#define _TW_HASHTABLE_H_

#include "twdef.h"
#include "hashtable.conf.h"
#include "err.h"
#include "mm.h"
#include "arc.h"

typedef uintptr_t tw_hashtable_key;
typedef uintptr_t tw_hashtable_hash;
typedef uintptr_t tw_hashtable_value;

typedef tw_hashtable_hash (*tw_hashtable_fn_hash)(tw_hashtable_key key, void* priv);
typedef bool (*tw_hashtable_fn_comp)(tw_hashtable_key a, tw_hashtable_key b, void* priv);

typedef struct {
	tw_hashtable_key key;
	tw_hashtable_value value;
} tw_hashtable_entry;
typedef struct tw_hashtable_bucket {
	struct tw_hashtable_bucket* next;
	tw_hashtable_entry entry;
} tw_hashtable_bucket;
typedef struct {
	tw_hashtable_fn_hash hash_fn;
	tw_hashtable_fn_comp comp_fn;
	size_t count;
	size_t capacity;
	void* priv;
	tw_hashtable_bucket** buckets;
	tw_mm_allocator allocator;

#ifdef TW_HASHTABLE_CONF_NAME
	char* name;
#endif /* TW_HASHTABLE_CONF_NAME */
#if TW_HASHTABLE_CONF_IT_SAFETY
	tw_arc rc_it;
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */
} tw_hashtable;

typedef bool (*tw_hashtable_fn_it)(tw_hashtable* table, tw_hashtable_entry* entry, void* priv);
typedef void (*tw_hashtable_fn_free)(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc);

#define tw_hashtable_fmt_spec "tw_hashtable<%p>" _tw_hashtable_name_fmt_spec "[%zu/%zu]"
#define tw_hashtable_fmt_args(table) table _tw_hashtable_name_fmt_args(table), table -> count, table->capacity

#define tw_hashtable_key_fmt_spec "%p"
#define tw_hashtable_key_fmt_args(key) ((void*) key)

#define tw_hashtable_value_fmt_spec "%p"
#define tw_hashtable_value_fmt_args(value) ((void*) value)

#define tw_hashtable_entry_fmt_spec \
	"tw_hashtable_entry{" tw_hashtable_key_fmt_spec " -> " tw_hashtable_value_fmt_spec "}"
#define tw_hashtable_entry_fmt_args(entry) entry->key, entry->value

#ifdef TW_HASHTABLE_CONF_NAME
#define _tw_hashtable_name_fmt_spec "[%s]"
#define _tw_hashtable_name_fmt_args(table) , table->name
#else /* TW_HASHTABLE_CONF_NAME */
#define _tw_hashtable_name_fmt_spec
#define _tw_hashtable_name_fmt_args(table)
#endif /* TW_HASHTABLE_CONF_NAME */

typedef struct {
	tw_hashtable_entry* entry;
	struct {
		tw_hashtable* table;
		tw_hashtable_bucket* bucket;
		tw_hashtable_bucket** hole;
		tw_hashtable_bucket** end;
	} _;
} tw_hashtable_it;

tw_err tw_hashtable_init(tw_hashtable_fn_hash fn_hash, tw_hashtable_fn_comp fn_comp, tw_mm_allocator allocator,
						 size_t capacity, void* priv, char* name, const tw_loc loc, tw_hashtable* table);
void tw_hashtable_fini(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc);

tw_hashtable* tw_hashtable_new(tw_hashtable_fn_hash fn_hash, tw_hashtable_fn_comp fn_comp, tw_mm_allocator allocator,
							   size_t capacity, void* priv, char* name, const tw_loc loc);
void tw_hashtable_del(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc);

static inline void* tw_hashtable_priv(tw_hashtable* table) {
	return table->priv;
}

void tw_hashtable_clear(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc);

tw_hashtable_it tw_hashtable_it_new(tw_hashtable* table);
bool tw_hashtable_it_next(tw_hashtable_it* it);
void tw_hashtable_it_del(tw_hashtable_it* it);
void tw_hashtable_iter_f(tw_hashtable* table, tw_hashtable_fn_it fn, void* priv);

#define tw_hashtable_iter(table_, entry_, body_)          \
	tw_expr({                                             \
		tw_hashtable_it it = tw_hashtable_it_new(table_); \
		for (; tw_hashtable_it_next(&it);) {              \
			tw_hashtable_entry* entry_ = it.entry;        \
			body_;                                        \
		}                                                 \
		tw_hashtable_it_del(&it);                         \
	})

tw_hashtable_entry* tw_hashtable_entry_get(tw_hashtable* table, tw_hashtable_key key);
tw_hashtable_entry* tw_hashtable_entry_get_set(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value value);

tw_hashtable_entry* tw_hashtable_entry_set(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value value);

tw_err tw_hashtable_entry_del_get(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value* value);
tw_err tw_hashtable_entry_del(tw_hashtable* table, tw_hashtable_key key);

tw_hashtable_hash tw_hashtable_fn_hash__self(tw_hashtable_key key);
bool tw_hashtable_fn_comp__self(tw_hashtable_key a, tw_hashtable_key b);

void tw_hashtable_fn_free__warn(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc);
void tw_hashtable_fn_free__silent(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc);

#endif /* _TW_HASHTABLE_H_ */
