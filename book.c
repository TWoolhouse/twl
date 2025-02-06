#include "book.h"

typedef struct tw_book_page {
	tw_flex_arr(uint8_t, data);
} tw_book_page;

tw_book_page* _tw_book_page_new(tw_book* book) {
	tw_book_page** page = tw_vec_push(&book->pages);
	tw_cf_return_with_if_null_log(NULL, page, tw_bark_lvl_err, tw_err_nomem);

	*page = tw_mm_alloc(tw_flex_arr_size((*page)->data, book->stride * tw_bit_shift(book->shift)), tw_mm_flag_none,
						book->allocator, tw_location);
	tw_cf_goto_if_null_log(err_pages_pop_, *page, tw_bark_lvl_err, tw_err_nomem);

	return *page;

err_pages_pop_:
	tw_vec_pop(&book->pages);
	return NULL;
}

void _tw_book_page_del(tw_book* book, tw_book_page* page) {
	tw_mm_free(page, tw_mm_flag_none, book->allocator, tw_location);
}

tw_err tw_book_init(size_t stride, tw_shift capacity, size_t pages, tw_mm_allocator allocator, char* name,
					const tw_loc loc, tw_book* book) {
	tw_err err;
	err = tw_vec_init(pages, sizeof(tw_book_page*), allocator, name, loc, &book->pages);
	tw_cf_goto_if_err_log_at(err_ret_, err, tw_bark_lvl_err, loc);
	err = tw_vec_init(1, sizeof(size_t), allocator, name, loc, &book->freelist);
	tw_cf_goto_if_err_log_at(err_pages_fini_, err, tw_bark_lvl_err, loc);

	book->allocator = allocator;
	book->stride = stride;
	book->shift = capacity;
	book->head = tw_bit_shift(capacity);

	return tw_err_ok;

err_pages_fini_:
	tw_vec_fini(&book->pages, loc);
err_ret_:
	return err;
}

void tw_book_fini(tw_book* book, const tw_loc loc) {
	for (size_t i = 0; i < tw_vec_size(&book->pages); ++i) {
		_tw_book_page_del(book, *(tw_book_page**) tw_vec_at(&book->pages, i));
	}
	tw_vec_fini(&book->pages, loc);
	tw_vec_fini(&book->freelist, loc);
}

void* tw_book_at(tw_book* book, size_t index) {
	size_t page_index = (index & ~tw_bit_mask(book->shift)) >> book->shift;
	size_t page_offset = index & tw_bit_mask(book->shift);
	tw_book_page* page = *(tw_book_page**) tw_vec_at(&book->pages, page_index);
	return tw_addr_rel(page, page_offset * book->stride);
}

size_t tw_book_idx(tw_book* book, void* ptr) {
#ifdef TW_BOOK_CONF_REVERSE_IDX_MAP
#error "Not Implemented"
#else /* TW_BOOK_CONF_REVERSE_IDX_MAP */
	for (size_t i = 0; i < tw_vec_size(&book->pages); ++i) {
		tw_book_page* page = *(tw_book_page**) tw_vec_at(&book->pages, i);
		uintptr_t dist = tw_addr_dist(page->data, ptr);
		if (dist < book->stride * tw_bit_shift(book->shift)) {
			size_t page_offset = dist / book->stride;
			return tw_bit_shifts(i, book->shift) + page_offset;
		}
	}
#endif /* TW_BOOK_CONF_REVERSE_IDX_MAP */
	return tw_book_idx_bad;
}

size_t tw_book_push(tw_book* book) {
	if (tw_vec_size(&book->freelist))
		return *tw_cast(size_t*, tw_vec_pop(&book->freelist));

	if (book->head < tw_bit_shift(book->shift)) {
		return tw_bit_shifts(tw_vec_size(&book->pages) - 1, book->shift) + book->head++;
	}

	tw_book_page* page = _tw_book_page_new(book);
	size_t page_index = tw_vec_size(&book->pages) - 1;
	tw_cf_return_with_if_null_log(tw_book_idx_bad, page, tw_bark_lvl_err, tw_err_nomem);

	book->head = 1;
	return tw_bit_shifts(page_index, book->shift);
}

void* tw_book_push_at(tw_book* book) {
	size_t idx = tw_book_push(book);
	tw_cf_return_with_if(NULL, idx == tw_book_idx_bad);
	return tw_book_at(book, idx);
}

void tw_book_pop(tw_book* book, size_t idx) {
	*tw_cast(size_t*, tw_vec_push(&book->freelist)) = idx;
}

void tw_book_clear(tw_book* book) {
	while (tw_vec_size(&book->pages) > 0) {
		_tw_book_page_del(book, *tw_cast(tw_book_page**, tw_vec_pop(&book->pages)));
	}
}
