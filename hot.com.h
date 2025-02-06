#ifndef _TW_HOT_COM_H_
#define _TW_HOT_COM_H_

#include "twdef.h"
#include "hot.conf.h"
#include "bit.h"

typedef enum _tw_hot_flag {
	tw_hot_flag_none = 0,
	tw_hot_flag_optional = tw_bit_shift(0),
	tw_hot_flag_required = tw_hot_flag_none,
} tw_hot_flag;

typedef struct {
	size_t size;
	size_t version;
} __tw_hot_module_meta;

#endif /* _TW_HOT_COM_H_ */
