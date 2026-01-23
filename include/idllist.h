#ifndef _TW_IDLLIST_H_
#define _TW_IDLLIST_H_

#include "twdef.h"
#include "idllist.conf.h"

typedef struct tw_idllist_node {
	struct tw_idllist_node* next;
	struct tw_idllist_node* prev;
} tw_idllist_node;

#define tw_idllist_fmt_spec "[%p <- %p -> %p]"
#define tw_idllist_fmt_args(node) (node)->prev, (node), (node)->next

static inline void tw_idllist_init(tw_idllist_node* node) {
	node->next = node;
	node->prev = node;
}

static inline void tw_idllist_add_before(tw_idllist_node* list, tw_idllist_node* node) {
	node->next = list;
	node->prev = list->prev;
	list->prev->next = node;
	list->prev = node;
}
static inline void tw_idllist_add_after(tw_idllist_node* list, tw_idllist_node* node) {
	node->next = list->next;
	node->prev = list;
	list->next->prev = node;
	list->next = node;
}

static inline void tw_idllist_add_head(tw_idllist_node* list, tw_idllist_node* node) {
	tw_idllist_add_before(list, node);
}
static inline void tw_idllist_add_tail(tw_idllist_node* list, tw_idllist_node* node) {
	tw_idllist_add_after(list, node);
}

static inline void tw_idllist_pop(tw_idllist_node* node) {
	node->prev->next = node->next;
	node->next->prev = node->prev;
}

static inline void tw_idllist_del(tw_idllist_node* node) {
	tw_idllist_pop(node);
	tw_idllist_init(node);
}

static inline void tw_idllist_join_before(tw_idllist_node* list, tw_idllist_node* other) {
	tw_idllist_node* tmp = list->prev;
	list->prev->next = other;
	other->prev->next = list;
	list->prev = other->prev;
	other->prev = tmp;
}

static inline void tw_idllist_join_after(tw_idllist_node* list, tw_idllist_node* other) {
	list->next->prev = other->prev;
	other->prev->next = list->next;
	list->next = other;
	other->prev = list;
}
static inline void tw_idllist_join_head(tw_idllist_node* list, tw_idllist_node* other) {
	tw_idllist_join_after(list, other);
}
static inline void tw_idllist_join_tail(tw_idllist_node* list, tw_idllist_node* other) {
	tw_idllist_join_before(list, other);
}

static inline void tw_idllist_split(tw_idllist_node* list, tw_idllist_node* other) {
	tw_idllist_node* tmp;

	tmp = list->prev;
	list->prev = other->prev;
	list->prev->next = list;

	other->prev = tmp;
	tmp->next = other;
}

#define tw_idllist_entry(node, type_, member_) tw_container_of(node, type_, member_)

#define tw_idllist_iter(list, type_, obj_, member_, body_) \
	tw_idllist_iter_node(list, _tw_node, _tw_idllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_idllist_iter_rev(list, type_, obj_, member_, body_) \
	tw_idllist_iter_node_rev(list, _tw_node, _tw_idllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_idllist_iter_safe(list, type_, obj_, member_, body_) \
	tw_idllist_iter_node_safe(list, _tw_node, _tw_idllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_idllist_iter_safe_rev(list, type_, obj_, member_, body_) \
	tw_idllist_iter_node_safe_rev(list, _tw_node, _tw_idllist_iter_typed(_tw_node, type_, obj_, member_, body_))

#define tw_idllist_iter_node(list, node_, body_) __tw_idllist_iter(list, node_, next, prev, body_)
#define tw_idllist_iter_node_rev(list, node_, body_) __tw_idllist_iter(list, node_, prev, next, body_)
#define tw_idllist_iter_node_safe(list, node_, body_) __tw_idllist_iter_safe(list, node_, next, prev, body_)
#define tw_idllist_iter_node_safe_rev(list, node_, body_) __tw_idllist_iter_safe(list, node_, prev, next, body_)

#define _tw_idllist_iter_typed(node_, type_, obj_, member_, body_) \
	{                                                              \
		type_* obj_ = tw_idllist_entry(node_, type_, member_);     \
		body_;                                                     \
	}

#define __tw_idllist_iter(list, node_, fwd_, bck_, body_) \
	tw_expr({                                             \
		tw_idllist_node* node_ = list;                    \
		do {                                              \
			body_;                                        \
			(node_) = (node_)->fwd_;                      \
		} while ((node_) != (list));                      \
	})

#define __tw_idllist_iter_safe(list, node_, fwd_, bck_, body_) \
	tw_expr({                                                  \
		tw_idllist_node* node_ = list;                         \
		tw_idllist_node* _tw_node_last = (node_)->bck_;        \
		do {                                                   \
			tw_idllist_node* _tw_node_next = (node_)->fwd_;    \
			body_;                                             \
			if ((node_) == _tw_node_last)                      \
				break;                                         \
			(node_) = _tw_node_next;                           \
		} while ((node_) != (list));                           \
	})

#endif /* _TW_IDLLIST_H_ */
