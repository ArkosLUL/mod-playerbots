"""Tests for the check of the docs against the tree they describe.

    python -m unittest discover -s tools/doclint/tests

Each test builds a small core and module in a temp folder.
"""
from __future__ import annotations

import contextlib
import importlib.util
import io
import os
import pathlib
import subprocess
import sys
import tempfile
import unittest
from unittest import mock

REPO = pathlib.Path(__file__).resolve().parents[3]
_spec = importlib.util.spec_from_file_location("doclint", REPO / "tools" / "doclint" / "doclint.py")
doclint = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(doclint)


class Tree(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name).resolve()
        self.repo = self.root / "modules" / "mod-playerbots"
        kept = self.root / "kept"
        kept.mkdir()
        for patch in (mock.patch.object(doclint, "REPO", self.repo),
                      mock.patch.object(doclint.tempfile, "gettempdir", lambda: str(kept)),
                      mock.patch.dict(os.environ, {"GIT_CEILING_DIRECTORIES": str(self.root.parent)})):
            patch.start()
            self.addCleanup(patch.stop)
        self.forget()
        self.addCleanup(self.forget)
        self.write("src/Thing.cpp", "float constexpr ICE_RADIUS = 6.5f;\nuint32 constexpr SPENT_MS = 3300;\n"
                                    "class IceTombAction {};\nauto x = SPELL_AURA_MOD_TAUNT;\n")
        self.write("conf/playerbots.conf.dist", "AiPlayerbot.Enabled = 1\nPlayerbots.Obs.MaxDirMB = 5\n")

    @staticmethod
    def forget():
        for cached in (doclint.tree_texts, doclint.tree_names, doclint.all_names, doclint.options,
                       doclint.read_in_source, doclint.constants):
            cached.cache_clear()

    def write(self, rel: str, text: str):
        path = self.repo / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8", newline="\n")

    def git(self, repo: pathlib.Path, *args: str):
        subprocess.run(["git", "-C", str(repo), "-c", "user.name=t", "-c", "user.email=t@example.invalid",
                        "-c", "commit.gpgsign=false", "-c", "core.autocrlf=false", *args], check=True,
                       capture_output=True)

    def commit(self, repo: pathlib.Path):
        self.assertTrue(repo.is_relative_to(self.root))
        if not (repo / ".git").exists():
            subprocess.run(["git", "init", "-q", str(repo)], check=True, capture_output=True)
        self.assertTrue((repo / ".git").exists())
        self.git(repo, "add", "-A")
        self.git(repo, "commit", "-q", "-m", "state")

    def checks(self, text: str, rel: str = "docs/a.md") -> list[str]:
        self.write(rel, text)
        return [finding.check for finding in doclint.run([doclint.Doc(rel, text)])]


class Links(Tree):
    def test_missing_file(self):
        self.assertEqual(self.checks("See [b](b.md)."), ["dead-link"])

    def test_missing_anchor(self):
        self.write("docs/b.md", "# The `Old` name\n")
        self.assertEqual(self.checks("[b](b.md#the-new-name)"), ["dead-link"])

    def test_links_that_work(self):
        self.write("docs/b.md", "# The `Old` name, v2\n## Same\n## Same\n")
        self.assertEqual(self.checks("# Top\n[a](#top) [b](b.md#the-old-name-v2) [c](b.md#same-1) "
                                     "[d](../src/Thing.cpp#L2) [e](https://example.com/x)"), [])

    def test_link_in_code_is_no_link(self):
        self.assertEqual(self.checks("`[b](b.md)`\n```\n[b](b.md)\n```\n"), [])


class Names(Tree):
    def test_gone_name(self):
        self.assertEqual(self.checks("Call `IceTombMultiplier`."), ["unknown-name"])

    def test_known_names(self):
        self.assertEqual(self.checks("`IceTombAction::Execute` `SPENT_MS`"), [])

    def test_short_names(self):
        self.assertEqual(self.checks("`MOD_TAUNT` and `IceTomb`"), [])

    def test_text_that_says_it_is_gone(self):
        self.assertEqual(self.checks("`IceTombMultiplier` was\ndeleted: it never ran."), [])

    def test_patterns_and_commands_are_no_names(self):
        self.assertEqual(self.checks("`SPELL_ICE_*` `python IceThing.py --all` `<IceName>` `IceSettings.env`"), [])

    def test_core_and_sibling_names(self):
        core = self.root / "src" / "server" / "Unit.h"
        core.parent.mkdir(parents=True)
        core.write_text("void ProhibitSchool();", encoding="utf-8")
        sibling = self.root / "modules" / "mod-other"
        (sibling / "conf").mkdir(parents=True)
        (sibling / "conf" / "other.conf.dist").write_text("Dungeon.Test.RosterDir = 1\n", encoding="utf-8")
        self.commit(sibling)
        (self.root / ".gitignore").write_text("modules/\nkept/\n", encoding="utf-8")
        self.commit(self.root)
        text = "`ProhibitSchool` `AC_DUNGEON_TEST_ROSTER_DIR` `AC_DUNGEON_TEST_ROSTER_FILE`"
        for _ in range(2):
            self.forget()
            found = doclint.check_names([doclint.Doc("docs/a.md", text)])
            self.assertEqual(["ROSTER_FILE" in finding.message for finding in found], [True])


