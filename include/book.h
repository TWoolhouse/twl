#ifndef _TW_BOOK_H_
#define _TW_BOOK_H_

#include "twdef.h"
#include "book.conf.h"
#include "vec.h"
#include "mm.h"
#include "bit.h"

static const size_t tw_book_idx_bad = tw_cast(size_t, -1);

typedef struct {
	tw_mm_allocator allocator;
	// The stride of each element in the book
	size_t stride;
	// The capacity of each page in the book
	tw_shift shift;
	// `tw_book_page*`
	// The list of pages in the book
	tw_vec pages;
	// The next available index in the book
	size_t head;
#ifdef TW_BOOK_CONF_EMBED_FREELIST
#error "Not Implemented"
#else /* TW_BOOK_CONF_EMBED_FREELIST */
	// `size_t`
	// The list of available indices in the book
	tw_vec freelist;
#endif /* TW_BOOK_CONF_EMBED_FREELIST */
} tw_book;

tw_err tw_book_init(size_t stride, tw_shift capacity, size_t pages, tw_mm_allocator allocator, char* name,
					const tw_loc loc, tw_book* book);
void tw_book_fini(tw_book* book, const tw_loc loc);

void* tw_book_at(tw_book* book, size_t index);
size_t tw_book_idx(tw_book* book, void* ptr);

size_t tw_book_push(tw_book* book);
void* tw_book_push_at(tw_book* book);
void tw_book_pop(tw_book* book, size_t idx);

void tw_book_clear(tw_book* book);

#endif /* _TW_BOOK_H_ */
