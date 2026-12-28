"""The scoreboard a boss's report opens with, and the ranking of its failed guide checks.

    python -m unittest discover -s tools/raidtest/tests
"""
from __future__ import annotations

import contextlib
import dataclasses
import datetime
import io
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import checks  # noqa: E402
import pack  # noqa: E402
import score  # noqa: E402
import walks  # noqa: E402
from pools import PullRow  # noqa: E402
from pulls import DIFF_IDS, DeathRow, TraceFacts, canonical_boss  # noqa: E402
from raidobs.checks import FAIL, NONE, PASS  # noqa: E402
from raidobs.damage import LOSSES  # noqa: E402
from report import State, render  # noqa: E402

BUILT = datetime.datetime(2026, 12, 25, 12, 0, tzinfo=datetime.timezone.utc)
START = 1_798_200_000_000
SECOND = 1000


def damage(dealt: int = 1000, **lost: int) -> dict:
    kinds = {kind: lost.get(kind.replace(" ", "_"), 0) for kind in LOSSES}
    return {"ms": 300 * SECOND, "dealt": dealt,
            "roles": {"melee": {"n": 8, "time": {}, "lost": kinds},
                      "ranged": {"n": 10, "time": {}, "lost": dict.fromkeys(LOSSES, 0)}}}


def pull(outcome: str = "kill", seconds: int = 300, deaths: list[tuple[int, str]] = (), **extra) -> TraceFacts:
    rows = [DeathRow(at * SECOND, f"Bot{index}", "melee", mechanic) for index, (at, mechanic) in enumerate(deaths)]
    base = dict(path=pathlib.Path("/logs/x.ndjson"), encounter="sindragosa", built=BUILT, diff=3, warnings=[],
                hardmode=None, start_ms=START, end_ms=START + seconds * SECOND, outcome=outcome, closed=True,
                deaths=[row.name for row in rows], death_rows=rows, damage=damage())
    base.update(extra)
    return TraceFacts(**base)


def fell(at: int, mechanic: str = "Frost Breath 73061", count: int = 6) -> list[tuple[int, str]]:
    return [(at, mechanic)] * count


def raid(a: list[TraceFacts], b: list[TraceFacts], c: list[TraceFacts]) -> score.Pulls:
    return [(f"icch{3 * index + offset}", facts) for offset, mine in ((1, a), (2, b), (3, c))
            for index, facts in enumerate(mine)]


def tens(*clears: int, pulls: int = 10) -> score.Pulls:
    return raid(*([pull() for _ in range(good)] + [pull("wipe", 280, fell(250)) for _ in range(pulls - good)]
                  for good in clears))


class Stage(unittest.TestCase):
    def stage(self, pulls: score.Pulls) -> str:
        return score.stage(score.designs_of("sindragosa", pulls))

    def test_every_design_at_eight_goes_on_to_kill_time(self):
        self.assertIn("Every design is at 8 of 10. Next: kill time, and once that is done 10 more pulls a design",
                      self.stage(tens(8, 9, 10)))

    def test_one_design_at_seven_gets_them_too_but_two_or_a_six_do_not(self):
        self.assertIn("Only B is short, by one. Next: 10 more pulls", self.stage(tens(8, 7, 9)))
        self.assertIn("Below 8 of 10. Next: fix B, A;", self.stage(tens(7, 7, 9)).replace("A, B", "B, A"))
        self.assertIn("Next: fix C;", self.stage(tens(10, 10, 6)))

    def test_twenty_pulls_need_sixteen_in_each_design(self):
        self.assertIn("Stable", self.stage(tens(16, 20, 17, pulls=20)))
        self.assertIn("Not stable on 20 pulls a design. Next: fix B.", self.stage(tens(16, 15, 20, pulls=20)))

    def test_too_few_pulls_or_a_missing_design_are_not_judged(self):
        self.assertIn("this has A 10, B 9, C 10.", self.stage(tens(10, 9, 10)[:19] + tens(10, 9, 10)[20:]))
        self.assertIn("this has A 10, B 10, C 0.", self.stage(raid([pull()] * 10, [pull()] * 10, [])))


