"""Tests for the reader of silent failures over several pulls.

    python -m unittest discover -s tools/botobs/tests
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))
from raidobs.suspects import EVENTS, below_floor, churn, merge, pacing, render, suspects  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

SECOND = 1000
BOSS = 99


def snap(when: int, places: dict[int, tuple], target: int = 0) -> dict:
    return {"t": when, "e": "snap",
            "u": [[guid, x, y, z, 0.0, 100.0, 100.0, target, 0, 0, 0, 0] for guid, (x, y, z) in places.items()]}


class Pull(unittest.TestCase):
    def trace(self, records: list, events=EVENTS, count: int = 6) -> Trace:
        roster = [{"g": guid, "n": f"Bot{guid}", "r": "heal" if guid == 6 else "ranged"} for guid in range(1, count + 1)]
        rows = [{"v": 14, "e": "hdr", "boss": "sindragosa", "map": 631, "roster": roster},
                {"t": 0, "e": "unit", "g": BOSS, "n": "Sindragosa", "b": 1}, *records]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "631_1_sindragosa_1796650000.ndjson"
            path.write_text("\n".join(json.dumps(row) for row in rows) + "\n", encoding="utf-8")
            return Trace(path, events)

    def rows(self, records: list) -> list[tuple[str, str]]:
        return [(row["kind"], row["what"]) for row in suspects(self.trace(records))["rows"]]


class Loading(Pull):
    def test_only_the_wanted_events_and_the_definitions_are_kept(self):
        records = [{"t": 5, "e": "heal", "s": 1}, {"t": 6, "e": "note", "g": 1, "k": "a", "txt": "b"}]
        trace = self.trace(records)
        self.assertEqual([rec["e"] for rec in trace.records], ["note"])
        self.assertEqual(trace.name(BOSS), "Sindragosa")
        self.assertEqual(len(self.trace(records, None).records), 2)


class Floor(Pull):
    def pull(self, fallen: dict[int, tuple], down_at: int = 5, up_at: int = 9, death: bool = False) -> list[dict]:
        rows = []
        for second in range(12):
            places = {guid: (float(guid), 0.0, 200.0) for guid in range(1, 7)}
            if down_at <= second < up_at:
                places.update(fallen)
            rows.append(snap(second * SECOND, places))
        if death:
            rows = [row for row in rows if row["t"] <= down_at * SECOND]
            rows.append({"t": down_at * SECOND + 200, "e": "death", "g": next(iter(fallen))})
        return below_floor(self.trace(rows))

    def test_a_bot_under_the_others(self):
        found, = self.pull({2: (2.0, 0.0, 180.0)})
        self.assertEqual((found["guid"], found["start"], found["ms"], found["z"], found["died"]),
                         (2, 5000, 3000, 180.0, False))

    def test_a_bot_past_the_edge_where_nobody_stood(self):
        self.assertEqual([row["guid"] for row in self.pull({2: (25.0, 0.0, 150.0)})], [2])

    def test_a_fall_that_kills_within_a_second_counts(self):
        found, = self.pull({2: (25.0, 0.0, 150.0)}, death=True)
        self.assertTrue(found["died"])

    def test_steps_and_a_raid_that_moves_down_together_are_no_fall(self):
        self.assertEqual(self.pull({2: (2.0, 0.0, 196.0)}), [])
        self.assertEqual(self.pull({guid: (40.0 + guid / 10, 0.0, 150.0) for guid in range(1, 7)}), [])

    def test_a_portal_to_a_lower_room_is_no_fall(self):
        self.assertEqual(self.pull({2: (80.0, 0.0, 150.0)}), [])

    def test_a_level_walk_under_where_others_were_lifted_is_no_fall(self):
        lifted = {guid: (24.0, 0.0, 230.0) for guid in range(1, 6)}
        rows = [snap(0, {guid: (0.0, 0.0, 200.0) for guid in range(1, 7)}), snap(SECOND, {**lifted, 6: (0.0, 0.0, 200.0)})]
        rows += [snap((2 + n) * SECOND, {**lifted, 6: (24.0, 0.0, 200.0)}) for n in range(4)]
        self.assertEqual(below_floor(self.trace(rows)), [])

    def test_stairs_only_one_bot_takes_are_no_fall(self):
        rows = [snap(second * SECOND, {**{guid: (0.0, 0.0, 200.0) for guid in range(1, 6)},
                                       6: (6.0 * second, 0.0, 200.0 - 4.0 * second)}) for second in range(9)]
        self.assertEqual(below_floor(self.trace(rows)), [])

    def test_the_lower_side_of_a_ledge_is_no_fall(self):
        ledge = {guid: (20.0, 0.0, 200.0) for guid in (3, 4, 5)} | {guid: (24.0, 0.0, 190.0) for guid in (1, 6)}
        rows = [snap(0, {guid: (20.0, 0.0, 200.0) for guid in range(1, 7)}),
                snap(SECOND, {guid: (24.0, 0.0, 190.0) for guid in range(1, 7)})]
        rows += [snap((2 + n) * SECOND, {**ledge, 2: (20.0, 0.0, 190.0)}) for n in range(4)]
        self.assertEqual(below_floor(self.trace(rows)), [])


class Pacing(Pull):
    @staticmethod
    def order(when: int, by: str, x: float) -> dict:
        return {"t": when, "e": "move", "g": 1, "x": x, "y": 0.0, "z": 0.0, "ok": 1, "by": by}

    def test_two_movers_taking_turns(self):
        found, = pacing(self.trace([self.order(1000 * n, "ab"[n % 2], 20.0 * (n % 2)) for n in range(9)]))
        self.assertEqual((found["turns"], found["by"]), (8, ("a", "b")))

    def test_close_goals_slow_turns_and_one_mover_are_no_pacing(self):
        for orders in ([self.order(1000 * n, "ab"[n % 2], 2.0 * (n % 2)) for n in range(9)],
                       [self.order(9000 * n, "ab"[n % 2], 20.0 * (n % 2)) for n in range(9)],
                       [self.order(1000 * n, "a", 20.0 * (n % 2)) for n in range(9)],
                       [self.order(1000 * n, "abc"[n % 3], 20.0 * (n % 3)) for n in range(9)]):
            self.assertEqual(pacing(self.trace(orders)), [])


class Churn(Pull):
    @staticmethod
    def note(when: int, text: str) -> dict:
        return {"t": when, "e": "note", "g": 1, "k": "sindy.hold", "txt": text}

    def test_a_note_that_flips_every_tick(self):
        found, = churn(self.trace([self.note(100 * n, "ab"[n % 2]) for n in range(20)]))
        self.assertEqual((found["key"], found["flips"], found["values"]), ("sindy.hold", 19, ("a", "b")))

    def test_a_count_down_and_a_slow_note_are_no_churn(self):
        self.assertEqual(churn(self.trace([self.note(100 * n, str(n)) for n in range(20)])), [])
        self.assertEqual(churn(self.trace([self.note(2000 * n, "ab"[n % 2]) for n in range(20)])), [])


class Merge(unittest.TestCase):
    @staticmethod
    def pull(name: str, rows=()) -> dict:
        return {"name": name, "boss": "sindragosa", "rows": list(rows)}

    def test_rows_group_by_cause_and_name_the_worst(self):
        row = {"kind": "pacing", "what": "a <-> b", "who": "Bot1 (melee)", "start": 61000, "size": 6, "detail": "6 turns"}
        found = merge([self.pull("a", [row, {**row, "size": 9, "detail": "9 turns"}]), self.pull("b", [row])])
        text = render(found, 2)
        self.assertIn("a <-> b: 3x in 2/2 pulls; worst Bot1 (melee) 1:01", text)
        self.assertIn("9 turns, `a`", text)

    def test_nothing_found(self):
        self.assertEqual(render(merge([self.pull("a")]), 1), "Nothing in 1 pull(s).")


if __name__ == "__main__":
    unittest.main()
