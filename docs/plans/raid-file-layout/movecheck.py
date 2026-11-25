"""Step 3a's proof that a boss folder split only moved code.

    python -I docs/plans/raid-file-layout/movecheck.py <base rev> <src/Ai/Raid/<Raid>/<Folder>> [<rev>]

Compares the folder's lines at <base rev> with <rev> (default: the working tree) as multisets, after dropping what a pure move
changes anyway: blank lines, comments, includes, guards, namespace and using lines, lone braces, `static`, and
`Name::` qualifiers. Every line left on one side only is printed; a pure move prints only the new declarations.
"""
from __future__ import annotations

import collections
import pathlib
import re
import subprocess
import sys

REPO = pathlib.Path(__file__).resolve().parents[3]
SKIP = re.compile(r"^(?:$|//|/\*|\*|#\s*(?:include|ifndef|define|endif|pragma)\b|namespace\b|using\b|[{}];?$)")
QUALIFIER = re.compile(r"\b[A-Za-z_]\w*::(?=[A-Za-z_~])")


def normalized(text: str) -> list[str]:
    out = []
    for line in text.splitlines():
        line = line.strip()
        if SKIP.match(line):
            continue
        line = QUALIFIER.sub("", line)
        line = re.sub(r"^static\s+", "", line)
        out.append(re.sub(r"\s+", " ", line))
    return out


def git(*args: str) -> str:
    return subprocess.run(["git", "-C", str(REPO), *args], check=True, capture_output=True, text=True,
                          encoding="utf-8").stdout


def main() -> int:
    if len(sys.argv) not in (3, 4):
        print(__doc__)
        return 2
    base, folder = sys.argv[1], sys.argv[2].rstrip("/")
    target = sys.argv[3] if len(sys.argv) == 4 else None
    before: collections.Counter[str] = collections.Counter()
    for path in git("ls-tree", "-r", "--name-only", base, "--", folder).splitlines():
        if path.endswith((".h", ".cpp")):
            before.update(normalized(git("show", f"{base}:{path}")))
    after: collections.Counter[str] = collections.Counter()
    if target:
        for path in git("ls-tree", "-r", "--name-only", target, "--", folder).splitlines():
            if path.endswith((".h", ".cpp")):
                after.update(normalized(git("show", f"{target}:{path}")))
    else:
        for path in sorted((REPO / folder).rglob("*")):
            if path.suffix in (".h", ".cpp"):
                after.update(normalized(path.read_text(encoding="utf-8", errors="replace")))
    gone, added = before - after, after - before
    for title, lines in (("only before", gone), ("only after", added)):
        print(f"== {title}: {sum(lines.values())}")
        for line, count in sorted(lines.items()):
            print(f"  {count}x {line}" if count > 1 else f"  {line}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
