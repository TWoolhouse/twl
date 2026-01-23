#ifndef _TW_HOT_HOST_H_
#define _TW_HOT_HOST_H_

#include "tc.h"
#include "hot.com.h"
#include "err.h"
#include "cf.h"
#include "mm.h"

/********** tw_hot_lib **********/

#define tw_hot_lib_fmt_spec __tw_hot_lib_fmt_spec
#define tw_hot_lib_fmt_args(lib) __tw_hot_lib_fmt_args(lib)

#ifdef TW_HOT_CONF_DEBUG_LIBRARY_NAME
#define __tw_hot_lib_name_fmt_spec "[%s]"
#define __tw_hot_lib_name_fmt_args(lib) , (lib)->name
#else
#define __tw_hot_lib_name_fmt_spec
#define __tw_hot_lib_name_fmt_args(lib)
#endif /* TW_HOT_CONF_DEBUG_LIBRARY_NAME */

typedef struct __tw_hot_lib tw_hot_lib;

typedef void (*tw_hot_lib_fn)(void);

tw_err tw_hot_lib_init(tw_hot_lib* lib, const char* name);
tw_err tw_hot_lib_fini(tw_hot_lib* lib);
tw_err tw_hot_lib_func(tw_hot_lib* lib, const char* name, tw_hot_lib_fn* func);

#if TW_TC_OS == TW_TC_OS_WINDOWS

#define __tw_hot_lib_fmt_spec "tw_hot_lib<%p>" __tw_hot_lib_name_fmt_spec
#define __tw_hot_lib_fmt_args(lib) (lib)->handle __tw_hot_lib_name_fmt_args(lib)

struct __tw_hot_lib {
	void* handle;
#ifdef TW_HOT_CONF_DEBUG_LIBRARY_NAME
	const char* name;
#endif /* TW_HOT_CONF_DEBUG_LIBRARY_NAME */
};

#endif /* TW_TC_OS */

/********** tw_hot_api **********/

typedef tw_hot_lib_fn* tw_hot_api_generic;
typedef struct {
	const char* name;
	tw_hot_flag flags;
} tw_hot_api_lut;

tw_err tw_hot_api_bind(tw_hot_lib* lib, tw_hot_api_generic api, const tw_hot_api_lut* lut, size_t len,
					   const tw_loc loc);

#define TW_HOT_API_REGISTRY(name_, ...) \
	typedef struct name_ {              \
		__VA_ARGS__                     \
		tw_dummy_member;                \
	} name_;                            \
	static tw_err name_##_bind(tw_hot_lib* lib, name_* api, const tw_loc loc)

#define TW_HOT_X_API_REGISTRY(flags_, ret_, name_, ...)                      \
	tw_static_assert(sizeof(ret_ (*)(__VA_ARGS__)) == sizeof(tw_hot_lib_fn), \
					 "'" #name_ "' cannot be stored as a tw_hot_lib_fn");    \
	ret_ (*name_)(__VA_ARGS__);

#define TW_HOT_API_LUT(api_, name_, ...)                                                              \
	static const tw_hot_api_lut name_[] = { tw_expand(__VA_ARGS__) };                                 \
	static tw_err api_##_bind(tw_hot_lib* lib, api_* api, const tw_loc loc) {                         \
		return tw_hot_api_bind(lib, tw_cast(tw_hot_api_generic, api), name_, tw_arr_len(name_), loc); \
	}

#define TW_HOT_X_API_LUT(flags_, ret_, name_, ...) { .name = #name_, .flags = (flags_) },

/********** tw_hot_module **********/

#define __TW_HOT_MODULE_API                                                 \
	X(tw_hot_flag_required, void, __tw_hot_brg_meta, __tw_hot_module_meta*) \
	X(tw_hot_flag_required, void, __tw_hot_brg_bind, void*)                 \
	X(tw_hot_flag_optional, void, __tw_hot_brg_load, void)                  \
	X(tw_hot_flag_optional, void, __tw_hot_brg_suspend, void)               \
	X(tw_hot_flag_optional, void, __tw_hot_brg_resume, void)                \
	X(tw_hot_flag_optional, void, __tw_hot_brg_unload, void)