class Weakest(unittest.TestCase):
    def test_the_fewest_clears_then_the_slowest_kill(self):
        designs = score.designs_of("sindragosa", tens(9, 8, 10))
        self.assertEqual(score.weakest(designs).name, "B")
        designs = score.designs_of("sindragosa", raid([pull()], [pull()], [pull(seconds=400)]))
        self.assertEqual(score.weakest(designs).name, "C")

    def test_kills_with_many_deaths_count_only_where_kills_are_enough(self):
        messy = raid([pull(deaths=fell(200))], [pull()], [pull()])
        self.assertEqual(score.designs_of("sindragosa", messy)[0].passed, 0)
        self.assertEqual(score.designs_of("yogg-saron", messy)[0].passed, 1)

    def test_the_problem_names_the_mechanic_and_how_the_other_designs_do_with_it(self):
        bad = [pull("wipe", 280, fell(250, "Frost Aura 71052", 4) + fell(251, "Cleave 19983", 3)) for _ in range(5)]
        designs = score.designs_of("sindragosa", raid([pull()] * 10, bad + [pull()] * 5, [pull()] * 10))
        self.assertEqual(score.main_problem(designs[1], designs, "sindragosa", "25h"),
                         "deaths, most of all to Frost Aura 71052 (20 of the first 30 in its 5 failed pulls, "
                         "2.0 a pull against 0.0 in A, C)")

    def test_a_pull_that_reached_the_berserk_was_too_slow(self):
        designs = score.designs_of("sindragosa", raid([pull("wipe", 620, fell(605))], [pull()], [pull()]))
        self.assertIn("too slow, 1 of its 1 failed pull ran into the Berserk at 10:00",
                      score.main_problem(designs[0], designs, "sindragosa", "25h"))

    def test_a_raid_already_down_at_the_berserk_was_not_too_slow(self):
        designs = score.designs_of("sindragosa", raid([pull("wipe", 620, fell(400))], [pull()], [pull()]))
        self.assertNotIn("too slow", score.main_problem(designs[0], designs, "sindragosa", "25h"))

    def test_a_pace_past_the_berserk_is_too_slow_before_anyone_reaches_it(self):
        slow = [100.0 - step for step in range(31)]
        designs = score.designs_of("sindragosa", raid([pull("wipe", 300, fell(300), curve=slow)], [pull()], [pull()]))
        self.assertIn("too slow, at its pace the kill comes at 16:40, past the Berserk at 10:00",
                      score.main_problem(designs[0], designs, "sindragosa", "25h"))

    def test_without_a_failed_pull_the_problem_is_the_largest_loss(self):
        slow = pull(seconds=400, damage=damage(walking=250))
        designs = score.designs_of("sindragosa", raid([slow], [pull()], [pull()]))
        self.assertEqual(score.main_problem(designs[0], designs, "sindragosa", "25h"),
                         "no failed pull; its largest loss of damage is walking, 20% (up to 60 s of its kill)")


class Race(unittest.TestCase):
    def test_two_paces_from_the_sixth_death(self):
        curve = [100.0, 90.0, 80.0, 70.0, 60.0, 60.0, 60.0, 60.0, 60.0, 60.0, 58.0]
        race = score.race_of(pull("wipe", 120, fell(100), curve=curve))
        self.assertEqual((race.collapsed_ms, race.left), (100 * SECOND, 58.0))
        self.assertAlmostEqual(race.whole_pace_ms, 100_000 + 58 * 100_000 / 42)
        self.assertAlmostEqual(race.last_pace_ms, 100_000 + 58 * 60_000 / 2)

    def test_no_race_for_a_kill_five_deaths_or_an_early_collapse(self):
        curve = [100.0, 90.0, 80.0]
        self.assertIsNone(score.race_of(pull("kill", 120, fell(100), curve=curve)))
        self.assertIsNone(score.race_of(pull("wipe", 120, fell(100, count=5), curve=curve)))
        self.assertIsNone(score.race_of(pull("wipe", 120, fell(30), curve=curve)))

    def test_a_boss_that_stopped_losing_health_has_no_last_pace(self):
        still = [100.0, 60.0] + [60.0] * 9
        lines = score.race_lines(score.designs_of("sindragosa", raid([pull("wipe", 120, fell(100), curve=still)], [], [])),
                                 "sindragosa", "25h")
        self.assertEqual(lines, ["- A, 1 wipe: sixth death at 1:40, the boss at 60%; the kill would come at 4:10 at the "
                                 "pace since the pull, and it lost almost nothing in the last minute before that death; "
                                 "Berserk at 10:00."])


