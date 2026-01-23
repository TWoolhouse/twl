#include "os.win.h"
#include <windows.h>
#include <string.h>

char* tw_os_err_str(DWORD err_code) {
	static char err_buf[4096];
	DWORD msg_len = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, err_code,
								   MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), err_buf, sizeof(err_buf), NULL);
	if (msg_len == 0) {
		static const char unknown[] = "Unknown error";
		strncpy_s(err_buf, sizeof(err_buf), unknown, sizeof(unknown) - 1);
		return err_buf;
	}

	// Trim trailing whitespace
	while (msg_len && isspace(err_buf[msg_len - 1])) {
		err_buf[--msg_len] = '\0';
	}
	return err_buf;
}