class Values(Tree):
    def test_wrong_number(self):
        self.assertEqual(self.checks("`ICE_RADIUS` is 8 yd."), ["stale-number"])

    def test_right_numbers_in_other_units(self):
        self.assertEqual(self.checks("`ICE_RADIUS` 6.5 yd, `SPENT_MS` 3.3s, `SPENT_MS` = 3300"), [])

    def test_numbers_that_are_not_the_value(self):
        self.assertEqual(self.checks("`SPENT_MS` = 3,300 ms; past `ICE_RADIUS` 29-34% of the time"), [])

    def test_constant_with_two_values_is_left_out(self):
        self.write("src/Other.cpp", "float constexpr ICE_RADIUS = 9.0f;\n")
        self.assertEqual(self.checks("`ICE_RADIUS` is 8 yd."), [])

    def test_option(self):
        self.assertEqual(self.checks("Set `AiPlayerbot.Enabeld = 1`."), ["unknown-option"])
        self.assertEqual(self.checks("`AiPlayerbot.Enabled`, `Playerbots.Obs`, `AiPlayerbot.X`, `Playerbot.env`"), [])


class NewOnly(Tree):
    def lint(self, *args: str) -> tuple[int, str]:
        self.forget()
        out = io.StringIO()
        with mock.patch.object(sys, "argv", ["doclint.py", *args]), contextlib.redirect_stdout(out):
            return doclint.main(), out.getvalue()

    def test_old_finding_warns_and_new_one_fails(self):
        self.write("docs/a.md", "`GoneThing`\n")
        self.write("AGENTS.md", "fine\n")
        self.commit(self.repo)
        self.assertEqual(self.lint()[0], 0)
        self.write("docs/a.md", "moved down\n\n`GoneThing`\n")
        self.assertEqual(self.lint()[0], 0)
        self.write("docs/a.md", "`GoneThing` `OtherThing`\n")
        code, out = self.lint()
        self.assertEqual(code, 1)
        self.assertIn("OtherThing", out)
        self.assertNotIn("GoneThing", out)

    def test_untracked_doc_fails_and_plans_and_test_tasks_are_skipped(self):
        self.write("docs/b.md", "fine\n")
        self.commit(self.repo)
        self.write("docs/plans/x/x.PLAN.md", "`GoneThing`\n")
        self.assertEqual(self.lint()[0], 0)
        self.write("tools/doceval/tasks/x/rule.md", "`GoneThing`\n")
        self.assertEqual(self.lint(str(self.repo / "tools/doceval/tasks/x/rule.md"))[0], 0)
        self.write("docs/a.md", "`GoneThing`\n")
        self.assertEqual(self.lint()[0], 1)

    def test_upstream_file_only_warns(self):
        self.write("AGENTS.md", "fine\n")
        self.commit(self.repo)
        self.write("AGENTS.md", "`GoneThing`\n")
        code, out = self.lint("--warnings")
        self.assertEqual(code, 0)
        self.assertIn("GoneThing", out)


class Rules(Tree):
    HEAD = '---\npaths:\n  - "src/Ai/Raid/**"\n---\n'

    def test_rule_without_paths(self):
        self.assertEqual(self.checks("# Raid\n\npaths: none\n", ".claude/rules/raid.md"), ["rule-scope"])

    def test_rule_too_long(self):
        self.assertEqual(self.checks(self.HEAD + "word " * 1700, ".claude/rules/raid.md"), ["rule-size"])

    def test_good_rule_and_long_doc(self):
        self.assertEqual(self.checks(self.HEAD + "word " * 1500, ".claude/rules/raid.md"), [])
        self.assertEqual(self.checks("word " * 1700, "docs/a.md"), [])


class Message(unittest.TestCase):
    def test_good(self):
        for text in ("fix(Raid/ICC): Stop a bot\n", "docs: Say why\n\nOne reason.\n", "Merge branch 'x'\n"):
            self.assertEqual(doclint.check_message(text), [], text)

    def test_bad(self):
        for text in ("fix(raidtest): show the raid", "Fix the raid", "fix(Raid): Stop it.", "feat(Raid): " + "A" * 61,
                     "fix(Raid): Stop it\nbecause", "fix(Raid): Stop it\n\nCo-Authored-By: Claude <x@example.invalid>"):
            self.assertEqual(len(doclint.check_message(text)), 1, text)


if __name__ == "__main__":
    unittest.main()
