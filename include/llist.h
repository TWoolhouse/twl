#ifndef _TW_LLIST_H_
#define _TW_LLIST_H_

#include "twdef.h"

static inline void tw_llist_terminate(void** node) {
	*node = NULL;
}
static inline void tw_llist_init(void** node) {
	tw_llist_terminate(node);
}

#define tw_llist_add_after(list_, node_, member_) \
	tw_expr({                                     \
		(node_)->member_ = (list_)->member_;      \
		(list_)->member_ = (node_);               \
	})

#define tw_llist_add_head(head_, node_, member_) \
	tw_expr({                                    \
		(node_)->member_ = (head_);              \
		(head_) = (node_);                       \
	})

#define tw_llist_add_tail(head_, node_, type_, member_)   \
	tw_expr({                                             \
		type_** _tw_llist_tail = &(head_);                \
		while (*_tw_llist_tail) {                         \
			_tw_llist_tail = &(*_tw_llist_tail)->member_; \
		}                                                 \
		*_tw_llist_tail = (node_);                        \
	})

#define tw_llist_pop_after(node_, member_, into_) \
	tw_expr({                                     \
		(into_) = (node_)->member_;               \
		if (into_) {                              \
			(node_)->member_ = (into_)->member_;  \
		}                                         \
	})

#define tw_llist_pop_head(head_, member_, node_) \
	tw_expr({                                    \
		(node_) = (head_);                       \
		if (node_) {                             \
			(head_) = (node_)->member_;          \
		}                                        \
	})

#define tw_llist_iter(head_, type_, obj_, member_, body_) \
	tw_expr({                                             \
		type_* obj_ = (head_);                            \
		while (obj_) {                                    \
			body_;                                        \
			obj_ = (obj_)->member_;                       \
		}                                                 \
	})

#define tw_llist_iter_safe(head_, type_, obj_, member_, body_) \
	tw_expr({                                                  \
		type_* obj_ = (head_);                                 \
		while (obj_) {                                         \
			type_* _tw_llist_next = (obj_)->member_;           \
			body_;                                             \
			obj_ = _tw_llist_next;                             \
		}                                                      \
	})

#define tw_llist_iter_prev(head_, type_, obj_, prev_, member_, body_) \
	tw_expr({                                                         \
		type_* obj_ = (head_);                                        \
		type_** prev_ = &(head_);                                     \
		while (obj_) {                                                \
			body_;                                                    \
			prev_ = &(obj_)->member_;                                 \
			obj_ = *(prev_);                                          \
		}                                                             \
	})

#define tw_llist_iter_prev_safe(head_, type_, obj_, prev_, member_, body_) \
	tw_expr({                                                              \
		type_* obj_ = (head_);                                             \
		type_** prev_ = &(head_);                                          \
		while (obj_) {                                                     \
			type_** _tw_llist_prev = &(obj_)->member_;                     \
			body_;                                                         \
			prev_ = _tw_llist_prev;                                        \
			obj_ = *(prev_);                                               \
		}                                                                  \
	})

#endif /* _TW_LLIST_H_ */
