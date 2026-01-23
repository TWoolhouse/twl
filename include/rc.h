#ifndef _TW_RC_H_
#define _TW_RC_H_

#include "rc.conf.h"
#include "twdef.h"
#include "loc.h"
#include "err.h"

#define TW_RC_COUNT_MAX (SIZE_MAX - 1)
#define TW_RC_COUNT_DEAD SIZE_MAX

typedef size_t tw_rc_count;

/* Reference Count
 * Note: Not thread safe, see `tw_arc` */
typedef struct {
	tw_rc_count references;
#ifdef TW_RC_CONF_NAME
	const char* name;
#endif
} tw_rc;

#define _TW_RC_ERR_LIST_ \
	X(ok)                \
	X(dead)              \
	X(overflow)          \
	X(underflow)
typedef enum {
#define X(name) tw_rc_err_##name = tw_err_##name,
	_TW_RC_ERR_LIST_
#undef X
} tw_rc_err;

typedef struct {
	tw_rc_err err;
	tw_rc_count count;
} tw_rc_try;

#define tw_rc_fmt_spec "tw_rc<%p>" _tw_rc_fmtspec_name "(%u)"
#define tw_rc_fmt_args(rc) rc _tw_rc_fmtargs_name(rc), _tw_rc_get(rc)

#define tw_rc_ok(rc_try) ((rc_try).err == tw_rc_err_ok)

/* Initialise a new RC */
tw_rc tw_rc_new(const char* const name) tw_fatr_nodsicard;
/* Initialise an existing RC */
void tw_rc_init(tw_rc* rc, const char* const name);
/* Get the current number of active references */
tw_rc_count tw_rc_get(const tw_rc* const rc) tw_fatr_nodsicard;
/* Set the reference count */
void tw_rc_set(tw_rc* rc, const tw_rc_count value);
/* Increment the reference. Return potential error code and the current count. */
tw_rc_try tw_rc_try_inc(tw_rc* rc) tw_fatr_nodsicard;
/* Decrement the reference. Return potential error code and the current count. */
tw_rc_try tw_rc_try_dec(tw_rc* rc) tw_fatr_nodsicard;
/* Increment the reference and return the new count.
 * No safety provided against overflows and death protection. */
#define tw_rc_inc(rc) _tw_rc_inc(rc, tw_location)
/* Decrement the reference and return the new count.
 * No safety provided against underflows and death protection. */
#define tw_rc_dec(rc) _tw_rc_dec(rc, tw_location)
/* Mark the RC as dead / invalid. */
void tw_rc_die(tw_rc* rc);
/* Check if the RC is dead. */
bool tw_rc_dead(const tw_rc* const rc) tw_fatr_nodsicard;
/* Revive the RC from death to a specific count. */
void tw_rc_revive(tw_rc* rc, const tw_rc_count count);

/* Decrement and mark for death if the RC is now `when`.
 * Returns the number of references or `TW_RC_COUNT_DEAD`. */
tw_rc_count tw_rc_dec_and_die(tw_rc* rc, const tw_rc_count when) tw_fatr_nodsicard;
/* Decrement and mark for death if the RC is now `when`.
 * Returns the number of references or `TW_RC_COUNT_DEAD`. */
tw_rc_try tw_rc_try_dec_and_die(tw_rc* rc, const tw_rc_count when) tw_fatr_nodsicard;

#ifdef TW_RC_CONF_NAME
#define _tw_rc_fmtspec_name "[%s]"
#define _tw_rc_fmtargs_name(rc) , (rc)->name
#else
#define _tw_rc_fmtspec_name
#define _tw_rc_fmtargs_name(rc)
#endif

tw_rc_count _tw_rc_get(const tw_rc* const rc);
tw_rc_count _tw_rc_inc(tw_rc* rc, const tw_loc loc);
tw_rc_count _tw_rc_dec(tw_rc* rc, const tw_loc loc);

#endif /* _TW_RC_H_ */
