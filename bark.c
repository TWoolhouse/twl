#include "bark.h"

const char* tw_bark_lvl_str(tw_bark_lvl lvl) {
	switch (lvl) {
	case tw_bark_lvl_fatal:
		return "FATAL";
	case tw_bark_lvl_err:
		return "ERROR";
	case tw_bark_lvl_warn:
		return "WARN";
	case tw_bark_lvl_info:
		return "INFO";
	case tw_bark_lvl_dbg:
		return "DEBUG";
	default:
		return "???";
	}
}

void _tw_bark_lvl_at(const tw_loc loc, const tw_loc locc, tw_bark_lvl lvl, const char* fmt, ...) {
	if (tw_loc_eq(loc, locc)) {
		printf("[%5s] " tw_loc_fmt_spec " ", tw_bark_lvl_str(lvl), tw_loc_fmt_args(loc));
	} else {
		printf("[%5s] " tw_loc_fmt_spec " -> " tw_loc_fmt_spec " ", tw_bark_lvl_str(lvl), tw_loc_fmt_args(locc),
			   tw_loc_fmt_args(loc));
	}

	va_list args;
	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);
	printf("\n");
}
