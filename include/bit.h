#ifndef _TW_BIT_H_
#define _TW_BIT_H_

#include "twdef.h"

#define tw_bit_shifts(x, n) (tw_cast_typeof(x, x) << (n))
#define tw_bit_shift(n) (tw_cast(size_t, 1) << (n))

typedef uint8_t tw_shift;

#define tw_bit_mask(n) (tw_bit_shift(n) - 1)
#define tw_bit_set(x, n) ((x) |= tw_bit_shift(n))
#define tw_bit_clear(x, n) ((x) &= ~tw_bit_shift(n))
#define tw_bit_toggle(x, n) ((x) ^= tw_bit_shift(n))
#define tw_bit_test(x, n) ((x) & tw_bit_shift(n))

#define tw_bit_align(x, align) tw_align(x, tw_bit_shift(align))
#define tw_bit_aligned(x, align) tw_align(x, tw_bit_shift(align))

#define tw_align(x, align) (((x) + (align) - 1) & ~((align) - 1))
#define tw_aligned(x, align) ((x) % (align) == 0)

#endif /* _TW_BIT_H_ */
