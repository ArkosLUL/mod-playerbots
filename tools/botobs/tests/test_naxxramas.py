"""Tests for the Naxxramas readers.

    python -m unittest discover -s tools/botobs/tests

No trace of a Naxxramas pull with these probes exists yet, so synthetic pulls pin what each section reads,
and the shared fixture shows every reader refuses another boss's trace rather than raising.
"""
from __future__ import annotations

import contextlib
import importlib
import io
import json
import pathlib
import sys
import tempfile
import unittest
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import naxxramas  # noqa: E402
from raidobs.encounter import NAXX_PREFIXES  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL = BOTOBS / "fixtures" / "full-v14.ndjson"
READERS = {slug: importlib.import_module(f"bosses.{slug.replace('-', '_')}") for slug in set(NAXX_PREFIXES.values())}

DECIMATE = 28375
BOSS = 4294968700
SECOND = 4294968701
UNDERSTUDY = 4294968702
TANK = 8101
OFFTANK = 8102
MAGE = 8103
PRIEST = 8104


def note(when: int, key: str, value) -> dict:
    return {"t": when, "e": "note", "g": TANK, "k": key, "txt": str(value)}


def unit(guid: int, entry: int, name: str) -> dict:
    return {"t": 0, "e": "unit", "g": guid, "en": entry, "n": name}


def snap(when: int, *targets: tuple[int, int]) -> dict:
    return {"t": when, "e": "snap", "hz": [], "u": [
        [guid, 0.0, 0.0, 80.0, 0.0, 90.0, 0, target, 0, 0, 0, 0, 0, 0] for guid, target in targets]}


def death(when: int, guid: int, spell: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": BOSS, "blow": [BOSS, 9000],
            "rewind": [[when - 10, BOSS, spell, 9000, 0]], "cause": "combat"}


def pull(boss: str, name: str, extra: list[dict]) -> Trace:
    records = [
        {"e": "hdr", "v": 20, "ts": 1792000000000, "map": 533, "inst": 9, "diff": 1, "boss": boss,
         "cfg": {"cheats": ""},
         "roster": [{"g": TANK, "n": "Bulwark", "r": "tank", "c": 1, "h": 0},
                    {"g": OFFTANK, "n": "Aegis", "r": "tank", "c": 2, "h": 0},
                    {"g": MAGE, "n": "Frost", "r": "ranged", "c": 8, "h": 0},
                    {"g": PRIEST, "n": "Mend", "r": "heal", "c": 5, "h": 0}]},
        {"t": 0, "e": "pull", "boss": boss, "src": "bossstate"},
        {"t": 0, "e": "unit", "g": BOSS, "en": 1, "n": name, "b": 1},
        {"t": 0, "e": "spell", "sp": DECIMATE, "n": "Decimate"},
        *extra,
        {"t": 90000, "e": "end", "out": "wipe"},
    ]
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"533_9_{boss}_1792000000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, trace: Trace) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out):
        show(trace)
    return out.getvalue()


class EveryReader(unittest.TestCase):
    def test_all_fifteen_have_a_reader(self):
        self.assertEqual(len(READERS), 15)

    def test_phases_and_deaths_name_the_phase(self):
        for slug, module in READERS.items():
            reader = module.READER
            if not reader.phase_key:
                continue
            values = list(reader.phases)
            trace = pull(slug, reader.title, [
                note(0, reader.phase_key, values[0]), note(40000, reader.phase_key, values[-1]),
                death(50000, MAGE, DECIMATE)])
            self.assertIn(f"phases: {reader.phases[values[0]]} 0:00.000-0:40.000, "
                          f"{reader.phases[values[-1]]} 0:40.000-1:30.000", printed(reader.show_phases, trace), slug)
            text = printed(reader.show_deaths, trace)
            self.assertIn(f"deaths: 1, the first at 0:50.000 in {reader.phases[values[-1]]} to "
                          f"{trace.spell(DECIMATE)} from {reader.title}", text, slug)
            self.assertIn("Frost (ranged)", text, slug)

    def test_a_fight_of_one_phase_says_so_and_still_names_the_blow(self):
        for slug, module in READERS.items():
            reader = module.READER
            if reader.phase_key:
                continue
            trace = pull(slug, reader.title, [death(50000, MAGE, DECIMATE), death(51000, PRIEST, DECIMATE)])
            self.assertIn(naxxramas.ONE_PHASE, printed(reader.show_phases, trace), slug)
            text = printed(reader.show_deaths, trace)
            blow = f"{trace.spell(DECIMATE)} from {reader.title}"
            self.assertIn(f"deaths: 2, the first at 0:50.000 to {blow}", text, slug)
            self.assertIn(f"{blow} x2", text, slug)

    def test_a_silent_probe_is_named_in_the_banner(self):
        for slug, module in READERS.items():
            reader = module.READER
            text = printed(reader.show_banner, pull(slug, reader.title, []))
            self.assertIn(f"{slug} 25-man normal", text, slug)
            for key in ([reader.phase_key] if reader.phase_key else []) + [key for key, _ in reader.holders]:
                self.assertIn(key, text, slug)

    def test_another_bosss_trace_reads_empty(self):
        trace = Trace(FULL)
        for slug, module in READERS.items():
            self.assertIn(f"not a {module.TITLE} pull", printed(module.READER.show_banner, trace), slug)
            for _, _, show in module.SECTIONS:
                self.assertEqual(printed(show, trace), "", slug)

    def test_every_summary_row_is_a_section(self):
        for slug, module in READERS.items():
            self.assertLessEqual(set(module.SUMMARY), {flag for flag, _, _ in module.SECTIONS}, slug)

    def test_the_command_line_prints_the_summary(self):
        for slug, module in READERS.items():
            out = io.StringIO()
            with mock.patch.object(sys, "argv", [slug, str(FULL), "--summary"]), contextlib.redirect_stdout(out):
                self.assertEqual(module.main(), 0, slug)
            self.assertIn(f"not a {module.TITLE} pull", out.getvalue(), slug)


