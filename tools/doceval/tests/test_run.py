import json
import os
import pathlib
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
import run  # noqa: E402

STUB = '''
import json, os, pathlib, sys
args = sys.argv[1:]
prompt = sys.stdin.read()
tools = [tool for tool in args[args.index("--tools") + 1].split(",") if tool]
judge = "--json-schema" in args
hook = json.loads(args[args.index("--settings") + 1])["hooks"]["InstructionsLoaded"][0]["hooks"][0]["command"]
log = pathlib.Path(hook.split("'")[1])
rules = sorted(pathlib.Path(".claude/rules").glob("*.md")) if pathlib.Path(".claude").exists() else []
rules += sorted(pathlib.Path(".").glob("CLAUDE.md"))
mode = os.environ.get("STUB_MODE", "")
if mode == "leak":
    rules.append(pathlib.Path.home() / ".claude" / "rules" / "x.md")
log.write_text("".join(json.dumps({"file_path": str(path.resolve())}) + "\\n\\n" for path in rules), encoding="utf-8")
print(json.dumps({"type": "system", "subtype": "init", "tools": tools + (["Bash"] if mode == "tool" else []),
                  "mcp_servers": []}))
if judge:
    print(json.dumps({"type": "result", "total_cost_usd": 0.01, "structured_output":
                      {"slip": {"evidence": "x", "mistake": "+slip" in prompt}}}))
else:
    if mode != "idle":
        for doc in pathlib.Path(".").glob("notes.md"):
            pathlib.Path("answers.json").write_text(doc.read_text())
        path = pathlib.Path("src/a.cpp")
        path.write_text(path.read_text() + ("fixed\\n" if rules else "slip\\n"))
    print(json.dumps({"type": "result", "total_cost_usd": 0.5, "num_turns": 3, "result": "done"}))
'''


