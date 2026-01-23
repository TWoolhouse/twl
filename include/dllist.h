#ifndef _TW_DLLIST_H_
#define _TW_DLLIST_H_

#include "twdef.h"
#include "idllist.h"

typedef struct tw_dllist_node {
	struct tw_dllist_node* next;
	struct tw_dllist_node* prev;
} tw_dllist_node;

typedef struct {
	tw_dllist_node node;
} tw_dllist;

#define tw_dllist_as_node(list) (tw_member_of(list, tw_dllist, node, tw_dllist_node))
#define tw_dllist_as_idllist(node) ((tw_idllist_node*) (node))
#define tw_dllist_entry(node, type, member) tw_container_of(node, type, member)

tw_static_assert(sizeof(tw_dllist_node) == sizeof(tw_idllist_node),
				 "Size mismatch between tw_dllist_node and tw_idllist");
tw_static_assert(tw_offset_of(tw_dllist_node, next) == tw_offset_of(tw_idllist_node, next),
				 "Offset mismatch between tw_dllist and tw_idllist");
tw_static_assert(tw_offset_of(tw_dllist_node, prev) == tw_offset_of(tw_idllist_node, prev),
				 "Offset mismatch between tw_dllist and tw_idllist");

#define tw_dllist_fmt_spec tw_idllist_fmt_spec
#define tw_dllist_fmt_args(node) tw_idllist_fmt_args(tw_dllist_as_idllist(node))

static inline void tw_dllist_init(tw_dllist* head) {
	tw_idllist_init(tw_dllist_as_idllist(head));
}

static inline bool tw_dllist_is_empty(tw_dllist* head) {
	return tw_dllist_as_node(head)->next == tw_dllist_as_node(head);
}

static inline void tw_dllist_add_before(tw_dllist_node* list, tw_dllist_node* node) {
	tw_idllist_add_before(tw_dllist_as_idllist(list), tw_dllist_as_idllist(node));
}

static inline void tw_dllist_add_after(tw_dllist_node* list, tw_dllist_node* node) {
	tw_idllist_add_after(tw_dllist_as_idllist(list), tw_dllist_as_idllist(node));
}

static inline void tw_dllist_add_head(tw_dllist* head, tw_dllist_node* node) {
	tw_dllist_add_before(tw_dllist_as_node(head), node);
}
static inline void tw_dllist_add_tail(tw_dllist* head, tw_dllist_node* node) {
	tw_dllist_add_after(tw_dllist_as_node(head), node);
}

static inline void tw_dllist_pop(tw_dllist_node* node) {
	tw_idllist_pop(tw_dllist_as_idllist(node));
}

static inline void tw_dllist_join_before(tw_dllist_node* list, tw_dllist_node* other) {
	tw_idllist_join_before(tw_dllist_as_idllist(list), tw_dllist_as_idllist(other));
}

static inline void tw_dllist_join_after(tw_dllist_node* list, tw_dllist_node* other) {
	tw_idllist_join_after(tw_dllist_as_idllist(list), tw_dllist_as_idllist(other));
}

static void tw_dllist_join_head(tw_dllist* head, tw_dllist* other) {
	tw_dllist_node* node = tw_dllist_as_node(other)->next;
	if (tw_dllist_is_empty(other))
		return;
	tw_dllist_pop(tw_dllist_as_node(other));
	tw_dllist_init(other);
	tw_dllist_join_after(tw_dllist_as_node(head), node);
}
static void tw_dllist_join_tail(tw_dllist* head, tw_dllist* other) {
	tw_dllist_node* node = tw_dllist_as_node(other)->next;
	if (tw_dllist_is_empty(other))
		return;
	tw_dllist_pop(tw_dllist_as_node(other));
	tw_dllist_init(other);
	tw_dllist_join_before(tw_dllist_as_node(head), node);
}

static inline void tw_dllist_split(tw_dllist* list, tw_dllist_node* at, tw_dllist* other) {
	tw_idllist_split(tw_dllist_as_idllist(list), tw_dllist_as_idllist(at));
	tw_dllist_add_before(at, tw_dllist_as_node(other));
}

#define tw_dllist_iter(list, type_, obj_, member_, body_) \
	tw_dllist_iter_node(list, _tw_node, _tw_dllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_dllist_iter_rev(list, type_, obj_, member_, body_) \
	tw_dllist_iter_node_rev(list, _tw_node, _tw_dllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_dllist_iter_safe(list, type_, obj_, member_, body_) \
	tw_dllist_iter_node_safe(list, _tw_node, _tw_dllist_iter_typed(_tw_node, type_, obj_, member_, body_))
#define tw_dllist_iter_safe_rev(list, type_, obj_, member_, body_) \
	tw_dllist_iter_node_safe_rev(list, _tw_node, _tw_dllist_iter_typed(_tw_node, type_, obj_, member_, body_))

#define tw_dllist_iter_node(list, node_, body_) __tw_dllist_iter(list, node_, next, prev, body_)
#define tw_dllist_iter_node_rev(list, node_, body_) __tw_dllist_iter(list, node_, prev, next, body_)
#define tw_dllist_iter_node_safe(list, node_, body_) __tw_dllist_iter_safe(list, node_, next, prev, body_)
#define tw_dllist_iter_node_safe_rev(list, node_, body_) __tw_dllist_iter_safe(list, node_, prev, next, body_)

#define _tw_dllist_iter_typed(node_, type_, obj_, member_, body_) \
	{                                                             \
		type_* obj_ = tw_dllist_entry(node_, type_, member_);     \
		body_;                                                    \
	}

#define __tw_dllist_iter(list, node_, fwd_, bck_, body_)       \
	tw_expr({                                                  \
		tw_dllist_node* node_ = tw_dllist_as_node(list)->fwd_; \
		while ((node_) != tw_dllist_as_node(list)) {           \
			body_;                                             \
			(node_) = (node_)->fwd_;                           \
		};                                                     \
	})

#define __tw_dllist_iter_safe(list, node_, fwd_, bck_, body_)  \
	tw_expr({                                                  \
		tw_dllist_node* node_ = tw_dllist_as_node(list)->fwd_; \
		while ((node_) != tw_dllist_as_node(list)) {           \
			tw_dllist_node* tw_dllist_next_ = (node_)->fwd_;   \
			body_;                                             \
			node_ = tw_dllist_next_;                           \
		};                                                     \
	})

#endif /* _TW_DLLIST_H_ */