class Board(unittest.TestCase):
    def render(self, pulls: score.Pulls, boss: str = "sindragosa", diff: str = "25h") -> str:
        out = io.StringIO()
        score.render_scoreboard(boss, diff, pulls, out)
        return out.getvalue()

    def test_it_opens_with_the_weakest_design(self):
        text = self.render(tens(9, 6, 10))
        self.assertTrue(text.startswith("\n## Scoreboard\n\n**Weakest design: B, 6 of 10.** Main problem: deaths"))
        self.assertIn("| A | 9 of 10 | 9 | 5:00 | 5:00 | - | dead, 0% (up to 0 s of its kill) |", text)

    def test_the_kill_time_is_held_against_the_target_and_the_berserk(self):
        text = self.render(raid([pull(seconds=400)], [pull(seconds=200)], [pull(seconds=370)]), "val-kyr-twins")
        self.assertIn("| left before the Berserk (6:00) | target 3:16 |", text)
        self.assertIn("| A | 1 of 1 | 1 | 6:40 | 0:40 past it | 3:24 over |", text)
        self.assertIn("| B | 1 of 1 | 1 | 3:20 | 2:40 | 0:04 over |", text)

    def test_no_pull_and_no_damage(self):
        self.assertIn("No valid pull after HEAD.", self.render([]))
        text = self.render(raid([pull(damage={})], [pull(damage={})], []))
        self.assertIn("| A | 1 of 1 | 1 | 5:00 | 5:00 | - | - |", text)
        self.assertNotIn("Damage lost", text)

    def test_one_line_per_boss(self):
        self.assertEqual(score.headline_of("sindragosa", tens(9, 6, 10)),
                         "A 9/10, B 6/10, C 10/10; slowest design's kill 5:00; weakest B")
        self.assertEqual(score.headline_of("sindragosa", []), "no valid pull")

    def test_the_targets_name_known_bosses_and_difficulties(self):
        for kind, bosses in score.targets().items():
            for boss, diffs in bosses.items():
                self.assertEqual(canonical_boss(boss), boss, kind)
                self.assertLessEqual(set(diffs), set(DIFF_IDS))
                self.assertTrue(all(60 < seconds <= 900 for seconds in diffs.values()))


def walking(lost: int, areas: tuple = ("Shadow Trap", "Defile")) -> dict:
    role = {"n": 5, "alive": 500_000, "walking": 100_000, "busy": [0.9, 0.4], "needless": 60_000, "lost": lost}
    rule = {"rule": "stand", "role": "heal", "walks": 20, "yards": 200, "lost": lost,
            "verdicts": {"hit": 40_000, "not": 50_000, "early": 10_000}, "why": {"Shadow Trap": 40_000}}
    return {"areas": list(areas), "roles": {"heal": role}, "rules": [rule, {**rule, "rule": "dodge", "lost": 0}]}


class Walking(unittest.TestCase):
    def test_the_healers_row_and_the_costly_rules(self):
        lines = score.walk_lines([pull(walking=walking(30_000)), pull(walking=walking(60_000)), pull()])
        self.assertIn("Walking, over 2 pulls.", lines[0])
        self.assertIn("| healers | 20% | 60% | 90% / 40% | 9 s |", lines)
        self.assertIn("| stand | heal | 20 | 60% | 45 s |", lines)
        self.assertTrue(any("knows here: Defile, Shadow Trap." in line for line in lines))
        self.assertFalse(any("dodge |" in line or "knows no danger area" in line for line in lines))

    def test_it_says_when_the_boss_has_no_areas_and_is_silent_without_figures(self):
        self.assertTrue(any("knows no danger area" in line for line in score.walk_lines([pull(walking=walking(1, ()))])))
        self.assertEqual(score.walk_lines([pull()]), [])

    def test_the_command_lists_every_rule_with_its_reasons(self):
        self.assertIn("| stand | heal | 20 | 10.0 | 100 | 40% | 0% | 0% | 10% | 50% | 0% | 30 | Shadow Trap 40% |",
                      walks.rule_table([walking(30_000)]))