class Holders(unittest.TestCase):
    def tanks(self, slug: str, extra: list[dict]) -> str:
        reader = READERS[slug].READER
        return printed(reader.show_tanks, pull(slug, reader.title, extra))

    def test_a_player_who_is_no_tank_is_named_with_its_time(self):
        text = self.tanks("gluth", [note(0, "gluth.holder", TANK), note(60000, "gluth.holder", MAGE),
                                    note(62000, "gluth.holder", OFFTANK)])
        self.assertIn("held Gluth: Bulwark (tank) 60.0 s, Aegis (tank) 28.0 s, Frost (ranged) 2.0 s", text)
        self.assertIn("1:00.000  on Frost (ranged) for 2.0 s", text)
        self.assertEqual(text.count("  on "), 1)

    def test_nobody_reads_as_nobody(self):
        text = self.tanks("heigan-the-unclean", [note(0, "heigan.holder", TANK), note(45000, "heigan.holder", 0)])
        self.assertIn("nobody 45.0 s", text)
        self.assertNotIn("  on ", text)

    def test_an_understudy_is_no_player(self):
        text = self.tanks("instructor-razuvious", [
            unit(UNDERSTUDY, 16803, "Death Knight Understudy"),
            note(0, "razuvious.holder", UNDERSTUDY), note(80000, "razuvious.holder", PRIEST)])
        self.assertIn("Death Knight Understudy (?) 80.0 s", text)
        self.assertEqual(text.count("  on "), 1)
        self.assertIn("1:20.000  on Mend (heal) for 10.0 s", text)

    def test_the_two_probed_horsemen_and_the_two_off_the_snapshots(self):
        thane, baron = BOSS, SECOND
        text = self.tanks("four-horsemen", [
            unit(thane, 16064, "Thane Korth'azz"), unit(baron, 30549, "Baron Rivendare"),
            note(0, "horsemen.zeliek", MAGE), note(0, "horsemen.blaumeux", PRIEST),
            *(snap(at, (thane, TANK), (baron, OFFTANK)) for at in range(0, 10001, 250))])
        self.assertIn("held Sir Zeliek: Frost (ranged) 90.0 s", text)
        self.assertIn("held Lady Blaumeux: Mend (heal) 90.0 s", text)
        self.assertIn("Thane Korth'azz, off the snapshots: Bulwark (tank) 10 s", text)
        self.assertIn("Baron Rivendare, off the snapshots: Aegis (tank) 10 s", text)

    def test_thaddius_names_who_had_each_of_the_pair(self):
        stalagg, feugen = SECOND, UNDERSTUDY
        text = self.tanks("thaddius", [
            unit(stalagg, 15929, "Stalagg"), unit(feugen, 15930, "Feugen"), note(60000, "thaddius.holder", TANK),
            *(snap(at, (stalagg, TANK if at < 6000 else OFFTANK), (feugen, OFFTANK)) for at in range(0, 10001, 250))])
        self.assertIn("held Thaddius: Bulwark (tank) 30.0 s", text)
        self.assertIn("Stalagg, off the snapshots: Bulwark (tank) 6 s, Aegis (tank) 4 s", text)
        self.assertIn("Feugen, off the snapshots: Aegis (tank) 10 s", text)

    def test_patchwerk_comes_off_the_snapshots(self):
        self.assertIn("Patchwerk, off the snapshots: never seen", self.tanks("patchwerk", []))
        text = self.tanks("patchwerk", [unit(BOSS, 16028, "Patchwerk"),
                                        *(snap(at, (BOSS, TANK)) for at in range(0, 10001, 250))])
        self.assertIn("Patchwerk, off the snapshots: Bulwark (tank) 10 s", text)


if __name__ == "__main__":
    unittest.main()
