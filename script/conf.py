import argparse
import enum
import re
from collections.abc import Iterable, Iterator
from dataclasses import dataclass
from pathlib import Path

PATH = Path(__file__).parent.parent

MARKER_OPTS = "tw_autoconf_opts"
MARKER_CONF = "tw_autoconfig"


def re_opts() -> re.Pattern:
    return re.compile(
        rf"#ifdef\s+{MARKER_OPTS}\s+(.*?)\s+#endif\s+/\*\s*{MARKER_OPTS}\s*\*/",
        re.DOTALL | re.MULTILINE | re.IGNORECASE,
    )


def re_conf() -> re.Pattern:
    return re.compile(
        rf"(#ifndef\s+{MARKER_CONF}\s+)(.*?)(\s+#endif\s+/\*\s*{MARKER_CONF}\s*\*/)",
        re.DOTALL | re.MULTILINE | re.IGNORECASE,
    )


def re_confline() -> re.Pattern:
    return re.compile(r"tw_autoconf(.*?):\s*(.*)\s*", re.IGNORECASE)


RE_CONFLINE = re_confline()


class Variant(enum.StrEnum):
    BOOL = "bool"
    VALUE = "value"
    ENUM = "enum"


class Flag(enum.StrEnum):
    REQUIRED = "req"
    NULLABLE = "nullable"


@dataclass(kw_only=True)
class Option:
    name: str
    var: Variant
    value: str
    flags: set[Flag]
    config: dict[str, str]
    comments: list[str]

    def c_comments(self) -> list[str]:
        return [f"// {comment}" for comment in self.comments]


def parse_option(lines: list[str]) -> Option:
    define = lines[-1].strip().split(maxsplit=3)[1:]
    if len(define) == 1:
        define_name, define_value = define[0], ""
    else:
        define_name, define_value = define

    commented = []
    for line in lines:
        sline = line.lstrip()
        if sline.startswith("//"):
            commented.append(sline[2:].strip())

    comments = []
    config: dict[str, str] = {}
    for comment in commented:
        if (m := RE_CONFLINE.search(comment)) is None:
            comments.append(comment)
            continue
        config[m.group(1).strip().lower()] = m.group(2)

    if "" not in config:
        raise ValueError(f"No variant specified for {define_name}")
    variant = Variant(config[""].lower())

    flags: set[Flag] = (
        set() if (flag := config.get("flag")) is None else {Flag(f.strip()) for f in flag.lower().split(",")}
    )

    return Option(
        name=define_name,
        value=define_value,
        var=variant,
        flags=flags,
        config=config,
        comments=comments,
    )


def build_options(src: str) -> Iterator[Option]:
    buffer: list[str] = []
    lines = src.splitlines()
    for line in lines:
        buffer.append(line)
        if line.lstrip().startswith("#define") and buffer:
            yield parse_option(buffer)
            buffer.clear()
    if buffer:
        yield parse_option(buffer)


def build_conf_dependencies(opt: Option) -> list[str]:
    if "depends" not in opt.config:
        return []

    def parse_condition(cond: str) -> str:
        # TODO: Support equality checking
        return cond.strip()

    conditions = [parse_condition(c) for c in opt.config["depends"].split(",")]
    lines: list[str] = ["", "// Dependencies", f"#if {opt.name}__on == 1"]

    for cond in conditions:
        p = [
            f"#if ({cond}__on != 1) && defined({cond}__user)",
            f"#error {opt.name} depends on {cond}!",
            f"#endif /* ({cond}__on != 1) && defined({cond}__user) */",
        ]
        lines.extend(p)
    lines.append(f"#endif /* {opt.name}__on == 1 */")

    return lines


def build_conf_bool(opt: Option) -> list[str]:
    if Flag.REQUIRED in opt.flags:
        top = [*opt.c_comments()]
        default = [f"#error {opt.name} is not defined"]
    else:
        default_on = opt.value.lower() not in ("", "0", "false", "n", "no")
        if default_on:
            top: list[str] = []
            bot = [*opt.c_comments(), f"#define {opt.name} 1"]
        else:
            top = [*opt.c_comments()]
            bot = [f"// #define {opt.name}"]

        default = [
            *bot,
            f"#define {opt.name}__on {int(default_on)}",
        ]
    return [
        f"#ifdef {opt.name}",
        f"#define {opt.name}__user 1",
        f"#if {opt.name} == 0",
        f"#undef {opt.name}",
        f"// #define {opt.name}",
        f"#define {opt.name}__on 0",
        f"#else /* {opt.name} == 0 */",
        f"#undef {opt.name}",
        *top,
        f"#define {opt.name} 1",
        f"#define {opt.name}__on 1",
        f"#endif /* {opt.name} == 0 */",
        f"#else /* {opt.name} */",
        *default,
        f"#endif /* {opt.name} */",
    ]


