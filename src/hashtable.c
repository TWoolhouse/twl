#include "hashtable.h"
#include "cf.h"
#include "llist.h"

#define _tw_hashtable_assert(loc, hashtable, cond, fmt, ...) \
	tw_assert_at(loc, cond, tw_hashtable_fmt_spec " " fmt, tw_hashtable_fmt_args(hashtable), ##__VA_ARGS__)

static tw_hashtable_bucket** _tw_hashtable_bucket_addr(tw_hashtable* table, tw_hashtable_key key) {
	tw_hashtable_hash hash = table->hash_fn(key, table->priv);
	return &table->buckets[hash % table->capacity];
}

tw_err tw_hashtable_init(tw_hashtable_fn_hash fn_hash, tw_hashtable_fn_comp fn_comp, tw_mm_allocator allocator,
						 size_t capacity, void* priv, char* name, const tw_loc loc, tw_hashtable* table) {
	tw_hashtable tbl = {
		.allocator = allocator,
		.hash_fn = fn_hash,
		.comp_fn = fn_comp,
		.count = 0,
		.capacity = capacity,
		.priv = priv,

#ifdef TW_HASHTABLE_CONF_NAME
		.name = name,
#endif /* TW_HASHTABLE_CONF_NAME */
#if TW_HASHTABLE_CONF_IT_SAFETY
		.rc_it = tw_arc_new("tw_hashtable::iterators"),
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */
	};
	tbl.buckets = tw_mm_alloc_arr(tbl.buckets, capacity, tw_mm_flag_zero, allocator, loc);
	tw_cf_return_with_err_if_null_log(tw_err_nomem, tbl.buckets, tw_bark_lvl_err);

#ifndef TW_HASHTABLE_CONF_NAME
	tw_unused(name);
#endif /* !TW_HASHTABLE_CONF_NAME */

	*table = tbl;
	return tw_ok;
}

void tw_hashtable_fini(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc) {
	tw_hashtable_clear(table, destructor, loc);
	tw_mm_free(table->buckets, tw_mm_flag_none, table->allocator, loc);
}

tw_hashtable* tw_hashtable_new(tw_hashtable_fn_hash fn_hash, tw_hashtable_fn_comp fn_comp, tw_mm_allocator allocator,
							   size_t capacity, void* priv, char* name, const tw_loc loc) {
	tw_hashtable* table = tw_mm_alloc_obj(table, tw_mm_flag_none, allocator, loc);
	tw_cf_goto_if_null_log(err_return_, table, tw_bark_lvl_err, tw_err_nomem);
	tw_err err = tw_hashtable_init(fn_hash, fn_comp, allocator, capacity, priv, name, loc, table);
	tw_cf_goto_if_err_log_why(err_free_table_, err, tw_bark_lvl_err, "Unable to initialise hashtable");
	return table;

err_free_table_:
	tw_mm_free(table, tw_mm_flag_none, allocator, loc);
err_return_:
	return NULL;
}

void tw_hashtable_del(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc) {
	tw_hashtable_fini(table, destructor, loc);
	tw_mm_free(table, tw_mm_flag_none, table->allocator, loc);
}

tw_hashtable_it tw_hashtable_it_new(tw_hashtable* table) {
#ifdef TW_HASHTABLE_CONF_IT_SAFETY
	tw_arc_inc(&table->rc_it);
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */

	return (tw_hashtable_it) {
		._.table = table,
		._.bucket = NULL,
		._.hole = table->buckets,
		._.end = table->buckets + table->capacity,
	};
}
bool tw_hashtable_it_next(tw_hashtable_it* it) {
	if (it->_.bucket) {
		it->_.bucket = it->_.bucket->next;
	}
	while (!it->_.bucket && it->_.hole < it->_.end) {
		it->_.bucket = *it->_.hole++;
	}
	if (it->_.bucket) {
		it->entry = &it->_.bucket->entry;
		return true;
	}
	return false;
}
void tw_hashtable_it_del(tw_hashtable_it* it) {
#ifdef TW_HASHTABLE_CONF_IT_SAFETY
	tw_arc_dec(&it->_.table->rc_it);
#else /* TW_HASHTABLE_CONF_IT_SAFETY */
	tw_unused(it);
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */
}

#ifdef TW_HASHTABLE_CONF_IT_SAFETY
#define _tw_hashtable_it_is_safe(table)                                        \
	_tw_hashtable_assert(tw_location, table, tw_arc_get(&(table)->rc_it) == 0, \
						 "is being iterated by " tw_arc_fmt_spec, tw_arc_fmt_args(&(table)->rc_it))
#else /* TW_HASHTABLE_CONF_IT_SAFETY */
#define _tw_hashtable_it_is_safe(table)
#endif /* TW_HASHTABLE_CONF_IT_SAFETY */

void tw_hashtable_iter_f(tw_hashtable* table, tw_hashtable_fn_it fn, void* priv) {
	tw_hashtable_iter(table, entry, {
		if (!fn(table, entry, priv))
			break;
	});
}

void tw_hashtable_clear(tw_hashtable* table, tw_hashtable_fn_free destructor, const tw_loc loc) {
	if (!table->count)
		return;
	_tw_hashtable_it_is_safe(table);
	for (tw_hashtable_bucket **it = table->buckets, **end = table->buckets + table->capacity; it < end; ++it) {
		if (!*it)
			continue;
		tw_llist_iter_safe(*it, tw_hashtable_bucket, bucket, next, {
			destructor(table, &bucket->entry, loc);
			tw_mm_free(bucket, tw_mm_flag_none, table->allocator, loc);
		});
		*it = NULL;
	}
	table->count = 0;
}

tw_hashtable_entry* tw_hashtable_entry_get(tw_hashtable* table, tw_hashtable_key key) {
	tw_hashtable_bucket** hole = _tw_hashtable_bucket_addr(table, key);
	tw_llist_iter(*hole, tw_hashtable_bucket, bucket, next, {
		if (table->comp_fn(bucket->entry.key, key, table->priv)) {
			return &bucket->entry;
		}
	});
	return NULL;
}

tw_hashtable_entry* _tw_hashtable_bucket_new(tw_hashtable* table, tw_hashtable_bucket** hole, tw_hashtable_key key,
											 tw_hashtable_value value) {
	tw_hashtable_bucket* bucket = tw_mm_alloc_obj(bucket, tw_mm_flag_none, table->allocator, tw_location);
	tw_cf_goto_if_null_log(err_return_, bucket, tw_bark_lvl_err, tw_err_nomem);

	bucket->entry.key = key;
	bucket->entry.value = value;

	_tw_hashtable_it_is_safe(table);
	table->count++;
	tw_llist_add_head(*hole, bucket, next);

	return &bucket->entry;

err_return_:
	return NULL;
}

tw_hashtable_entry* tw_hashtable_entry_get_set(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value value) {
	tw_hashtable_bucket** hole = _tw_hashtable_bucket_addr(table, key);
	tw_llist_iter(*hole, tw_hashtable_bucket, bucket, next, {
		if (table->comp_fn(bucket->entry.key, key, table->priv)) {
			return &bucket->entry;
		}
	});
	return _tw_hashtable_bucket_new(table, hole, key, value);
}

tw_hashtable_entry* tw_hashtable_entry_set(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value value) {
	tw_hashtable_bucket** hole = _tw_hashtable_bucket_addr(table, key);
	tw_llist_iter(*hole, tw_hashtable_bucket, bucket, next, {
		if (table->comp_fn(bucket->entry.key, key, table->priv)) {
			bucket->entry.value = value;
			return &bucket->entry;
		}
	});
	return _tw_hashtable_bucket_new(table, hole, key, value);
}

tw_err tw_hashtable_entry_del_get(tw_hashtable* table, tw_hashtable_key key, tw_hashtable_value* value) {
	tw_hashtable_bucket** hole = _tw_hashtable_bucket_addr(table, key);
	tw_llist_iter_prev_safe(*hole, tw_hashtable_bucket, bucket, p, next, {
		if (table->comp_fn(bucket->entry.key, key, table->priv)) {
			_tw_hashtable_it_is_safe(table);

			*value = bucket->entry.value;
			tw_llist_pop_head(*p, next, bucket);

			tw_mm_free(bucket, tw_mm_flag_none, table->allocator, tw_location);
			table->count--;
			return tw_ok;
		}
	});
	return tw_err_not_found;
}

tw_err tw_hashtable_entry_del(tw_hashtable* table, tw_hashtable_key key) {
	tw_hashtable_value value;
	return tw_hashtable_entry_del_get(table, key, &value);
}

tw_hashtable_hash tw_hashtable_fn_hash__self(tw_hashtable_key key) {
	return key;
}
bool tw_hashtable_fn_comp__self(tw_hashtable_key a, tw_hashtable_key b) {
	return a == b;
}

void tw_hashtable_fn_free__warn(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc) {
	tw_bark_warn_at(loc, tw_hashtable_fmt_spec ": contains " tw_hashtable_entry_fmt_spec, tw_hashtable_fmt_args(table),
					tw_hashtable_entry_fmt_args(entry));
}
void tw_hashtable_fn_free__silent(tw_hashtable* table, tw_hashtable_entry* entry, const tw_loc loc) {
	tw_unused(table);
	tw_unused(entry);
	tw_unused(loc);
}
