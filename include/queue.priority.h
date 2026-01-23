#ifndef _TW_QUEUE_PRIORITY_H_
#define _TW_QUEUE_PRIORITY_H_

#include "twdef.h"
#include "vec.h"

typedef struct {
	// `__tw_queue_priority_item`
	// The list of items in the priority queue
	// They all have the same size
	tw_vec items;
	// The size of each item in the queue
	size_t stride;
} tw_queue_priority;

tw_err tw_queue_priority_init(size_t type_size, tw_mm_allocator allocator, char* name, const tw_loc loc,
							  tw_queue_priority* queue);
void tw_queue_priority_fini(tw_queue_priority* queue, const tw_loc loc);

void tw_queue_priority_push(tw_queue_priority* queue, void* item, size_t priority);
bool tw_queue_priority_pop(tw_queue_priority* queue, void* item);

#endif /* _TW_QUEUE_PRIORITY_H_ */
