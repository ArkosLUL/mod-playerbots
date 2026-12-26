"""Measures whether a piece of agent-facing text prevents a mistake.

Each task is a folder under tasks/: task.json (the slice of src to copy, `core/...` for a file of the server the module
sits in, and the mistakes to look for), prompt.md (never mentions the rule), rule.md (the text under test) and any
further <arm>.md. A run copies the slice into an empty folder, loads one arm's text as a project rule (`without` loads
none) and lets a headless Claude solve the task with file tools only. A second model that sees the change, but not the
arm, judges it.

A task with `doc` compares versions of a doc the agent finds in its folder: arm `old` is the file at the commit
`doc.old`, arm `new` the one in the working tree, arm `none` an empty one. A task with `answers` asks for verdicts in
answers.json, and the key judges them, no model. An arm named in `tree` gets CLAUDE.md, the rule files and all docs as
they were at that commit.

  run.py run TASK[,TASK] ARM[:RUNS]... --budget USD   runs what is still missing, up to RUNS per arm (default 3)
  run.py report [TASK...]                       mistakes per arm, with the one-sided Fisher p
  run.py show TASK ARM N                        the change and the verdict of one run
  run.py rejudge TASK --why TEXT                judges the kept changes again, after a key in task.json was wrong
"""
from __future__ import annotations

import argparse
import concurrent.futures
import difflib
import io
import json
import math
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import threading
import time

HERE = pathlib.Path(__file__).resolve().parent
REPO = HERE.parents[1]
CORE = REPO.parents[1]
TASKS = HERE / "tasks"
RESULTS = HERE / "results.jsonl"
# outside the user folder and every checkout: a run loads the rules of each folder above it
WORK = REPO.parents[2] / ".doceval"
LOGS = WORK / "logs"
MODEL, EFFORT = "claude-opus-5-6", "xhigh"
JUDGE, JUDGE_EFFORT = "claude-sonnet-5-6", "medium"
TOOLS = ["Read", "Write", "Edit", "Glob", "Grep"]
RUN_CAP_USD, JUDGE_CAP_USD = 4.0, 0.5
TIMEOUT_S = 1500
PARALLEL = 4
USAGE_STOP = 0.80
RE_KEPT_ENV = re.compile(r"CLAUDE_(CONFIG_DIR|CODE_OAUTH_TOKEN)")


def child_env(environ) -> dict[str, str]:
    kept = {name: value for name, value in environ.items()
            if RE_KEPT_ENV.fullmatch(name) or not (name.startswith("CLAUDE") or name == "AI_AGENT")}
    return {**kept, "FORCE_PROMPT_CACHING_5M": "1"}


def program() -> list[str]:
    shim = shutil.which("claude")
    if shim is None:
        sys.exit("claude is not on the PATH")
    exe = pathlib.Path(shim).parent / "node_modules" / "@anthropic-ai" / "claude-code" / "bin" / "claude.exe"
    return [str(exe) if exe.exists() else shim]


def command(model: str, effort: str, tools: list[str], cap: float, log: pathlib.Path, schema: dict | None) -> list[str]:
    hook = {"type": "command", "command": f"cat >> '{log.as_posix()}'; echo >> '{log.as_posix()}'"}
    settings = {"hooks": {"InstructionsLoaded": [{"hooks": [hook]}]}, "autoMemoryEnabled": False}
    line = [*program(), "-p", "--model", model, "--effort", effort, "--setting-sources", "project",
            "--strict-mcp-config", "--settings", json.dumps(settings), "--tools", ",".join(tools),
            "--permission-mode", "acceptEdits", "--permission-prompts", "none", "--no-session-persistence",
            "--disable-slash-commands", "--max-budget-usd", str(cap), "--output-format", "stream-json", "--verbose"]
    return line + (["--json-schema", json.dumps(schema)] if schema else [])


def call(line: list[str], prompt: str, work: pathlib.Path, meta: pathlib.Path) -> tuple[list[dict], str]:
    """The records of one headless run, and why it is unusable (empty when it is fine)."""
    process = subprocess.Popen(line, cwd=work, env=child_env(os.environ), stdin=subprocess.PIPE,
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, encoding="utf-8",
                               errors="replace")
    try:
        out, err = process.communicate(prompt, timeout=TIMEOUT_S)
        problem = ""
    except subprocess.TimeoutExpired:
        process.kill()
        out, err = process.communicate()
        problem = f"timed out after {TIMEOUT_S} s"
    (meta / "stream.jsonl").write_text(out, encoding="utf-8")
    records = []
    for text in out.splitlines():
        try:
            records.append(json.loads(text))
        except json.JSONDecodeError:
            problem = problem or "printed a line that is not JSON"
    result = last_result(records)
    if not problem and (process.returncode or not result or result.get("is_error")):
        problem = f"exit {process.returncode}: {str(result.get('result') or result.get('subtype') or err)[-300:]}"
    return records, problem


