#include "hot.host.h"

/********** tw_hot_lib **********/

#if TW_TC_OS == TW_TC_OS_WINDOWS
#define NOMINMAX
#include <Windows.h>
#undef NOMINMAX
// #include <libloaderapi.h>
// #include <errhandlingapi.h>

tw_err tw_hot_lib_init(tw_hot_lib* lib, const char* name) {
#ifdef TW_HOT_CONF_DEBUG_LIBRARY_NAME
	lib->name = name;
#endif /* TW_HOT_CONF_DEBUG_LIBRARY_NAME */
	lib->handle = LoadLibrary(name);
	tw_cf_return_with_err_if_null(tw_err_os, lib->handle);
	return tw_err_ok;
}

tw_err tw_hot_lib_fini(tw_hot_lib* lib) {
	BOOL res = FreeLibrary(lib->handle);
	tw_cf_return_with_err_if(tw_err_os, res == 0);
	return tw_err_ok;
}

tw_err tw_hot_lib_func(tw_hot_lib* lib, const char* name, tw_hot_lib_fn* func) {
	tw_static_assert(sizeof(tw_hot_lib_fn) == sizeof(FARPROC), "tw_hot_lib_fn size mismatch.");
	*func = (tw_hot_lib_fn) GetProcAddress(lib->handle, name);
	tw_cf_return_with_err_if_null(tw_err_os, *func);
	return tw_err_ok;
}

#endif /* TW_TC_OS */

/********** tw_hot_api **********/

tw_err tw_hot_api_bind(tw_hot_lib* lib, tw_hot_api_generic api, const tw_hot_api_lut* lut, size_t len,
					   const tw_loc loc) {
	tw_err err;
	for (size_t i = 0; i < len; i++) {
		api[i] = NULL;
		err = tw_hot_lib_func(lib, lut[i].name, &api[i]);
		if ((lut[i].flags & tw_hot_flag_optional) != tw_hot_flag_optional) {
			tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc,
													"failed to bind '%s' from " tw_hot_lib_fmt_spec, lut[i].name,
													tw_hot_lib_fmt_args(lib));
		}
	}
	return tw_err_ok;
}

/********** tw_hot_module **********/

const char* tw_hot_module_state_str(const tw_hot_module_state state) {
	static const char* string[] = {
#define X(name) #name,
		_TW_HOT_MODULE_STATE_
#undef X
	};
	return string[state];
}

void tw_hot_module_init(tw_hot_module* module, const char* name, tw_mm_allocator allocator, const tw_loc loc) {
	tw_unused(loc);
	module->name = name;
	module->persistant = NULL;
	module->allocator = allocator;
	module->state = tw_hot_module_state_unloaded;
}

void tw_hot_module_init_callback(tw_hot_module* module, tw_hot_module_callbacks* callbacks) {
	module->callbacks = *callbacks;
}

void tw_hot_module_fini(tw_hot_module* module, const tw_loc loc) {
	tw_hot_module_unload(module, loc);
}

tw_err __tw_hot_module_migrate(tw_hot_module* module, __tw_hot_module_meta* old, __tw_hot_module_meta* new,
							   const tw_loc loc) {
	if (old->size < new->size) {
		tw_bark_info_at(loc, "migrating module: " tw_hot_module_fmt_spec " from %zu -> %zu bytes",
						tw_hot_module_fmt_args(module), old->size, new->size);
		void* data = tw_mm_alloc(new->size, tw_mm_flag_none, module->allocator, loc);
		memcpy(data, module->persistant, old->size);
		tw_mm_free(module->persistant, tw_mm_flag_none, module->allocator, loc);
		module->persistant = data;
	} else if (old->size > new->size) {
		tw_bark_info_at(loc,
						"migrating module: " tw_hot_module_fmt_spec " from %zu -> %zu bytes. Retaining extra data.",
						tw_hot_module_fmt_args(module), old->size, new->size);
	}

	if (old->version != new->version) {
		tw_bark_info_at(loc, "migrating module: " tw_hot_module_fmt_spec " from version %zu -> %zu",
						tw_hot_module_fmt_args(module), old->version, new->version);
	}

	return tw_err_ok;
}

tw_err __tw_hot_module_load(tw_hot_module* module, const tw_loc loc) {
	tw_err err;

	err = tw_hot_lib_init(&module->lib, module->name);
	tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc, "failed to load lib: " tw_hot_module_fmt_spec,
											tw_hot_module_fmt_args(module));

	err = __tw_hot_module_api_bind(&module->lib, &module->api, loc);
	tw_cf_goto_if_err_log_at_why(err_lib_, err, tw_bark_lvl_err, loc,
								 "failed to bind module api: " tw_hot_module_fmt_spec, tw_hot_module_fmt_args(module));

	module->api.__tw_hot_brg_meta(&module->info);
	module->persistant = tw_mm_alloc(module->info.size, tw_mm_flag_none, module->allocator, loc);
	tw_cf_goto_if_null_log_at_why(err_lib_, module->persistant, tw_bark_lvl_err, tw_err_nomem, loc,
								  "failed to allocate module persistant: " tw_hot_module_fmt_spec,
								  tw_hot_module_fmt_args(module));

	module->api.__tw_hot_brg_bind(module->persistant);
	module->state = tw_hot_module_state_loaded;

	if (module->api.__tw_hot_brg_load)
		module->api.__tw_hot_brg_load();
	if (module->callbacks.load) {
		module->callbacks.load(module, module->callbacks.priv, loc);
		tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc,
												"module host callback.load failed: " tw_hot_module_fmt_spec,
												tw_hot_module_fmt_args(module));
	}

	return tw_err_ok;