class NextStep(unittest.TestCase):
    def steps(self, pulls: score.Pulls, earlier: score.Pulls = (), boss: str = "sindragosa") -> list[score.Step]:
        return score.next_steps(score.designs_of(boss, pulls), boss, "25h", pulls, earlier)

    def names(self, *args, **kwargs) -> list[str]:
        return [step.name for step in self.steps(*args, **kwargs)]

    @staticmethod
    def older(pulls: score.Pulls, builds: int) -> score.Pulls:
        return [(pool, dataclasses.replace(facts, built=BUILT - datetime.timedelta(hours=builds)))
                for pool, facts in pulls]

    @staticmethod
    def walked(pulls: score.Pulls, lost: int, areas: tuple = ("Defile",)) -> score.Pulls:
        return [(pool, dataclasses.replace(facts, walking=walking(lost, areas))) for pool, facts in pulls]

    def test_more_pulls_until_they_settle_it(self):
        self.assertEqual(self.names(tens(10, 9, 10)[:25]), ["pull"])
        self.assertEqual(self.names(tens(8, 7, 9)), ["pull"])
        self.assertEqual(self.names(raid([pull("wipe", 280, fell(250))] * 2, [], [])), ["pull"])
        self.assertEqual(self.names(tens(4, 4, 5, pulls=5)), ["pull"])

    def test_a_bar_already_out_of_reach_is_not_pulled_to_the_end(self):
        lost = [pull("wipe", 280, fell(250))]
        early = self.steps(raid(lost * 2, lost * 2, lost))
        self.assertEqual([step.name for step in early], ["fix"])
        one = raid([pull()] * 8, lost * 3, [pull()] * 7)
        self.assertEqual([step.name for step in self.steps(one)], ["fix"])
        self.assertTrue(self.steps(one)[0].why.startswith("B: "))
        self.assertIn("Below 8 of 10 before 10 pulls a design: A 8 of 8, B 0 of 3, C 7 of 7",
                      score.stage(score.designs_of("sindragosa", one)))

    def test_eight_of_ten_goes_on_to_kill_time_and_ten_more_pulls_come_before_done(self):
        self.assertEqual(self.names(tens(8, 9, 10)), ["tactics"])
        quick = raid(*([pull(seconds=190) for _ in range(10)] for _ in range(3)))
        self.assertEqual(self.names(quick, boss="val-kyr-twins"), ["pull"])
        ready = tens(10, 10, 10)
        self.assertEqual(self.names(ready, self.older(ready, 1) + self.older(ready, 2)), ["pull"])

    def test_a_design_clearly_short_is_fixed_by_its_own_problem(self):
        steps = self.steps(tens(9, 5, 9))
        self.assertEqual([step.name for step in steps], ["fix"])
        self.assertTrue(steps[0].why.startswith("B: deaths, most of all to Frost Breath 73061"))

    def test_a_race_that_cannot_be_won_asks_for_tactics_first(self):
        slow = [100.0 - step for step in range(31)]
        lost = [pull("wipe", 300, fell(300), curve=slow) for _ in range(10)]
        steps = self.steps(raid(lost, lost, lost))
        self.assertEqual([step.name for step in steps], ["tactics", "fix"])
        self.assertEqual(steps[0].why, "A's kill would come at 16:40 at best, past the Berserk at 10:00")

    def test_two_rounds_without_a_gain_ask_for_tactics_and_one_does_not(self):
        now, same = tens(9, 5, 9), tens(9, 5, 9)
        self.assertEqual(self.names(now, self.older(same, 1)), ["fix"])
        self.assertEqual(self.names(now, self.older(same, 1) + self.older(same, 2)), ["tactics", "fix"])
        self.assertEqual(self.names(now, self.older(same, 1) + self.older(tens(3, 3, 3), 2)), ["fix"])

    def test_costly_walks_ask_for_positions_only_where_the_areas_are_known(self):
        self.assertEqual(self.names(self.walked(tens(9, 5, 9), 60_000)), ["fix", "positions"])
        self.assertEqual(self.names(self.walked(tens(9, 5, 9), 10_000)), ["fix"])
        self.assertEqual(self.names(self.walked(tens(9, 5, 9), 60_000, ())), ["fix"])

    def test_a_stable_boss_gets_faster_until_the_target_or_two_small_gains(self):
        stable = tens(20, 20, 20, pulls=20)
        self.assertEqual(self.names(stable), ["tactics"])
        self.assertEqual(self.names(stable, self.older(stable, 1) + self.older(stable, 2)), ["done"])
        quick = raid(*([pull(seconds=190) for _ in range(20)] for _ in range(3)))
        self.assertEqual(self.names(quick, boss="val-kyr-twins"), ["done"])
        self.assertIn("target 3:16", self.steps(stable, boss="val-kyr-twins")[0].why)

    def test_walks_come_first_where_walking_is_the_largest_loss_of_damage(self):
        stable = self.walked(raid(*([pull(damage=damage(walking=250)) for _ in range(20)] for _ in range(3))), 60_000)
        self.assertEqual(self.names(stable), ["positions", "tactics"])

    def test_the_scoreboard_prints_it(self):
        out = io.StringIO()
        score.render_scoreboard("sindragosa", "25h", tens(9, 5, 9), out, [])
        self.assertIn("\n**Next step: `fix`** (B: deaths", out.getvalue())
        self.assertEqual(len(pack.STEP.findall(out.getvalue())), 1)

    def test_a_page_without_the_older_builds_names_no_step(self):
        out = io.StringIO()
        score.render_scoreboard("sindragosa", "25h", tens(9, 5, 9), out)
        self.assertNotIn("Next step", out.getvalue())


