#ifndef _TW_OS_WIN_H_
#define _TW_OS_WIN_H_

#include "twdef.h"
#include <Windows.h>

#define tw_os_err_fmt_spec "Win<%u>(%s)"
#define tw_os_err_fmt_args(err_code) (err_code), tw_os_err_str(err_code)

char* tw_os_err_str(DWORD err_code);

#endif // _TW_OS_WIN_H_
