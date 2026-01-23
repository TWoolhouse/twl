#ifndef _TW_CMD_H_
#define _TW_CMD_H_

#include "twdef.h"
#include "tc.h"
#include "err.h"
#include "str.h"
#include <stdio.h>

#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
#include <Windows.h>
#include <processthreadsapi.h>
#endif /* TW_TC_OS_FAMILY */

#define _TW_CMD_ERR_LIST_ \
	X(ok)                 \
	X(os)                 \
	X(pending)

typedef enum {
#define X(name) tw_cmd_err_##name = tw_err_##name,
	_TW_CMD_ERR_LIST_
#undef X
} tw_cmd_err;

typedef enum {
	tw_cmd_redirect_file_type_default,
	tw_cmd_redirect_file_type_file,
	tw_cmd_redirect_file_type_fd,
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
	tw_cmd_redirect_file_type_handle
#endif /* TW_TC_OS_FAMILY */
} tw_cmd_redirect_file_type;

typedef struct {
	tw_cmd_redirect_file_type type;
	union {
		FILE* file;
		int fd;
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
		HANDLE handle;
#endif /* TW_TC_OS_FAMILY */
	};
} tw_cmd_redirect_file;

typedef struct {
	tw_cmd_redirect_file std_in;
	tw_cmd_redirect_file std_out;
	tw_cmd_redirect_file std_err;
} tw_cmd_redirect;

typedef struct {
	char* args;
	char* cwd;
	tw_cmd_redirect redirect;
} tw_cmd;

typedef enum {
	tw_cmd_process_state_unknown,
	tw_cmd_process_state_active,
	tw_cmd_process_state_done,
} tw_cmd_process_state;

typedef struct {
	uint32_t exit_code;
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
	PROCESS_INFORMATION os;
#else
#error "Unsupported OS family"
#endif /* TW_TC_OS_FAMILY */
	tw_cmd_process_state state;
} tw_cmd_process;

tw_cmd_err tw_cmd_launch(tw_cmd* cmd, tw_cmd_process* proc);

void tw_cmd_process_fini(tw_cmd_process* proc);
tw_cmd_err tw_cmd_process_poll(tw_cmd_process* proc);
tw_cmd_err tw_cmd_process_wait(tw_cmd_process* proc);

#endif /* _TW_CMD_H_ */