err_lib_:
	tw_err err2 = tw_hot_lib_fini(&module->lib);
	tw_cf_return_with_err_if_err_log_at_why(err2, tw_bark_lvl_err, loc, "failed to unload lib: " tw_hot_module_fmt_spec,
											tw_hot_module_fmt_args(module));

	return err;
}

tw_err __tw_hot_module_suspend(tw_hot_module* module, bool unload, const tw_loc loc) {
	if (module->api.__tw_hot_brg_suspend)
		module->api.__tw_hot_brg_suspend();
	if (unload && module->api.__tw_hot_brg_unload)
		module->api.__tw_hot_brg_unload();

	tw_err err = tw_hot_lib_fini(&module->lib);
	tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc, "failed to unload lib: " tw_hot_module_fmt_spec,
											tw_hot_module_fmt_args(module));

	module->state = tw_hot_module_state_suspended;
	return tw_err_ok;
}

tw_err __tw_hot_module_resume(tw_hot_module* module, const tw_loc loc) {
	tw_err err;

	err = tw_hot_lib_init(&module->lib, module->name);
	tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc, "failed to load lib: " tw_hot_module_fmt_spec,
											tw_hot_module_fmt_args(module));

	err = __tw_hot_module_api_bind(&module->lib, &module->api, loc);
	tw_cf_goto_if_err_log_at_why(err_lib_, err, tw_bark_lvl_err, loc,
								 "failed to bind module api: " tw_hot_module_fmt_spec, tw_hot_module_fmt_args(module));

	__tw_hot_module_meta info_new = { 0 };
	module->api.__tw_hot_brg_meta(&info_new);
	err = __tw_hot_module_migrate(module, &module->info, &info_new, loc);
	tw_cf_goto_if_err_log_at_why(err_lib_, err, tw_bark_lvl_err, loc,
								 "failed to migrate module: " tw_hot_module_fmt_spec, tw_hot_module_fmt_args(module));
	module->info = info_new;

	module->api.__tw_hot_brg_bind(module->persistant);
	module->state = tw_hot_module_state_loaded;

	if (module->api.__tw_hot_brg_resume)
		module->api.__tw_hot_brg_resume();
	if (module->callbacks.resume) {
		err = module->callbacks.resume(module, module->callbacks.priv, loc);
		tw_cf_return_with_err_if_err_log_at_why(err, tw_bark_lvl_err, loc,
												"module host callback.resume failed: " tw_hot_module_fmt_spec,
												tw_hot_module_fmt_args(module));
	}

	return tw_err_ok;

err_lib_:
	tw_err err2 = tw_hot_lib_fini(&module->lib);
	tw_cf_return_with_err_if_err_log_at_why(err2, tw_bark_lvl_err, loc, "failed to unload lib: " tw_hot_module_fmt_spec,
											tw_hot_module_fmt_args(module));

	return err;
}

tw_err __tw_hot_module_unload(tw_hot_module* module, const tw_loc loc) {
	tw_mm_free(module->persistant, tw_mm_flag_none, module->allocator, loc);
	module->persistant = NULL;
	module->state = tw_hot_module_state_unloaded;

	return tw_err_ok;
}

tw_err tw_hot_module_load(tw_hot_module* module, const tw_loc loc) {
	switch (module->state) {
	case tw_hot_module_state_unloaded:
		return __tw_hot_module_load(module, loc);
	case tw_hot_module_state_suspended:
		return __tw_hot_module_resume(module, loc);
	case tw_hot_module_state_loaded:
		return tw_err_ok;
	}
	return tw_err_invalid;
}

tw_err tw_hot_module_suspend(tw_hot_module* module, const tw_loc loc) {
	switch (module->state) {
	case tw_hot_module_state_unloaded:
	case tw_hot_module_state_suspended:
		return tw_err_ok;
	case tw_hot_module_state_loaded:
		return __tw_hot_module_suspend(module, false, loc);
	}
	return tw_err_invalid;
}

tw_err tw_hot_module_resume(tw_hot_module* module, const tw_loc loc) {
	switch (module->state) {
	case tw_hot_module_state_unloaded:
		return __tw_hot_module_load(module, loc);
	case tw_hot_module_state_suspended:
		return __tw_hot_module_resume(module, loc);
	case tw_hot_module_state_loaded:
		return tw_err_ok;
	}
	return tw_err_invalid;
}

tw_err tw_hot_module_unload(tw_hot_module* module, const tw_loc loc) {
	switch (module->state) {
	case tw_hot_module_state_unloaded:
		return tw_err_ok;
	case tw_hot_module_state_suspended:
		if (module->api.__tw_hot_brg_unload)
			tw_bark_warn_at(
				loc,
				"module: " tw_hot_module_fmt_spec
				" is being unloaded while suspended. The module's unload hook cannot be called and may leak resources.",
				tw_hot_module_fmt_args(module));
		return __tw_hot_module_unload(module, loc);
	case tw_hot_module_state_loaded: {
		tw_err err = __tw_hot_module_suspend(module, true, loc);
		tw_cf_return_with_err_if_err(err);
		return __tw_hot_module_unload(module, loc);
	}
	}
	return tw_err_invalid;
}

tw_err tw_hot_module_reload(tw_hot_module* module, bool clear, const tw_loc loc) {
	tw_err err;
	if (clear) {
		err = tw_hot_module_unload(module, loc);
		tw_cf_return_with_err_if_err(err);
	} else {
		err = tw_hot_module_suspend(module, loc);
		tw_cf_return_with_err_if_err(err);
	}
	return tw_hot_module_resume(module, loc);
}
