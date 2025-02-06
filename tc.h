#ifndef _TW_TC_H_
#define _TW_TC_H_

/*********** TW_TC_COMPILER ***********/

#define TW_TC_COMPILER_GCC 1
#define TW_TC_COMPILER_MSVC 2
#define TW_TC_COMPILER_CLANG 3

#if defined(__clang__)
#define TW_TC_COMPILER TW_TC_COMPILER_CLANG
#elif defined(__GNUC__) || defined(__GNUG__)
#define TW_TC_COMPILER TW_TC_COMPILER_GCC
#elif defined(_MSC_VER)
#define TW_TC_COMPILER TW_TC_COMPILER_MSVC
#else
#define TW_TC_COMPILER TW_TC_COMPILER_UNKNOWN
#error "Unknown compiler"
#endif /* TW_TC_COMPILER */

/*********** TW_TC_OS ***********/

#define TW_TC_OS_WINDOWS 1
#define TW_TC_OS_LINUX 2
#define TW_TC_OS_ANDROID 3
#define TW_TC_OS_IOS 4
#define TW_TC_OS_MACOS 5
#define TW_TC_OS_UNIX 6
#define TW_TC_OS_POSIX 7

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
// Windows
#define TW_TC_OS TW_TC_OS_WINDOWS
#elif defined(__linux__) || defined(__gnu_linux__)
// Linux based
#if defined(__ANDROID__)
#define TW_TC_OS TW_TC_OS_ANDROID
#else
#define TW_TC_OS TW_TC_OS_LINUX
#endif
#elif defined(__unix__)
// Unix
#define TW_TC_OS TW_TC_OS_UNIX
#elif defined(_POSIX_VERSION)
// Posix
#define TW_TC_OS TW_TC_OS_POSIX
#elif defined(__APPLE__)
// Apple platforms
#define NOVA_OS_APPLE
#include <TargetConditionals.h>
#if defined(TARGET_OS_IPHONE) || defined(TARGET_IPHONE_SIMULATOR)
// iOS
#define TW_TC_OS TW_TC_OS_IOS
#elif defined(TARGET_OS_MAC)
#define TW_TC_OS TW_TC_OS_MACOS
#else
#error "Unknown Apple OS"
#endif
#else
// Error
#error "Unknown OS!"
#endif

/*********** TW_TC_OS_FAMILY ***********/

#define TW_TC_OS_FAMILY_WINDOWS 1
#define TW_TC_OS_FAMILY_UNIX 2
#define TW_TC_OS_FAMILY_APPLE 3

#if TW_TC_OS == TW_TC_OS_WINDOWS
#define TW_TC_OS_FAMILY TW_TC_OS_FAMILY_WINDOWS
#elif TW_TC_OS == TW_TC_OS_UNIX || TW_TC_OS == TW_TC_OS_LINUX || TW_TC_OS == TW_TC_OS_ANDROID
#define TW_TC_OS_FAMILY TW_TC_OS_FAMILY_UNIX
#elif TW_TC_OS == TW_TC_OS_IOS || TW_TC_OS == TW_TC_OS_MACOS
#define TW_TC_OS_FAMILY TW_TC_OS_FAMILY_APPLE
#else
#error "Unknown OS family"
#endif

/*********** TW_TC_ARCH ***********/

#define TW_TC_ARCH_X86 1
#define TW_TC_ARCH_X64 2
#define TW_TC_ARCH_ARM 3
#define TW_TC_ARCH_ARM64 4

// TODO: Determine the architecture

#endif /* _TW_TC_H_ */