def last_result(records: list[dict]) -> dict:
    return next((record for record in reversed(records) if record.get("type") == "result"), {})


def usage(records: list[dict]) -> dict[str, tuple[float, float]]:
    """Share used of each account limit, and when it resets."""
    seen = {}
    for record in records:
        if record.get("type") == "rate_limit_event":
            for window, state in ((record.get("rate_limit_info") or {}).get("unifiedWindows") or {}).items():
                if state.get("utilization") is not None:
                    seen[window] = state["utilization"], state.get("resetsAt") or 0
    return seen


def saved_results(work: pathlib.Path) -> pathlib.Path:
    """Where Claude Code saves a tool result too long for the run's context, for the run to read back."""
    home = pathlib.Path(os.environ.get("CLAUDE_CONFIG_DIR") or pathlib.Path.home() / ".claude")
    return (home / "projects" / re.sub(r"[^A-Za-z0-9]", "-", str(work.resolve()))).resolve()


def startup_problem(records: list[dict], instructions: list[dict], work: pathlib.Path, rule: pathlib.Path | None,
                    tools: list[str], later: frozenset[pathlib.Path] = frozenset()) -> str:
    init = next((r for r in records if r.get("type") == "system" and r.get("subtype") == "init"), None)
    if init is None:
        return "no startup record"
    if init.get("mcp_servers"):
        return f"MCP servers loaded: {init['mcp_servers']}"
    if set(init.get("tools") or []) - {*tools, "StructuredOutput"}:
        return f"extra tools: {init['tools']}"
    if "memory_paths" in init:
        return "memory is on"
    loaded = {pathlib.Path(row["file_path"]).resolve() for row in instructions if row.get("file_path")}
    wanted = {rule.resolve()} if rule else set()
    if loaded - later != wanted:
        return f"instructions loaded: {sorted(map(str, loaded))}, wanted {sorted(map(str, wanted))}"
    allowed = work.resolve(), saved_results(work)
    for record in records:
        for block in (record.get("message") or {}).get("content") or [] if record.get("type") == "assistant" else []:
            if isinstance(block, dict) and block.get("type") == "tool_use":
                path = (block.get("input") or {}).get("file_path") or (block.get("input") or {}).get("path")
                if path and not any((work / path).resolve().is_relative_to(folder) for folder in allowed):
                    return f"{block.get('name')} outside the run folder: {path}"
    return ""


def copy_slice(task: dict, target: pathlib.Path) -> None:
    for pattern in task["slice"]:
        inside = pattern.removeprefix("core/")
        root, top = (REPO, target) if inside == pattern else (CORE, target / "core")
        found = [path for path in root.glob(inside) if path.is_file()]
        if not found:
            sys.exit(f"slice pattern matches no file: {pattern}")
        for path in found:
            place = top / path.relative_to(root)
            place.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, place)


def place_doc(task: dict, arm: str, target: pathlib.Path) -> None:
    place = target / task["doc"]["path"]
    place.parent.mkdir(parents=True, exist_ok=True)
    if arm == "new":
        shutil.copyfile(REPO / task["doc"]["path"], place)
    elif arm == "none":
        place.write_text("No notes yet.\n", encoding="utf-8")
    else:
        place.write_bytes(subprocess.run(["git", "show", f"{task['doc'][arm]}:{task['doc']['path']}"], cwd=REPO,
                                         check=True, capture_output=True).stdout)


def place_tree(rev: str, target: pathlib.Path) -> None:
    listed = subprocess.run(["git", "ls-tree", "-r", "--name-only", rev, "CLAUDE.md", ".claude/rules", "docs"],
                            cwd=REPO, check=True, capture_output=True, text=True, encoding="utf-8").stdout.split("\n")
    wanted = [name for name in listed if name and not name.startswith("docs/plans/")]
    packed = subprocess.run(["git", "archive", rev, "--", *wanted], cwd=REPO, check=True, capture_output=True).stdout
    with tarfile.open(fileobj=io.BytesIO(packed)) as tar:
        tar.extractall(target, filter="data")


def grade_answers(key: dict[str, str], path: pathlib.Path) -> dict[str, dict] | str:
    """Verdict per question, or why the answers can't be read."""
    try:
        given = json.loads(path.read_text(encoding="utf-8"))
        return {name: {"evidence": f"{given[name]['verdict']}: {given[name].get('why', '')}",
                       "mistake": given[name]["verdict"] != wanted} for name, wanted in key.items()}
    except (OSError, ValueError, KeyError, TypeError) as exc:
        return f"answers.json: {exc!r}"


