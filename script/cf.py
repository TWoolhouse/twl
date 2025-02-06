import itertools
from pathlib import Path
from typing import Self

PATH = Path(__file__).parent.parent
PATH_OUT = PATH / "include" / "cf.api.h"

segments = [
    ["", "goto", "return"],
    ["", "with", "with_err", "with_null"],
    ["", *[j for i in ["if", "if_null", "if_err"] for j in (i, f"{i}_then")]],
    ["", "log", "log_at", "log_why", "log_at_why"],
]


def func_name(segments: tuple[str, ...]) -> str:
    return "_".join(filter(None, segments))


def main() -> None:
    count = 0
    with PATH_OUT.open("w") as f:
        for func in itertools.product(*segments):
            builder = build_macro(func)
            src = builder.done()
            if not src:
                continue
            print(builder.name)
            f.write(src)
            f.write("\n\n")
            count += 1
    print(f"Built {count} functions")


class Builder:
    def __init__(self, segments: tuple[str, ...] | Self) -> None:
        if isinstance(segments, Builder):
            self.segments = segments.segments
            self.name = segments.name
        else:
            self.segments: tuple[str, ...] = segments
            self.name = func_name(self.segments)

        self.params: list[str] = []
        self.lines: list[str] = []

    def wrap(self, begin: str, end: str) -> Self:
        self.lines.insert(0, begin)
        self.lines.append(end)
        return self

    def begin(self, *begin: str) -> Self:
        for line in reversed(begin):
            self.lines.insert(0, line)
        return self

    def end(self, *end: str) -> Self:
        self.lines.extend(end)
        return self

    def require(self, *params: str) -> Self:
        for p in params:
            if p not in self.params:
                self.params.append(p)
        return self

    def child(self) -> Self:
        return self.__class__(self)

    def done(self) -> str:
        return " ".join(filter(None, self.lines))


def build_macro(segments: tuple[str, ...]) -> Builder:  # noqa: C901
    b = Builder(segments)
    flow, val, cond, log = b.segments
    b_flow: Builder | None = None
    b_log: Builder | None = None

    # Skip if we only have a conditional
    if cond == b.name:
        return b

    if "_then" in cond:
        b.begin("{ then; }")

    if flow:
        b_flow = b.child()
        if flow == "goto":
            b_flow.end("goto label;").require("label")
        elif flow == "return":
            if val == "with":
                b_flow.end("return val;").require("val")
            elif val == "with_err":
                b_flow.end("return err;").require("err")
            elif val == "with_null":
                b_flow.end("return NULL;")
            else:
                b_flow.end("return;")
        b.require(*b_flow.params)

    if val and "return" not in flow:
        if val == "with":
            b.begin("var = (val);").require("var", "val")
        elif val == "with_err":
            b.begin("var = (err);").require("var", "err")

    if log:
        b_log = build_logger(b.child())
        b.end(*b_log.lines)

    if b_flow:
        b.end(*b_flow.lines)

    if cond:
        then = False
        if cond.endswith("_then"):
            then = True
            cond = cond[: -len("_then")]
        if cond == "if":
            b.wrap("if (cond) {", "}").require("cond")
        elif cond == "if_null":
            b.wrap("if (tw_unlikely((ptr) == NULL)) {", "}").require("ptr")
        elif cond == "if_err":
            b.wrap("if (tw_unlikely((err) != tw_ok)) {", "}").require("err")

        if then:
            b.require("then")

    if b_log:
        b.require(*b_log.params)

    b.wrap("tw_expr({", "})")
    b.begin(f"#define tw_cf_{b.name}({', '.join(b.params)})")
    return b


def build_logger(b: Builder) -> Builder:
    _, _, _, log = b.segments

    if log == "log":
        b.begin("_tw_cf_log_at(lvl, err, tw_location);").require("lvl", "err")
    elif log == "log_at":
        b.begin("_tw_cf_log_at(lvl, err, loc);").require("lvl", "err", "loc")
    elif log == "log_why":
        b.begin("_tw_cf_log_at_why(lvl, err, tw_location, fmt, ##__VA_ARGS__);").require("lvl", "err", "fmt", "...")
    elif log == "log_at_why":
        b.begin("_tw_cf_log_at_why(lvl, err, loc, fmt, ##__VA_ARGS__);").require("lvl", "err", "loc", "fmt", "...")

    return b


main()
