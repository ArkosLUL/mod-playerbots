"""List shared lines on Custom that are neither upstream nor in one of our open PRs, per commit."""

import collections
import concurrent.futures
import re
import subprocess
import sys

UPSTREAM = "upstream/test-staging"
PRS = {
    "2876": "origin/raid-encounter-framework",
    "2877": "origin/eoe-malygos-rework",
    "2985": "origin/raid-shared-helpers",
    "2986": "origin/ulduar-rework",
    "3064": "origin/trial-of-the-crusader",
    "3109": "origin/obsidian-sanctum-rework",
    "3007": "origin/ritual-of-souls",
    "3175": "origin/item-use-fix",
    "3176": "origin/offensive-potions",
    "3177": "origin/dk-hysteria-target",
    "3182": "origin/server-performance",
}
HUNK = re.compile(r"@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@")


def git(*args, check=True):
    done = subprocess.run(["git", *args], capture_output=True)
    if check and done.returncode:
        sys.exit(f"git {' '.join(args)}: {done.stderr.decode('utf-8', 'replace').strip()}")
    return done.stdout.decode("utf-8", "replace")


def squeeze(line):
    return re.sub(r"\s+", "", line)


def added_lines(base, paths):
    for line in git("diff", "-M", "-U0", base, "Custom", "--", *paths).splitlines():
        hunk = HUNK.match(line)
        if hunk:
            start, count = int(hunk[1]), int(hunk[2] or 1)
            yield from range(start, start + count)


def unsent(base, paths):
    path = paths[-1]
    added = list(added_lines(base, paths))
    if not added:
        return path, {}
    known = set()
    for branch in [UPSTREAM, *PRS.values()]:
        known.update(squeeze(line) for line in git("show", f"{branch}:{path}", check=False).splitlines())
    lines = git("show", f"Custom:{path}").splitlines()
    blame = git("blame", "-s", "-l", "Custom", "--", path).splitlines()
    left = collections.Counter()
    for number in added:
        text = squeeze(lines[number - 1])
        if len(text) >= 4 and text not in known:
            left[blame[number - 1].split()[0].lstrip("^")[:9]] += 1
    return path, left


def main():
    for branch in [UPSTREAM, *PRS.values()]:
        git("rev-parse", "--verify", "--quiet", branch)
    base = git("merge-base", UPSTREAM, "Custom").strip()
    changed = git("diff", "-M", "--name-status", base, "Custom", "--", "src", ":!src/Ai/Raid/*/*", ":!src/Bot/Debug")
    files = [row.split("\t")[1:] for row in changed.splitlines() if not row.startswith("D")]
    commits = collections.defaultdict(dict)
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        for path, left in pool.map(lambda paths: unsent(base, paths), files):
            for commit, count in left.items():
                commits[commit][path.split("/")[-1]] = count
    rows = [(git("log", "-1", "--format=%ad %s", "--date=short", commit).strip(), commit) for commit in commits]
    for subject, commit in sorted(rows, reverse=True):
        names = ", ".join(f"{name} {count}" for name, count in sorted(commits[commit].items(), key=lambda row: -row[1]))
        print(f"{commit} {sum(commits[commit].values()):4d} {subject[:100]} :: {names}")


if __name__ == "__main__":
    main()