#define X TW_HOT_X_API_REGISTRY
TW_HOT_API_REGISTRY(__tw_hot_module_api, __TW_HOT_MODULE_API);
#undef X

#define X TW_HOT_X_API_LUT
TW_HOT_API_LUT(__tw_hot_module_api, __tw_hot_module_lut, __TW_HOT_MODULE_API);
#undef X

#define tw_hot_module_fmt_spec "tw_hot_module<%s>[%s]{lib = " tw_hot_lib_fmt_spec "}"
#define tw_hot_module_fmt_args(module) \
	(module)->name, tw_hot_module_state_str((module)->state), tw_hot_lib_fmt_args(&(module)->lib)

#define _TW_HOT_MODULE_STATE_ \
	X(unloaded)               \
	X(loaded)                 \
	X(suspended)

typedef enum {
#define X(name) tw_hot_module_state_##name,
	_TW_HOT_MODULE_STATE_
#undef X
} tw_hot_module_state;

const char* tw_hot_module_state_str(const tw_hot_module_state state);
typedef struct __tw_hot_module tw_hot_module;
typedef tw_err (*tw_hot_module_fn_load)(tw_hot_module* module, void* priv, const tw_loc loc);
typedef tw_err (*tw_hot_module_fn_resume)(tw_hot_module* module, void* priv, const tw_loc loc);

typedef struct {
	void* priv;
	tw_hot_module_fn_load load;
	tw_hot_module_fn_resume resume;
} tw_hot_module_callbacks;

struct __tw_hot_module {
	const char* name;
	tw_hot_lib lib;
	__tw_hot_module_api api;
	__tw_hot_module_meta info;
	tw_mm_allocator allocator;
	// Library data that persists between loads.
	void* persistant;
	// Callbacks for module events from the host side.
	// Library callbacks are registered through the module's API.
	tw_hot_module_callbacks callbacks;
	tw_hot_module_state state;
};

void tw_hot_module_init(tw_hot_module* module, const char* name, tw_mm_allocator allocator, const tw_loc loc);
void tw_hot_module_init_callback(tw_hot_module* module, tw_hot_module_callbacks* callbacks);
void tw_hot_module_fini(tw_hot_module* module, const tw_loc loc);

tw_err tw_hot_module_load(tw_hot_module* module, const tw_loc loc);
tw_err tw_hot_module_suspend(tw_hot_module* module, const tw_loc loc);
tw_err tw_hot_module_resume(tw_hot_module* module, const tw_loc loc);
tw_err tw_hot_module_unload(tw_hot_module* module, const tw_loc loc);

tw_err tw_hot_module_reload(tw_hot_module* module, bool clear, const tw_loc loc);

/********** tw_hot_plugin **********/

#define TW_HOT_PLUGIN(name_, api_)                                                                    \
	typedef struct name_ {                                                                            \
		tw_hot_module module;                                                                         \
		api_ api;                                                                                     \
	} name_;                                                                                          \
	tw_err __tw_hot_plugin__##name_(tw_hot_module* module, void* priv, const tw_loc loc) {            \
		name_* plugin = priv;                                                                         \
		return api_##_bind(&module->lib, &plugin->api, loc);                                          \
	}                                                                                                 \
	void name_##_init(name_* plugin, const char* name, tw_mm_allocator allocator, const tw_loc loc) { \
		tw_hot_module_init(&plugin->module, name, allocator, loc);                                    \
		tw_hot_module_callbacks callbacks = {                                                         \
			.priv = plugin,                                                                           \
			.load = __tw_hot_plugin__##name_,                                                         \
			.resume = __tw_hot_plugin__##name_,                                                       \
		};                                                                                            \
		tw_hot_module_init_callback(&plugin->module, &callbacks);                                     \
	}                                                                                                 \
	void name_##_fini(name_* plugin, const tw_loc loc) {                                              \
		tw_hot_module_fini(&plugin->module, loc);                                                     \
	}

#endif /* _TW_HOT_HOST_H_ */
