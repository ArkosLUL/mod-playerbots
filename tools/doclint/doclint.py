#!/usr/bin/env python3
"""Checks what the docs say against the tree they describe.

    doclint.py [path ...]       default: CLAUDE.md, .claude/rules, docs/ without docs/plans, upstream's agent docs
    doclint.py --warnings       also print findings the base revision already had
    doclint.py --base REV       revision a change is compared with (default: HEAD)
    doclint.py --message FILE   check a commit message instead

Exit status is 1 if a doc has a finding its version at --base did not have. Upstream's own files only ever warn.
"""
from __future__ import annotations

import argparse
import functools
import hashlib
import os
import pathlib
import re
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from typing import NamedTuple

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1] / "pblint"))
from cpptext import Finding, strip_comments  # noqa: E402

REPO = pathlib.Path(__file__).resolve().parents[2]
UPSTREAM = ("AGENTS.md", ".agents/", ".github/", "apps/", "README.md")
SKIPPED = ("docs/plans/", "tools/doceval/tasks/")
RULES = ".claude/rules/"
RULE_LIMIT = 8000
CODE_DIRS = ("src", "tools", "conf", "data/sql/playerbots", "apps")
CODE_SUFFIXES = {".h", ".hpp", ".cpp", ".py", ".sh", ".dist", ".sql", ".yml", ".lua", ".toc", ".json"}
OUTSIDE_SUFFIXES = (".h", ".cpp", ".lua", ".py", ".dist", "CMakeLists.txt")
# names of other programs: the WoW client, MySQL, Windows, GitHub
FOREIGN = {"MouselookStart", "MouselookStop", "MoveViewRightStart", "MoveViewRightStop", "LocalSubnet",
           "OWNER_THREAD_ID", "PULL_REQUEST_TEMPLATE"}

RE_SCOPE = re.compile(r"\A---\n(?:.*\n)*?paths:.*\n(?:.*\n)*?---\n")
RE_FENCE = re.compile(r"^\s*(```|~~~)")
RE_LINK = re.compile(r"(?<!!)\[(?:[^\]\[]|\[[^\]]*\])*\]\(([^()\s]+(?:\([^()]*\))?)\)")
RE_HEADING = re.compile(r"^#{1,6}\s+(.*?)\s*#*$")
RE_CODE = re.compile(r"`([^`\n]+)`")
RE_NAME = re.compile(r"[A-Za-z_]\w*")
RE_CODE_NAME = re.compile(r"(?=\w*[a-z])[A-Z][a-z0-9]+(?:[A-Z][a-z0-9]*)+|[A-Z][A-Z0-9]*(?:_[A-Z0-9]+)+")
RE_GONE = re.compile(r"\b(?:deleted?|deletion|removed?|gone|no longer|does not exist|renamed)\b", re.I)
RE_SUBJECT = re.compile(r"(?:feat|fix|refactor|style|docs|test|chore)(?:\([^()]+\))?: [^a-z\s].*[^.\s]")
RE_ATTRIBUTION = re.compile(r"co-authored-by:.*(?:claude|anthropic|copilot|codex|gpt)|generated with|claude-session",
                            re.I)
RE_CHAIN = re.compile(r"^[\w:.>()\-]+$")
RE_OPTION = re.compile(r"^((?:AiPlayerbot|Playerbots)\.[\w.]*\w\w)(?:\s*=.*)?$")
RE_CONSTANT = re.compile(r"`([A-Z][A-Z0-9]*(?:_[A-Z0-9]+)+)`(?: is| =)? ?\(?"
                         r"([−-]?\d+(?:\.\d+)?)(?: ?(ms|s|yd|%))?(?![\d.\w°/]|[,–-]\d)")
RE_DEFINED = re.compile(r"\b([A-Z][A-Z0-9]*(?:_[A-Z0-9]+)+)\s*=\s*(-?\d+(?:\.\d+)?)[fFuUlL]*\s*[;,\n}]")


class Doc(NamedTuple):
    rel: str
    text: str

    def lines(self):
        """(number, line) outside fenced blocks."""
        fenced = False
        for number, line in enumerate(self.text.splitlines(), 1):
            if RE_FENCE.match(line):
                fenced = not fenced
            elif not fenced:
                yield number, line


