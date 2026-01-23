#include "queue.priority.h"

typedef struct {
	size_t priority;
	tw_flex_arr(uint8_t, data);
} __tw_queue_priority_item;

tw_err tw_queue_priority_init(size_t stride, tw_mm_allocator allocator, char* name, const tw_loc loc,
							  tw_queue_priority* queue) {
	queue->stride = stride;
	return tw_vec_init(
		1, sizeof(__tw_queue_priority_item) + tw_flex_arr_size(tw_cast(__tw_queue_priority_item*, NULL)->data, stride),
		allocator, name, loc, &queue->items);
}

void tw_queue_priority_fini(tw_queue_priority* queue, const tw_loc loc) {
	tw_vec_fini(&queue->items, loc);
}

void tw_queue_priority_push(tw_queue_priority* queue, void* data, size_t priority) {
	__tw_queue_priority_item* item = tw_vec_push(&queue->items);
	size_t idx = tw_vec_size(&queue->items) - 1;

	while (idx > 0) {
		size_t parent_idx = (idx - 1) / 2;
		__tw_queue_priority_item* parent = tw_vec_at(&queue->items, parent_idx);
		if (priority < parent->priority) {
			// Move the parent down.
			memcpy(item, parent, sizeof(__tw_queue_priority_item) + queue->stride);
			idx = parent_idx;
			// Point to a vacant item was the parent was.
			item = tw_vec_at(&queue->items, idx);
		} else {
			break;
		}
	}

	item->priority = priority;
	memcpy(item->data, data, queue->stride);
}

inline void __tw_queue_priority_rebalance_find_child(tw_vec* queue, size_t idx, size_t size, size_t* best,
													 size_t* to_beat) {
	if (idx < size) {
		__tw_queue_priority_item* item = tw_vec_at(queue, idx);
		if (item->priority < *to_beat) {
			*best = idx;
			*to_beat = item->priority;
		}
	}
}

bool tw_queue_priority_pop(tw_queue_priority* queue, void* item) {
	if (tw_vec_size(&queue->items) == 0) {
		return false;
	}
	__tw_queue_priority_item* head = tw_vec_ptr(&queue->items);
	__tw_queue_priority_item* tail = tw_vec_pop(&queue->items);
	// Copy the item out of the queue.
	memcpy(item, head->data, queue->stride);

	size_t idx = 0;
	size_t priority = tail->priority;
	size_t size = tw_vec_size(&queue->items);
	while (true) {
		size_t best = idx;
		__tw_queue_priority_rebalance_find_child(&queue->items, idx * 2 + 1, size, &best, &priority);
		__tw_queue_priority_rebalance_find_child(&queue->items, idx * 2 + 2, size, &best, &priority);
		if (idx != best) {
			__tw_queue_priority_item* child = tw_vec_at(&queue->items, best);
			// Move the child up.
			memcpy(head, child, sizeof(__tw_queue_priority_item) + queue->stride);
			head = child;
			idx = best;
		} else {
			// Move the tail to it's new position.
			memcpy(head, tail, sizeof(__tw_queue_priority_item) + queue->stride);
			break;
		}
	}
	return true;
}