def read(outcome: str, seconds: int = 300, cost: float | None = None, **verdicts: str) -> checks.Read:
    deaths = fell(200) if outcome == "wipe" else ()
    return checks.Read(pull(outcome, seconds, deaths), verdicts, {} if cost is None else {"flank": cost})


class CheckCosts(unittest.TestCase):
    def test_measured_costs_come_first_then_the_gap_in_clears_then_the_count(self):
        reads = [read("wipe", flank=PASS, cold=FAIL, often=FAIL, never=PASS) for _ in range(5)]
        reads += [read("kill", cost=12.0, flank=FAIL, cold=PASS, often=FAIL, never=PASS) for _ in range(5)]
        ranked = checks.ranked(checks.checks_of(reads), "sindragosa")
        self.assertEqual([check.name for check in ranked], ["flank", "cold", "often"])
        text = checks.render("sindragosa", "25h", reads)
        self.assertIn("| flank | 5 of 10 | 12.0 s | 100% / 0% | 5:00 / - |", text)
        self.assertIn("| cold | 5 of 10 | not measured | 0% / 100% | - / 5:00 |", text)
        self.assertIn("| often | 10 of 10 | not measured | - | - |", text)

    def test_a_check_the_pull_never_tested_is_on_neither_side(self):
        found = checks.checks_of([read("kill", flank=FAIL), read("kill", flank=NONE)])
        self.assertEqual((len(found[0].failing), len(found[0].holding)), (1, 0))

    def test_the_pulls_are_read_out_of_a_rendered_report(self):
        name = "631_9_sindragosa_1798000000.ndjson"
        good = pull(path=pathlib.Path("/logs") / name)
        ten = pull(path=pathlib.Path("/logs/631_8_sindragosa_1.ndjson"), diff=0)
        rows = [PullRow("test", "icch2", "tr-1", 1, None, "", good), PullRow("test", "icch3", "tr-2", 1, None, "", ten)]
        state = State(boss="sindragosa", diff="25h", head_sha="abc1234", head_time=BUILT - datetime.timedelta(hours=1),
                      wanted=1, pools=["icch2", "icch3"], rows=rows, counted={"icch2": [good]})
        out = io.StringIO()
        render(state, lambda command, **kwargs: mock.Mock(stdout="", stderr="", returncode=0), out)
        text = out.getvalue()
        self.assertEqual(checks.pulls_in(text), [("icch2", name)])
        self.assertEqual(checks.TITLE.search(text).groups(), ("sindragosa", "25h"))
        self.assertLess(text.index("\n## Scoreboard\n"), text.index("\n## Pulls\n"))
        self.assertIn("tools/raidtest/checks.py", text)

    def test_a_report_of_a_boss_without_checks_reads_no_trace(self):
        with tempfile.TemporaryDirectory() as folder:
            report = pathlib.Path(folder) / "r.md"
            report.write_text("# Raid test: hodir 25n\n\n| 1 | uld1 (A) | r | kill | counts | 603_1_hodir_1.ndjson |\n",
                              encoding="utf-8")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                code = checks.main(["--jobs", "1", str(report)])
        self.assertEqual((code, out.getvalue()), (0, "hodir has no guide checks.\n\n"))

    def test_the_targets_file_is_plain_json(self):
        self.assertEqual(set(json.loads(score.TARGETS.read_text(encoding="utf-8"))), {"berserk_s", "kill_s"})


if __name__ == "__main__":
    unittest.main()