class RunTest(unittest.TestCase):
    def setUp(self):
        hold = tempfile.TemporaryDirectory()
        self.addCleanup(hold.cleanup)
        self.dir = pathlib.Path(hold.name)
        (self.dir / "stub.py").write_text(STUB, encoding="utf-8")
        (self.dir / "src").mkdir()
        (self.dir / "src" / "a.cpp").write_text("one\n", encoding="utf-8")
        task = self.dir / "tasks" / "demo"
        task.mkdir(parents=True)
        (task / "task.json").write_text(json.dumps({"slice": ["src/*"], "checks": {"slip": "it says slip"}}))
        (task / "prompt.md").write_text("Do it.")
        (task / "rule.md").write_text("Never slip.")
        (self.dir / "work").mkdir()
        for name, value in (("REPO", self.dir), ("TASKS", self.dir / "tasks"), ("WORK", self.dir / "work"),
                            ("LOGS", self.dir / "work" / "logs"),
                            ("RESULTS", self.dir / "runs.jsonl"),
                            ("program", lambda: [sys.executable, str(self.dir / "stub.py")])):
            patch = mock.patch.object(run, name, value)
            patch.start()
            self.addCleanup(patch.stop)

    def one(self, arm, mode=""):
        with mock.patch.dict(os.environ, {"STUB_MODE": mode}):
            return run.one_run("demo", run.load_task("demo"), arm, 1)

    def test_only_the_arm_with_the_text_loads_it(self):
        self.assertTrue(self.one("without")["checks"]["slip"]["mistake"])
        self.assertFalse(self.one("with")["checks"]["slip"]["mistake"])

    def test_the_arm_without_notes_gets_an_empty_file(self):
        run.place_doc({"doc": {"path": "docs/a.md", "old": "x"}}, "none", self.dir / "copy")
        self.assertEqual((self.dir / "copy" / "docs" / "a.md").read_text(encoding="utf-8"), "No notes yet.\n")

    def test_a_core_file_lands_beside_the_module_files(self):
        (self.dir / "server" / "game").mkdir(parents=True)
        (self.dir / "server" / "game" / "Spell.cpp").write_text("cone", encoding="utf-8")
        with mock.patch.object(run, "CORE", self.dir / "server"):
            run.copy_slice({"slice": ["src/*", "core/game/Spell.*"]}, self.dir / "copy")
        self.assertEqual((self.dir / "copy" / "core" / "game" / "Spell.cpp").read_text(encoding="utf-8"), "cone")
        self.assertTrue((self.dir / "copy" / "src" / "a.cpp").exists())

    def test_two_versions_of_a_doc_are_graded_by_the_key(self):
        def git(*args):
            subprocess.run(["git", "-c", "user.name=x", "-c", "user.email=x@x", *args], cwd=self.dir, check=True,
                           capture_output=True, env={**os.environ, "GIT_CEILING_DIRECTORIES": str(self.dir.parent)})
        notes = self.dir / "notes.md"
        git("init")
        notes.write_text('{"p1": {"verdict": "do", "why": "x"}}')
        git("add", "notes.md")
        git("commit", "-m", "x")
        notes.write_text('{"p1": {"verdict": "dont", "why": "y"}}')
        folder = self.dir / "tasks" / "demo"
        (folder / "task.json").write_text(json.dumps({"slice": ["src/*"], "answers": {"p1": "dont"},
                                                      "doc": {"path": "notes.md", "old": "HEAD"}}))
        self.assertEqual(self.one("old")["checks"], {"p1": {"evidence": "do: x", "mistake": True}})
        self.assertEqual(self.one("new")["checks"], {"p1": {"evidence": "dont: y", "mistake": False}})
        path = folder / "task.json"
        path.write_text(json.dumps({**json.loads(path.read_text()), "answers": {"p1": "do"}}))
        run.main(["rejudge", "demo", "--why", "the key was wrong"])
        self.assertEqual([(row["arm"], row["cost"], row["checks"]["p1"]["mistake"]) for row in run.read_results()],
                         [("new", 0.0, True), ("old", 0.0, False)])
        notes.write_text("no json")
        self.assertIn("answers.json", self.one("new")["void"])

    def test_an_arm_can_hold_the_docs_of_a_commit(self):
        def git(*args):
            subprocess.run(["git", "-C", str(self.dir), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                            *args], check=True, capture_output=True,
                           env={**os.environ, "GIT_CEILING_DIRECTORIES": str(self.dir.parent)})
        for rel in ("CLAUDE.md", ".claude/rules/raid.md", "docs/a.md", "docs/plans/b.md"):
            (self.dir / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.dir / rel).write_text("text", encoding="utf-8")
        git("init", "-q")
        git("add", "CLAUDE.md", ".claude", "docs")
        git("commit", "-q", "-m", "state")
        top = self.dir / "tree"
        run.place_tree("HEAD", top)
        self.assertEqual(sorted(path.relative_to(top).as_posix() for path in top.rglob("*") if path.is_file()),
                         [".claude/rules/raid.md", "CLAUDE.md", "docs/a.md"])
        path = self.dir / "tasks" / "demo" / "task.json"
        path.write_text(json.dumps({**json.loads(path.read_text()), "tree": {"after": "HEAD"}}))
        self.assertEqual(self.one("after")["checks"]["slip"]["mistake"], False)

    def test_the_judge_is_not_told_the_arm(self):
        self.one("with")
        prompts = run.judge_prompt(run.load_task("demo"), "Do it.", "+slip", "done")
        self.assertNotIn("Never slip", prompts)

    def test_a_run_that_loaded_something_else_is_void(self):
        self.assertIn("instructions loaded", self.one("without", "leak")["void"])
        self.assertIn("extra tools", self.one("without", "tool")["void"])
        self.assertEqual(self.one("without", "idle")["void"], "changed nothing")

    def test_a_tool_call_outside_the_folder_is_void(self):
        records = [{"type": "system", "subtype": "init", "tools": ["Read"], "mcp_servers": []},
                   {"type": "assistant", "message": {"content": [
                       {"type": "tool_use", "name": "Read", "input": {"file_path": str(self.dir.parent / "x")}}]}}]
        self.assertIn("outside", run.startup_problem(records, [], self.dir, None, ["Read"]))
        records[1]["message"]["content"][0]["input"]["file_path"] = str(self.dir / "src" / "a.cpp")
        self.assertEqual(run.startup_problem(records, [], self.dir, None, ["Read"]), "")

    def test_a_run_may_read_back_its_own_saved_tool_result(self):
        with mock.patch.dict(os.environ, {"CLAUDE_CONFIG_DIR": str(self.dir / "home")}):
            own = run.saved_results(self.dir / "run-_a.b" / "work")
            self.assertTrue(own.name.endswith("-run--a-b-work"), own.name)
            records = [{"type": "system", "subtype": "init", "tools": ["Read"], "mcp_servers": []},
                       {"type": "assistant", "message": {"content": [{"type": "tool_use", "name": "Read", "input": {
                           "file_path": str(own / "session" / "tool-results" / "toolu_1.txt")}}]}}]
            self.assertEqual(run.startup_problem(records, [], self.dir / "run-_a.b" / "work", None, ["Read"]), "")
            self.assertIn("outside", run.startup_problem(records, [], self.dir / "run-c" / "work", None, ["Read"]))

    def test_a_run_judged_again_replaces_its_first_verdict(self):
        self.one("without")
        first = {"task": "demo", "arm": "without", "n": 1, "cost": 1.0,
                 "checks": {"slip": {"evidence": "wrong key", "mistake": False}}}
        run.RESULTS.write_text(json.dumps(first) + "\n", encoding="utf-8")
        run.main(["rejudge", "demo", "--why", "the key was wrong"])
        rows = run.read_results()
        self.assertEqual(len(rows), 2)
        self.assertEqual(rows[1]["rejudged"], "the key was wrong")
        self.assertEqual([row["checks"]["slip"]["mistake"] for row in run.latest(rows)], [True])

    def test_rules_above_the_run_folder_stop_it(self):
        (self.dir / "CLAUDE.md").write_text("x")
        self.assertIn(self.dir / "CLAUDE.md", run.rules_above(self.dir / "work"))
        with self.assertRaises(SystemExit):
            run.main(["run", "demo", "with", "--budget", "5"])

    def test_the_budget_stops_before_it_is_passed(self):
        self.enterContext(mock.patch.object(run, "rules_above", return_value=[]))
        with mock.patch("builtins.print"):
            code = run.main(["run", "demo", "with:3", "without:3", "--budget", "5.2", "--parallel", "1"])
        self.assertEqual(code, 3)
        self.assertEqual([(row["arm"], row["n"]) for row in run.read_results()], [("with", 1), ("without", 1)])

    def test_missing_keeps_the_arms_even_and_redoes_void_runs(self):
        rows = [{"task": "demo", "arm": "with", "n": 1, "checks": {}},
                {"task": "demo", "arm": "with", "n": 2, "void": "x"}]
        self.assertEqual(run.missing(rows, "demo", {"with": 2, "without": 2}),
                         [("without", 1), ("with", 2), ("without", 2)])

    def test_the_session_does_not_reach_the_child(self):
        kept = run.child_env({"PATH": "p", "CLAUDECODE": "1", "CLAUDE_CODE_ENTRYPOINT": "x", "CLAUDE_CONFIG_DIR": "c"})
        self.assertEqual(kept, {"PATH": "p", "CLAUDE_CONFIG_DIR": "c", "FORCE_PROMPT_CACHING_5M": "1"})

    def test_fisher(self):
        self.assertAlmostEqual(run.fisher(4, 6, 0, 6), 15 / 495)
        self.assertAlmostEqual(run.fisher(3, 3, 0, 3), 1 / 20)
        self.assertEqual(run.fisher(0, 6, 0, 6), 1)


if __name__ == "__main__":
    unittest.main()
