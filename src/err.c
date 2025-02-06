#include "err.h"

const char* tw_err_str_name(tw_err err) {
	switch (err) {
#define X(name)         \
	case tw_err_##name: \
		return #name;
		_TW_ERR_LIST_
#undef X
	default:
		return "???";
	}
}
