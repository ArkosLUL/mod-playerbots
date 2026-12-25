"""How often agents really read each section of the docs, from the Claude Code transcripts on this machine.

A doc line counts as read when it comes back in the result of a tool call, whichever tool it was, so a `sed -n` or a
`grep` counts like a Read. `carried` is the text read times the API calls it then stayed in context for.

  usage.py [--days 14] [--jobs 8] [--top 60] [--tsv FILE]
"""
from __future__ import annotations

import argparse
import json
import pathlib
import re
import subprocess
import sys
import time
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor

REPO = pathlib.Path(__file__).resolve().parents[2]
PROJECTS = pathlib.Path.home() / ".claude" / "projects"
LINE_MIN = 40
RE_USE = re.compile(rb'"type":"tool_use","id":"([^"]+)"|"id":"(toolu_[^"]+)"')
RE_RESULT = re.compile(rb'"tool_use_id":"([^"]+)"')
RE_MESSAGE = re.compile(rb'"id":"(msg_[^"]+)"')
DOCS = (b"docs/", b"docs\\\\", b"SKILL.md", b'"name":"Skill"')
LOOKUP: dict[str, tuple[str, str]] = {}


def sections(text: str):
    heading = "(top)"
    for line in text.splitlines():
        if re.match(r"#{1,2} ", line):
            heading = line.lstrip("# ").strip()
        yield heading, line.strip()


def git(*args: str) -> str:
    return subprocess.run(["git", "-C", str(REPO), *args], capture_output=True, text=True, encoding="utf-8",
                          errors="replace", check=True).stdout


def build_lookup(days: int) -> dict[str, tuple[str, str]]:
    """Each long doc line and its section, in today's docs and as they were through the period."""
    found: dict[str, tuple[str, str]] = {}
    for back in range(days, -1, -2):
        commit = git("log", "-1", "--format=%H", f"--before={back} days ago").strip() if back else "HEAD"
        if not commit:
            continue
        names = [name for name in git("ls-tree", "-r", "--name-only", commit, "docs", "CLAUDE.md").splitlines()
                 if name.endswith(".md") and not name.startswith("docs/plans/")]
        batch = subprocess.run(["git", "-C", str(REPO), "cat-file", "--batch"], capture_output=True,
                               input="".join(f"{commit}:{name}\n" for name in names).encode()).stdout
        at = 0
        for name in names:
            end = batch.index(b"\n", at)
            size = int(batch[at:end].split()[-1])
            for heading, line in sections(batch[end + 1:end + 1 + size].decode("utf-8", "replace")):
                if len(line) >= LINE_MIN:
                    found[line] = name, heading
            at = end + 1 + size + 1
    return found


def start(lookup) -> None:
    LOOKUP.update(lookup)


def result_text(record: dict, wanted: set[str]) -> str:
    out = []
    for block in (record.get("message") or {}).get("content") or []:
        if isinstance(block, dict) and block.get("type") == "tool_result" and block.get("tool_use_id") in wanted:
            content = block.get("content")
            if isinstance(content, list):
                content = "\n".join(part.get("text") or "" for part in content if isinstance(part, dict))
            out.append(content or "")
    return "\n".join(out)


def read(path: pathlib.Path) -> dict[tuple[str, str], tuple[int, int]]:
    """Per section: characters read in one transcript, and characters times later calls."""
    pending: set[str] = set()
    calls, seen = 0, set()
    held: list[tuple[int, Counter]] = []
    chars, carried = Counter(), Counter()

    def settle():
        for since, texts in held:
            for key, size in texts.items():
                carried[key] += size * (calls - since)
        held.clear()

    with path.open("rb") as fh:
        for line in fh:
            if b'"type":"assistant"' in line:
                message = RE_MESSAGE.search(line)
                if message and message.group(1) not in seen:
                    seen.add(message.group(1))
                    calls += 1
                if b'"tool_use"' in line and any(mark in line for mark in DOCS):
                    pending |= {(one or two).decode() for one, two in RE_USE.findall(line)}
            elif b'"tool_result"' in line and pending:
                ids = {found.decode() for found in RE_RESULT.findall(line)} & pending
                if ids:
                    pending -= ids
                    texts = Counter()
                    try:
                        record = json.loads(line)
                    except json.JSONDecodeError:
                        continue
                    for text in result_text(record, ids).splitlines():
                        text = re.sub(r"^\s*(?:\S+\.md[:-])?\d+[\t:-]", "", text).strip()
                        key = LOOKUP.get(text)
                        if key:
                            texts[key] += len(text)
                    if texts:
                        chars.update(texts)
                        held.append((calls, texts))
            elif b'"compact_boundary"' in line:
                settle()
    settle()
    return {key: (chars[key], carried[key]) for key in chars}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--days", type=int, default=14)
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--top", type=int, default=60)
    parser.add_argument("--tsv", type=pathlib.Path)
    args = parser.parse_args()
    since = time.time() - args.days * 86400
    paths = [path for path in PROJECTS.glob("*playerbots*/**/*.jsonl") if path.stat().st_mtime > since]
    paths += [path for path in PROJECTS.glob("*azerothcore-wotlk-pb/**/*.jsonl") if path.stat().st_mtime > since]
    paths.sort(key=lambda path: -path.stat().st_size)
    lookup = build_lookup(args.days)
    opened, chars, carried = Counter(), Counter(), Counter()
    by_doc = defaultdict(set)
    with ProcessPoolExecutor(args.jobs, initializer=start, initargs=(lookup,)) as pool:
        for path, found in zip(paths, pool.map(read, paths)):
            for key, (size, kept) in found.items():
                opened[key] += 1
                chars[key] += size
                carried[key] += kept
                by_doc[key[0]].add(path)
    rows = [f"{opened[key]}\t{chars[key] // 4}\t{carried[key] // 4000}\t{key[0]}\t{key[1]}"
            for key, _ in opened.most_common()]
    head = "transcripts\ttokens read\tk tokens carried\tdoc\tsection"
    if args.tsv:
        args.tsv.write_text("\n".join([head, *rows]) + "\n", encoding="utf-8", newline="\n")
    print(f"{len(paths)} transcripts of the last {args.days} days\n")
    for name, held in sorted(by_doc.items(), key=lambda item: -len(item[1]))[:25]:
        print(f"{len(held)}\t{name}")
    print("\n" + "\n".join([head, *rows[:args.top]]))
    return 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