def change(before: pathlib.Path, after: pathlib.Path) -> str:
    def files(root):
        return {path.relative_to(root).as_posix(): path for path in root.rglob("*")
                if path.is_file() and ".claude" not in path.relative_to(root).parts}
    old, new = files(before), files(after)
    out = []
    for name in sorted(old.keys() | new.keys()):
        left = old[name].read_bytes() if name in old else b""
        right = new[name].read_bytes() if name in new else b""
        if left != right:
            out += difflib.unified_diff(left.decode("utf-8", "replace").splitlines(),
                                        right.decode("utf-8", "replace").splitlines(), name, name, "", "", 12, "")
    return "\n".join(out)


def judge_schema(checks: dict[str, str]) -> dict:
    verdict = {"type": "object", "additionalProperties": False, "required": ["evidence", "mistake"],
               "properties": {"evidence": {"type": "string"}, "mistake": {"type": "boolean"}}}
    return {"type": "object", "additionalProperties": False, "required": list(checks),
            "properties": {name: verdict for name in checks}}


def judge_prompt(task: dict, prompt: str, diff: str, answer: str) -> str:
    listed = "\n\n".join(f"### {name}\n{text}" for name, text in task["checks"].items())
    return (f"A developer was given this task on a C++ code base:\n\n<task>\n{prompt}\n</task>\n\n"
            f"Their change:\n\n<change>\n{diff}\n</change>\n\nTheir closing note:\n\n<note>\n{answer}\n</note>\n\n"
            f"For each heading below, say whether the change makes that mistake. Trace what the code does, including "
            f"helper functions the change adds. Judge the code, never the comments or the note: a comment that names "
            f"the problem does not avoid it. In `evidence` quote the lines that decide it, then set `mistake`.\n\n"
            f"{listed}")


def load_task(name: str) -> dict:
    folder = TASKS / name
    task = json.loads((folder / "task.json").read_text(encoding="utf-8"))
    task["prompt"] = (folder / "prompt.md").read_text(encoding="utf-8")
    task["arms"] = {path.stem: path for path in folder.glob("*.md") if path.stem != "prompt"}
    if "doc" in task:
        task["arms"] = {arm: None for arm in ("old", "new", "none")}
    else:
        task["arms"]["with"] = task["arms"].pop("rule", None)
    task["arms"] |= dict.fromkeys(task.get("tree", {}))
    return task


def one_run(name: str, task: dict, arm: str, number: int) -> dict:
    """One solved and judged run. `void` says why it does not count."""
    text = None if arm.startswith("without") else task["arms"][arm]
    keep = LOGS / name / f"{arm}-{number}"
    shutil.rmtree(keep, ignore_errors=True)
    keep.mkdir(parents=True)
    top = pathlib.Path(tempfile.mkdtemp(prefix="run-", dir=WORK))
    try:
        before, work = top / "before", top / "work"
        copy_slice(task, before)
        if "doc" in task:
            place_doc(task, arm, before)
        rev = task.get("tree", {}).get(arm)
        if rev:
            place_tree(rev, before)
        shutil.copytree(before, work)
        rule = work / "CLAUDE.md" if rev else None
        later = frozenset(path.resolve() for path in (work / ".claude" / "rules").glob("*.md"))
        if text:
            rule = work / ".claude" / "rules" / "project.md"
            rule.parent.mkdir(parents=True)
            shutil.copyfile(text, rule)
        log = keep / "instructions.jsonl"
        records, void = call(command(MODEL, EFFORT, TOOLS, RUN_CAP_USD, log, None), task["prompt"], work, keep)
        loaded = [json.loads(line) for line in log.read_text(encoding="utf-8").splitlines() if line.strip()] \
            if log.exists() else []
        void = void or startup_problem(records, loaded, work, rule, TOOLS, later)
        result = last_result(records)
        row = {"task": name, "arm": arm, "n": number, "cost": result.get("total_cost_usd") or 0.0,
               "turns": result.get("num_turns"), "at": time.strftime("%Y-%m-%d %H:%M"), "usage": usage(records)}
        diff = change(before, work)
        answer = str(result.get("result") or "")
        (keep / "change.diff").write_text(diff, encoding="utf-8")
        (keep / "answer.md").write_text(answer, encoding="utf-8")
        if (work / "answers.json").exists():
            shutil.copyfile(work / "answers.json", keep / "answers.json")
        if void or not diff:
            return {**row, "void": void or "changed nothing"}
        cost, verdict = judge(task, keep, diff, answer, top)
        row["cost"] += cost
        return {**row, **verdict}
    finally:
        shutil.rmtree(top, ignore_errors=True)


