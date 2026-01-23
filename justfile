set windows-shell := ["powershell", "-Command"]

default: build

# alias for build debug
[group("build")]
debug: (build "debug")
# alias for build release
[group("build")]
release: (build "release")

# target=debug|release
[group("build")]
build target="debug": (build-main target) (build-share target)

[group("test")]
test target="debug": (build-tw-lib target) (build-c target "example/test.c test/*.c" "bin/twl.lib")
	./bin/test.exe

# Build Targets

# main executable
[windows]
[group("build")]
build-main target: (build-coro target) (build-c target "example/main.c" "build/coro_msvc.obj")

# library
[windows]
[group("build")]
build-tw-lib target: (build-coro target) (build-c target "src/*.c" "build/coro_msvc.obj" "lib") (build-lib target "build/*.obj" "bin/twl.lib")

# coroutine asm obj
[windows]
[group("build")]
build-coro target: dirs (build-asm target "src/coro_msvc64.asm" "build/coro_msvc.obj")

# shared library
[windows]
[group("build")]
build-share target: (build-c target "example/share.c" "" "dll")

# Scripts
py := "uv run --script "

[group("codegen")]
control-flow:
	{{py}} script/cf.py
alias cf := control-flow

[group("codegen")]
header-only:
	{{py}} script/unify.py
alias one := header-only

[group("config")]
configure:
	{{py}} script/conf.py
alias cfg := configure

# Windows Compiler

cl_flags_native := "/arch:AVX512 /favor:AMD64 "
cl_flags_common := "" +\
	"/nologo " +\
	"/std:c17 " +\
	"/experimental:c11atomics " +\
	"/EHsc " +\
	"/Fo:build\\ " +\
	"/Fd:bin\\ " +\
	"/Fe:bin\\ " +\
	"/analyze " +\
	"/W4 " +\
	"/wd4200 " +\
	\
	"/Ibuild " +\
	"/Iinclude " +\
	"/Isrc " +\
	"/Itest " +\
	""
cl_flags_debug := cl_flags_common +\
	cl_flags_native +\
	"/Gs- " +\
	"/Od " +\
	"/Zi" +\
	""
cl_flags_release := cl_flags_common +\
	cl_flags_native +\
	"/O2 " +\
	"/Oy " +\
	"/Ot " +\
	"/Oi " +\
	"/Zo- " +\
	"/GF " +\
	"/GL " +\
	""
link_flags_common := "user32.lib "
link_flags_debug := link_flags_common +\
	"/PROFILE " +\
	""
link_flags_release := link_flags_common

ml64_flags_debug := "/Zi "
ml64_flags_release := ""

[windows]
[private]
build-lib target src dst: dirs
	lib /nologo /libpath:build {{src}} /out:{{dst}}

[windows]
[private]
[group("build")]
build-c target src link libtype="exe": dirs
	cl {{if target == "debug" {cl_flags_debug} else {cl_flags_release} }} {{if libtype == "lib" {"/c"} else {""} }} {{if libtype == "dll" {if target == "debug" {"/LDd"} else {"/LD"} } else {""} }} {{src}} /link {{if target == "debug" {link_flags_debug} else {link_flags_release} }} {{link}}

[windows]
[private]
[group("build")]
build-asm target src dst:
	ml64 /nologo /c {{if target == "debug" {ml64_flags_debug} else {ml64_flags_release} }} "/Fo{{dst}}" {{src}}

# Create directories

[private]
dirs: (mkdir "build") (mkdir "bin")

[windows]
[private]
@mkdir path:
	{{if path_exists(path) != "true" { f"echo 'mkdir {{path}}'" } else {""} }}
	If(!(test-path -PathType container {{path}})) { New-Item -ItemType Directory -Path {{path}} | Out-Null }
