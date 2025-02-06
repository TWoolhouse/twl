#ifndef _TW_HOT_LIB_H_
#define _TW_HOT_LIB_H_

#include "hot.com.h"
#include "tc.h"
#include "err.h"

typedef struct {
	size_t version;
} tw_hot_config;

#if TW_TC_COMPILER == TW_TC_COMPILER_MSVC
#define TW_HOT_EXPOSE __declspec(dllexport)
#else
#error "Unsupported compiler"
#define TW_HOT_EXPOSE __attribute__((visibility("default")))
#endif /* TW_TC_COMPILER */

#define TW_HOT_EXPOSE_API(...) __VA_ARGS__
#define TW_HOT_X_EXPOSE_API(flags_, ret_, name_, ...) TW_HOT_EXPOSE ret_ name_(__VA_ARGS__);

#define TW_HOT_EXPOSE_MODULE(ctx_type_, ctx_name_, config_)            \
	static ctx_type_* ctx_name_ = NULL;                                \
	TW_HOT_EXPOSE void __tw_hot_brg_meta(__tw_hot_module_meta* info) { \
		info->version = (config_).version;                             \
		info->size = sizeof(ctx_type_);                                \
	}                                                                  \
	TW_HOT_EXPOSE void __tw_hot_brg_bind(ctx_type_* ptr) {             \
		ctx_name_ = ptr;                                               \
	}

#define TW_HOT_EXPOSE_MODULE_ON_LOAD() TW_HOT_EXPOSE void __tw_hot_brg_load(void)
#define TW_HOT_EXPOSE_MODULE_ON_SUSPEND() TW_HOT_EXPOSE void __tw_hot_brg_suspend(void)
#define TW_HOT_EXPOSE_MODULE_ON_RESUME() TW_HOT_EXPOSE void __tw_hot_brg_resume(void)
#define TW_HOT_EXPOSE_MODULE_ON_UNLOAD() TW_HOT_EXPOSE void __tw_hot_brg_unload(void)

#endif /* _TW_HOT_LIB_H_ */