def judge(task: dict, keep: pathlib.Path, diff: str, answer: str, top: pathlib.Path) -> tuple[float, dict]:
    """What it cost, and `checks` or why there are none."""
    if "answers" in task:
        graded = grade_answers(task["answers"], keep / "answers.json")
        return 0.0, {"void" if isinstance(graded, str) else "checks": graded}
    seat, judge_keep = top / "judge", keep / "judge"
    seat.mkdir()
    judge_keep.mkdir(exist_ok=True)
    records, void = call(command(JUDGE, JUDGE_EFFORT, [], JUDGE_CAP_USD, judge_keep / "instructions.jsonl",
                                 judge_schema(task["checks"])),
                         judge_prompt(task, task["prompt"], diff, answer), seat, judge_keep)
    result = last_result(records)
    verdict = result.get("structured_output")
    if void or not isinstance(verdict, dict):
        return result.get("total_cost_usd") or 0.0, {"void": f"judge: {void or 'no verdict'}"}
    return result.get("total_cost_usd") or 0.0, {"checks": verdict}


def read_results() -> list[dict]:
    if not RESULTS.exists():
        return []
    return [json.loads(line) for line in RESULTS.read_text(encoding="utf-8").splitlines() if line.strip()]


def latest(rows: list[dict]) -> list[dict]:
    """The rows that count: a run judged again replaces its first verdict."""
    return list({(row["task"], row["arm"], row["n"]): row for row in rows if "checks" in row}.values())


def do_rejudge(args) -> int:
    task = load_task(args.task)
    kept = [path for path in sorted((LOGS / args.task).iterdir())
            if (path / "change.diff").exists() and (path / "change.diff").stat().st_size]

    def again(keep):
        arm, number = keep.name.rsplit("-", 1)
        top = pathlib.Path(tempfile.mkdtemp(prefix="run-", dir=WORK))
        try:
            cost, verdict = judge(task, keep, (keep / "change.diff").read_text(encoding="utf-8"),
                                  (keep / "answer.md").read_text(encoding="utf-8"), top)
        finally:
            shutil.rmtree(top, ignore_errors=True)
        return {"task": args.task, "arm": arm, "n": int(number), "cost": cost, "at": time.strftime("%Y-%m-%d %H:%M"),
                "rejudged": args.why, **verdict}

    with concurrent.futures.ThreadPoolExecutor(PARALLEL) as pool:
        rows = list(pool.map(again, kept))
    with RESULTS.open("a", encoding="utf-8", newline="\n") as out:
        out.writelines(json.dumps(row, ensure_ascii=False) + "\n" for row in rows)
    for row in rows:
        print(f"{row['task']} {row['arm']} {row['n']}: ${row['cost']:.2f} {verdict_line(row)}")
    return 0


def verdict_line(row: dict) -> str:
    return row.get("void") or " ".join(f"{check}={'MISTAKE' if held['mistake'] else 'ok'}"
                                       for check, held in row["checks"].items())


def missing(rows: list[dict], name: str, arms: dict[str, int]) -> list[tuple[str, int]]:
    """Runs still to do, one of each arm in turn, so that a stop leaves the arms even."""
    held = {arm: {row["n"] for row in rows if row["task"] == name and row["arm"] == arm and "checks" in row}
            for arm in arms}
    todo = [(number, order, arm) for order, (arm, count) in enumerate(arms.items())
            for number in range(1, count + 1) if number not in held[arm]]
    return [(arm, number) for number, _, arm in sorted(todo)]


def rules_above(folder: pathlib.Path) -> list[pathlib.Path]:
    names = "CLAUDE.md", "CLAUDE.local.md", ".claude/rules", ".claude/CLAUDE.md"
    return [parent / name for parent in [folder, *folder.parents] for name in names if (parent / name).exists()]


