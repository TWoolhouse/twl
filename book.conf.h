#ifndef _TW_BOOK_CONF_H_
#define _TW_BOOK_CONF_H_

#ifdef tw_autoconf_opts
// Enable fast lookups for book ptrs back to their indices
// This makes use of a reverse index map, which is a hash table
// and therefore has a large memory overhead.
//
// This converts the O(n) lookup of book indices to O(1).
// tw_autoconf: bool
#define TW_BOOK_CONF_REVERSE_IDX_MAP 0
// Use the tombstone entires in the book to keep track of free list
// This pads the book to atleast `sizeof(void*)` bytes.
// tw_autoconf: bool
#define TW_BOOK_CONF_EMBED_FREELIST 1
#endif /* tw_autoconf_opts */

#ifndef tw_autoconfig

/* ====================== TW_BOOK_CONF_REVERSE_IDX_MAP ====================== */
#ifdef TW_BOOK_CONF_REVERSE_IDX_MAP
#define TW_BOOK_CONF_REVERSE_IDX_MAP__user 1
#if TW_BOOK_CONF_REVERSE_IDX_MAP == 0
#undef TW_BOOK_CONF_REVERSE_IDX_MAP
// #define TW_BOOK_CONF_REVERSE_IDX_MAP
#define TW_BOOK_CONF_REVERSE_IDX_MAP__on 0
#else /* TW_BOOK_CONF_REVERSE_IDX_MAP == 0 */
#undef TW_BOOK_CONF_REVERSE_IDX_MAP
// Enable fast lookups for book ptrs back to their indices
// This makes use of a reverse index map, which is a hash table
// and therefore has a large memory overhead.
// 
// This converts the O(n) lookup of book indices to O(1).
#define TW_BOOK_CONF_REVERSE_IDX_MAP 1
#define TW_BOOK_CONF_REVERSE_IDX_MAP__on 1
#endif /* TW_BOOK_CONF_REVERSE_IDX_MAP == 0 */
#else /* TW_BOOK_CONF_REVERSE_IDX_MAP */
// #define TW_BOOK_CONF_REVERSE_IDX_MAP
#define TW_BOOK_CONF_REVERSE_IDX_MAP__on 0
#endif /* TW_BOOK_CONF_REVERSE_IDX_MAP */
/* ====================== TW_BOOK_CONF_REVERSE_IDX_MAP ====================== */

/* ====================== TW_BOOK_CONF_EMBED_FREELIST ======================= */
#ifdef TW_BOOK_CONF_EMBED_FREELIST
#define TW_BOOK_CONF_EMBED_FREELIST__user 1
#if TW_BOOK_CONF_EMBED_FREELIST == 0
#undef TW_BOOK_CONF_EMBED_FREELIST
// #define TW_BOOK_CONF_EMBED_FREELIST
#define TW_BOOK_CONF_EMBED_FREELIST__on 0
#else /* TW_BOOK_CONF_EMBED_FREELIST == 0 */
#undef TW_BOOK_CONF_EMBED_FREELIST
#define TW_BOOK_CONF_EMBED_FREELIST 1
#define TW_BOOK_CONF_EMBED_FREELIST__on 1
#endif /* TW_BOOK_CONF_EMBED_FREELIST == 0 */
#else /* TW_BOOK_CONF_EMBED_FREELIST */
// Use the tombstone entires in the book to keep track of free list
// This pads the book to atleast `sizeof(void*)` bytes.
#define TW_BOOK_CONF_EMBED_FREELIST 1
#define TW_BOOK_CONF_EMBED_FREELIST__on 1
#endif /* TW_BOOK_CONF_EMBED_FREELIST */
/* ====================== TW_BOOK_CONF_EMBED_FREELIST ======================= */

#endif /* tw_autoconfig */

#endif /* _TW_BOOK_CONF_H_ */
