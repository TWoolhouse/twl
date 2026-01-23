#include "cmd.h"
#include "cf.h"

#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
#include "os.win.h"
#include <Windows.h>
#include <io.h>
#include <stdio.h>

HANDLE __tw_cmd_redirect_file_as_handle(tw_cmd_redirect_file file, DWORD default_) {
	switch (file.type) {
	case tw_cmd_redirect_file_type_default:
		return GetStdHandle(default_);
	case tw_cmd_redirect_file_type_fd:
		return (HANDLE) _get_osfhandle(file.fd);
	case tw_cmd_redirect_file_type_handle:
		return file.handle;
	case tw_cmd_redirect_file_type_file:
		return (HANDLE) _get_osfhandle(_fileno(file.file));
	default:
		tw_unreachable("Invalid file type for redirect");
		return NULL;
	}
}

tw_cmd_err __tw_cmd_process_get_exit_code_and_destroy(tw_cmd_process* proc) {
	DWORD exit_code = 0;
	BOOL success = GetExitCodeProcess(proc->os.hProcess, &exit_code);
	tw_cf_return_with_err_if_log_why(tw_cmd_err_os, success == FALSE, tw_bark_lvl_err,
									 "Unable to GetExitCodeProcess: " tw_os_err_fmt_spec,
									 tw_os_err_fmt_args(GetLastError()));

	proc->exit_code = exit_code;
	CloseHandle(proc->os.hProcess);
	CloseHandle(proc->os.hThread);

	proc->state = tw_cmd_process_state_done;
	return tw_cmd_err_ok;
}

#endif /* TW_TC_OS_FAMILY */

void tw_cmd_process_fini(tw_cmd_process* proc) {
	switch (proc->state) {
	case tw_cmd_process_state_unknown:
		tw_assert(false, "Process is not launched yet");
		break;
	case tw_cmd_process_state_active:
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
		TerminateProcess(proc->os.hProcess, UINT_MAX);
		CloseHandle(proc->os.hProcess);
		CloseHandle(proc->os.hThread);
#endif /* TW_TC_OS_FAMILY */
		break;
	case tw_cmd_process_state_done:
		break;
	}
}

tw_cmd_err tw_cmd_launch(tw_cmd* cmd, tw_cmd_process* proc) {
	proc->state = tw_cmd_process_state_unknown;
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
	STARTUPINFO startup_info = { 0 };
	startup_info.cb = sizeof(startup_info);
	startup_info.hStdInput = __tw_cmd_redirect_file_as_handle(cmd->redirect.std_in, STD_INPUT_HANDLE);
	startup_info.hStdOutput = __tw_cmd_redirect_file_as_handle(cmd->redirect.std_out, STD_OUTPUT_HANDLE);
	startup_info.hStdError = __tw_cmd_redirect_file_as_handle(cmd->redirect.std_err, STD_ERROR_HANDLE);
	startup_info.dwFlags = STARTF_USESTDHANDLES;

	BOOL success = CreateProcessA(NULL, cmd->args, NULL, NULL, TRUE, 0, NULL, cmd->cwd, &startup_info, &proc->os);
	tw_cf_return_with_err_if_log_why(tw_cmd_err_os, success == FALSE, tw_bark_lvl_err,
									 "Unable to CreateProcess: " tw_os_err_fmt_spec,
									 tw_os_err_fmt_args(GetLastError()));

	proc->state = tw_cmd_process_state_active;
	return tw_cmd_err_ok;

#else /* TW_TC_OS_FAMILY */
#error "Unsupported OS family"
#endif /* TW_TC_OS_FAMILY */
}

tw_cmd_err tw_cmd_process_poll(tw_cmd_process* proc) {
	if (proc->state == tw_cmd_process_state_done) {
		return tw_cmd_err_ok;
	}
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
	DWORD res = WaitForSingleObject(proc->os.hProcess, 0);
	if (res == WAIT_OBJECT_0) {
		return __tw_cmd_process_get_exit_code_and_destroy(proc);
	} else if (res == WAIT_TIMEOUT) {
		return tw_cmd_err_ok;
	} else {
		tw_cf_return_with_err_log_why(tw_cmd_err_os, tw_bark_lvl_err,
									  "Unable to WaitForSingleObject: " tw_os_err_fmt_spec,
									  tw_os_err_fmt_args(GetLastError()));
	}
#endif /* TW_TC_OS_FAMILY */
}

tw_cmd_err tw_cmd_process_wait(tw_cmd_process* proc) {
	if (proc->state == tw_cmd_process_state_done) {
		return tw_cmd_err_ok;
	}
#if TW_TC_OS_FAMILY == TW_TC_OS_FAMILY_WINDOWS
	DWORD res = WaitForSingleObject(proc->os.hProcess, INFINITE);
	tw_cf_return_with_err_if_log_why(tw_cmd_err_os, res == WAIT_FAILED, tw_bark_lvl_err,
									 "Unable to WaitForSingleObject: " tw_os_err_fmt_spec,
									 tw_os_err_fmt_args(GetLastError()));

	return __tw_cmd_process_get_exit_code_and_destroy(proc);
#else /* TW_TC_OS_FAMILY */
#error "Unsupported OS family"
#endif /* TW_TC_OS_FAMILY */
}