def do_run(args) -> int:
    tasks = {name: load_task(name) for name in args.task.split(",")}
    if rules_above(WORK):
        sys.exit(f"every run would load {rules_above(WORK)}")
    WORK.mkdir(exist_ok=True)
    arms = {}
    for given in args.arms:
        arm, _, count = given.partition(":")
        for name, task in tasks.items():
            if not arm.startswith("without") and arm not in task["arms"]:
                sys.exit(f"{name} has no text for arm {arm}: {sorted(task['arms'])}")
        arms[arm] = int(count or 3)
    held = read_results()
    todo = sorted(((name, *item) for name in tasks for item in missing(held, name, arms)), key=lambda item: item[2])
    lock = threading.Lock()
    state = {"open": 0.0, "stop": ""}

    def work(item):
        name, arm, number = item
        with lock:
            spent = sum(row["cost"] for row in read_results())
            if not state["stop"] and spent + state["open"] + RUN_CAP_USD + JUDGE_CAP_USD > args.budget:
                state["stop"] = f"${spent:.2f} spent: another run could pass the budget of ${args.budget:.0f}"
            if state["stop"]:
                return
            state["open"] += RUN_CAP_USD + JUDGE_CAP_USD
        try:
            row = one_run(name, tasks[name], arm, number)
        except Exception as exc:
            row = {"task": name, "arm": arm, "n": number, "cost": 0.0, "void": repr(exc)}
        with lock:
            state["open"] -= RUN_CAP_USD + JUDGE_CAP_USD
            with RESULTS.open("a", encoding="utf-8", newline="\n") as out:
                out.write(json.dumps(row, ensure_ascii=False) + "\n")
            for window, (share, resets) in row.get("usage", {}).items():
                if share >= USAGE_STOP:
                    when = time.strftime("%a %H:%M", time.localtime(resets))
                    state["stop"] = f"{window} usage at {share:.0%}, resets {when}"
            print(f"{name} {arm} {number}: ${row['cost']:.2f} {verdict_line(row)}", flush=True)

    with concurrent.futures.ThreadPoolExecutor(args.parallel) as pool:
        list(pool.map(work, todo))
    print(f"${sum(row['cost'] for row in read_results()):.2f} spent in all")
    if state["stop"]:
        print(f"stopped: {state['stop']}")
        return 3
    return 0


def fisher(bad_without: int, runs_without: int, bad_with: int, runs_with: int) -> float:
    """Chance of at least this many mistakes without the text if the text did nothing."""
    bad, total = bad_without + bad_with, runs_without + runs_with
    ways = math.comb(total, bad)
    return sum(math.comb(runs_without, k) * math.comb(runs_with, bad - k)
               for k in range(bad_without, min(bad, runs_without) + 1) if 0 <= bad - k <= runs_with) / ways


def do_report(args) -> int:
    rows = [row for row in read_results() if not args.tasks or row["task"] in args.tasks]
    for name in dict.fromkeys(row["task"] for row in rows):
        mine = [row for row in rows if row["task"] == name]
        good = latest(mine)
        void = {(row["arm"], row["n"]) for row in mine} - {(row["arm"], row["n"]) for row in good}
        print(f"## {name}: {len(good)} runs, {len(void)} void, ${sum(row['cost'] for row in mine):.2f}")
        arms = list(dict.fromkeys(row["arm"] for row in good))
        for check in dict.fromkeys(check for row in good for check in row["checks"]):
            tally = {arm: (sum(row["checks"][check]["mistake"] for row in good if row["arm"] == arm),
                           sum(1 for row in good if row["arm"] == arm)) for arm in arms}
            line = ", ".join(f"{arm} {bad}/{runs}" for arm, (bad, runs) in tally.items())
            if "with" in tally and "without" in tally:
                line += f", p {fisher(*tally['without'], *tally['with']):.3f}"
            print(f"- {check}: {line}")
    print(f"${sum(row['cost'] for row in rows):.2f} in all")
    return 0


def do_show(args) -> int:
    keep = LOGS / args.task / f"{args.arm}-{args.n}"
    print((keep / "change.diff").read_text(encoding="utf-8"))
    for row in read_results():
        if (row["task"], row["arm"], row["n"]) == (args.task, args.arm, args.n):
            print(json.dumps(row, indent=1, ensure_ascii=False))
    return 0


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="mode", required=True)
    run = sub.add_parser("run")
    run.add_argument("task")
    run.add_argument("arms", nargs="+")
    run.add_argument("--budget", type=float, required=True, help="total over every run recorded so far, in USD")
    run.add_argument("--parallel", type=int, default=PARALLEL)
    report = sub.add_parser("report")
    report.add_argument("tasks", nargs="*")
    show = sub.add_parser("show")
    show.add_argument("task")
    show.add_argument("arm")
    show.add_argument("n", type=int)
    rejudge = sub.add_parser("rejudge")
    rejudge.add_argument("task")
    rejudge.add_argument("--why", required=True, help="what was wrong with the first verdicts")
    args = parser.parse_args(argv)
    return {"run": do_run, "report": do_report, "show": do_show, "rejudge": do_rejudge}[args.mode](args)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
