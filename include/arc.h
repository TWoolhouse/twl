#ifndef _TW_ARC_H_
#define _TW_ARC_H_

#include "rc.h"
#include "atom.h"

typedef atomic_size_t _tw_arc_count;
tw_static_assert(sizeof(_tw_arc_count) == sizeof(tw_rc_count), "_tw_arc_count and tw_rc_count must be the same size");

/* Atomic Reference Count
 * Note: thread safe version of `tw_rc` */
typedef struct {
	_tw_arc_count references;
#ifdef TW_RC_CONF_NAME
	const char* name;
#endif
} tw_arc;

#define tw_arc_fmt_spec "tw_arc<%p>" _tw_rc_fmtspec_name "(%u)"
#define tw_arc_fmt_args(arc) arc _tw_rc_fmtargs_name(arc), _tw_arc_get(arc)

/* Initialise a new ARC */
tw_arc tw_arc_new(const char* const name) tw_fatr_nodsicard;
/* Initialise an existing ARC */
void tw_arc_init(tw_arc* arc, const char* const name);
/* Get the current number of active references */
tw_rc_count tw_arc_get(const tw_arc* const arc) tw_fatr_nodsicard;
/* Set the reference count */
void tw_arc_set(tw_arc* arc, const tw_rc_count value);
/* Increment the reference. Return potential error code and the current count. */
tw_rc_try tw_arc_try_inc(tw_arc* arc) tw_fatr_nodsicard;
/* Decrement the reference. Return potential error code and the current count. */
tw_rc_try tw_arc_try_dec(tw_arc* arc) tw_fatr_nodsicard;
/* Increment the reference and return the new count.
 * No safety provided against overflows and death protection. */
#define tw_arc_inc(arc) _tw_arc_inc(arc, tw_location)
/* Decrement the reference and return the new count.
 * No safety provided against underflows and death protection. */
#define tw_arc_dec(arc) _tw_arc_dec(arc, tw_location)
/* Mark the ARC as dead / invalid. */
void tw_arc_die(tw_arc* arc);
/* Check if the ARC is dead. */
bool tw_arc_dead(const tw_arc* const arc) tw_fatr_nodsicard;
/* Revive the ARC from death to a specific count. */
void tw_arc_revive(tw_arc* arc, const tw_rc_count count);

/* Decrement and mark for death if the ARC is now `when`.
 * Returns the number of references or `TW_ARC_COUNT_DEAD`. */
tw_rc_count tw_arc_dec_and_die(tw_arc* arc, const tw_rc_count when) tw_fatr_nodsicard;
/* Decrement and mark for death if the ARC is now `when`.
 * Returns the number of references or `TW_ARC_COUNT_DEAD`. */
tw_rc_try tw_arc_try_dec_and_die(tw_arc* arc, const tw_rc_count when) tw_fatr_nodsicard;

tw_rc_count _tw_arc_inc(tw_arc* arc, const tw_loc loc);
tw_rc_count _tw_arc_dec(tw_arc* arc, const tw_loc loc);
tw_rc_count _tw_arc_get(const tw_arc* const arc);

#endif /* _TW_ARC_H_ */
