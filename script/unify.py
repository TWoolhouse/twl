from collections.abc import Iterable
from dataclasses import dataclass
from pathlib import Path
from pprint import pp
from typing import Self, TextIO

ROOT = Path(__file__).parent.parent
PATHS = [ROOT / "include", ROOT / "src", ROOT / "test"]
FILENAME = "twl.h"
OUTPUT = ROOT / FILENAME
OUTPUT2 = ROOT / "build" / FILENAME

IGNORE = {OUTPUT, ROOT / "conf.h"}


@dataclass(frozen=True, slots=True, order=True)
class File:
    path: Path
    includes: set[Self]

    @property
    def name(self) -> str:
        return self.path.name

    def __hash__(self) -> int:
        return hash(self.name)


def include_line(line: str) -> str | None:
    line = line.lstrip()
    if line.startswith("#include") and '"' in line:
        return line.split()[1].strip('"')
    return None


def find_includes(file: Path) -> set[str]:
    includes = set()
    with file.open() as f:
        for line in f:
            if (inc := include_line(line)) is not None:
                includes.add(inc)
    return includes


def sanity_check(dependencies: dict[str, File]) -> None:
    for file, file_obj in dependencies.items():
        for include in file_obj.includes:
            if include not in dependencies:
                print(f"File {file} includes {include}, but {include} is not in the project")


@dataclass(frozen=True, slots=True)
class Buckets:
    headers: list[File]
    src: list[File]
    tests: list[File]

    class Builder:
        def __init__(self, dependencies: Iterable[File]) -> None:
            self.headers: list[File] = []
            self.src: list[File] = []
            self.tests: list[File] = []
            self.dependencies = set(dependencies)

        def filter_confs(self) -> None:
            done: set[File] = set()
            for file in self.dependencies:
                if file.name.endswith(".conf.h"):
                    self.headers.append(file)
                    done.add(file)
            self.headers.sort()
            self.dependencies -= done

        def header_order(self, file: File) -> None:
            if file.name.endswith(".h"):
                # can be removed in earlier recursive step
                if file not in self.dependencies:
                    return
                self.dependencies.remove(file)
                for child in file.includes:
                    self.header_order(child)
                self.headers.append(file)

        def filter_headers(self) -> None:
            for file in list(self.dependencies):
                self.header_order(file)

        def filter_tests(self) -> None:
            done: set[File] = set()
            for file in self.dependencies:
                if file.name.endswith(".test.c") or "test" in (file.path.relative_to(ROOT).parts):
                    self.tests.append(file)
                    done.add(file)
            self.dependencies -= done

        def filter_src(self) -> None:
            done = set()
            for file in self.dependencies:
                if file.name.endswith(".c"):
                    self.src.append(file)
                    done.add(file)
            self.dependencies -= done

        def build(self) -> "Buckets":
            self.filter_confs()
            self.filter_headers()
            self.filter_tests()
            self.filter_src()
            return Buckets(
                headers=self.headers,
                src=self.src,
                tests=self.tests,
            )

    @classmethod
    def from_dependencies(cls, dependencies: Iterable[File]) -> "Buckets":
        return cls.Builder(dependencies).build()


def _order_header(file: File, order: list[File], done: set[File]) -> None:
    if not file.name.endswith(".h") or file in done:
        return
    done.add(file)
    children = file.includes
    for child in children:
        _order_header(child, order, done)
    order.append(file)


def order_headers(includes: Iterable[File]) -> list[File]:
    done: set[File] = set()
    headers: list[File] = []
    for file in includes:
        if file.name.endswith(".conf.h"):
            done.add(file)
            headers.append(file)
    headers.sort()
    for file in includes:
        _order_header(file, headers, done)
    return headers


def _order_src(includes: Iterable[File]) -> list[File]:
    return [file for file in includes if file.name.endswith(".c")]


def order_src(includes: Iterable[File]) -> list[File]:
    return list(filter(lambda x: ".test" not in x.name, _order_src(includes)))


def order_tests(includes: Iterable[File]) -> list[File]:
    return list(filter(lambda x: ".test" in x.name, _order_src(includes)))


def build_strip(name: str, read: TextIO, remove: set[str], write: TextIO) -> None:
    write.write(f"/*{' ' + name + ' ':*^76}*/\n")
    for line in read:
        if (inc := include_line(line)) in remove:
            write.write(f'/* #include "{inc}" */\n')
        else:
            write.write(line)
    write.write(f"/*{' !' + name + ' ':*^76}*/\n")


def build_files(files: list[File], output: TextIO) -> None:
    for file in files:
        with file.path.open() as f:
            build_strip(file.name, f, {inc.name for inc in file.includes}, output)


def build_headers(files: list[File], output: TextIO) -> None:
    output.write("#ifndef _TW_H_\n#define _TW_H_\n\n")
    build_files(files, output)
    output.write("\n#endif /* _TW_H_ */\n")


def build_src(files: list[File], output: TextIO) -> None:
    output.write("#ifdef TW_SRC\n#undef TW_SRC\n")
    build_files(files, output)
    output.write("#endif /* TW_SRC */\n")


def build_tests(files: list[File], output: TextIO) -> None:
    output.write("#ifdef TW_TESTS\n#undef TW_TESTS\n")
    build_files(files, output)
    output.write("#endif /* TW_TESTS */\n")


def collect_dependencies() -> list[File]:
    dependencies: dict[str, tuple[Path, set[str]]] = {}

    for path in PATHS:
        for file in path.glob("*.[ch]"):
            if file in IGNORE:
                continue
            dependencies[file.name] = (file, find_includes(file))

    files = {name: File(path, set()) for name, (path, _) in dependencies.items()}
    for file in files.values():
        file.includes.update({files[inc] for inc in dependencies[file.name][1]})

    return sorted(files.values(), key=lambda f: f.name)


def main() -> None:
    dependencies = collect_dependencies()

    ordered = Buckets.from_dependencies(dependencies)
    pp(ordered)

    with OUTPUT.open("w") as file:
        build_headers(ordered.headers, file)
        build_src(ordered.src, file)
        build_tests(ordered.tests, file)
    OUTPUT2.parent.mkdir(exist_ok=True, parents=True)
    OUTPUT2.unlink(missing_ok=True)
    OUTPUT2.hardlink_to(OUTPUT)


if __name__ == "__main__":
    main()