def slug(heading: str) -> str:
    """GitHub's anchor for a heading, before the -1, -2 it adds to repeats."""
    text = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", heading).replace("`", "").replace("*", "").strip().lower()
    return re.sub(r"[^\w\- ]", "", text).replace(" ", "-")


def anchors(text: str) -> set[str]:
    seen: Counter = Counter()
    out = set()
    for _, line in Doc("", text).lines():
        match = RE_HEADING.match(line)
        if match:
            name = slug(match.group(1))
            out.add(f"{name}-{seen[name]}" if seen[name] else name)
            seen[name] += 1
    return out | set(re.findall(r'<a (?:id|name)="([^"]+)"', text))


def check_links(doc: Doc) -> list[Finding]:
    out = []
    here = REPO / doc.rel
    for number, line in doc.lines():
        for match in RE_LINK.finditer(RE_CODE.sub(lambda m: " " * len(m.group()), line)):
            target = match.group(1)
            if re.match(r"[a-z][a-z0-9+.-]*:|/", target, re.I):
                continue
            name, _, anchor = target.partition("#")
            path = (here.parent / name).resolve() if name else here
            if not path.exists():
                out.append(Finding("dead-link", doc.rel, number, f"{target}: no such file"))
            elif anchor and path.suffix == ".md" and not re.fullmatch(r"L\d+(-L\d+)?", anchor):
                text = doc.text if path == here else path.read_text(encoding="utf-8", errors="replace")
                if anchor not in anchors(text):
                    out.append(Finding("dead-link", doc.rel, number, f"{target}: no heading has that anchor"))
    return out


@functools.lru_cache(maxsize=None)
def tree_texts() -> dict[str, str]:
    out = {}
    for top in CODE_DIRS:
        for path in (REPO / top).rglob("*"):
            if path.suffix in CODE_SUFFIXES and path.is_file():
                out[path.relative_to(REPO).as_posix()] = path.read_text(encoding="utf-8", errors="replace")
    return out


@functools.lru_cache(maxsize=None)
def tree_names() -> frozenset[str]:
    names: set[str] = set()
    for rel, text in tree_texts().items():
        names.update(RE_NAME.findall(text))
        names.add(pathlib.PurePosixPath(rel).stem)
    return frozenset(names)


def names_of(repo: pathlib.Path) -> str:
    """Every name in a repo's committed sources, one a line. Kept per commit, since reading the core takes seconds."""
    git = ["git", "-C", str(repo)]
    head = subprocess.run([*git, "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
    key = hashlib.sha1(f"{repo} {head} {OUTSIDE_SUFFIXES}".encode()).hexdigest()
    kept = pathlib.Path(tempfile.gettempdir()) / "doclint" / key
    if head and kept.is_file():
        return kept.read_text(encoding="utf-8")
    names: set[str] = set()
    for rel in subprocess.run([*git, "ls-files", "-z"], capture_output=True, text=True,
                              encoding="utf-8").stdout.split("\0"):
        path = repo / rel
        if rel.endswith(OUTSIDE_SUFFIXES) and path.is_file():
            names.update(RE_NAME.findall(path.read_text(encoding="utf-8", errors="replace")))
            names.add(path.stem)
            if rel.endswith(".conf.dist"):
                names.update(env_name(option) for option in options_in(path))
    text = "\n".join(sorted(names)) + "\n"
    if head:
        kept.parent.mkdir(exist_ok=True)
        partial = kept.with_suffix(f".{os.getpid()}")
        partial.write_text(text, encoding="utf-8")
        partial.replace(kept)
    return text


@functools.lru_cache(maxsize=None)
def all_names() -> str:
    """Every name the module, the core and the sibling modules hold, one a line."""
    core = REPO.parents[1]
    repos = [path for path in [core, *sorted((core / "modules").glob("*"))]
             if (path / ".git").exists() and path != REPO and path.name != REPO.name]
    with ThreadPoolExecutor(4) as pool:
        return "\n" + "\n".join(sorted(tree_names())) + "\n" + "".join(pool.map(names_of, repos))


def env_name(option: str) -> str:
    """The AC_ variable that sets an option, without the underscores, whose places the core's rule makes ambiguous."""
    return "AC_" + re.sub(r"[^A-Za-z0-9]", "", option).upper()


def is_known(name: str) -> bool:
    """Whether the sources hold the name, or a longer one it is short for."""
    if name in FOREIGN or f"\n{name}\n" in all_names():
        return True
    if name.startswith("AC_"):
        wanted = env_name(name[3:])
        return wanted in {env_name(option) for option in options()} or f"\n{wanted}\n" in all_names()
    if name.isupper():
        return f"_{name}\n" in all_names() or f"\n{name}_" in all_names()
    return re.search(rf"\n{name}[A-Z]|[a-z]{name}\n", all_names()) is not None


def code_names(doc: Doc):
    """(line, name) of every code name in backticks, unless the text around it says the thing is gone."""
    lines = dict(doc.lines())
    for number, line in lines.items():
        if any(RE_GONE.search(lines.get(near, "")) for near in (number - 1, number, number + 1)):
            continue
        for span in RE_CODE.findall(line):
            if RE_CHAIN.match(span) and not RE_OPTION.match(span) and not span.endswith(".env"):
                for name in RE_NAME.findall(span):
                    if RE_CODE_NAME.fullmatch(name):
                        yield number, name


def check_names(docs: list[Doc]) -> list[Finding]:
    asked = defaultdict(list)
    for doc in docs:
        for number, name in code_names(doc):
            if name not in tree_names():
                asked[name].append((doc.rel, number))
    gone = [name for name in sorted(asked) if not is_known(name)]
    return [Finding("unknown-name", rel, number,
                    f"`{name}` is in no source file here, in the core or in a sibling module. Use the name the code "
                    f"has now. A name of another program goes into FOREIGN in tools/doclint/doclint.py")
            for name in gone for rel, number in asked[name]]


def options_in(dist: pathlib.Path) -> set[str]:
    return set(re.findall(r"^([A-Za-z][\w.]*)[ \t]*=", dist.read_text(encoding="utf-8", errors="replace"), re.M))


@functools.lru_cache(maxsize=None)
def options() -> set[str]:
    dist = REPO / "conf" / "playerbots.conf.dist"
    return options_in(dist) if dist.is_file() else set()


@functools.lru_cache(maxsize=None)
def read_in_source(option: str) -> bool:
    return any(f'"{option}"' in text for rel, text in tree_texts().items() if rel.startswith("src/"))


def check_options(doc: Doc) -> list[Finding]:
    out = []
    for number, line in doc.lines():
        for span in RE_CODE.findall(line):
            match = RE_OPTION.match(span)
            name = match.group(1) if match else None
            if name and name not in options() and not any(known.startswith(name + ".") for known in options()) \
                    and not read_in_source(name):
                out.append(Finding("unknown-option", doc.rel, number, f"{name} is not in conf/playerbots.conf.dist"))
    return out


@functools.lru_cache(maxsize=None)
def constants() -> dict[str, float]:
    """Each constant with one value in the whole tree; a name with two is left out."""
    values = defaultdict(set)
    for rel, text in tree_texts().items():
        if rel.startswith("src/"):
            for name, value in RE_DEFINED.findall("\n".join(strip_comments(text))):
                values[name].add(float(value))
    return {name: next(iter(held)) for name, held in values.items() if len(held) == 1}


def check_constants(doc: Doc) -> list[Finding]:
    out = []
    for number, line in doc.lines():
        for name, value, unit in RE_CONSTANT.findall(line):
            held = constants().get(name)
            if held is None:
                continue
            said = float(value.replace("−", "-"))
            means = {said}
            if unit == "s" or not unit:
                means.add(said * 1000)
            if unit == "%" or not unit:
                means |= {said / 100, 1 - said / 100}
            if not any(abs(meant - held) < 1e-6 for meant in means):
                out.append(Finding("stale-number", doc.rel, number,
                                   f"{name} is {held:g} in the code, not {value}{' ' + unit if unit else ''}"))
    return out


def check_rule(doc: Doc) -> list[Finding]:
    if not doc.rel.startswith(RULES):
        return []
    out = []
    if not RE_SCOPE.match(doc.text):
        out.append(Finding("rule-scope", doc.rel, 1, "no `paths:` header, so it loads into every session"))
    if len(doc.text) > RULE_LIMIT:
        out.append(Finding("rule-size", doc.rel, 1, f"longer than {RULE_LIMIT} characters, about 2,000 tokens, "
                                                        "and it loads with every file under its paths"))
    return out


def run(docs: list[Doc]) -> list[Finding]:
    out = check_names(docs)
    for doc in docs:
        out += check_links(doc) + check_options(doc) + check_constants(doc) + check_rule(doc)
    return out


def check_message(text: str) -> list[str]:
    lines = [line for line in text.splitlines() if not line.startswith("#")]
    subject = lines[0] if lines else ""
    out = []
    if not subject.startswith(("Merge ", "Revert ")):
        if not RE_SUBJECT.fullmatch(subject):
            out.append("the subject is not `type(Scope): Summary`, with a capital letter and no full stop")
        if len(subject) > 72:
            out.append(f"the subject has {len(subject)} characters, the limit is 72")
    if len(lines) > 1 and lines[1].strip():
        out.append("the second line is not empty")
    if RE_ATTRIBUTION.search(text):
        out.append("the message credits an AI tool")
    return out


def tracked(paths: list[pathlib.Path]) -> list[str]:
    if paths:
        rels = [path.resolve().relative_to(REPO).as_posix() for path in paths]
    else:
        rels = ["CLAUDE.md", "docs", RULES, *UPSTREAM]
    listed = subprocess.run(["git", "-C", str(REPO), "ls-files", "-z", "--cached", "--others", "--exclude-standard",
                             "--", *rels], capture_output=True, text=True, encoding="utf-8").stdout.split("\0")
    return sorted({rel for rel in listed if rel.endswith(".md") and not rel.startswith(SKIPPED)
                   and (REPO / rel).is_file()})


def at_base(rel: str, base: str) -> str:
    return subprocess.run(["git", "-C", str(REPO), "show", f"{base}:{rel}"], capture_output=True,
                          check=True).stdout.decode("utf-8", "replace")


def judge(findings: list[Finding], base: str) -> list[Finding]:
    """Marks what the base revision already had as a warning."""
    changed = set(subprocess.run(["git", "-C", str(REPO), "diff", "--name-only", base, "--"], capture_output=True,
                                 text=True).stdout.split("\n"))
    listed = set(subprocess.run(["git", "-C", str(REPO), "ls-tree", "-r", "--name-only", base], capture_output=True,
                                text=True).stdout.split("\n"))
    docs = [Doc(rel, at_base(rel, base)) for rel in sorted({finding.rel for finding in findings} & changed & listed)]
    old = Counter((finding.rel, finding.message) for finding in run(docs)) if docs else Counter()
    for finding in findings:
        key = (finding.rel, finding.message)
        same = finding.rel in listed and finding.rel not in changed
        finding.error = not same and old[key] <= 0 and not finding.rel.startswith(UPSTREAM)
        old[key] -= 1
    return findings


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("paths", nargs="*", type=pathlib.Path)
    parser.add_argument("--warnings", action="store_true")
    parser.add_argument("--base", default="HEAD", metavar="REV")
    parser.add_argument("--message", type=pathlib.Path, metavar="FILE")
    args = parser.parse_args()

    if args.message:
        problems = check_message(args.message.read_text(encoding="utf-8"))
        print("\n".join(problems) or "clean")
        return 1 if problems else 0

    docs = [Doc(rel, (REPO / rel).read_text(encoding="utf-8", errors="replace")) for rel in tracked(args.paths)]
    findings = judge(run(docs), args.base)
    errors = [finding for finding in findings if finding.error]
    warnings = [finding for finding in findings if not finding.error]
    for finding in sorted(errors + (warnings if args.warnings else []), key=lambda f: (f.rel, f.line)):
        print(finding)
    print(f"\n{len(docs)} doc(s): {len(errors)} error(s), {len(warnings)} warning(s)"
          + (" (--warnings to show)" if warnings and not args.warnings else ""))
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