def build_conf_value(opt: Option) -> list[str]:
    if Flag.NULLABLE in opt.flags and Flag.REQUIRED in opt.flags:
        raise ValueError(f"Option {opt.name} cannot be both nullable and required")

    default = [f"#error {opt.name} is not defined"] if Flag.REQUIRED in opt.flags else []
    if opt.value in (""):
        if not default:
            default = [
                *opt.c_comments(),
                f"// #define {opt.name}",
                f"#define {opt.name}__on 0",
            ]
        if Flag.NULLABLE in opt.flags:
            return [
                f"#ifdef {opt.name}",
                f"#define {opt.name}__user 1",
                f"#if {opt.name} == 0",
                f"#undef {opt.name}",
                f"// #define {opt.name}",
                f"#define {opt.name}__on 0",
                f"#else /* {opt.name} == 0 */",
                f"#define {opt.name}__on 1",
                f"#endif /* {opt.name} == 0 */",
                f"#else /* {opt.name} */",
                *default,
                f"#endif /* {opt.name} */",
            ]
        return [
            f"#ifdef {opt.name}",
            f"#define {opt.name}__user 1",
            f"#define {opt.name}__on 1",
            f"#else /* {opt.name} */",
            *default,
            f"#endif /* {opt.name} */",
        ]
    default = [
        *opt.c_comments(),
        f"#define {opt.name} {opt.value}",
        f"#define {opt.name}__on 1",
    ]
    if Flag.NULLABLE in opt.flags:
        return [
            f"#ifdef {opt.name}",
            f"#define {opt.name}__user 1",
            f"#if {opt.name} == 0",
            f"#undef {opt.name}",
            f"// #define {opt.name}",
            f"#define {opt.name}__on 0",
            f"#else /* {opt.name} == 0 */",
            f"#define {opt.name}__on 1",
            f"#endif /* {opt.name} == 0 */",
            f"#else /* {opt.name} */",
            *default,
            f"#endif /* {opt.name} */",
        ]
    return [
        f"#ifdef {opt.name}",
        f"#define {opt.name}__user 1",
        f"#define {opt.name}__on 1",
        f"#else /* {opt.name} */",
        *default,
        f"#endif /* {opt.name} */",
    ]


def build_conf_enum(opt: Option) -> list[str]:
    def variant_name(variant: str) -> str:
        return variant.strip().upper().replace(" ", "_")

    def decode_variant(variant: str) -> tuple[str, str]:
        res = variant.split("=", 1)
        if len(res) == 1:
            return res[0], ""
        return variant_name(res[0]), res[1].strip()

    if "variants" not in opt.config:
        raise ValueError(f"No variants specified for {opt.name}")

    if opt.value != "":
        opt.value = f"{opt.name}_{variant_name(opt.value)}"
    base = build_conf_value(opt)
    variants = [decode_variant(v) for v in opt.config["variants"].split(",")]
    if len({v[0] for v in variants}) != len(variants):
        raise ValueError(f"Duplicate variants in {opt.name}")

    decl_variants = [
        line
        for i, (variant, desc) in enumerate(variants)
        for line in (f"// {desc}", f"#define {opt.name}_{variant} {i}")
    ]
    decl_variants.append(f"// Number of {opt.name}_* variants")
    decl_variants.append(f"#define {opt.name}__count {len(variants)}")

    val_var = [
        f"#if ({opt.name} < 0) || ({opt.name} >= {opt.name}__count)",
        f"#error {opt.name} is not a valid {opt.name}_* value",
        f"#endif /* {opt.name} */",
    ]

    return [
        *decl_variants,
        "",
        *base,
        "",
        *val_var,
    ]


def build_conf(opt: Option) -> list[str]:
    print(f"\t{opt.name}")
    deps = build_conf_dependencies(opt)
    if opt.var == Variant.BOOL:
        lines = build_conf_bool(opt)
    elif opt.var == Variant.VALUE:
        lines = build_conf_value(opt)
    elif opt.var == Variant.ENUM:
        lines = build_conf_enum(opt)
    else:
        raise ValueError(f"Invalid variant {opt.var} for {opt.name}")

    return lines + deps


def build_confs(opts: Iterable[Option]) -> Iterator[str]:
    for opt in opts:
        conf = build_conf(opt)
        name = f" {opt.name} "
        marker = f"/* {name:{'='}^74} */"
        conf.insert(0, marker)
        conf.append(marker)
        yield "\n".join(i.strip() for i in conf)


def build(path: Path):
    file = path.read_text()
    if (m := re_opts().search(file)) is None:
        return
    opts = list(build_options(m[1]))
    confs = "\n\n".join(build_confs(opts))

    out = re_conf().sub(lambda m: f"{m[1].strip()}\n\n{confs}\n\n{m[3].strip()}", file)
    path.write_text(out)
    print(f"Options: {len(opts)}")


def revert(path: Path) -> None:
    out = re_conf().sub(lambda m: f"{m[1].strip()}\n\n/* None */\n\n{m[3].strip()}", path.read_text())
    path.write_text(out)


def main():
    args = cli()
    func = revert if args.clean else build
    for path_conf in (PATH / "include").glob("*.conf.h"):
        print(path_conf)
        func(path_conf)


def cli() -> argparse.Namespace:
    parser = argparse.ArgumentParser()
    parser.add_argument("--clean", action="store_true", help="Revert all changes made by this script.")
    return parser.parse_args()


if __name__ == "__main__":
    main()
