"""Tests for the pure parts of the trace toolchain.

    python -m unittest discover -s tools/botobs/tests

stdlib unittest rather than pytest: nothing else in this repo declares a Python dependency, and a
test suite that needs an install is one nobody runs before a commit.

What is worth pinning here is the arithmetic that a reader has no way to sanity-check by eye - churn
counting, which shape a probe key is, whether a boss slug reaches its encounter - plus the invariant
checks, which have to be shown failing on bad input or they only prove the fixture is quiet.
"""
from __future__ import annotations

import json
import pathlib
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

import argparse  # noqa: E402
import collections  # noqa: E402
import contextlib  # noqa: E402
import datetime  # noqa: E402
import io  # noqa: E402
import math  # noqa: E402
import types  # noqa: E402
from unittest import mock  # noqa: E402

import postmortem  # noqa: E402
from bosses import flame_leviathan, hodir, yogg_saron  # noqa: E402
from raidobs import (  # noqa: E402
    corpus, coverage, deathreport, encounter, geometry, probes, space, stuck, timeline, validity, verify,
)
from raidobs.corpus import pull_time  # noqa: E402
from raidobs.coverage import bucket, coverage_metrics  # noqa: E402
from raidobs.encounter import boss_key, canonical_boss, prefix_matches_boss, recover_boss  # noqa: E402
from raidobs.metrics import Side, compare  # noqa: E402
from raidobs.probes import (  # noqa: E402
    EVENT, HOLDER, LATCH, Series, declared_keys, holder_spans, latch_spans, latch_windows, resolve_guids,
)
from raidobs.stuck import idle_windows  # noqa: E402
from raidobs.trace import Trace, combat_deaths, death_records, own_blow, own_blow_spell  # noqa: E402
from raidobs.verify import verify_checks  # noqa: E402

FIXTURE = BOTOBS / "fixtures" / "coverage-v12.ndjson"


class BossIdentity(unittest.TestCase):
    def test_council_members_share_an_encounter(self):
        for slug in ("stormcaller-brundir", "runemaster-molgeim", "steelbreaker", "assembly-of-iron"):
            self.assertEqual(canonical_boss(slug), "iron-assembly", slug)

    def test_elders_are_freya(self):
        self.assertEqual(canonical_boss("elder-stonebark"), "freya")

    def test_both_spellings_of_xt_agree(self):
        self.assertEqual(canonical_boss("xt002"), canonical_boss("xt-002-deconstructor"))

    def test_an_arm_engaging_first_is_kologarn(self):
        for slug in ("left-arm", "right-arm"):
            self.assertEqual(canonical_boss(slug), "kologarn", slug)

    def test_algalon_engages_under_his_full_name(self):
        self.assertEqual(canonical_boss("algalon-the-observer"), "algalon")
        self.assertEqual(boss_key(pathlib.Path("603_4_algalon-the-observer_1789500000.ndjson")), "algalon")

    def test_an_unmapped_slug_is_its_own_encounter(self):
        self.assertEqual(canonical_boss("thorim"), "thorim")

    def test_boss_key_reads_the_filename(self):
        self.assertEqual(boss_key(pathlib.Path("603_1_stormcaller-brundir_1788810873.ndjson")),
                         "iron-assembly")

    def test_pull_time_reads_the_epoch(self):
        when = pull_time(pathlib.Path("603_1_mimiron_1789144166.ndjson"))
        self.assertIsNotNone(when)
        self.assertEqual((when.year, when.month, when.day), (2026, 9, 11))

    def test_pull_time_declines_a_name_it_cannot_read(self):
        self.assertIsNone(pull_time(pathlib.Path("notatrace.ndjson")))


class ProbePrefixes(unittest.TestCase):
    def test_initials_reach_the_slug(self):
        self.assertTrue(prefix_matches_boss("fl", "flame-leviathan"))

    def test_punctuation_stripped_slug_matches(self):
        self.assertTrue(prefix_matches_boss("ironassembly", "iron-assembly"))
        self.assertTrue(prefix_matches_boss("xt002", "xt-002"))

    def test_a_different_encounter_does_not_match(self):
        self.assertFalse(prefix_matches_boss("thorim", "mimiron"))
        self.assertFalse(prefix_matches_boss("fl", "freya"))


class GuidSubstitution(unittest.TestCase):
    class FakeTrace:
        names = {4294968722: "Leviathan MK II", 12: "Shortcounter"}

        def name(self, guid):
            return self.names.get(guid, str(guid))

    def test_a_guid_inside_a_payload_is_named(self):
        trace = self.FakeTrace()
        self.assertEqual(resolve_guids(trace, "slot 3 orb 4294968722"), "slot 3 orb Leviathan MK II")

    def test_a_short_counter_is_left_alone(self):
        # A slot index and a player's guid key are both bare small integers, so anything under four
        # digits stays as written even when it happens to collide with a known guid.
        trace = self.FakeTrace()
        self.assertEqual(resolve_guids(trace, "slot 12 bearing 239"), "slot 12 bearing 239")


class Churn(unittest.TestCase):
    def rows(self, *values, guid=1, step=1000):
        return [(index * step, guid, value) for index, value in enumerate(values)]

    def test_repeats_are_not_changes(self):
        series = Series("k", HOLDER, self.rows("a", "a", "a"))
        self.assertEqual(series.changes, 0)
        self.assertEqual(series.flips, 0)

    def test_a_flip_is_a_value_coming_back(self):
        series = Series("k", HOLDER, self.rows("a", "b", "a"))
        self.assertEqual(series.changes, 2)
        self.assertEqual(series.flips, 1)
        self.assertEqual(series.flip_pairs[("a", "b")], 1)

    def test_a_one_way_walk_never_flips(self):
        series = Series("k", HOLDER, self.rows("a", "b", "c", "d"))
        self.assertEqual(series.changes, 3)
        self.assertEqual(series.flips, 0)

    def test_holders_keep_their_own_trajectories(self):
        # Two bots each holding one value are not one bot changing its mind, which is the whole
        # difference between a per-guid key and a raid-wide latch.
        rows = self.rows("a", guid=1) + self.rows("b", guid=2)
        self.assertEqual(Series("k", HOLDER, rows).changes, 0)

    def test_a_latch_reads_the_global_order(self):
        rows = [(0, 1, "a"), (1000, 2, "b"), (2000, 3, "a")]
        series = Series("k", LATCH, rows)
        self.assertEqual(series.changes, 2)
        self.assertEqual(series.flips, 1)

    def test_mean_hold_is_the_time_between_changes(self):
        series = Series("k", HOLDER, self.rows("a", "b", "c", step=2000))
        self.assertEqual(series.mean_hold_ms, 2000)


class LatchWindows(unittest.TestCase):
    class FakeTrace:
        def __init__(self, marks):
            self.marks = marks

        def of(self, *events):
            return [{"e": "note", "k": "p.phase", "t": t, "txt": v} for t, v in self.marks]

    def test_a_window_runs_to_the_next_mark(self):
        trace = self.FakeTrace([(0, "1"), (500, "2"), (900, "1")])
        spans = latch_windows(trace, "p.phase", "1")
        self.assertEqual(spans[0], (0, 500))
        self.assertEqual(spans[1][0], 900)

    def test_a_value_never_held_has_no_window(self):
        trace = self.FakeTrace([(0, "1")])
        self.assertEqual(latch_windows(trace, "p.phase", "4"), [])

    def test_a_restated_value_does_not_split_its_window(self):
        # A traced container writes its state again when a trace opens, which is not a change.
        trace = self.FakeTrace([(0, "1"), (300, "1"), (500, "2")])
        self.assertEqual(latch_windows(trace, "p.phase", "1"), [(0, 500)])


class Buckets(unittest.TestCase):
    def entry(self, fired_by=(), **counts):
        base = {c: 0 for c in ("checks", "fires", "pushes", "won", "shared", "throttled",
                               "minimal", "dead")}
        base.update(counts)
        base["fired_by"] = set(fired_by)
        return base

    def test_a_node_only_a_couple_of_bots_fire_is_thin(self):
        self.assertEqual(bucket(self.entry(fired_by=(1,), checks=9, fires=9, won=9), 10), "THIN")

    def test_a_node_the_whole_raid_fires_is_ok(self):
        self.assertEqual(bucket(self.entry(fired_by=range(10), checks=9, fires=9, won=9), 10), "ok")

    def test_a_dead_name_outranks_everything(self):
        self.assertEqual(bucket(self.entry(dead=1, won=99, checks=99), 10), "DEAD")

    def test_fired_but_never_ran_is_lost(self):
        self.assertEqual(bucket(self.entry(checks=9, fires=9, pushes=9), 10), "LOST")

    def test_asked_and_never_true_is_never(self):
        self.assertEqual(bucket(self.entry(checks=9), 10), "NEVER")

    def test_never_asked_is_throttled(self):
        self.assertEqual(bucket(self.entry(throttled=9), 10), "THROT")


class Comparison(unittest.TestCase):
    def side(self, label, *values):
        return Side(label, [{"metrics": {"m": v}} for v in values])

    def test_disjoint_ranges_have_moved(self):
        finding = compare(self.side("a", 1.0, 2.0), self.side("b", 8.0, 9.0))[0]
        self.assertTrue(finding["moved"])

    def test_overlapping_ranges_have_not(self):
        finding = compare(self.side("a", 1.0, 9.0), self.side("b", 2.0, 8.0))[0]
        self.assertFalse(finding["moved"])

    def test_a_metric_on_one_side_only_is_reported_as_such(self):
        before = Side("a", [{"metrics": {"gone": 3.0}}])
        after = Side("b", [{"metrics": {"new": 3.0}}])
        only = {f["key"]: f["only"] for f in compare(before, after)}
        self.assertEqual(only, {"gone": "before", "new": "after"})

    def test_zero_on_both_sides_is_not_a_finding(self):
        self.assertEqual(compare(self.side("a", 0.0, 0.0), self.side("b", 0.0, 0.0)), [])


class Fixture(unittest.TestCase):
    def setUp(self):
        self.trace = Trace(FIXTURE)

    def test_every_invariant_passes(self):
        failures = [(label, count) for label, count, _ in verify_checks(self.trace) if count]
        self.assertEqual(failures, [])

    def test_the_fixture_exercises_every_bucket(self):
        counts = coverage_metrics(self.trace)
        for tag in ("dead", "never", "lost", "thin", "throt", "ok"):
            self.assertIn(f"cov.{tag}", counts, tag)

    def corrupt(self, mangle) -> Trace:
        lines = FIXTURE.read_text(encoding="utf-8").splitlines()
        out = [json.dumps(mangle(json.loads(line))) for line in lines if line.strip()]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "broken.ndjson"
            path.write_text("\n".join(out) + "\n", encoding="utf-8")
            return Trace(path)

    def failing(self, trace) -> list[str]:
        return [label for label, count, _ in verify_checks(trace) if count]

    def test_an_undefined_coverage_id_is_caught(self):
        # Proves the check bites rather than that the fixture is quiet: without this, a check that
        # never fails and a check that cannot fail look the same.
        def mangle(rec):
            if rec.get("e") == "cov":
                rec["r"] = [[999] + row[1:] for row in rec["r"]]
            return rec

        self.assertTrue(self.failing(self.corrupt(mangle)))

    def test_more_fires_than_checks_is_caught(self):
        def mangle(rec):
            if rec.get("e") == "cov" and rec["r"]:
                row = rec["r"][0]
                while len(row) < 3:
                    row.append(0)
                row[1], row[2] = 1, 9999
            return rec

        self.assertTrue(self.failing(self.corrupt(mangle)))


FULL = BOTOBS / "fixtures" / "full-v12.ndjson"


def rich() -> Trace:
    return Trace(FULL)


class Geometry(unittest.TestCase):
    def test_dist2_ignores_height(self):
        self.assertAlmostEqual(geometry.dist2((0, 0, 100), (3, 4, -50)), 5.0)

    def test_edge_is_signed(self):
        self.assertAlmostEqual(geometry.edge((0, 0), [(0, 0, 10)]), -10.0)
        self.assertAlmostEqual(geometry.edge((20, 0), [(0, 0, 10)]), 10.0)

    def test_edge_takes_the_nearest_rim_not_the_nearest_centre(self):
        # A far circle with a wide radius can have the closer edge, which is the whole point.
        self.assertAlmostEqual(geometry.edge((0, 0), [(8, 0, 1), (30, 0, 29)]), 1.0)

    def test_edge_of_nothing(self):
        self.assertEqual(geometry.edge((0, 0), []), math.inf)

    def test_nearest_picks_the_closest(self):
        self.assertEqual(geometry.nearest((0, 0), {"far": (9, 0), "near": (2, 0)}), ("near", 2.0))

    def test_nearest_of_nothing(self):
        self.assertIsNone(geometry.nearest((0, 0), {}))

    def test_at_before_never_looks_forward(self):
        trace = rich()
        # The boss sits still, so what is being pinned is the policy, not the coordinates.
        self.assertIsNotNone(geometry.at(trace, 5001, 500))
        self.assertIsNone(geometry.at(trace, 5001, -9999))

    def test_at_nearest_respects_tolerance(self):
        trace = rich()
        self.assertIsNone(geometry.at(trace, 5001, 500000, geometry.NEAREST, tol=10))
        self.assertIsNotNone(geometry.at(trace, 5001, 500000, geometry.NEAREST))

    def test_at_unknown_guid(self):
        self.assertIsNone(geometry.at(rich(), 987654321, 0))

    def test_track_skips_rows_too_short_for_the_column(self):
        trace = rich()
        for snap in trace.of("snap"):
            snap["u"] = [row[:6] for row in snap["u"]]
        trace.__dict__.pop("_geom_frames", None)
        trace.__dict__.pop("_geom_index", None)
        self.assertEqual(geometry.track(trace, {5001}, ("t", "target")), {})
        self.assertTrue(geometry.track(trace, {5001}, ("t", "x", "y")))

    def test_anchors_and_radii_come_out_of_the_raid_tree(self):
        self.assertEqual(geometry.anchor("ULDUAR_YOGG_SARON_MIDDLE")[:2], (1980.28, -25.5868))
        self.assertAlmostEqual(geometry.radius("ULDUAR_YOGG_SARON_P1_LEASH"), 6.5)

    def test_a_unique_suffix_resolves(self):
        self.assertEqual(geometry.anchor("YOGG_SARON_MIDDLE"),
                         geometry.anchor("ULDUAR_YOGG_SARON_MIDDLE"))

    def test_an_ambiguous_suffix_names_the_candidates(self):
        with self.assertRaises(geometry.Unknown) as caught:
            geometry.anchor("MIDDLE")
        self.assertIn("ULDUAR_YOGG_SARON_MIDDLE", str(caught.exception))

    def test_an_unknown_name_is_not_silently_zero(self):
        with self.assertRaises(geometry.Unknown):
            geometry.anchor("NO_SUCH_ANCHOR_ANYWHERE")

    def declared_in(self, folder: str, **files: str) -> pathlib.Path:
        root = pathlib.Path(folder)
        for name, text in files.items():
            (root / f"{name}.h").write_text(text, encoding="utf-8")
        return root

    def test_every_way_the_tree_writes_a_position_is_read(self):
        with tempfile.TemporaryDirectory() as folder:
            root = self.declared_in(folder, spots=(
                "const Position CALL_SPOT = Position(1.0f, 2.0f, 3.0f);\n"
                "const Position BRACE_SPOT =\n    { 1.5f, -2.0f, 3.0f };\n"
                "inline Position const FLIPPED_SPOT = { 4.0f, 5.0f, 6.0f, 0.5f };\n"
                "static const Position DIRECT_SPOT{ 7, 8, 9 };\n"
                "const Position ROW_SPOTS[2] = { { 1.0f, 2.0f, 3.0f }, { 4.0f, 5.0f, 6.0f } };\n"))
            self.assertEqual(geometry.anchor("CALL_SPOT", root), (1.0, 2.0, 3.0))
            self.assertEqual(geometry.anchor("BRACE_SPOT", root), (1.5, -2.0, 3.0))
            self.assertEqual(geometry.anchor("FLIPPED_SPOT", root), (4.0, 5.0, 6.0))
            self.assertEqual(geometry.anchor("DIRECT_SPOT", root), (7.0, 8.0, 9.0))
            with self.assertRaises(geometry.Unknown):
                geometry.anchor("ROW_SPOTS", root)

    def test_a_name_two_files_disagree_on_is_refused(self):
        # Neither file is more right than the other, so neither value gets to win.
        with tempfile.TemporaryDirectory() as folder:
            root = self.declared_in(folder, lich="constexpr float LEASH = 40.0f;\n",
                                    valithria="constexpr float LEASH = 35.0f;\n",
                                    twins="constexpr float SAME = 5.0f;\n",
                                    twins_copy="constexpr float SAME = 5.0f;\n")
            with self.assertRaises(geometry.Unknown) as caught:
                geometry.radius("LEASH", root)
            self.assertIn("40.0", str(caught.exception))
            self.assertIn("35.0", str(caught.exception))
            self.assertAlmostEqual(geometry.radius("SAME", root), 5.0)

    def test_an_entry_several_creatures_share_names_no_point(self):
        trace = rich()
        self.assertEqual(geometry.reference("entry:33999", trace)[:2], (0.0, 0.0))
        trace.entries[5001] = 33999
        with self.assertRaises(geometry.Unknown):
            geometry.reference("entry:33999", trace)


FULL_V13 = BOTOBS / "fixtures" / "full-v13.ndjson"
SIEGE = (3 << 32) | 77


class SchemaV13(unittest.TestCase):
    def test_every_invariant_passes(self):
        failures = [(label, count) for label, count, _ in verify_checks(Trace(FULL_V13)) if count]
        self.assertEqual(failures, [])

    def test_vehicle_power_reads_through_track(self):
        track = geometry.track(Trace(FULL_V13), {SIEGE}, ("t", "power_type", "power"))
        self.assertEqual(track[SIEGE], [(-2000, 3, 100.0), (0, 3, 100.0), (1000, 3, 60.0),
                                        (2000, 3, 60.0), (2500, 3, 60.0)])

    def test_a_v12_row_reads_as_no_power_rather_than_an_empty_bar(self):
        self.assertEqual(geometry.track(rich(), {5001}, ("t", "power")), {})

    def test_the_hull_takes_a_dmg_row(self):
        hits = [rec for rec in Trace(FULL_V13).of("dmg") if rec["d"] == SIEGE]
        self.assertEqual([(rec["a"], rec["hp"]) for rec in hits], [(40000, 100.0)])

    def test_a_v12_width_row_under_a_v13_header_is_caught(self):
        lines = FULL_V13.read_text(encoding="utf-8").splitlines()
        out = []
        for line in lines:
            rec = json.loads(line)
            if rec.get("e") == "snap":
                rec["u"] = [row[:12] for row in rec["u"]]
            out.append(json.dumps(rec))
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "short.ndjson"
            path.write_text("\n".join(out) + "\n", encoding="utf-8")
            failing = [label for label, count, _ in verify_checks(Trace(path)) if count]
        self.assertIn("snapshot rows well formed", failing)


FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"
FULL_V15 = BOTOBS / "fixtures" / "full-v15.ndjson"


def load_lines(*records: dict) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "lines.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


class SchemaV15(unittest.TestCase):
    def test_the_compact_file_reads_back_as_the_full_one(self):
        full = Trace(FULL_V14).records
        for rec in full:
            if rec.get("e") == "snap":
                rec.setdefault("hz", [])
        self.assertEqual(Trace(FULL_V15).records, full)

    def test_the_fixture_exercises_every_compaction(self):
        raw = [json.loads(line) for line in FULL_V15.read_text(encoding="utf-8").splitlines()]
        snaps = [rec for rec in raw if rec["e"] == "snap"]
        self.assertTrue(any(len(row) == 1 for snap in snaps for row in snap["u"]))
        self.assertTrue(any("hz" not in snap for snap in snaps))
        self.assertTrue(any(rec["e"] == "cast" and "ct" not in rec for rec in raw))
        self.assertTrue(any(rec["e"] == "aura" and not {"r", "st"} & rec.keys() for rec in raw))

    def test_every_invariant_passes(self):
        failures = [(label, count) for label, count, _ in verify_checks(Trace(FULL_V15)) if count]
        self.assertEqual(failures, [])

    def test_skipped_fields_read_as_their_defaults(self):
        for version in (15, 16, 17):
            with self.subTest(version=version):
                trace = load_lines({"v": version, "e": "hdr", "roster": []},
                                   {"t": 1, "e": "cast", "s": 5001, "sp": 100},
                                   {"t": 2, "e": "aura", "d": 5001, "s": 5001, "sp": 100, "dur": 0})
                cast, aura = trace.records
                self.assertEqual((cast["tgt"], cast["ct"]), (0, 0))
                self.assertEqual((aura["r"], aura["st"], aura["p"]), (0, 1, 1))

    def test_an_older_trace_keeps_its_fields_as_written(self):
        trace = load_lines({"v": 4, "e": "hdr", "roster": []},
                           {"t": 2, "e": "aura", "d": 5001, "s": 5001, "sp": 100, "r": 0, "st": 1, "dur": 0},
                           {"t": 3, "e": "snap", "u": [[5001, 1.0, 2.0, 0.0, 0.5, 100.0, 100.0, 0, 0, 0, 0]]})
        aura, snap = trace.records
        self.assertNotIn("p", aura)
        self.assertNotIn("hz", snap)


class Spatial(unittest.TestCase):
    def test_event_spots_reads_a_cast_as_its_casters_position(self):
        found = space.event_spots(rich(), "cast:100")
        self.assertEqual([guid for _, guid, _ in found], [5003])

    def test_event_spots_reads_deaths(self):
        self.assertEqual(len(space.event_spots(rich(), "death")), 1)

    def test_event_spots_reads_notes(self):
        self.assertEqual(len(space.event_spots(rich(), "note:fixture.role")), 2)

    def test_event_spots_rejects_an_unknown_stream(self):
        with self.assertRaises(geometry.Unknown):
            space.event_spots(rich(), "nonsense")

    def test_band_takes_a_bare_number(self):
        self.assertAlmostEqual(space.band_of("15"), 15.0)
        self.assertAlmostEqual(space.band_of("ULDUAR_YOGG_SARON_P1_LEASH"), 6.5)
        self.assertIsNone(space.band_of(None))

    def test_scope_narrows_to_a_latch_value(self):
        trace = rich()
        inside = space.scope(trace, "fixture.phase=2")
        self.assertFalse(inside(0))
        self.assertTrue(inside(2200))

    def test_scope_of_a_value_nothing_held(self):
        self.assertIsNone(space.scope(rich(), "fixture.phase=9"))

    def test_clump_counts_only_the_frames_in_scope(self):
        trace = rich()
        self.assertEqual(dict(space.clump_histogram(trace, 10.0)), {2: 4})
        inside = space.scope(trace, "fixture.phase=2")
        self.assertEqual(dict(space.clump_histogram(trace, 10.0, inside)), {2: 1})

    def test_scope_without_during_drops_the_pre_roll(self):
        inside = space.scope(rich(), None)
        self.assertFalse(inside(-1))
        self.assertTrue(inside(0))

    def test_move_rows_join_an_origin_onto_a_destination(self):
        trace = rich()
        rows = space.move_rows(trace, (0.0, 0.0, 0.0), lambda when: when >= 0)
        movers = {row[0] for row in rows}
        self.assertEqual(movers, {"flee", "reach melee"})
        # A move record carries only where it was going; the start radius has to come from a snapshot.
        for row in rows:
            self.assertGreater(row[2], 0.0)

    def test_role_held_separates_a_pet_from_an_unknown(self):
        trace = rich()
        self.assertEqual(space.role_held(trace, 5001), "tank")
        self.assertEqual(space.role_held(trace, 5005), "pet")
        self.assertEqual(space.role_held(trace, 0), "nobody")
        self.assertEqual(space.role_held(trace, 111222333), "other")

    def test_the_raids_own_pets_are_not_hostiles(self):
        trace = rich()
        for snap in trace.of("snap"):
            for row in snap["u"]:
                if row[0] == 5005:
                    row[7] = 4294967400
        _, per_unit = space.threat_share(trace, None, lambda when: when >= 0)
        self.assertNotIn(5005, per_unit)
        self.assertIn(4294967400, per_unit)

    def test_a_frame_counts_until_the_next_snapshot_not_the_next_one_in_scope(self):
        # Snapshots at 0, 1000, 2000 and 2500. Scoped to 0 and 2000 only, the frame at 0 holds for
        # 1000 ms and not for the 2000 ms up to the next frame that passed the scope.
        held, _ = space.threat_share(rich(), None, lambda when: when in (0, 2000))
        self.assertEqual(dict(held), {"tank": 1500, "ranged": 1000})


class Decidability(unittest.TestCase):
    def test_a_human_role_always_decides(self):
        self.assertIn("human-role", validity.decidable_kinds())

    def test_the_build_only_decides_when_a_ref_is_named(self):
        self.assertNotIn("stale-build", validity.decidable_kinds())
        self.assertIn("stale-build", validity.decidable_kinds(since="HEAD"))

    def test_hard_mode_only_decides_when_asked_for(self):
        self.assertNotIn("hardmode-off", validity.decidable_kinds())
        self.assertIn("hardmode-off", validity.decidable_kinds(hardmode=True))

    def test_a_since_that_does_not_resolve_disqualifies(self):
        with contextlib.redirect_stdout(io.StringIO()) as banner:
            counted = validity.show_validity(rich(), "HEAD~no-such-ref")
        self.assertEqual(counted, 1)
        self.assertIn("cannot resolve", banner.getvalue())

    def test_a_time_without_an_offset_is_read_as_local(self):
        # build and pull stamps are aware, so a naive ref can't be compared with either
        _, when = validity.resolve_since(validity.REPO, "2026-09-10T00:00:00")
        self.assertEqual(when, datetime.datetime(2026, 9, 10).astimezone())
        with contextlib.redirect_stdout(io.StringIO()) as banner:
            validity.show_validity(rich(), "2026-09-10T00:00:00")
        self.assertIn("after given", banner.getvalue())

    def dead_at_open(self, dead):
        trace = rich()
        for snap in trace.of("snap"):
            for row in snap["u"]:
                if row[0] in dead:
                    row[5] = 0.0
        return [kind for kind, _ in validity.inspect(trace, None)[1]]

    def test_a_raid_dead_when_the_trace_opened_always_decides(self):
        self.assertIn("raid-dead", validity.decidable_kinds())
        self.assertIn("raid-dead", self.dead_at_open({5002, 5003, 5004}))

    def test_half_the_raid_dead_is_not_yet_nobody_pulling(self):
        # The recorder's wipe line is more than half, so the two agree on what counts.
        self.assertNotIn("raid-dead", self.dead_at_open(set()))
        self.assertNotIn("raid-dead", self.dead_at_open({5003, 5004}))

    def engines(self, tags):
        trace = rich()
        trace.covnodes = {i: {"node": f"n{i}", "strategy": "", "engine": tag, "alias": ""}
                          for i, tag in enumerate(tags)}
        return [kind for kind, _ in validity.inspect(trace, None)[1]]

    def test_a_raid_that_never_entered_combat_always_decides(self):
        self.assertIn("no-combat", validity.decidable_kinds())
        self.assertIn("no-combat", self.engines(["n", "n", "d"]))
        self.assertNotIn("no-combat", self.engines(["n", "c", "d"]))

    def test_a_trace_without_coverage_cannot_say_whether_anyone_fought(self):
        # Pre-v12 has no covdef at all, and silence there is not the same answer as no combat engine.
        self.assertNotIn("no-combat", self.engines([]))

    def freya_nodes(self, fires):
        """A Freya pull whose two nodes were asked 40x on each of two bots, `fires` of them on one."""
        trace = rich()
        trace.header["boss"] = "elder-stonebark"
        trace.covnodes = {
            1: {"node": "freya set dps priority", "strategy": "ulduar", "engine": "c", "alias": ""},
            2: {"node": "freya near nature bomb", "strategy": "ulduar", "engine": "c", "alias": ""},
        }
        trace.records = [r for r in trace.records if r.get("e") != "cov"] + [
            {"t": 2600, "e": "cov", "g": 5001, "r": [[1, 40, fires], [2, 40, 0]]},
            {"t": 2600, "e": "cov", "g": 5002, "r": [[1, 40, 0], [2, 40, 0]]},
        ]
        return [kind for kind, _ in validity.inspect(trace, None)[1]]

    def test_a_fight_whose_own_nodes_never_fired_always_decides(self):
        self.assertIn("strategy-off", validity.decidable_kinds())
        self.assertIn("strategy-off", self.freya_nodes(0))

    def test_one_fire_is_enough_to_show_the_gate_opened(self):
        self.assertNotIn("strategy-off", self.freya_nodes(1))

    def test_an_encounter_with_no_nodes_of_its_own_gets_no_verdict(self):
        # The fixture boss maps to no encounter prefix, so its nodes say nothing about a gate.
        self.assertNotIn("strategy-off", [kind for kind, _ in validity.inspect(rich(), None)[1]])

    def test_a_time_with_an_offset_keeps_it(self):
        _, when = validity.resolve_since(validity.REPO, "2026-09-10T00:00:00+00:00")
        self.assertEqual(when, datetime.datetime(2026, 9, 10, tzinfo=datetime.timezone.utc))


class Recovery(unittest.TestCase):
    """A pull nothing renamed is filed under the map, and has to be found by its units instead."""

    def test_the_engaged_boss_is_the_one_that_traded_damage(self):
        trace = rich()
        trace.header["boss"] = "ulduar"
        self.assertEqual(encounter.engaged_of(trace), "fixture-boss")

    def test_a_rename_outranks_the_units(self):
        trace = rich()
        trace.records.append({"t": 5, "e": "pull", "boss": "named-by-rename", "src": "rename"})
        self.assertEqual(encounter.encounter_of(trace), "named-by-rename")

    def test_a_pull_filed_under_the_map_is_named_by_its_units(self):
        trace = rich()
        trace.header["boss"] = "ulduar"
        self.assertEqual(encounter.encounter_of(trace), "fixture-boss")

    def test_a_pull_filed_under_its_encounter_keeps_that_name(self):
        # Mimiron's pull is filed `mimiron` and never renamed, while the first boss-flagged unit to
        # trade damage is Leviathan Mk II. The units must not overrule a name that was never the map's.
        trace = rich()
        self.assertEqual(trace.header["boss"], "fixtureboss")
        self.assertEqual(encounter.encounter_of(trace), "fixtureboss")

    def test_find_traces_opens_only_a_file_filed_under_the_map(self):
        with tempfile.TemporaryDirectory() as folder:
            unnamed = pathlib.Path(folder) / "603_4_ulduar_1789500000.ndjson"
            other = pathlib.Path(folder) / "603_4_thorim_1789500001.ndjson"
            for path in (unnamed, other):
                path.write_bytes(FULL.read_bytes())
            with mock.patch.object(corpus, "recover_boss", wraps=encounter.recover_boss) as opened:
                found = corpus.find_traces([folder], "fixture-boss")
            self.assertEqual([path.name for path in found], [unnamed.name])
            self.assertEqual([call.args[0].name for call in opened.call_args_list], [unnamed.name])

    def test_the_yogg_probe_check_does_not_depend_on_the_filed_name(self):
        trace = rich()
        trace.header["boss"] = "ulduar"
        self.assertIn("yogg.phase", yogg_saron.missing_probes(trace))

    def test_recover_boss_reads_it_off_disk(self):
        self.assertEqual(recover_boss(FULL), "fixture-boss")

    def test_recover_boss_on_a_file_that_is_not_one(self):
        with tempfile.TemporaryDirectory() as folder:
            junk = pathlib.Path(folder) / "junk.ndjson"
            junk.write_text("not json at all\n", encoding="utf-8")
            self.assertEqual(recover_boss(junk), "")


class Prefixes(unittest.TestCase):
    def test_the_first_word_of_a_slug_counts(self):
        # Otherwise no yogg.* key matches its own boss.
        self.assertTrue(prefix_matches_boss("yogg", "yogg-saron"))

    def test_the_other_two_forms_still_count(self):
        self.assertTrue(prefix_matches_boss("ironassembly", "iron-assembly"))
        self.assertTrue(prefix_matches_boss("fl", "flame-leviathan"))

    def test_an_unrelated_prefix_does_not(self):
        self.assertFalse(prefix_matches_boss("thorim", "yogg-saron"))


class Declarations(unittest.TestCase):
    def test_a_key_on_the_line_after_its_call_is_still_declared(self):
        self.assertIn("yogg.deathray", declared_keys())

    def test_both_keys_of_a_prediction_are_events(self):
        for key in ("lk.ahead", "lk.spike", "thorim.ahead", "thorim.spike", "algalon.ahead", "algalon.spike", "yogg.ahead",
                    "yogg.spike", "anub.ahead", "anub.spike"):
            self.assertEqual(declared_keys().get(key, ("",))[0], EVENT, key)

    def test_a_key_handed_to_a_row_or_a_table_is_declared(self):
        for key in ("sartharion.wave", "sartharion.target", "sartharion.defensive", "shadron.realm", "shadron.squad"):
            self.assertEqual(declared_keys().get(key, ("",))[0], HOLDER, key)

    def test_a_key_nothing_declares_is_absent(self):
        self.assertNotIn("yogg.nothing", declared_keys())


class HolderSpans(unittest.TestCase):
    def test_each_guid_keeps_its_own_value(self):
        # Read as one latch, the tank's "anchor" would end the moment the healer's note arrived.
        spans = holder_spans(rich(), "fixture.role", end=9999)
        self.assertEqual(spans, {5001: [("anchor", -1000, 9999)], 5002: [("healer", 1100, 9999)]})
        self.assertEqual(latch_spans(rich(), "fixture.role", end=9999)[0], ("anchor", -1000, 1100))

    def test_an_unknown_key_is_empty(self):
        self.assertEqual(holder_spans(rich(), "no.such.key"), {})


class _HoldFrame:
    """The two things hold_quality asks a frame for."""

    def __init__(self, t, hulls):
        self.t, self.hulls = t, hulls


class _HoldFight:
    """Frames and the guid -> entry map, which is all hold_quality touches on a Fight."""

    def __init__(self, frames, entries):
        self.frames = frames
        self.trace = argparse.Namespace(entries=entries)

    def frame_at(self, when, tol=1500):
        usable = [frame for frame in self.frames if frame.t <= when and when - frame.t <= tol]
        return usable[-1] if usable else None


class FlameLeviathanReader(unittest.TestCase):
    def test_reticle_phases_split_chasing_from_stopped(self):
        track = [(0, 0.0, 0.0), (250, 3.0, 0.0), (500, 6.0, 0.0), (750, 6.1, 0.0), (1000, 6.1, 0.1),
                 (1250, 9.0, 0.0)]
        self.assertEqual(flame_leviathan.reticle_phases(track), [
            (False, 0, 500, 0.0, 0.0), (True, 500, 1000, 6.0, 0.0), (False, 1000, 1250, 6.1, 0.1),
        ])

    def test_add_fates_tell_a_timeout_from_a_kill(self):
        lasher, ward = 33387, 34275
        entries = {1: lasher, 2: ward, 3: lasher, 4: ward, 5: lasher, 6: lasher}
        tracks = {
            1: [(0, 0, 0, 100.0, 0), (10050, 0, 0, 100.0, 0)],      # gone at full after 10 s
            2: [(0, 0, 0, 100.0, 0), (2900, 0, 0, 100.0, 0)],       # gone at full after 3 s
            3: [(0, 0, 0, 100.0, 0), (6000, 0, 0, 12.0, 0)],        # worn down, then gone
            4: [(0, 0, 0, 100.0, 0), (6000, 0, 0, 100.0, 0)],       # gone at full, but not on the timer
            5: [(0, 0, 0, 100.0, 0), (19900, 0, 0, 100.0, 0)],      # still up when the pull ended
            6: [(0, 0, 0, 100.0, 0), (9950, 0, 0, 40.0, 0)],        # worn down, gone on the timer anyway
        }
        fates = flame_leviathan.add_fates(tracks, entries, end=20000)
        self.assertEqual({key: sorted(value) for key, value in fates.items()},
                         {"died": [3], "alive": [5], "timeout": [1, 2, 6], "vanished": [4]})

    def test_wave_cleared_waits_for_the_last_add(self):
        tracks = {
            1: [(1000, 0, 0, 100.0, 0), (9000, 0, 0, 5.0, 0)],
            2: [(1000, 0, 0, 100.0, 0), (21000, 0, 0, 30.0, 0)],
            3: [(1000, 0, 0, 100.0, 0), (60000, 0, 0, 50.0, 0)],     # still up when the pull ended
            4: [(1000, 0, 0, 100.0, 0), (4000, 0, 0, 100.0, 0)],     # gone at full health
        }
        self.assertEqual(flame_leviathan.wave_cleared_ms(tracks, [1, 2], 1000, end=60000), 20000)
        self.assertIsNone(flame_leviathan.wave_cleared_ms(tracks, [1, 3], 1000, end=60000))
        self.assertIsNone(flame_leviathan.wave_cleared_ms(tracks, [1, 4], 1000, end=60000))

    def test_move_outcomes_count_issued_and_waiting_by_priority(self):
        moves = [{"pr": "combat", "ok": 1}, {"pr": "combat", "ok": 0, "r": "wait"},
                 {"pr": "combat", "ok": 0, "r": "wait"}, {"pr": "forced", "ok": 1},
                 {"pr": "forced", "ok": 0, "r": "dup"}]
        self.assertEqual(flame_leviathan.move_outcomes(moves), {"combat": [1, 2], "forced": [1, 0]})

    def test_first_within_and_first_rush(self):
        self.assertEqual(flame_leviathan.first_within([(0, 60.0), (1000, 45.0), (2000, 39.0), (3000, 20.0)], 40.0),
                         2000)
        self.assertIsNone(flame_leviathan.first_within([(0, 60.0)], 40.0))
        # 7 yd/s driving, then 10 yd in 0.25 s
        self.assertEqual(flame_leviathan.first_rush([(0, 0.0, 0.0), (250, 1.75, 0.0), (500, 11.75, 0.0)]), 250)
        self.assertIsNone(flame_leviathan.first_rush([(0, 0.0, 0.0), (250, 1.75, 0.0)]))

    def test_blast_kind_names_what_he_rammed(self):
        self.assertEqual(flame_leviathan.blast_kind(7, 7, 0), "pursued")
        self.assertEqual(flame_leviathan.blast_kind(7, 8, 0), "other")
        self.assertEqual(flame_leviathan.blast_kind(7, 0, 7), "victim")
        self.assertEqual(flame_leviathan.blast_kind(7, 0, 0), "no aura")

    def test_ram_blasts_split_target_from_splash(self):
        casts = [{"t": 1000, "tgt": 7}, {"t": 1500, "tgt": 8}]
        # the second cast's row is written 3 ms ahead of its cast row
        hits = [{"t": 1000, "d": 7, "a": 30}, {"t": 1001, "d": 9, "a": 20}, {"t": 1497, "d": 8, "a": 40},
                {"t": 4000, "d": 8, "a": 99}]
        blasts = flame_leviathan.ram_blasts(casts, hits)
        self.assertEqual([[rec["d"] for rec in rows] for _, rows in blasts], [[7, 9], [8]])
        roles = flame_leviathan.blast_roles(blasts, lambda hull, when: "station" if hull == 9 else "kite")
        self.assertEqual(roles, {("target", "kite"): 70, ("splash", "station"): 20})

    def test_crate_repeats_split_by_gunner_and_by_the_despawn_delay(self):
        casts = [
            {"t": 0, "s": 1, "tgt": 100}, {"t": 90, "s": 2, "tgt": 100}, {"t": 1200, "s": 1, "tgt": 100},
            {"t": 5000, "s": 1, "tgt": 200}, {"t": 9000, "s": 2, "tgt": 200},
        ]
        self.assertEqual(flame_leviathan.crate_duplicates(casts),
                         {"casts": 5, "crates": 2, "same": 1, "cross": 1, "later": 1})

    def test_turret_changes_read_kills_and_installs_off_the_mask(self):
        spans = [("15", 0, 1000), ("13", 1000, 2000), ("4", 2000, 3000), ("0", 3000, 9000), ("15", 9000, 12000)]
        self.assertEqual(flame_leviathan.turret_changes(spans), ([1000, 2000, 2000, 3000], [9000] * 4))
        self.assertEqual(flame_leviathan.turret_changes([("12", 0, 500)]), ([], []))

    def test_hp_rates_split_the_stun_from_the_rest_and_skip_resets(self):
        points = [(0, 100.0), (1000, 99.0), (2000, 96.0), (3000, 93.0), (4000, 92.0), (5000, 100.0), (9000, 90.0)]
        inside, outside = flame_leviathan.hp_rates(points, [(1000, 3000)])
        self.assertAlmostEqual(inside, 3.0)
        self.assertAlmostEqual(outside, 1.0)
        self.assertEqual(flame_leviathan.hp_rates([], []), (0.0, 0.0))

    def test_throw_records_parse_passenger_distance_and_his_speed(self):
        notes = [{"t": 100, "g": 7, "txt": "12 58 6"}, {"t": 200, "g": 7, "txt": "x 58 6"}, {"t": 300, "txt": "12 5"}]
        self.assertEqual(flame_leviathan.throw_records(notes), [(100, 7, 12, 58.0, 6.0)])

    def test_first_value_after_finds_the_landing_inside_the_window(self):
        track = [("5", 0, 2000), ("9", 2000, 2400), ("6", 2400, 9000)]
        self.assertEqual(flame_leviathan.first_value_after(track, 1900, 3000, "6"), 2400)
        self.assertIsNone(flame_leviathan.first_value_after(track, 1900, 300, "6"))
        self.assertIsNone(flame_leviathan.first_value_after(None, 0, 3000, "6"))

    def test_seat_stays_name_what_came_next(self):
        track = [("4", 0, 100), ("5", 100, 900), ("6", 1000, 5000), ("9", 5000, 8000), ("8", 8000, 9000), ("6", 9500, 9900)]
        self.assertEqual(flame_leviathan.seat_stays(track, "6"), [(1000, 5000, "9"), (9500, 9900, "-")])
        self.assertEqual(flame_leviathan.seat_stays(track, "9"), [(5000, 8000, "8")])

    def test_seat_label_reads_his_frame_whichever_way_he_faces(self):
        boss = (100.0, 50.0, math.pi / 2)
        ahead, left = flame_leviathan.his_frame(boss, (100.0, 53.0))
        self.assertAlmostEqual(ahead, 3.0)
        self.assertAlmostEqual(left, 0.0)
        rider = flame_leviathan.his_frame(boss, (97.0, 49.4))
        self.assertEqual(flame_leviathan.seat_label(rider, rider=True), "rear-left")
        self.assertEqual(flame_leviathan.seat_label((2.8, -1.6), rider=True), "front-right")
        self.assertEqual(flame_leviathan.seat_label((4.0, 1.6), rider=False), "front-left")

    def test_turret_bearings_from_his_heading_on_a_rear_and_a_front_seat(self):
        bands = {seat: {aim: flame_leviathan.bearing_band(flame_leviathan.seat_bearing(seat, aim))
                        for aim in flame_leviathan.TURRET_SPOTS} for seat in flame_leviathan.TURRET_SPOTS}
        self.assertEqual(bands["rear-left"], {"rear-left": "ahead", "front-left": "ahead",
                                              "front-right": "ahead", "rear-right": "flank"})
        self.assertEqual(bands["front-right"], {"front-right": "ahead", "front-left": "flank",
                                                "rear-left": "behind", "rear-right": "behind"})

    def test_turn_sample_counts_only_turrets_behind_the_cast_arc(self):
        boss = (0.0, 0.0, 0.0)
        self.assertIsNone(flame_leviathan.turn_sample(boss, True, (0.0, 0.0, 0.0), (2.0, 1.0)))
        self.assertEqual(flame_leviathan.turn_sample(boss, True, (0.0, 0.0, 0.0), (-2.0, 1.0)), "moving not")
        self.assertEqual(flame_leviathan.turn_sample(boss, False, (0.0, 0.0, math.pi), (-2.0, 1.0)), "still faced")
        stays = [{"turned": collections.Counter({"moving not": 3, "moving faced": 1})},
                 {"turned": collections.Counter({"still faced": 2})}]
        self.assertEqual(flame_leviathan.turned_line(stays),
                         "riders turned onto a turret behind them (past 90 deg of his heading): "
                         "while he is moving 1/4 (25%), while he is still 2/2 (100%)")

    def test_hooked_strandings_count_only_jumps_inside_the_hookshot(self):
        auras = [{"t": 1000, "sp": 62336, "d": 7, "r": 0}, {"t": 6000, "sp": 62336, "d": 7, "r": 1},
                 {"t": 9000, "sp": 62336, "d": 8, "r": 0}, {"t": 9500, "sp": 99, "d": 8, "r": 1}]
        hooked = flame_leviathan.aura_windows(auras, 62336, end=20000)
        self.assertEqual(hooked, {7: [(1000, 6000)], 8: [(9000, 20000)]})
        jumps = [(7, 1200, "stranded"), (7, 7000, "stranded"), (7, 3000, "shutdown"), (8, 9100, "stranded")]
        self.assertEqual(flame_leviathan.hooked_strandings(jumps, hooked), 2)

    def test_kite_burn_gate_names_what_held_the_detour_back(self):
        self.assertEqual(flame_leviathan.kite_burn_gate(15.0, None), "in his Ram range")
        self.assertEqual(flame_leviathan.kite_burn_gate(40.0, 20000), "out of range, Ram debuff on")
        self.assertEqual(flame_leviathan.kite_burn_gate(40.0, 20001), "out of range, no debuff")

    def test_kite_ring_and_a_leg_aimed_past_him(self):
        ring = flame_leviathan.kite_ring()
        self.assertEqual(len(ring), 8)
        self.assertAlmostEqual(ring[0][0], 170.1, places=1)
        self.assertAlmostEqual(ring[6][1], -130.1, places=1)
        degrees, passes = flame_leviathan.leg_against_him((0.0, 0.0), (100.0, 0.0), (40.0, 10.0))
        self.assertAlmostEqual(degrees, 14.04, places=1)
        self.assertAlmostEqual(passes, 10.0)
        degrees, passes = flame_leviathan.leg_against_him((0.0, 0.0), (-100.0, 0.0), (40.0, 10.0))
        self.assertAlmostEqual(degrees, 165.96, places=1)
        self.assertAlmostEqual(passes, math.hypot(40.0, 10.0))

    def test_concurrent_max_counts_overlapping_stays(self):
        self.assertEqual(flame_leviathan.concurrent_max([(0, 10), (5, 20), (10, 30), (25, 40)]), 2)
        self.assertEqual(flame_leviathan.concurrent_max([]), 0)

    def test_lift_shots_keep_the_earliest_note_per_lift(self):
        notes = [
            {"t": 500, "txt": "7 210 -40"}, {"t": 300, "txt": "7 205 -38"}, {"t": 900, "txt": "8 300 10"},
            {"t": 100, "txt": "9 x 10"}, {"t": 200, "txt": "9 10"}, {"t": 250},
        ]
        self.assertEqual(flame_leviathan.lift_shots(notes), {"7": (300, 205.0, -38.0), "8": (900, 300.0, 10.0)})

    def test_lift_openers_count_a_gunner_once_per_lift(self):
        notes = [{"t": 900, "g": 1, "txt": "7 210 -40"}, {"t": 300, "g": 1, "txt": "7 205 -38"},
                 {"t": 500, "g": 2, "txt": "7 210 -40"}, {"t": 600, "g": 1, "txt": "8 300 10"}]
        self.assertEqual(flame_leviathan.lift_openers(notes), {(1, "7"): 300, (2, "7"): 500, (1, "8"): 600})

    def test_between_channels_drops_the_approach_and_the_channel(self):
        channels = [(10000, 12000, 3)]
        points = [(7000, 50.0), (7999, 51.0), (8000, 40.0), (12000, 30.0), (12001, 45.0)]
        self.assertEqual(flame_leviathan.between_channels(points, channels, 2000), [50.0, 51.0, 45.0])
        self.assertEqual(flame_leviathan.between_channels(points, [], 2000), [50.0, 51.0, 40.0, 30.0, 45.0])

    def test_energy_steps_count_barrels_and_credits(self):
        # Two barrels between samples, a clipped credit at the cap, and float noise that is neither.
        track = [(0, 50.0), (250, 45.0), (500, 35.0), (750, 35.4), (1000, 50.0), (1250, 25.0), (1500, 50.0)]
        self.assertEqual(flame_leviathan.energy_steps(track), (8, 2))

    def test_bar_energy_scales_the_percent_to_each_vehicles_own_pool(self):
        self.assertEqual(flame_leviathan.bar_energy(flame_leviathan.DEMOLISHER, 70.0), 35.0)
        self.assertEqual(flame_leviathan.bar_energy(flame_leviathan.SIEGE, 70.0), 70.0)

    def test_gunner_ride_runs_until_the_gun_is_taken_again(self):
        track = [("7", 0, 5000), ("0", 5000, 6000), ("7", 6000, 20000), ("0", 20400, 60000), ("9", 60000, 90000)]
        self.assertEqual(flame_leviathan.gunner_ride(track, 20000, 90000), (60000, True))
        self.assertEqual(flame_leviathan.gunner_ride(track, 61000, 90000), (90000, False))
        self.assertEqual(flame_leviathan.gunner_ride(None, 0, 90000), (90000, False))

    def test_gun_hull_follows_a_gunner_to_another_demolisher(self):
        guns = {50: [("7", 0, 5000), ("0", 5000, 9000)], 51: [("8", 0, 6000), ("7", 6000, 9000)]}
        self.assertEqual(flame_leviathan.gun_hull(guns, 7, 1000), 50)
        self.assertEqual(flame_leviathan.gun_hull(guns, 7, 7000), 51)
        self.assertIsNone(flame_leviathan.gun_hull(guns, 8, 7000))

    def test_top_up_is_a_grab_shortly_before_that_gunners_own_load(self):
        loads = [(30000, 7), (90000, 8)]
        self.assertTrue(flame_leviathan.top_up(12000, 7, loads))
        self.assertFalse(flame_leviathan.top_up(9000, 7, loads))
        self.assertFalse(flame_leviathan.top_up(80000, 7, loads))

    def test_open_since_counts_from_the_first_of_a_waves_open_seats(self):
        slots = [("0", 0, 1000), ("2", 1000, 4000), ("1", 4000, 9000), ("0", 9000, 20000), ("2", 20000, 30000)]
        self.assertEqual(flame_leviathan.open_since(slots, 5000), 1000)
        self.assertEqual(flame_leviathan.open_since(slots, 25000), 20000)
        self.assertIsNone(flame_leviathan.open_since(slots, 9500))
        self.assertIsNone(flame_leviathan.open_since(None, 9500))

    def test_stack_means_and_pooled_share_weigh_each_drivers_own_window(self):
        windows = {1: (0, 4000), 2: (0, 1000)}
        stacks = {1: [("0", 0, 1000), ("10", 1000, 4000)], 2: [("5", 0, 9000)]}
        mean, full = flame_leviathan.stack_means(stacks, windows)
        self.assertAlmostEqual(mean, 7.0)
        self.assertAlmostEqual(full, 0.6)
        barrel = {1: [("dry", 0, 1000), ("hold", 1000, 4000)]}
        self.assertAlmostEqual(flame_leviathan.pooled_share(barrel, windows, "dry"), 0.2)
        self.assertEqual(flame_leviathan.pooled_share(barrel, {}, "dry"), 0.0)

    def test_hits_by_target_split_him_from_the_ward_adds(self):
        entries = {1: flame_leviathan.BOSS_ENTRY, 2: min(flame_leviathan.ADD_ENTRIES), 3: 99}
        cannon = flame_leviathan.CANNON_HIT
        rows = [{"d": 1, "sp": cannon}, {"d": 1, "sp": cannon}, {"d": 2, "sp": cannon}, {"d": 3, "sp": cannon},
                {"d": 1, "sp": flame_leviathan.PYRITE_TICK}]
        self.assertEqual(flame_leviathan.hits_by_target(rows, entries, cannon), {"him": 2, "adds": 1, "other": 1})

    def test_stack_losses_blame_the_worst_decision_before_the_fall(self):
        pyrite = [("0", 0, 1000), ("10", 1000, 30000), ("0", 30000, 40000), ("4", 40000, 50000),
                  ("0", 50000, 70000), ("6", 70000, 80000), ("0", 80000, 99999)]
        barrel = [("burst", 1000, 5000), ("hold", 5000, 22000), ("fail", 22000, 23000), ("hold", 23000, 45000),
                  ("dry", 45000, 60000), ("hold", 60000, 99999)]
        self.assertEqual(flame_leviathan.stack_losses(pyrite, barrel),
                         [(30000, 10, 1000, "fail"), (50000, 4, 40000, "dry"), (80000, 6, 70000, "late")])

    def test_stack_losses_without_the_probe_have_no_cause(self):
        self.assertEqual(flame_leviathan.stack_losses([("3", 0, 5000), ("0", 5000, 9000)], None), [(5000, 3, 0, None)])

    def test_pyrite_lapses_need_a_gap_longer_than_the_aura(self):
        landings = [1000, 2000, 3000, 13050, 30000]
        self.assertEqual(flame_leviathan.pyrite_lapses(landings, gone=60000), [(23050, 4), (40000, 1)])
        self.assertEqual(flame_leviathan.pyrite_lapses(landings, gone=39000), [(23050, 4)])

    def test_passing_names_what_the_driver_did_as_a_stack_ran_out(self):
        driver, boss, hull = 1, (1 << 32) | 1, (1 << 32) | 2
        records = [
            {"e": "hdr", "v": 19, "ts": 1798020000000, "map": 603, "inst": 62, "diff": 1, "boss": "flame-leviathan",
             "bin": 1798000000000, "cfg": {}, "roster": [{"g": driver, "n": "Steer", "r": "melee", "c": 1, "h": 0}]},
            {"t": 0, "e": "unit", "g": boss, "en": flame_leviathan.BOSS_ENTRY, "n": "Flame Leviathan", "b": 1},
            {"t": 0, "e": "unit", "g": hull, "en": flame_leviathan.DEMOLISHER, "n": "Salvaged Demolisher"},
        ]
        for t in range(0, 70001, 500):
            facing = math.pi if t < 45000 else 0.0
            records.append({"t": t, "e": "snap", "u": [
                [boss, 0.0, 0.0, 409.0, 0.0, 90.0, 0, 0, 0, 0, 0, 0, 0, 0],
                [hull, 40.0, 0.0, 409.0, facing, 100.0, 0, 0, 1, 0, 0, 0, 3, 100],
                [driver, 40.0, 0.0, 409.0, 0.0, 100.0, 0, 0, 0, 0, 0, 0, 0, 100],
            ]})
        records.append({"t": 600, "e": "move", "g": driver, "k": "point", "x": 50.0, "y": 0.0, "z": 409.0, "ok": 1,
                        "by": flame_leviathan.DRIVE_ACTION, "pr": "forced"})
        for t, branch in ((0, "station"), (26000, "kite:detour"), (52000, "hazard:fury")):
            records.append({"t": t, "e": "note", "g": driver, "k": "fl.drive", "txt": branch})
        for first in (1000, 20000, 40000):
            records += [{"t": first + step, "e": "dmg", "s": hull, "d": boss, "sp": flame_leviathan.BARREL_HIT, "a": 9000}
                        for step in range(0, 5000, 1000)]
        records.append({"t": 48000, "e": "note", "g": driver, "k": "fl.pass", "txt": "5 4600 40"})
        records.append({"t": 49000, "e": "note", "g": driver, "k": "fl.pass", "txt": "5 3600 40 turn"})
        records.append({"t": 30000, "e": "cast", "s": boss, "sp": flame_leviathan.RAM_SPELL, "tgt": hull})
        records.append({"t": 50000, "e": "dmg", "s": hull, "d": boss, "sp": flame_leviathan.BARREL_HIT, "a": 9000})
        trace = load_lines(records[0], *sorted(records[1:], key=lambda rec: rec["t"]))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            flame_leviathan.show_passing(trace)
        self.assertEqual(out.getvalue().splitlines()[3:], [
            "   0:34.000  Steer           5 stacks lost kiting, with him in reach and in front",
            "   1:00.000  Steer           6 stacks lost dodging",
            "   0:48.000  Steer          threw in passing at 40 yd, 5 stacks with 4600 ms left: landed 2.0 s later",
            "   0:49.000  Steer          threw after a turn at 40 yd, 5 stacks with 3600 ms left: landed 1.0 s later",
            "",
            "  score: 1:10.000 stacks lost kiting 1 dodging 1 (in reach and in front 1) other 1"
            " | barrels in passing 2 landed 2 after a turn 1 | lost kiting with fuel and in reach 1 | Rams at a demolisher 1",
        ])

    def test_stacks_at_counts_landings_inside_the_aura(self):
        landings = [1000 * step for step in range(1, 13)]
        self.assertEqual([flame_leviathan.stacks_at(landings, when) for when in (500, 3000, 12000, 22000, 22001)],
                         [0, 3, 10, 10, 0])
        self.assertEqual(flame_leviathan.stacks_at([1000, 20000], 21000), 1)

    def test_regun_waits_run_from_the_load_to_the_next_gunner(self):
        held = {9: [(0, 1), (1000, 1), (2000, 0), (3000, 2), (4000, 2), (5000, 0), (6000, 0)]}
        self.assertEqual(flame_leviathan.regun_waits([(900, 1, 9), (4500, 2, 9)], held, end=9000), ([2.1], 1))

    def test_stands_scores_driving_reach_and_the_empty_gun(self):
        driver, first, spare, boss, hull = 1, 2, 3, (1 << 32) | 1, (1 << 32) | 2
        roster = [{"g": bot, "n": name, "r": "ranged", "c": 8, "h": 0}
                  for bot, name in ((driver, "Steer"), (first, "First"), (spare, "Spare"))]
        records = [
            {"e": "hdr", "v": 19, "ts": 1798020000000, "map": 603, "inst": 62, "diff": 1, "boss": "flame-leviathan",
             "bin": 1798000000000, "cfg": {}, "roster": roster},
            {"t": 0, "e": "unit", "g": boss, "en": flame_leviathan.BOSS_ENTRY, "n": "Flame Leviathan", "b": 1},
            {"t": 0, "e": "unit", "g": hull, "en": flame_leviathan.DEMOLISHER, "n": "Salvaged Demolisher"},
        ]
        for t in range(0, 40001, 500):
            x = 40.0 if t <= 20000 else 40.0 + 7.0 * (t - 20000) / 1000.0
            records.append({"t": t, "e": "snap", "u": [
                [boss, 0.0, 0.0, 409.0, 0.0, 90.0, 0, 0, 0, 0, 0, 0, 0, 0],
                [hull, x, 0.0, 409.0, 0.0, 100.0, 0, 0, 1, 0, 0, 0, 3, 100 if t <= 36000 else 0],
                [driver, x, 0.0, 409.0, 0.0, 100.0, 0, 0, 0, 0, 0, 0, 0, 100],
            ]})
        records.append({"t": 600, "e": "move", "g": driver, "k": "point", "x": 50.0, "y": 0.0, "z": 409.0, "ok": 1,
                        "by": flame_leviathan.DRIVE_ACTION, "pr": "combat"})
        for t, g, key, text in ((0, driver, "fl.drive", "station"), (0, hull, "fl.gunseat", str(first)),
                                (0, first, "fl.seat", "4"), (30000, first, "fl.load", str(hull)),
                                (30000, first, "fl.seat", "5"), (32000, hull, "fl.gunseat", str(spare)),
                                (32000, spare, "fl.seat", "4"), (20000, driver, "fl.stand", "far")):
            records.append({"t": t, "e": "note", "g": g, "k": key, "txt": text})
        trace = load_lines(records[0], *sorted(records[1:], key=lambda rec: rec["t"]))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            flame_leviathan.show_stands(trace)
        lines = out.getvalue().splitlines()
        self.assertIn("  left its place because (fl.stand): far 1", lines)
        self.assertIn("   0:30.000  First          loaded, next gunner 2.0 s later", lines)
        self.assertIn("station past 70 yd 50.8% speed 4.48 driving 64%", lines[-1])
        self.assertIn("guns empty 0.13 regun median 2.0 s never 0 of 1", lines[-1])
        self.assertIn("loads short of a full bar 0 dry in the 30 s after a load 40.0%", lines[-1])

    def test_span_shares_clip_to_the_window(self):
        spans = [("burst", 0, 2000), ("hold", 2000, 10000)]
        self.assertEqual(flame_leviathan.span_shares(spans, 1000, 5000), {"burst": 0.25, "hold": 0.75})

    def test_inferno_reach_counts_both_object_sizes(self):
        self.assertAlmostEqual(flame_leviathan.inferno_reach(9.0, flame_leviathan.SIEGE), 17.089)
        self.assertAlmostEqual(flame_leviathan.inferno_reach(9.0, flame_leviathan.CHOPPER), 10.389)
        self.assertAlmostEqual(flame_leviathan.inferno_reach(9.0, 0), 9.389)

    def test_ward_waves_group_by_corner_and_time(self):
        cx, cy = flame_leviathan.ARENA_CORNERS[2]
        tracks = {
            1: [(34000, cx + 1, cy, 100.0, 0)], 2: [(35500, cx, cy + 2, 100.0, 0)],
            3: [(63000, cx, cy, 100.0, 0)], 4: [(34000, 0.0, 0.0, 100.0, 0)],
        }
        self.assertEqual(flame_leviathan.ward_waves(tracks), [(2, 34000, [1, 2]), (2, 63000, [3])])

    def test_the_post_sits_the_standoff_in_from_its_corner(self):
        for index, corner in enumerate(flame_leviathan.ARENA_CORNERS):
            self.assertAlmostEqual(geometry.dist2(flame_leviathan.post_point(index), corner),
                                   flame_leviathan.CORNER_STANDOFF, places=3)

    def test_hammer_share_follows_the_core_falloff(self):
        radius = flame_leviathan.HAMMER_RADIUS
        self.assertEqual(flame_leviathan.hammer_share(0.0), 1.0)
        self.assertEqual(flame_leviathan.hammer_share(radius), 1.0)
        # dist - 6 is clamped at 1, so just outside the circle is never worth more than a direct hit
        self.assertEqual(flame_leviathan.hammer_share(radius - 0.5), 1.0)
        self.assertAlmostEqual(flame_leviathan.hammer_share(7.5), 1 / 1.5)
        self.assertAlmostEqual(flame_leviathan.hammer_share(56.0), 1 / 50.0)

    def test_off_cone_deg_folds_both_ways_round(self):
        self.assertAlmostEqual(flame_leviathan.off_cone_deg((0.0, 0.0, 0.0), (10.0, 0.0)), 0.0)
        self.assertAlmostEqual(flame_leviathan.off_cone_deg((0.0, 0.0, 0.0), (0.0, 10.0)), 90.0)
        self.assertAlmostEqual(flame_leviathan.off_cone_deg((0.0, 0.0, 0.0), (0.0, -10.0)), 90.0)
        self.assertAlmostEqual(flame_leviathan.off_cone_deg((0.0, 0.0, math.pi), (10.0, 0.0)), 180.0)

    def test_hold_quality_separates_taking_an_add_from_being_able_to_shoot_it(self):
        engine = 50
        # The hull sits at the origin facing +x and never moves. One add parks 5 yd behind it: inside
        # Ram's range but behind the arc, and under Fire Cannon's floor, which is the dead band. The
        # other sits 20 yd ahead, where the cannon bears.
        frames = [_HoldFrame(t, {engine: (0.0, 0.0, 100.0, flame_leviathan.SIEGE, 0, 100.0, 0.0)})
                  for t in range(0, 4001, 1000)]
        fl = _HoldFight(frames, {engine: flame_leviathan.SIEGE})
        tracks = {
            1: [(0, -5.0, 0.0, 100.0, 0), (1000, -5.0, 0.0, 100.0, engine),
                (3000, -5.0, 0.0, 96.0, engine)],
            2: [(0, 20.0, 0.0, 100.0, 0), (1000, 20.0, 0.0, 100.0, engine),
                (3000, 20.0, 0.0, 60.0, engine)],
        }
        deaf, covered = flame_leviathan.hold_quality(tracks, fl)
        self.assertEqual((deaf["took"], deaf["frames"]), (1000, 2))
        self.assertEqual((deaf["under_floor"], deaf["blind"]), (2, 2))
        self.assertAlmostEqual(deaf["rate"], 2.0)
        # 20 yd out is past Ram, but that is the band Fire Cannon is for, so nothing is blind here
        self.assertEqual((covered["under_floor"], covered["blind"]), (0, 0))
        self.assertAlmostEqual(covered["rate"], 20.0)

    def test_hold_quality_reports_an_add_no_engine_ever_claimed(self):
        fl = _HoldFight([_HoldFrame(0, {})], {})
        rows = flame_leviathan.hold_quality({1: [(0, 0.0, 0.0, 100.0, 0)]}, fl)
        self.assertEqual((rows[0]["took"], rows[0]["frames"], rows[0]["rate"]), (None, 0, None))

    def test_rush_times_counts_a_charge_once_across_its_frames(self):
        points = [(0, 0.0, 0.0), (250, 10.0, 0.0), (500, 20.0, 0.0), (750, 21.75, 0.0),
                  (5000, 21.75, 0.0), (5250, 31.75, 0.0)]
        self.assertEqual(flame_leviathan.rush_times(points), [0, 5000])

    def test_rush_ready_waits_for_energy_and_the_last_charge_cooldown(self):
        power = [(1000, 20.0), (2000, 60.0), (9000, 60.0), (21000, 60.0)]
        # A window opening at 6 s after a charge at 5 s waits out its cooldown, energy or not.
        self.assertEqual(flame_leviathan.rush_ready(power, [5000], 6000, 30000), 21000)
        self.assertEqual(flame_leviathan.rush_ready(power, [], 1000, 30000), 2000)
        self.assertIsNone(flame_leviathan.rush_ready(power, [], 1000, 1500))

    def test_reversed_legs_counts_only_a_quick_turn_back(self):
        legs = [(0, 10.0, 0.0), (300, -10.0, 1.0), (600, 10.0, 0.0), (5000, -10.0, 0.0), (5300, -10.0, 5.0)]
        # two flips inside the window; the 5 s gap and the 27 degree turn after it do not count
        self.assertEqual(flame_leviathan.reversed_legs(legs), 2)

    def test_branch_turnbacks_charge_the_leg_that_turned_back(self):
        legs = [(0, 10.0, 0.0, "station"), (200, -10.0, 0.0, "station:detour"), (400, 10.0, 1.0, "station:detour"),
                (3000, -10.0, 0.0, "ferry"), (3200, -10.0, 4.0, "ferry")]
        self.assertEqual(flame_leviathan.branch_turnbacks(legs),
                         {"station": [1, 0], "station:detour": [2, 2], "ferry": [2, 0]})
        self.assertEqual(flame_leviathan.branch_turnbacks([]), {})

    def test_wave_repeats_count_a_demolisher_loading_in_back_to_back_waves(self):
        loads = [(1000, 7), (1200, 8), (40000, 7), (40100, 9), (90000, 8), (90200, 9), (150000, 7)]
        self.assertEqual(flame_leviathan.wave_repeats(loads, [30000, 60000, 100000, 130000]), (2, 4))
        self.assertEqual(flame_leviathan.wave_repeats([], [30000]), (0, 0))

    def test_kite_runs_merge_kite_branches_across_a_short_gap(self):
        spans = [("station", 0, 1000), ("kite", 1000, 3000), ("kite:detour", 3000, 4000), ("ram", 4000, 5000),
                 ("kite:reroute", 5000, 5200), ("kite", 5200, 9000), ("station", 9000, 20000),
                 ("kite:victim", 20000, 25000)]
        self.assertEqual(flame_leviathan.kite_runs(spans), [[1000, 9000], [20000, 25000]])
        self.assertEqual(flame_leviathan.kite_runs(None), [])

    def test_run_off_him_reads_where_the_hull_went(self):
        self.assertAlmostEqual(flame_leviathan.run_off_him((0.0, 0.0), (10.0, 0.0), (50.0, 0.0)), 0.0)
        self.assertAlmostEqual(flame_leviathan.run_off_him((0.0, 0.0), (0.0, 10.0), (50.0, 0.0)), 90.0)
        self.assertAlmostEqual(flame_leviathan.run_off_him((0.0, 0.0), (-10.0, 0.0), (50.0, 0.0)), 180.0)
        self.assertIsNone(flame_leviathan.run_off_him((0.0, 0.0), (0.5, 0.0), (50.0, 0.0)))

    def test_stalled_ms_counts_a_full_window_going_nowhere(self):
        shuttle = [(t, 2.0 if (t // 500) % 2 else 0.0, 0.0) for t in range(0, 8001, 500)]
        self.assertEqual(flame_leviathan.stalled_ms(shuttle), 5000)
        driving = [(t, 7.0 * t / 1000, 0.0) for t in range(0, 8001, 500)]
        self.assertEqual(flame_leviathan.stalled_ms(driving), 0)

    def test_gunner_label_names_where_the_gunner_was(self):
        self.assertEqual(flame_leviathan.gunner_label("4", True, False), "on its gun")
        self.assertEqual(flame_leviathan.gunner_label("4", False, False), "another gun")
        self.assertEqual(flame_leviathan.gunner_label("6", False, False), "his seat")
        self.assertEqual(flame_leviathan.gunner_label("5", False, False), "catapult")
        self.assertEqual(flame_leviathan.gunner_label("6", False, True), "dead")
        self.assertEqual(flame_leviathan.gunner_label(None, False, False), "none seen")

    def test_vent_window_splits_the_lead_in_from_the_channel(self):
        channels = [(20000, 21000, 2)]
        self.assertEqual(flame_leviathan.vent_window(channels, 14000), "-")
        self.assertEqual(flame_leviathan.vent_window(channels, 16000), "pre")
        self.assertEqual(flame_leviathan.vent_window(channels, 20500), "chan")
        self.assertEqual(flame_leviathan.vent_window(channels, 22000), "-")

    def test_side_of_him_reads_his_heading(self):
        boss = (0.0, 0.0, 0.0)
        self.assertEqual(flame_leviathan.side_of_him(boss, (30.0, 5.0)), "front")
        self.assertEqual(flame_leviathan.side_of_him(boss, (0.0, -30.0)), "flank")
        self.assertEqual(flame_leviathan.side_of_him(boss, (-30.0, 5.0)), "rear")

    def test_outside_him_measures_from_the_arena_centre(self):
        cx, cy = flame_leviathan.arena_centre()
        him = (cx + 50.0, cy)
        self.assertTrue(flame_leviathan.outside_him(him, (cx + 80.0, cy)))
        self.assertFalse(flame_leviathan.outside_him(him, (cx + 10.0, cy + 20.0)))

    def test_fire_bounces_counts_a_ride_leg_the_inferno_dodge_took_and_gave_back(self):
        seq = [(0, "ferry"), (900, "hazard:inferno"), (1300, "ferry"), (2000, "hazard:inferno"),
               (2300, "ferry:detour"), (3000, "hazard:fury"), (3400, "ferry"), (9000, "hazard:inferno"),
               (14000, "ferry"), (15000, "hazard:inferno"), (15500, "station")]
        self.assertEqual(flame_leviathan.fire_bounces(seq, flame_leviathan.RIDE_BRANCHES["ferry"]), [900, 2000])
        self.assertEqual(flame_leviathan.fire_bounces(seq, flame_leviathan.RIDE_BRANCHES["pickup"]), [])

    def test_gun_seat_state_flags_only_a_seat_nobody_could_board(self):
        seat_of = {11: "4", 12: "5", 13: "6", 14: "8"}.get
        self.assertIsNone(flame_leviathan.gun_seat_state("0", 900, seat_of))
        self.assertIsNone(flame_leviathan.gun_seat_state("11", 900, seat_of))
        self.assertIsNone(flame_leviathan.gun_seat_state("12", 900, seat_of))
        self.assertEqual(flame_leviathan.gun_seat_state("900", 900, seat_of), "no gun seat")
        self.assertEqual(flame_leviathan.gun_seat_state("13", 900, seat_of), "held by a bot reading fl.seat 6")
        self.assertEqual(flame_leviathan.gun_seat_state("14", 900, seat_of), "held by a bot reading fl.seat 8")

    def test_gun_seat_losses_mark_each_turn_to_the_demolishers_own_guid(self):
        track = [("11", 0, 500), ("900", 500, 900), ("900", 900, 1200), ("0", 1200, 1500), ("900", 1500, 2000)]
        self.assertEqual(flame_leviathan.gun_seat_losses(track, 900), [500, 1500])
        self.assertEqual(flame_leviathan.gun_seat_losses([("900", 0, 100)], 900), [0])

    def test_gun_loss_cause_reads_the_grab_race_before_a_second_load(self):
        loads = [(10000, 11, 900), (20000, 12, 900), (30000, 13, 901)]
        grabs = {11: [9200], 12: [15000], 13: [29500]}
        casts = [(10000, 11, 900), (20000, 12, 900), (20100, 14, 900), (30000, 13, 901)]
        cause = flame_leviathan.gun_loss_cause
        self.assertEqual(cause(10300, 900, loads, grabs, casts), "grab in flight")
        self.assertEqual(cause(20300, 900, loads, grabs, casts), "two loads")
        self.assertEqual(cause(30300, 900, loads, grabs, casts), "other")
        self.assertEqual(cause(26000, 900, loads, grabs, casts), "other")

    def test_crew_tier_puts_hunters_behind_the_ranged_that_can_ride(self):
        self.assertEqual(flame_leviathan.crew_tier("ranged", 8), "rider")
        self.assertEqual(flame_leviathan.crew_tier("ranged", flame_leviathan.HUNTER_CLASS), "hunter")
        self.assertEqual(flame_leviathan.crew_tier("heal", 5), "other")

    def test_idle_rear_seats_count_a_raider_on_foot_until_they_die(self):
        frames = [types.SimpleNamespace(t=t, hulls={900: (0, 0, 100)}) for t in range(0, 10000, 1000)]
        fl = types.SimpleNamespace(frames=frames, deaths={11: 5000}, end=9000)
        seats = {11: [(flame_leviathan.ON_FOOT, 0, 10000)], 12: [(flame_leviathan.CHOPPER_PASSENGER, 0, 10000)]}
        manned = {900: [("13", 0, 10000)]}
        self.assertEqual(flame_leviathan.idle_rear_seats(fl, seats, manned, {}), (4000, {12}))
        self.assertEqual(flame_leviathan.idle_rear_seats(fl, seats, manned, {11: [("1", 0, 10000)]}), (0, set()))
        free = {900: [("13", 0, 2000), ("0", 2000, 10000)]}
        self.assertEqual(flame_leviathan.idle_rear_seats(fl, seats, free, {}), (1000, {12}))


class HodirReader(unittest.TestCase):
    def test_singed_stacks_climb_cap_and_reset(self):
        curve = hodir.singed_curve([0, 1000, 2000], cap=2, duration=5000)
        self.assertEqual([stacks for _, stacks, _ in curve], [1, 2, 2])
        self.assertEqual(hodir.stacks_at(curve, 2500), 2)
        self.assertEqual(hodir.stacks_at(curve, 7001), 0)
        restarted = hodir.singed_curve([0, 1000, 9000], cap=25, duration=5000)
        self.assertEqual([stacks for _, stacks, _ in restarted], [1, 2, 1])

    def test_mean_stacks_counts_the_gap_as_zero(self):
        curve = hodir.singed_curve([0], cap=25, duration=1000)
        self.assertAlmostEqual(hodir.mean_stacks(curve, 0, 2000, step=500), 0.75)

    def test_latch_windows_clip_to_the_range(self):
        marks = [(-500, "centre"), (1000, "7"), (3000, "centre")]
        self.assertEqual(hodir.latch_windows(marks, 0, 4000),
                         [(0, 1000, "centre"), (1000, 3000, "7"), (3000, 4000, "centre")])

    def test_a_round_trip_is_all_undone_and_a_straight_walk_none(self):
        there_and_back = [(0, 0.0, 0.0), (1000, 3.0, 0.0), (2000, 0.0, 0.0)]
        self.assertEqual(hodir.walked_and_undone(there_and_back), (6.0, 6.0))
        straight = [(0, 0.0, 0.0), (1000, 3.0, 0.0), (2000, 6.0, 0.0)]
        self.assertEqual(hodir.walked_and_undone(straight), (6.0, 0.0))

    def test_aba_flips_collapse_repeats_and_respect_the_window(self):
        sequence = [(0, "dodge"), (100, "dodge"), (400, "reach melee"), (900, "dodge"), (9000, "reach melee")]
        self.assertEqual(hodir.aba_flips(sequence, within=5000), [(("dodge", "reach melee"), 900)])

    def test_zones_cluster_by_spot_and_split_on_a_gap(self):
        rows = [(0, 1.0, 1.0, 11.0), (250, 1.1, 1.0, 11.0), (500, 20.0, 1.0, 11.0), (5000, 1.0, 1.0, 11.0)]
        zones = hodir.cluster_zones(rows)
        self.assertEqual([(zone["t0"], zone["t1"]) for zone in zones], [(0, 250), (500, 500), (5000, 5000)])

    def assert_near(self, got, want):
        self.assertAlmostEqual(got[0], want[0], places=3)
        self.assertAlmostEqual(got[1], want[1], places=3)

    def test_a_fire_qualifies_inside_the_leash_of_the_centre(self):
        self.assertTrue(hodir.fire_in_leash(hodir.CENTRE[0] + 24.0, hodir.CENTRE[1]))
        self.assertFalse(hodir.fire_in_leash(hodir.CENTRE[0] + 26.0, hodir.CENTRE[1]))

    def test_a_stand_is_the_nearest_point_inside_the_zone(self):
        zone = (0.0, 0.0)
        self.assert_near(hodir.stand_point((20.0, 0.0), zone, 8.0), (8.0, 0.0))
        # Already inside: the bot keeps the spot it is on rather than walking to the edge.
        self.assert_near(hodir.stand_point((3.0, 0.0), zone, 8.0), (3.0, 0.0))

    def test_a_stand_outside_the_caster_band_is_not_usable(self):
        boss = (0.0, 0.0)
        # The fire is on him, so every point of it is inside his reach.
        self.assertIsNone(hodir.usable_within((14.0, 0.0), boss, [(6.0, 0.0)], 8.0))
        # A fire 28 yd out: the bot walks 5 yd to its near edge, which is 20 from him.
        self.assertAlmostEqual(hodir.usable_within((15.0, 0.0), boss, [(28.0, 0.0)], 8.0), 5.0)

    def test_a_stand_further_than_the_walk_is_not_usable(self):
        boss = (0.0, 0.0)
        self.assertIsNone(hodir.usable_within((0.0, 30.0), boss, [(50.0, 0.0)], 8.0, walk=15.0))

    def test_a_starlight_stand_may_come_inside_the_caster_band(self):
        boss = (0.0, 0.0)
        # The stand 1.5 short of a zone 10.5 yd out, toward the bot, is 12 from him.
        self.assertIsNone(hodir.usable_within((20.0, 0.0), boss, [(10.5, 0.0)], 1.5))
        self.assertAlmostEqual(
            hodir.usable_within((20.0, 0.0), boss, [(10.5, 0.0)], 1.5, band=hodir.STARLIGHT_BAND), 8.0)

    def test_a_starlight_stand_inside_his_melee_range_is_not_usable(self):
        boss = (0.0, 0.0)
        # The stand 1.5 past a zone 8.5 yd out, toward the bot, is 10 from him, inside his 10.33 melee range.
        self.assertIsNone(
            hodir.usable_within((20.0, 0.0), boss, [(8.5, 0.0)], 1.5, band=hodir.STARLIGHT_BAND))

    def test_breaker_motion_splits_moving_the_position_node_and_distance(self):
        samples = [(True, hodir.POSITION, 20.0), (True, hodir.DODGE, 40.0), (False, "", 30.0), (False, "", None)]
        self.assertEqual(hodir.breaker_motion(samples), (50.0, 25.0, 25.0))
        self.assertEqual(hodir.breaker_motion([]), (0.0, 0.0, 0.0))

    def test_starlight_rule_drops_the_zone_and_keeps_held(self):
        self.assertEqual(hodir.starlight_rule("stand 2004,-240,433"), "stand")
        self.assertEqual(hodir.starlight_rule("held noreach"), "held noreach")
        self.assertEqual(hodir.starlight_rule("far"), "far")

    def test_breaker_cast_split_buckets_by_target_and_counts_an_instant_as_a_second(self):
        split = hodir.breaker_cast_split(
            [(2500, 7), (0, 7), (0, 8), (1500, 1), (0, None), (0, 42)], own=7, blocks={7, 8}, boss=1)
        self.assertEqual(split, {"own": 3500, "other blocks": 1000, "Hodir": 1500, "ground/self": 1000,
                                 "other": 1000})

    def test_singed_reaches_the_cap_and_the_hole_is_only_counted_with_a_fire_up(self):
        curve = hodir.singed_curve([1000, 2000, 3000], cap=3, duration=4000)
        self.assertEqual(hodir.ramp_ms(curve, 500, cap=3), 2500)
        self.assertIsNone(hodir.ramp_ms(curve, 500, cap=4))
        self.assertEqual(hodir.stacks_ms(curve, 0, 8000, 3), 4500)
        # The stack expires at 7000; a fire burning after that is the hole worth reporting.
        self.assertEqual(hodir.dark_ms(curve, [(7000, 8000)], 0, 8000), 500)
        self.assertEqual(hodir.dark_ms(curve, [(0, 500)], 0, 8000), 1000)

    def test_inside_the_fire_takes_the_edge(self):
        self.assertTrue(hodir.inside_circle((11.0, 0.0), (0.0, 0.0), hodir.FIRE_RADIUS))
        self.assertFalse(hodir.inside_circle((11.5, 0.0), (0.0, 0.0), hodir.FIRE_RADIUS))

    def test_the_gap_profile_takes_the_limit_as_inclusive(self):
        self.assertEqual(hodir.gap_profile([2.0, 4.0, 6.0, 20.0], 6.0), (5.0, 75.0))
        self.assertEqual(hodir.gap_profile([], 6.0), (0.0, 0.0))

    def test_the_role_split_keeps_its_order_and_drops_empty_roles(self):
        tally = collections.Counter({"heal": 2, "melee": 7, "ranged": 1})
        self.assertEqual(hodir.role_split(tally), "m7 r1 h2")
        self.assertEqual(hodir.role_split(collections.Counter()), "")

    def test_reach_shares_measure_both_against_every_sample(self):
        walks = [2.0, 20.0, 40.0, None, None]
        there, within = hodir.reach_shares(walks, (15.0, 30.0))
        self.assertEqual(there, 60.0)
        self.assertEqual(within, (20.0, 40.0))
        self.assertEqual(hodir.reach_shares([], (15.0,)), (0.0, (0.0,)))

    def test_the_dps_split_reads_the_fire_at_the_sample_that_opens_each_step(self):
        samples = [(0, 100.0), (1000, 90.0), (2000, 85.0), (3000, 80.0)]
        split = hodir.dps_split(samples, [(0, 500)], max_hp=1000, end=3000)
        self.assertEqual(split["fire"], (100.0, 1000))
        self.assertEqual(split["none"], (50.0, 2000))

    def test_the_dps_split_drops_a_step_longer_than_the_cap(self):
        samples = [(0, 100.0), (5000, 50.0)]
        self.assertEqual(hodir.dps_split(samples, [], max_hp=1000, end=9000), {})

    def test_off_point_counts_each_sample_until_the_next(self):
        samples = [(0, 0.0, 0.0), (1000, 10.0, 0.0), (2000, 0.0, 0.0), (3000, 0.0, 0.0)]
        self.assertEqual(hodir.off_point_ms(samples, [(0, (0.0, 0.0))], 0, 3000), (1000, 3000))

    def test_a_walk_stopped_short_is_a_stall_and_an_arrival_is_not(self):
        stopped = [(0, 0.0, 0.0, 1), (300, 2.0, 0.0, 1), (600, 4.0, 0.0, 0), (1200, 4.0, 0.0, 0),
                   (1700, 4.0, 0.0, 0)]
        self.assertEqual(hodir.stalled_walks([(0, 10.0, 0.0, hodir.DODGE)], stopped)[hodir.DODGE], 1)
        arrived = [(0, 0.0, 0.0, 1), (600, 10.0, 0.0, 0), (1200, 10.0, 0.0, 0), (1800, 10.0, 0.0, 0)]
        self.assertEqual(hodir.stalled_walks([(0, 10.0, 0.0, hodir.DODGE)], arrived), {})
        superseded = [(0, 10.0, 0.0, hodir.DODGE), (900, 4.0, 0.0, "hodir raid position action")]
        self.assertEqual(hodir.stalled_walks(superseded, stopped), {})

    def test_still_at_the_arm_point_counts_only_standing_out_of_a_fire(self):
        changes = [(0, 4)]
        standing = [(0, 0), (1000, 0), (2000, 1), (3000, 0), (4000, 0)]
        self.assertEqual(hodir.still_armed_ms(standing, changes, [], [], 0, 4000), 3000)
        self.assertEqual(hodir.still_armed_ms(standing, changes, [(0, 1000)], [], 0, 4000), 2000)

    def test_starlight_moves_the_arm_point_up_one(self):
        samples = [(0, 0), (1000, 0)]
        self.assertEqual(hodir.still_armed_ms(samples, [(0, 4)], [], [(0, 1000)], 0, 1000), 0)
        self.assertEqual(hodir.still_armed_ms(samples, [(0, 5)], [], [(0, 1000)], 0, 1000), 1000)

    def test_still_at_the_arm_point_drops_a_step_longer_than_the_cap(self):
        self.assertEqual(hodir.still_armed_ms([(0, 0), (5000, 0)], [(0, 6)], [], [], 0, 9000), 0)

    def test_frozen_blows_moves_the_arm_point_down_one(self):
        samples = [(0, 0), (1000, 0), (2000, 0)]
        self.assertEqual(hodir.still_armed_ms(samples, [(0, 3)], [], [], 0, 2000), 0)
        self.assertEqual(hodir.still_armed_ms(samples, [(0, 3)], [], [], 0, 2000, blows=[(1000, 5000)]), 1000)
        self.assertEqual(hodir.still_armed_ms(samples, [(0, 3)], [], [(0, 2000)], 0, 2000, blows=[(0, 5000)]), 0)

    def test_a_shed_runs_from_its_first_verdict_to_the_floor(self):
        changes = [(0, 4), (3000, 3), (5000, 2), (7000, 1), (20000, 4), (40000, 1)]
        oks = [1000, 3000, 5000, 21000, 23000]
        # The second shed was cut short: the floor came long after its last verdict.
        self.assertEqual(hodir.shed_spans(oks, changes), [(1000, 7000), (21000, 25500)])
        self.assertEqual(hodir.shed_spans([1000, 5000], changes, gap=3000), [(1000, 3500), (5000, 7000)])

    def test_stacks_shed_counts_every_drop_and_the_removal(self):
        changes = [(0, 4), (2000, 3), (2500, 4), (4000, 2), (6000, 0)]
        self.assertEqual(hodir.stacks_shed(changes, 0, 6000), 5)
        self.assertEqual(hodir.stacks_shed(changes, 2000, 4000), 2)
        self.assertEqual(hodir.stacks_shed([], 0, 1000), 0)

    def test_kept_near_only_scores_a_bot_that_started_there(self):
        other = [(0, 0.0, 0.0), (1000, 10.0, 0.0)]
        seg = [(0, 1.0, 0.0), (500, 2.0, 0.0), (1000, 2.0, 0.0), (1500, 9.0, 0.0)]
        self.assertAlmostEqual(hodir.kept_near(seg, other, 3.0), 0.75)
        self.assertIsNone(hodir.kept_near([(0, 5.0, 0.0)], other, 3.0))
        self.assertIsNone(hodir.kept_near(seg, [], 3.0))

    def test_the_rare_cache_counts_only_a_kill_with_no_shatter(self):
        self.assertIn("kept", hodir.rare_cache("kill", 178151, None))
        self.assertIn("1.8s inside", hodir.rare_cache("kill", 178151, None))
        self.assertIn("shattered", hodir.rare_cache("kill", 201431, 180043))
        self.assertIn("unread", hodir.rare_cache("kill", 201431, None))
        self.assertIn("never decided", hodir.rare_cache("wipe", 150000, None))
        self.assertIn("unread: wipe", hodir.rare_cache("wipe", 201431, None))

    def test_cache_closing_counts_only_ice_in_the_last_30_s_before_3_00(self):
        self.assertEqual(hodir.cache_closing_ms([(146000, 152000), (155000, 185000)]), 27000)
        self.assertEqual(hodir.cache_closing_ms([(107000, 149000), (181000, 190000)]), 0)
        self.assertEqual(hodir.cache_closing_ms([(150000, 160000)], since=155000), 5000)

    def test_update_gap_reads_the_map_update_off_the_snapshot_stamps(self):
        self.assertEqual(hodir.update_gap([0, 250, 500, 750, 1000]), (250, 250))
        starved = [0, 600, 1250, 1850, 2500, 3400]
        self.assertEqual(hodir.update_gap(starved), (650, 650))
        self.assertGreater(hodir.update_gap(starved)[0], hodir.STARVED_GAP_MS)
        self.assertIsNone(hodir.update_gap([100]))

    def test_idle_since_pull_needs_no_target_and_no_step_off_the_first_fight_spot(self):
        idle = [(-500, 1990.0, -280.0, 0), (0, 1998.0, -288.0, 0), (20000, 1998.0, -288.0, 0)]
        self.assertTrue(hodir.idle_since_pull(idle))
        targeted = [(0, 1998.0, -288.0, 0), (500, 1998.0, -288.0, 4294968292)]
        self.assertFalse(hodir.idle_since_pull(targeted))
        walked = [(0, 1998.0, -288.0, 0), (500, 1998.0, -285.0, 0)]
        self.assertFalse(hodir.idle_since_pull(walked))
        self.assertFalse(hodir.idle_since_pull([(-500, 1998.0, -288.0, 0)]))

    def test_cold_stacks_at_death_counts_a_row_stripped_just_before(self):
        death = {"t": 127133, "auras": [[62039, 5, 12000, 1, 107948, 127121, 0], [62038, 1, -1, 2, 32, 127121, 0]]}
        self.assertEqual(hodir.cold_stacks_at_death(death), 5)
        shed = {"t": 130000, "auras": [[62039, 4, 12000, 1, 107948, 120000, 0]]}
        self.assertEqual(hodir.cold_stacks_at_death(shed), 0)

    def test_the_killing_spell_is_the_hit_matching_the_blow(self):
        swing = {"blow": [9, 26586], "rewind": [[100, 9, 64545, 3352], [200, 9, 0, 3998], [200, 9, 63511, 26586]]}
        self.assertEqual(hodir.death_mechanic(swing), "Frozen Blows swing")
        own = {"blow": [5, 1087], "rewind": [[100, 9, 64545, 2716], [200, 5, 62188, 1087]]}
        self.assertEqual(hodir.death_mechanic(own), "Biting Cold")
        self.assertEqual(hodir.death_mechanic({"blow": [9, 10], "rewind": [[1, 9, 0, 10]]}), "Hodir melee")

    def test_victim_stints_run_until_the_next_target(self):
        samples = [(900, 1), (1000, 1), (1250, 2), (1500, 1), (1750, 1), (2000, 2), (3000, 2)]
        self.assertEqual(hodir.victim_stints(samples, 1000, 2500),
                         [(1000, 1250, 1), (1250, 1500, 2), (1500, 2000, 1), (2000, 2500, 2)])
        self.assertEqual(hodir.victim_stints(samples, 5000, 6000), [])

    def test_turns_count_only_raiders_past_the_opening(self):
        stints = [(1000, 4000, 7), (4000, 9000, 1), (9000, 9250, 7), (9250, 12000, 2), (12000, 13000, 0)]
        self.assertEqual(hodir.turned_on(stints, {7}, 5000), [(9000, 9250, 7)])
        self.assertEqual(hodir.turned_on(stints, set(), 0), [])

    def test_a_probe_reads_its_newest_value(self):
        marks = [(1000, "fire"), (4000, "block"), (9000, "starlight")]
        self.assertIsNone(hodir.mark_at(marks, 999))
        self.assertEqual(hodir.mark_at(marks, 4000), "block")
        self.assertEqual(hodir.mark_at(marks, 8999), "block")
        self.assertIsNone(hodir.mark_at([], 5000))

    def test_the_shelter_then_a_cloud_then_the_gather_outrank_a_stale_stand(self):
        self.assertEqual(hodir.placed_by("starlight", True, True, "in"), "shelter")
        self.assertEqual(hodir.placed_by("block", False, True, "walk"), "cloud")
        self.assertEqual(hodir.placed_by("fire", False, False, "in"), "gather")
        self.assertEqual(hodir.placed_by("fire", False, False, "wait"), "fire")
        self.assertEqual(hodir.placed_by(None, False, False, None), "?")

    def test_stand_shares_sum_by_stand_largest_first(self):
        whole, shares = hodir.stand_shares([(250, "block"), (250, "starlight"), (500, "block")])
        self.assertEqual(whole, 1000)
        self.assertEqual(shares, [("block", 0.75), ("starlight", 0.25)])
        self.assertEqual(hodir.stand_shares([]), (0, []))

    def test_step_out_acts_close_together_are_one_step_out(self):
        self.assertEqual(hodir.step_out_runs([1000, 1250, 1500, 5000, 3600]), [(1000, 1500), (3600, 5000)])
        self.assertEqual(hodir.step_out_runs([]), [])

    def test_a_turn_names_the_newest_step_out_before_it(self):
        runs = [(1000, 1500), (8000, 8500)]
        self.assertEqual(hodir.stepped_out_before(runs, 9000), 8000)
        self.assertEqual(hodir.stepped_out_before(runs, 7000), 1000)
        self.assertIsNone(hodir.stepped_out_before(runs, 500))
        self.assertIsNone(hodir.stepped_out_before(runs, 30000))

    def test_a_storm_walk_carries_on_while_its_moves_aim_at_one_point(self):
        moves = [
            (0, 1, "gather", 0.0, 0.0, False),
            (100, 1, "gather", 0.0, 0.0, True),
            (300, 1, "gather", 0.5, 0.0, False),
            (1700, 1, "gather", 0.5, 0.0, True),
            (1800, 1, "carry", 0.5, 0.0, True),
            (2000, 1, "gather", 9.0, 0.0, True),
            (5000, 1, "gather", 9.0, 0.0, True),
            (5100, 2, "gather", 9.0, 0.0, True),
        ]
        self.assertEqual(hodir.walk_starts(moves), [
            (100, 1, "gather", 0.0, 0.0), (1800, 1, "carry", 0.5, 0.0), (2000, 1, "gather", 9.0, 0.0),
            (5000, 1, "gather", 9.0, 0.0), (5100, 2, "gather", 9.0, 0.0)])

    def test_arrival_is_the_first_sample_inside_release_after_the_walk_starts(self):
        path = [(0, 10.0, 0.0), (500, 6.0, 0.0), (1000, 2.4, 0.0), (1500, 0.0, 0.0)]
        self.assertEqual(hodir.arrival_ms(path, 200, (0.0, 0.0)), 800)
        self.assertEqual(hodir.arrival_ms(path, 1000, (0.0, 0.0)), 0)
        self.assertIsNone(hodir.arrival_ms(path, 0, (0.0, 0.0), limit=900))
        self.assertIsNone(hodir.arrival_ms([], 0, (0.0, 0.0)))

    def test_the_main_tank_holds_him_most_outside_frozen_blows(self):
        samples = [(0, 1), (1000, 1), (2000, 2), (3000, 2), (4000, 2), (5000, 3), (6000, 3), (7000, 3)]
        self.assertEqual(hodir.main_tank_of(samples, {1, 2}, [(2000, 5000)]), 1)
        self.assertEqual(hodir.main_tank_of(samples, {1, 2}, []), 2)
        self.assertIsNone(hodir.main_tank_of(samples, {4}, []))

    def test_a_bearing_change_is_an_anchor_jump_away_from_any_new_hold(self):
        anchors = [(0, 1, (0.0, 0.0)), (0, 2, (5.0, 0.0)), (1000, 1, (1.0, 0.0)),
                   (2000, 1, (9.0, 0.0)), (2100, 2, (5.0, 8.0)), (6000, 1, (0.0, 0.0))]
        self.assertEqual(hodir.bearing_changes(anchors, [6100]), [2000])
        self.assertEqual(hodir.bearing_changes(anchors, []), [2000, 6000])

    def test_he_settles_where_he_stops_after_walking(self):
        standing = [(0, 0.0, 0.0), (250, 0.0, 0.0), (500, 0.0, 0.0), (750, 0.0, 0.0), (1000, 0.0, 0.0)]
        self.assertIsNone(hodir.settle_index(standing))
        walk = [(0, 0.0, 0.0), (250, 2.0, 0.0), (500, 4.0, 0.0), (750, 4.1, 0.0), (1000, 4.1, 0.0),
                (1250, 4.2, 0.0), (1500, 4.2, 0.0), (1750, 4.2, 0.0)]
        self.assertEqual(hodir.settle_index(walk), 3)
        self.assertIsNone(hodir.settle_index(walk[:5]))

    def test_a_walk_belongs_to_the_newest_event_in_order_of_precedence(self):
        self.assertEqual(hodir.walk_cause(3000, [], [], [], True), "pull")
        self.assertEqual(hodir.walk_cause(60000, [57000], [58000], [], True), "after a landing")
        self.assertEqual(hodir.walk_cause(70000, [57000], [68000], [69000], True), "after a hold change")
        self.assertEqual(hodir.walk_cause(70000, [], [], [69000], True), "after a re-aim")
        self.assertEqual(hodir.walk_cause(90000, [], [], [69000], True), "other")
        self.assertEqual(hodir.walk_cause(90000, [], [], [], False), "on a non-tank")

    def test_button_up_at_death_reads_the_buff_not_the_cast(self):
        stand = {"t": 10000, "auras": [[12976, 1, 20000, 7, 0, -1, 0]]}
        self.assertEqual(hodir.button_up_at_death(stand), "last stand")
        lapsed = {"t": 10000, "auras": [[48707, 1, 5000, 7, 0, 7000, 0], [62039, 3, 12000, 7, 0, -1, 0]]}
        self.assertIsNone(hodir.button_up_at_death(lapsed))

    def test_a_shed_leg_onto_a_standing_bot_goes_nowhere(self):
        standing = [(0, 10.0, 10.0, 0)]
        walking = [(0, 10.0, 10.0, 1)]
        self.assertEqual(hodir.own_spot_legs([(100, 10.1, 10.0), (200, 16.0, 10.0)], standing), 1)
        self.assertEqual(hodir.own_spot_legs([(100, 10.1, 10.0)], walking), 0)

    def test_after_landing_counts_moves_outside_every_cast(self):
        self.assertEqual(hodir.after_landing([15000, 19500, 30000], [10000]), 2)

    def test_band_counts_time_at_the_floor_or_more(self):
        changes = [(0, 1), (4000, 2), (8000, 4), (10000, 5), (12000, 1)]
        self.assertEqual(hodir.band_ms(changes, 0, 20000, 4), 4000)
        self.assertEqual(hodir.stacks_before(changes, 9000), 4)

    def test_union_merges_overlaps(self):
        self.assertEqual(hodir.union_ms([(0, 10), (5, 20), (30, 40)], 0, 35), 25)

    def test_a_legal_fire_is_inside_both_the_fire_and_the_band(self):
        boss = (0.0, 0.0)
        self.assertTrue(hodir.in_legal_fire((20.0, 0.0), boss, [(25.0, 0.0)]))
        # The fire he is held on: in it, but too close to him.
        self.assertFalse(hodir.in_legal_fire((8.0, 0.0), boss, [(2.0, 0.0)]))
        self.assertFalse(hodir.in_legal_fire((20.0, 0.0), boss, [(40.0, 0.0)]))

    def test_both_runs_keeps_only_the_overlap_and_merges_it(self):
        fire = [(0, "stand"), (1000, "held noreach"), (5000, "stand")]
        stand = [(0, "fire"), (2000, "none"), (3000, "none"), (6000, "fire")]
        self.assertEqual(hodir.both_runs(fire, stand, 0, 8000, "held noreach", "none"), [(2000, 5000)])

    def test_a_probe_run_stops_at_the_first_stand_down(self):
        self.assertEqual(hodir.run_until_paused(1000, 5000, [500, 3000, 4000], []), 3000)
        self.assertEqual(hodir.run_until_paused(1000, 5000, [], [(4000, 9000)]), 4000)
        # Already carrying a cloud when the run opened: nothing of it counts.
        self.assertEqual(hodir.run_until_paused(1000, 5000, [3000], [(0, 1500)]), 1000)
        self.assertEqual(hodir.run_until_paused(1000, 5000, [500, 6000], [(5000, 6000)]), 5000)

    def test_a_storm_cloud_ends_spent_or_expired(self):
        rows = [(0, 7, 6, False, 30000), (1000, 7, 4, False, 29000), (4000, 7, 1, True, 26000),
                (10000, 8, 6, False, 30000), (40000, 8, 2, True, 0),
                (50000, 9, 6, False, 30000), (52000, 9, 3, False, 28000), (55000, 9, 6, False, 30000)]
        carries = hodir.storm_carries(rows)
        self.assertEqual([(carry["carrier"], carry["start"], carry["spent"]) for carry in carries],
                         [(7, 0, True), (8, 10000, False), (9, 50000, False), (9, 55000, None)])

    def test_storm_power_groups_by_the_pulse_that_gave_it(self):
        self.assertEqual(hodir.pulse_counts(20000, [20998, 21007, 23991, 24002, 24009, 24010, 27005]),
                         [(1, 2), (4, 4), (7, 1)])
        self.assertEqual(hodir.pulse_counts(20000, []), [])

    def test_a_leash_receiver_is_sorted_by_the_pulse_that_reached_it(self):
        self.assertEqual(hodir.receiver_fate(20000, 22010, False), "pulse 1-3")
        self.assertEqual(hodir.receiver_fate(20000, 23990, True), "pulse 4")
        self.assertEqual(hodir.receiver_fate(20000, 26000, False), "pulse 5+")
        self.assertEqual(hodir.receiver_fate(20000, None, True), "other cloud")
        self.assertEqual(hodir.receiver_fate(20000, None, False), "none")

    def test_a_fill_receiver_is_latched_on_that_carrier_by_its_landing(self):
        spans = [("none", 0, 20400), ("7", 20400, 26000), ("none", 26000, 90000)]
        self.assertTrue(hodir.latched_on(spans, 7, 20000))
        self.assertFalse(hodir.latched_on(spans, 8, 20000))
        self.assertFalse(hodir.latched_on(spans, 7, 50000))
        self.assertFalse(hodir.latched_on([("7", 23000, 26000)], 7, 20000))
        self.assertFalse(hodir.latched_on([], 7, 20000))

    def test_clouds_fall_into_the_freeze_cycle_they_landed_in(self):
        cycles = hodir.cycle_clouds([0, 60000, 110000], [(15000, 1), (62000, 2), (75000, 1), (105000, 1), (112000, 2)])
        self.assertEqual(cycles, [[(1, 15.0)], [(2, 2.0), (1, 15.0), (1, 45.0)], [(2, 2.0)]])
        self.assertEqual(hodir.cycle_clouds([0], []), [[]])

    def test_dealt_between_takes_the_cumulative_rise_inside_the_span(self):
        rows = [(0, 0), (1000, 500), (2000, 1500), (3000, 1500), (4000, 4000)]
        self.assertEqual(hodir.dealt_between(rows, 900, 3100), 1000)
        self.assertEqual(hodir.dealt_between(rows, 0, 9000), 4000)
        self.assertEqual(hodir.dealt_between(rows, 1500, 1900), 0)

    def test_buff_state_names_every_buff_held_in_table_order(self):
        spans = {"storm": [(0, 30000)], "fire": [(10000, 20000)], "starlight": []}
        self.assertEqual(hodir.buff_state(15000, spans), "storm+fire")
        self.assertEqual(hodir.buff_state(20000, spans), "storm")
        self.assertEqual(hodir.buff_state(30000, spans), "none")

    def test_rate_table_sums_damage_and_time_per_state(self):
        steps = [("none", 1000, 250), ("storm", 3000, 250), ("none", 1000, 250), ("fire", 5, 0)]
        self.assertEqual(hodir.rate_table(steps), {"none": (4.0, 500), "storm": (12.0, 250)})

    def test_helpers_come_free_when_their_block_was_last_up(self):
        lives = {1: [(-500, 100.0), (8000, 40.0), (9000, 0.0)], 2: [(-500, 100.0), (11000, 5.0)],
                 3: [(-500, 100.0), (15000, 60.0)], 4: [(-500, 100.0), (30000, 90.0)]}
        self.assertEqual(hodir.freed_by_kind(lives, {1: "mage", 2: "mage", 3: "druid"}),
                         {"mage": [8000, 11000], "druid": [15000], "?": [30000]})

    def test_ice_split_keeps_the_opening_ice_apart(self):
        samples = [(250, 250, 1), (500, 250, 1), (750, 250, 9), (60000, 500, 2), (60500, 500, 9)]
        self.assertEqual(hodir.ice_split(samples, {1}, {1, 2}), (500, 500, 500))
        self.assertEqual(hodir.ice_split(samples[2:3], {1}, {1, 2}), (0, 0, None))

    def test_late_ice_splits_by_block_kind_inside_the_window(self):
        windows = {1: [(0, 10000, 7), (10000, 20000, 9)], 2: [(5000, 15000, 8), (15000, 30000, 6)]}
        kinds = {7: "druid", 8: "priest", 9: "druid"}
        late = hodir.late_ice_by_kind(windows, kinds, {7, 8, 9}, 8000, 18000)
        self.assertEqual(late, {"druid": 10000, "priest": 7000})


class LatchAllValues(unittest.TestCase):
    def test_latch_spans_keeps_every_value_in_order(self):
        spans = latch_spans(rich(), "fixture.phase", end=9999)
        self.assertEqual([value for value, _, _ in spans], ["1", "2"])
        self.assertEqual(spans[0][1], -1000)
        self.assertEqual(spans[-1][2], 9999)

    def test_latch_windows_is_the_filtered_form(self):
        self.assertEqual(latch_windows(rich(), "fixture.phase", "1")[0][0], -1000)


class Ranking(unittest.TestCase):
    """What `--split-at` is allowed to call a move."""

    @staticmethod
    def sides(before_rows, after_rows):
        return (Side("before", [{"metrics": m} for m in before_rows]),
                Side("after", [{"metrics": m} for m in after_rows]))

    def find(self, findings, key):
        return next(f for f in findings if f["key"] == key)

    def test_a_change_under_the_printed_precision_is_not_a_move(self):
        before, after = self.sides([{"k": 0.144}, {"k": 0.144}], [{"k": 0.132}, {"k": 0.132}])
        self.assertFalse(self.find(compare(before, after), "k")["moved"])

    def test_a_real_shift_still_is(self):
        before, after = self.sides([{"k": 10.0}, {"k": 11.0}], [{"k": 1.0}, {"k": 2.0}])
        self.assertTrue(self.find(compare(before, after), "k")["moved"])

    def test_a_stream_in_a_minority_of_pulls_is_not_a_finding(self):
        before, after = self.sides([{"k": 5.0}, {}, {}, {}], [{}])
        self.assertEqual([f for f in compare(before, after) if f["key"] == "k"], [])

    def test_a_stream_in_most_pulls_is(self):
        before, after = self.sides([{"k": 5.0}, {"k": 6.0}, {"k": 5.5}], [{}])
        self.assertEqual(self.find(compare(before, after), "k")["only"], "before")

    def test_a_one_sided_zero_is_not_a_finding(self):
        before, after = self.sides([{"k": 0.0}, {"k": 0.0}], [{}])
        self.assertEqual([f for f in compare(before, after) if f["key"] == "k"], [])

    def test_a_value_only_one_of_two_pulls_carries_is_not_a_move(self):
        # Only one of the two pulls reached the phase that writes the key, so its side is one value.
        before, after = self.sides([{"k": 1.0}, {"k": 2.0}, {"k": 1.5}], [{"k": 9.0}, {}])
        self.assertFalse(self.find(compare(before, after), "k")["moved"])

    def test_the_same_shift_in_every_pull_still_is(self):
        before, after = self.sides([{"k": 1.0}, {"k": 2.0}, {"k": 1.5}], [{"k": 9.0}, {"k": 8.0}])
        self.assertTrue(self.find(compare(before, after), "k")["moved"])


class YoggPhases(unittest.TestCase):
    def test_damage_band_splits_guardians_at_the_floor_and_weakened(self):
        guardian = yogg_saron.NPC_IMMORTAL_GUARDIAN
        self.assertEqual(yogg_saron.damage_band(yogg_saron.NPC_YOGG_SARON, None, False), "yogg")
        self.assertEqual(yogg_saron.damage_band(yogg_saron.NPC_CRUSHER_TENTACLE, None, False), "tentacle")
        self.assertEqual(yogg_saron.damage_band(guardian, 30.5, False), "over 30")
        # At the floor it's already under it, and the gaze is the only reason to be there.
        self.assertEqual(yogg_saron.damage_band(guardian, 30.0, False), "10-30")
        self.assertEqual(yogg_saron.damage_band(guardian, 20.0, True), "10-30 gaze")
        self.assertEqual(yogg_saron.damage_band(guardian, 10.0, True), "weakened")
        self.assertEqual(yogg_saron.damage_band(guardian, None, False), "guardian ?")
        self.assertEqual(yogg_saron.damage_band(None, None, False), "other")

    def test_summon_split_counts_idle_pets_by_summon_time(self):
        pets = [(-30000, 31.0), (-29000, 12.5), (503000, 0.0), (486000, 1.9), (420000, 14.6)]
        split = yogg_saron.summon_split(pets)
        self.assertEqual(split["before"], (2, 21.75, 0))
        self.assertEqual(split["during"], (3, 1.9, 2))
        self.assertEqual(yogg_saron.summon_split([])["during"], (0, 0.0, 0))

    def test_fails_under_floor_reads_the_last_mana_before_each_fail(self):
        mana = [(1000, 90.0), (5000, 65.0), (9000, 40.0), (20000, 80.0)]
        self.assertEqual(yogg_saron.fails_under_floor([500, 4000, 5000, 9500, 21000], mana), (5, 2))
        self.assertEqual(yogg_saron.fails_under_floor([], mana), (0, 0))
        self.assertEqual(yogg_saron.fails_under_floor([3000], []), (1, 0))

    def test_before_the_healer_counts_damage_dealers_low_before_any_healer_came(self):
        rooms = {
            1: [("arena", 0, 100000), ("icecrown", 100000, 160000)],
            2: [("arena", 0, 101000), ("icecrown", 101000, 160000)],
            3: [("arena", 0, 112000), ("icecrown", 112000, 160000)],
            4: [("arena", 0, 102000), ("icecrown", 102000, 160000)],
            5: [("arena", 0, 200000), ("chamber", 200000, 260000)],
            6: [("arena", 0, 200500), ("chamber", 200500, 260000)],
        }
        roles = {1: "melee", 2: "melee", 3: "heal", 4: "ranged", 5: "melee", 6: "heal"}
        hp = {1: [(105000, 60.0), (110000, 35.0)], 2: [(105000, 80.0), (115000, 30.0)],
              4: [(108000, 39.0)], 5: [(205000, 20.0)]}
        deaths = [{"g": 1, "t": 111500}, {"g": 5, "t": 206000}]
        self.assertEqual(yogg_saron.before_the_healer(rooms, hp, roles, deaths), (2, 1, 2, 1))
        self.assertEqual(yogg_saron.before_the_healer({}, hp, roles, deaths), (0, 0, 0, 0))

    def test_handover_nova_pair_takes_the_kill_that_ended_sara_and_the_next(self):
        deaths = [100000, 125500, 120000, 131000, 140000]
        self.assertEqual(yogg_saron.handover_nova_pair(deaths, 126000), (125500, 131000))
        self.assertEqual(yogg_saron.handover_nova_pair([124800, 125900, 131000], 126000), (125900, 131000))
        self.assertIsNone(yogg_saron.handover_nova_pair(deaths, 129000))
        self.assertIsNone(yogg_saron.handover_nova_pair(deaths, 139000))
        self.assertIsNone(yogg_saron.handover_nova_pair([], 126000))

    def test_handover_novas_split_saras_own_the_window_and_after_the_ring(self):
        novas = [90000, 125900, 132000, 140000, 150000]
        hits = [125900, 126000, 132100, 132100, 150300, 160000]
        self.assertEqual(yogg_saron.handover_novas(novas, hits, [132600, 140100], 126000, 144000),
                         {"sara": (1, 2, 0), "window": (2, 2, 2), "after": (1, 1, 0)})
        self.assertEqual(yogg_saron.handover_novas([], hits, [132600], 126000, 144000),
                         {"sara": (0, 0, 0), "window": (0, 0, 0), "after": (0, 0, 0)})

    def test_rebirth_seconds_want_a_body_in_reach_and_nothing_on_the_bear(self):
        bear = [[when, 5, 0.0, 0.0, 0.0, 0, 100.0, 0, 0] for when in range(0, 6000, 1000)]
        body = [[when, 7, 20.0, 0.0, 0.0, 0, 0.0, 0, 0] for when in range(0, 6000, 1000)]
        guardian = [[1000, 20, 3.0, 0.0, 0.0, 0, 50.0, 0, 5], [2000, 20, 3.0, 0.0, 0.0, 0, 50.0, 0, 6]]
        crusher = [[3000, 30, 8.0, 0.0, 0.0, 0, 80.0, 0, 6]]
        holders = {20: guardian, 30: crusher}
        self.assertEqual(yogg_saron.rebirth_seconds(bear, {7: body}, {}, set(), 0, 6000), 6)
        self.assertEqual(yogg_saron.rebirth_seconds(bear, {7: body}, holders, {30}, 0, 6000), 3)
        self.assertEqual(yogg_saron.rebirth_seconds(bear, {7: body}, holders, set(), 0, 6000), 5)
        far = [[row[0], 7, 40.0, *row[3:]] for row in body]
        self.assertEqual(yogg_saron.rebirth_seconds(bear, {7: far}, {}, set(), 0, 6000), 0)
        alive = [[*row[:6], 30.0, *row[7:]] for row in body]
        self.assertEqual(yogg_saron.rebirth_seconds(bear, {7: alive}, {}, set(), 0, 6000), 0)

    def test_held_rows_take_a_gap_or_a_lower_neighbour_on_the_stack(self):
        x, y = yogg_saron.BODY
        rows = [(1, x + 2.0, y, 12.0), (2, x + 4.0, y, 25.0), (3, x + 3.0, y, 60.0), (4, x + 15.0, y, 20.0)]
        self.assertEqual(yogg_saron.held_rows(rows, False), {2})
        self.assertEqual(yogg_saron.held_rows(rows, True), {1, 2})
        self.assertEqual(yogg_saron.held_rows([(1, x, y, 12.0)], False), set())
        self.assertEqual(yogg_saron.held_rows([], True), set())

    def test_held_leak_splits_the_loss_by_a_tank_on_it(self):
        samples = [(1, 0, 20.0, True), (1, 500, 18.0, True), (1, 1000, 17.0, False), (1, 1500, 16.5, False),
                   (1, 3000, 10.0, False), (2, 0, 25.0, False), (2, 500, 26.0, False)]
        leak = yogg_saron.held_leak(samples)
        self.assertAlmostEqual(leak[True][0], 3.0 / 1.0)
        self.assertAlmostEqual(leak[True][1], 1.0)
        self.assertAlmostEqual(leak[False][0], 0.5 / 0.5)
        self.assertAlmostEqual(leak[False][1], 0.5)
        self.assertEqual(yogg_saron.held_leak([]), {True: (0.0, 0.0), False: (0.0, 0.0)})

    def test_stepped_to_keeps_bots_whose_move_ends_near_the_spot(self):
        moves = [(1, 1980.0, -25.0), (2, 1973.3, -5.2), (1, 1975.0, -10.0), (3, 1984.0, -21.0)]
        self.assertEqual(yogg_saron.stepped_to(moves, (1980.28, -25.59), 6.5), {1, 3})
        self.assertEqual(yogg_saron.stepped_to([], (1980.28, -25.59), 6.5), set())

    def test_brain_cycles_ends_the_last_wave_at_the_phase_3_line(self):
        waves = [(0, 1), (80000, 2), (160000, 3), (240000, 4)]
        series = [(-1000, 100.0), (61000, 78.0), (100000, 70.0), (141000, 56.0), (215000, 30.1)]
        self.assertEqual(yogg_saron.brain_cycles(waves[:3], 218000, series),
                         [(1, 100.0, 78.0), (2, 78.0, 56.0), (3, 56.0, 30.0)])
        self.assertEqual(yogg_saron.brain_cycles(waves[:2], None, series), [(1, 100.0, 78.0), (2, 78.0, 56.0)])
        self.assertEqual(len(yogg_saron.brain_cycles(waves, 218000, series)), 3)
        self.assertEqual(yogg_saron.brain_cycles([], 218000, series), [])

    def test_brain_cycles_leaves_a_wave_the_samples_stop_in_unread(self):
        waves = [(0, 1), (80000, 2), (160000, 3), (240000, 4)]
        series = [(-1000, 100.0), (61000, 78.0), (100000, 70.0)]
        self.assertEqual(yogg_saron.brain_cycles(waves, 290000, series),
                         [(1, 100.0, 78.0), (2, 78.0, None), (3, None, None), (4, None, 30.0)])

    def test_on_brain_ms_counts_the_brain_in_reach_between_the_door_and_the_end(self):
        x, y, z = 1977.0, -25.4, 236.3
        brain = 9

        def row(when, px=x, target=brain, hp=100.0):
            return [when, 1, px, y, z, 0.0, hp, 0.0, target, 0]

        rows = [row(0), row(500), row(1000, target=8), row(1500), row(2000, px=2010.0), row(2500), row(3000)]
        self.assertEqual(yogg_saron.on_brain_ms(rows, brain, 500, 3000, True), 500 + 500 + 500)
        self.assertEqual(yogg_saron.on_brain_ms(rows, brain, 500, 3000, False), 500 + 500 + 500 + 500)
        self.assertEqual(yogg_saron.on_brain_ms([row(0), row(5000)], brain, 0, 9000, True), 0)
        self.assertEqual(yogg_saron.on_brain_ms([row(0, hp=0.0), row(500)], brain, 0, 9000, True), 0)

    def test_left_up_names_why_a_melee_stayed(self):
        self.assertEqual(yogg_saron.left_up([(True, 80, True), (True, 55, False), (True, 41, False), (True, 12, False),
                                             (False, 100, False), (True, 90, False)]),
                         {"Sanity 50-59": 1, "Sanity 40-49": 1, "Sanity under 40": 1, "dead": 1, "Sanity 60+": 1})
        self.assertEqual(yogg_saron.left_up([]), {})

    def test_flee_trades_count_moves_beside_a_facing_walk(self):
        self.assertEqual(yogg_saron.flee_trades([1000, 9000], [2500]), 1)
        self.assertEqual(yogg_saron.flee_trades([1000], []), 0)

    def test_walked_with_held_needs_a_held_mate_in_reach(self):
        healer = [[0, 1, 0.0, 0.0, 0.0], [500, 1, 3.0, 0.0, 0.0], [1000, 1, 3.0, 0.0, 0.0], [1500, 1, 6.0, 0.0, 0.0]]
        near = [[0, 2, 10.0, 0.0, 0.0]]
        self.assertEqual(yogg_saron.walked_with_held(healer, [([(0, 1000)], near)]), (1000, 500))
        self.assertEqual(yogg_saron.walked_with_held(healer, [([(0, 1500)], [[0, 2, 90.0, 0.0, 0.0]])]), (0, 0))
        self.assertEqual(yogg_saron.walked_with_held(healer, []), (0, 0))

    def test_late_entry_cause_takes_the_first_that_fits(self):
        cause = yogg_saron.late_entry_cause
        self.assertEqual(cause([(0, 3), (20100, 5)], [(15000, "held")], [19000], 20000, 25000), "spot changed")
        self.assertEqual(cause([(0, 3), (20100, 3)], [(15000, "held")], [19000], 20000, 25000), "feared")
        self.assertEqual(cause([(0, 3)], [(15000, "held"), (16000, "clear")], [2000], 20000, 25000), "ray")
        self.assertEqual(cause([(0, 3)], [(5000, "held"), (6000, "clear")], [], 20000, 25000), "walking")
        self.assertEqual(cause([(0, 3)], [(5000, "held")], [], 20000, 25000), "ray")
        self.assertEqual(cause([], [], [], 20000, 25000), "walking")

    def test_burn_crossing_is_the_first_sample_under_the_line(self):
        series = [(0, 30.0), (10000, 12.0), (20000, 11.9), (30000, 8.0)]
        self.assertEqual(yogg_saron.burn_crossing(series), 20000)
        self.assertIsNone(yogg_saron.burn_crossing([(0, 30.0), (10000, 12.31)]))
        self.assertIsNone(yogg_saron.burn_crossing([]))

    def test_burn_lust_is_the_first_cast_from_just_before_the_crossing(self):
        lusts = [(20000, 7, 32182), (148500, 8, 2825), (151000, 7, 32182)]
        self.assertEqual(yogg_saron.burn_lust(lusts, 150000), (148500, 8, 2825))
        self.assertIsNone(yogg_saron.burn_lust(lusts[:1], 150000))
        self.assertIsNone(yogg_saron.burn_lust([], 150000))

    def test_lust_reach_counts_roster_auras_from_the_cast_within_a_second(self):
        auras = [{"t": 1000, "d": 1, "sp": 32182}, {"t": 1000, "d": 1, "sp": 32182},
                 {"t": 1900, "d": 2, "sp": 32182}, {"t": 2500, "d": 3, "sp": 32182},
                 {"t": 1000, "d": 4, "sp": 2825}, {"t": 1000, "d": 5, "sp": 32182},
                 {"t": 1200, "d": 6, "sp": 32182, "r": 1}, {"t": 900, "d": 6, "sp": 32182}]
        self.assertEqual(yogg_saron.lust_reach(auras, 1000, 32182, {1, 2, 3, 4, 6}), 2)
        self.assertEqual(yogg_saron.lust_reach([], 1000, 32182, {1}), 0)

    def test_fall_rate_reads_the_samples_at_or_before_each_end(self):
        series = [(0, 20.0), (10000, 18.0), (20000, 15.0), (40000, 11.0)]
        self.assertAlmostEqual(yogg_saron.fall_rate(series, 10000, 40000), 7.0 / 30.0)
        self.assertAlmostEqual(yogg_saron.fall_rate(series, 5000, 25000), 5.0 / 20.0)
        self.assertIsNone(yogg_saron.fall_rate(series, 12000, 15000))
        self.assertIsNone(yogg_saron.fall_rate(series, -1000, 40000))
        self.assertIsNone(yogg_saron.fall_rate([], 0, 1000))

    def test_link_ticks_below_counts_one_tick_a_raider_under_the_platform(self):
        below_z = yogg_saron.BRAIN_LEVEL_Z - 60.0
        ticks = [(1000, 1, below_z), (1100, 1, below_z), (1000, 2, below_z), (2000, 1, below_z),
                 (3000, 1, yogg_saron.BRAIN_LEVEL_Z + 25.0), (4000, 2, None)]
        self.assertEqual(yogg_saron.link_ticks_below(ticks), {1: 2, 2: 1})
        self.assertEqual(yogg_saron.link_ticks_below([]), {})

    def test_dot_uptime_counts_overlaps_once_and_clips_to_the_window(self):
        casts = [(0, 18000), (10000, 18000), (40000, 15000), (95000, 18000)]
        self.assertEqual(yogg_saron.dot_uptime(casts, 5000, 100000), 23000 + 15000 + 5000)
        self.assertEqual(yogg_saron.dot_uptime([], 0, 1000), 0)

    def test_room_entry_is_the_first_live_sample_inside_after_the_pull(self):
        x, y = yogg_saron.BODY
        door = x - 84.0
        samples = {
            1: [(-5000, x, y, 100.0), (2000, door, y, 100.0), (9000, x - 21.5, y, 100.0)],
            2: [(1000, door, y, 100.0), (60000, door, y, 100.0)],
            3: [(1000, door, y, 100.0), (8000, x - 2.0, y, 0.0)],
            4: [(1000, door, y, 100.0), (90000, x - 21.5, y, 100.0)],
        }
        self.assertEqual(yogg_saron.room_entries(samples, 80000), {1: 9000, 2: None, 3: None, 4: None})

    def test_ladder_stacks_counts_a_row_put_up_over_a_running_one_before_the_cutoff(self):
        spans = {
            7: [(1000, 6000, "anti-magic shell"), (1200, 11200, "vampiric blood"), (20000, 32000, "barkskin")],
            8: [(1000, 13000, "barkskin"), (13000, 23000, "frenzied regeneration")],
            9: [(1000, 13000, "barkskin"), (12000, 22000, "frenzied regeneration")],
        }
        self.assertEqual(yogg_saron.ladder_stacks(spans, 15000),
                         [(1200, 7, "anti-magic shell", "vampiric blood"),
                          (12000, 9, "barkskin", "frenzied regeneration")])
        self.assertEqual(yogg_saron.ladder_stacks(spans, 1100), [])

    def test_gap_leak_rates_loss_over_close_falling_samples_per_window_and_guardian(self):
        samples = [
            (1000, 7, 1200, 20.0, True), (1000, 7, 1500, 19.0, True), (1000, 7, 1700, 18.0, False),
            (1000, 7, 3000, 10.0, False),
            (1000, 8, 1300, 25.0, False), (1000, 8, 1600, 26.0, False),
            (9000, 7, 9100, 5.0, True), (9000, 7, 9600, 4.0, True),
        ]
        windows, rate, seconds, share = yogg_saron.gap_leak(samples)
        self.assertEqual(windows, 2)
        self.assertAlmostEqual(seconds, 1.0)
        self.assertAlmostEqual(rate, 3.0)
        self.assertAlmostEqual(share, 4 / 8)
        self.assertEqual(yogg_saron.gap_leak([]), (0, 0.0, 0.0, 0.0))

    def test_stack_turns_counts_a_guardian_leaving_a_tank_for_a_non_tank_on_the_stack(self):
        tanks = {1, 2}
        rows = [
            (100, 7, 1, 3.0), (200, 7, 0, 3.0), (300, 7, 9, 4.0), (400, 7, 9, 4.0), (500, 7, 2, 3.0),
            (100, 8, 1, 3.0), (200, 8, 2, 3.0), (300, 8, 9, 14.0),
            (100, 6, 9, 3.0), (200, 6, 9, 3.0),
        ]
        rows.sort()
        self.assertEqual(yogg_saron.stack_turns(rows, tanks, 10.0), [(300, 7, 9)])
        self.assertEqual(yogg_saron.stack_turns([], tanks, 10.0), [])

    def test_actions_in_windows_counts_only_inside_an_open_window(self):
        acts = [(1000, "maul"), (1500, "maul"), (2500, "consecration"), (7000, "whirlwind"), (9000, "maul")]
        ran = yogg_saron.actions_in_windows(acts, [(1000, 3000), (8000, 9000)])
        self.assertEqual(ran, collections.Counter({"maul": 2, "consecration": 1}))

    def test_spent_clicks_keeps_each_bots_first_click_that_teleported_nobody(self):
        clicks = [(100, 1), (300, 2), (500, 2), (900, 3), (1200, 3), (400, 4)]
        entries = [(110, 1), (4800, 2), (1210, 3)]
        self.assertEqual(yogg_saron.spent_clicks(clicks, entries), {2: (300, 4800), 3: (900, 1210), 4: (400, None)})
        self.assertEqual(yogg_saron.spent_clicks([], entries), {})

    def test_walks_while_holding_counts_a_node_only_under_a_holding_intent(self):
        intents = [(1000, "waiting"), (5000, "spreading"), (7000, "holding"), (9000, "late")]
        moves = [(2000, "yogg-saron body detour action"), (5500, "reach melee"),
                 (6000, "yogg-saron body detour action"), (7000, "yogg-saron body detour action"),
                 (8000, "yogg-saron body detour action"), (9500, "yogg-saron body detour action")]
        self.assertEqual(yogg_saron.walks_while_holding(intents, moves, "yogg-saron body detour action"), 2)
        self.assertEqual(yogg_saron.walks_while_holding([], moves, "yogg-saron body detour action"), 0)

    def test_left_held_spot_names_the_walks_that_took_a_holder_off_before_the_open(self):
        moves = [(4000, "yogg-saron move to enter portal action"), (6100, "yogg-saron body detour action"),
                 (9000, "reach melee")]
        held_then_left = [(1000, "spreading"), (6000, "holding"), (6300, "spreading"), (10500, "late")]
        self.assertEqual(yogg_saron.left_held_spot(held_then_left, moves, 10000),
                         ["yogg-saron body detour action"])
        self.assertIsNone(yogg_saron.left_held_spot([(1000, "spreading"), (6000, "holding")], moves, 10000))
        self.assertIsNone(yogg_saron.left_held_spot([(1000, "spreading"), (10500, "late")], moves, 10000))
        self.assertEqual(yogg_saron.left_held_spot([(6000, "holding"), (6300, "spreading")], [], 10000), [])
        self.assertEqual(yogg_saron.left_held_spot([(6100, "holding"), (6100, "spreading")], moves, 10000),
                         ["yogg-saron body detour action"])

    def test_rebuild_losses_keeps_only_a_near_bot_sent_farther(self):
        changes = [(1, (0.0, 0.0), (12.0, 0.0), (3.0, 0.0)), (2, (0.0, 0.0), (12.0, 0.0), (9.0, 0.0)),
                   (3, (0.0, 0.0), (12.0, 0.0), (-9.0, 0.0))]
        self.assertEqual(yogg_saron.rebuild_losses(changes), [(1, 3.0, 9.0)])
        self.assertEqual(yogg_saron.rebuild_losses([]), [])

    def test_room_team_roles_flags_a_wave_without_a_healer(self):
        self.assertEqual(yogg_saron.room_team_roles({1: "melee", 2: "melee", 3: "heal", 4: "ranged"}),
                         "heal 1 melee 2 ranged 1")
        self.assertEqual(yogg_saron.room_team_roles({1: "melee", 2: "melee"}), "melee 2, NO HEALER")

    def test_station_catches_counts_deaths_inside_the_reach_of_the_ranged_spot(self):
        x, y = yogg_saron.RANGED_SPOT
        deaths = [(x + 12.1, y), (x + 14.9, y + 1.0), (x + 15.2, y), (x + 21.5, y), (x + 10.0, y + 20.0)]
        self.assertEqual(yogg_saron.station_catches(deaths, yogg_saron.RANGED_SPOT, 15.0), 2)
        self.assertEqual(yogg_saron.station_catches([], yogg_saron.RANGED_SPOT, 15.0), 0)

    def test_inside_dodge_hits_counts_novas_on_a_bot_its_dodge_left_inside_the_band(self):
        moves = [(1000, 1, True, 12.8), (1000, 2, True, 23.0), (1000, 3, True, 14.0), (2000, 3, False, 21.5),
                 (1000, 4, False, 15.0)]
        hits = [(1500, 1, 13.0, True), (1500, 2, 22.8, False), (2500, 3, 18.0, False), (1500, 4, 15.0, False),
                (3000, 1, 21.0, False)]
        self.assertEqual(yogg_saron.inside_dodge_hits(moves, hits, 20.5), (2, 1, 1))
        self.assertEqual(yogg_saron.inside_dodge_hits([], hits, 20.5), (0, 0, 0))

    def test_roar_verdict_needs_a_press_and_no_silence(self):
        self.assertEqual(yogg_saron.roar_verdict(False, 0), "uncovered")
        self.assertEqual(yogg_saron.roar_verdict(True, 0), "covered")
        self.assertEqual(yogg_saron.roar_verdict(True, 3), "partial")

    def test_brain_hold_window_runs_from_the_first_hold_to_the_first_finish_after_it(self):
        rows = [(1000, "open"), (2000, "dots"), (3000, "hold"), (4000, "clear"), (5000, "finish")]
        self.assertEqual(yogg_saron.brain_hold_window(rows), (2000, 4000, "clear"))
        self.assertEqual(yogg_saron.brain_hold_window([(1000, "hold")]), (1000, None, "never"))
        self.assertIsNone(yogg_saron.brain_hold_window([(1000, "open"), (2000, "finish")]))

    def test_station_arrival_is_the_first_live_platform_row_inside_the_radius(self):
        spot = (2018.8, -18.9, 327.1)
        rows = [[900, 1, 2018.8, -18.9, 327.0, 0, 100.0],  # before the phase
                [1000, 1, 1940.0, -30.0, 240.0, 0, 100.0],  # brain level
                [2000, 1, 2018.0, -18.0, 260.0, 0, 100.0],  # under the spot, a floor down
                [3000, 1, 2000.0, -18.9, 327.0, 0, 100.0],
                [4000, 1, 2010.0, -18.9, 327.0, 0, 100.0]]
        self.assertEqual(yogg_saron.station_arrival(rows, [spot], 1000), 3000)
        self.assertEqual(yogg_saron.station_arrival(rows, [(1998.5, -22.9, 324.9), spot], 1000), 2000)
        dead = [[3000, 1, 2018.0, -18.0, 327.0, 0, 0.0]]
        self.assertIsNone(yogg_saron.station_arrival(dead, [spot], 1000))

    def test_melee_reach_share_counts_positions_within_a_swing_of_the_brain(self):
        # The melee spot (29.0 yd 3D), where reach melee stops (29.3), and 12.3 yd west at 30.15, out of a swing.
        points = [(1977.0, -25.43, 236.30), (1972.92, -25.41, 236.9), (1969.0, -25.4, 237.474)]
        self.assertEqual(yogg_saron.melee_reach_share(points), (2, 3))
        self.assertEqual(yogg_saron.melee_reach_share([]), (0, 0))

    def test_spot_reach_trades_counts_reach_melee_right_after_the_spot_walk(self):
        spot, reach = "yogg-saron brain spot action", "reach melee"
        moves = [(1000, spot), (1500, reach), (2000, spot), (4000, reach), (5000, reach), (6000, spot), (6400, reach)]
        self.assertEqual(yogg_saron.spot_reach_trades(moves), 2)
        self.assertEqual(yogg_saron.spot_reach_trades([(1000, reach), (1200, spot)]), 0)

    def test_stacked_heals_counts_each_marked_neighbour_inside_the_radius(self):
        # One beacon's three marks, two of them 8 yd apart and the third 25 yd off the first.
        self.assertEqual(yogg_saron.stacked_heals([(0.0, 0.0), (8.0, 0.0), (25.0, 0.0)]), [2, 3, 2])
        self.assertEqual(yogg_saron.stacked_heals([(0.0, 0.0), (21.0, 0.0), (42.0, 0.0)]), [1, 1, 1])
        self.assertEqual(yogg_saron.stacked_heals([]), [])

    def test_flip_cause_reads_dots_area_and_heal_threat(self):
        self.assertEqual(yogg_saron.flip_cause("ranged", {"Corruption", "Immolate"}), "dot")
        self.assertEqual(yogg_saron.flip_cause("ranged", {"Corruption", "Blizzard"}), "aoe")
        self.assertEqual(yogg_saron.flip_cause("melee", {"Mortal Strike"}), "direct")
        self.assertEqual(yogg_saron.flip_cause("heal", set()), "heal threat")
        self.assertEqual(yogg_saron.flip_cause("ranged", set()), "none")

    def test_phase3_taunt_aim_splits_tentacles_own_another_tank_and_loose(self):
        tanks = {1, 2}
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "tentacle", None, tanks), "tentacle")
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "guardian", 1, tanks), "own")
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "guardian", 2, tanks), "another tank")
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "guardian", 7, tanks), "loose")
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "guardian", None, tanks), "loose")
        self.assertEqual(yogg_saron.phase3_taunt_aim(1, "yogg", None, tanks), "other")

    def test_area_worth_counts_yogg_by_his_reach_and_only_held_guardians_over_the_floor(self):
        guardian = yogg_saron.NPC_IMMORTAL_GUARDIAN
        # A full Guardian joining three low ones by the pile, Yogg 18.5 yd off: two worth hitting.
        units = [(yogg_saron.NPC_YOGG_SARON, 18.5, 0.0, 25.0, False), (guardian, 0.0, 0.0, 100.0, True),
                 (guardian, 2.0, 0.0, 25.0, True), (guardian, 0.0, 2.0, 12.0, True), (guardian, 3.0, 3.0, 30.0, True)]
        self.assertEqual(yogg_saron.area_worth((0.0, 0.0), units), (2, False))
        held = units + [(guardian, 4.0, 0.0, 80.0, True), (yogg_saron.NPC_CRUSHER_TENTACLE, 15.0, 0.0, 40.0, False)]
        self.assertEqual(yogg_saron.area_worth((0.0, 0.0), held), (4, False))
        loose = units + [(guardian, 1.0, 1.0, 100.0, False), (guardian, 30.0, 0.0, 100.0, False)]
        self.assertEqual(yogg_saron.area_worth((0.0, 0.0), loose), (2, True))
        # Yogg's middle 40 yd off is past his 20 yd reach plus the 8 yd area.
        self.assertEqual(yogg_saron.area_worth((0.0, 0.0), [(yogg_saron.NPC_YOGG_SARON, 40.0, 0.0, 25.0, False)]),
                         (0, False))

    def test_taunt_outcome_reads_the_victim_after_the_check_unless_channelling(self):
        # Rows are [t, ..., victim at index 8]; the dragger is 5, the tank 9.
        rows = [[1000] + [0] * 7 + [9], [2600] + [0] * 7 + [5], [6000] + [0] * 7 + [9]]
        self.assertEqual(yogg_saron.taunt_outcome(rows, 1000, 5), "took")
        self.assertEqual(yogg_saron.taunt_outcome(rows, 1000, 7), "didn't take")
        # A channel already running as the taunt landed hides the victim switch, one begun after doesn't,
        # and a stale row says nothing.
        self.assertEqual(yogg_saron.taunt_outcome(rows, 1000, 7, [(1500, 7000)]), "channelling")
        self.assertEqual(yogg_saron.taunt_outcome(rows, 1000, 7, [(2100, 7000)]), "didn't take")
        self.assertEqual(yogg_saron.taunt_outcome(rows, 3000, 5), "-")
        self.assertEqual(yogg_saron.taunt_outcome(rows, 9000, 5), "-")

    def test_missed_verdicts_tell_a_taunt_that_took_at_a_channel_end_from_a_real_miss(self):
        taunts = [(1000, 5, 56222, 70), (20000, 6, 6795, 71), (40000, 5, 56222, 72)]
        swings = [(3200, 70, 5), (21600, 71, 9), (43000, 72, 5)]
        channels = [(500, 70, 2500), (19000, 71, 5000)]
        missed = [(3000, 5), (21500, 6), (41500, 5), (60000, 8)]
        self.assertEqual(yogg_saron.missed_verdicts(missed, taunts, swings, channels), (4, 1, 1))
        self.assertEqual(yogg_saron.missed_verdicts([(3000, 5)], taunts, swings, channels, look_ms=100), (1, 0, 1))
        self.assertEqual(yogg_saron.missed_verdicts([], taunts, swings, channels), (0, 0, 0))

    def test_dragger_deaths_count_draggers_dead_before_their_heal_and_covered_hunters(self):
        taunts = [(1000, 5, "taunt"), (5000, 6, "shot"), (5200, 7, "shot"), (50000, 8, "taunt"), (90000, 5, "taunt")]
        heals = [10000, 55000]
        died_at = {5: [4000], 6: [8000], 7: [10200], 8: [70000]}
        pressed = {7: [7500]}
        self.assertEqual(yogg_saron.dragger_deaths(taunts, heals, died_at, pressed), (4, 3, 2, 2, 1, 0, 0))
        self.assertEqual(yogg_saron.dragger_deaths(taunts, heals, {}, {}), (4, 0, 2, 0, 0, 0, 0))
        self.assertEqual(yogg_saron.dragger_deaths([], heals, died_at, pressed), (0, 0, 0, 0, 0, 0, 0))
        self.assertEqual(yogg_saron.dragger_deaths(taunts, heals, died_at, {6: [-80000], 7: [-90000, 7500]}),
                         (4, 3, 2, 2, 1, 1, 0))
        struck_at = {6: [6000], 7: [8000]}
        self.assertEqual(yogg_saron.dragger_deaths(taunts, heals, died_at, pressed, struck_at), (4, 3, 2, 2, 1, 0, 0))
        self.assertEqual(yogg_saron.dragger_deaths(taunts, heals, died_at, pressed, {7: [6000]}), (4, 3, 2, 2, 1, 0, 1))

    def test_drag_cover_deaths_bin_claims_by_button_and_mark_health(self):
        covers = [(1000, 5, "covered 88"), (1100, 6, "bare 65"), (1200, 7, "bare 12"), (50000, 5, "tank 40"),
                  (90000, 8, "covered 70"), (1300, 9, "bare ?")]
        heals = [11500, 61000]
        died_at = {6: [7000], 7: [20000], 5: [61200]}
        self.assertEqual(yogg_saron.drag_cover_deaths(covers, heals, died_at),
                         {("covered", "70+"): (1, 0), ("bare", "40-70"): (1, 1), ("bare", "under 40"): (1, 0),
                          ("tank", "40-70"): (1, 1)})
        self.assertEqual(yogg_saron.drag_cover_deaths(covers, [], died_at), {})
        self.assertEqual(yogg_saron.drag_cover_deaths([], heals, died_at), {})
        self.assertEqual(yogg_saron.mark_band(39.9), "under 40")
        self.assertEqual(yogg_saron.mark_band(69), "40-70")
        self.assertEqual(yogg_saron.mark_band(70), "70+")

    def test_hunters_passed_lists_free_ready_hunters_at_each_bare_paladin_or_dk_claim(self):
        covers = [(100000, 5, "bare 65"), (100000, 6, "covered 80"), (100100, 7, "bare 20"), (100100, 8, "bare 50"),
                  (100200, 9, "bare ?"), (145000, 5, "bare 30")]
        classes = {5: 2, 6: 2, 7: 6, 8: 3, 9: 2, 20: 3, 21: 3}
        presses = {20: [5000], 21: [50000]}
        busy = {100100: {20}}
        self.assertEqual(yogg_saron.hunters_passed(covers, classes, {20, 21}, presses, busy),
                         [(100000, 5, 65, [20]), (100100, 7, 20, []), (145000, 5, 30, [20, 21])])
        self.assertEqual(yogg_saron.hunters_passed(covers, classes, set(), presses, busy),
                         [(100000, 5, 65, []), (100100, 7, 20, []), (145000, 5, 30, [])])
        self.assertEqual(yogg_saron.hunters_passed([], classes, {20, 21}, presses, busy), [])

    def test_ghoul_hold_counts_live_guardians_on_the_ghouls_until_the_last(self):
        def row(t, hp, victim):
            return [t, 0, 0, 0, 0, 0, hp, 0, victim]
        victims = {
            1: [row(1000, 80, 50), row(4000, 30, 9)],
            2: [row(1500, 60, 51), row(2500, 60, 51), row(3500, 0, 51)],
            3: [row(1000, 100, 9)],
        }
        self.assertEqual(yogg_saron.ghoul_hold(victims, {50, 51}, 1000, 6000), (2, 3000))
        self.assertEqual(yogg_saron.ghoul_hold(victims, {52}, 1000, 6000), (0, None))

    def test_mark_drains_clips_channels_to_the_mark(self):
        channels = [(500, 7, 5000), (4000, 7, 1200), (2000, 8, 5000), (12000, 7, 5000)]
        seconds, count, cut = yogg_saron.mark_drains(channels, 7, 1000, 10000)
        self.assertAlmostEqual(seconds, 5.7)
        self.assertEqual((count, cut), (2, 1))
        self.assertEqual(yogg_saron.mark_drains([], 7, 1000, 10000), (0.0, 0, 0))

    def test_stage_gaps_reads_the_nearer_of_the_lane_spots(self):
        north = yogg_saron.BEACON_STAGE_SPOTS[0]
        hunter_south = yogg_saron.BEACON_DRAG_SPOTS[1]
        gaps = yogg_saron.stage_gaps([("Justice", (north[0] + 3.0, north[1])), ("Trueshot", hunter_south),
                                      ("Gone", None)])
        self.assertEqual(gaps, ["Justice north 3.0 yd", "Trueshot south 0.0 yd", "Gone northeast -"])
        self.assertEqual(yogg_saron.stage_gaps([]), [])

    def test_stage_gaze_split_counts_a_gaze_overlapping_the_staging_window_only(self):
        stagers = [(10000, 15000, 12.0), (10000, 15000, 1.0), (30000, 35000, 8.0), (50000, 55000, 0.5)]
        gazes = [7000, 54000, 80000]
        self.assertEqual(yogg_saron.stage_gaze_split(stagers, gazes), (1, 3, 1, 1))
        self.assertEqual(yogg_saron.stage_gaze_split(stagers, []), (0, 0, 2, 4))
        self.assertEqual(yogg_saron.stage_gaze_split([], gazes), (0, 0, 0, 0))

    def test_walks_after_taunt_tells_the_lane_walk_from_another_nodes(self):
        node = yogg_saron.BEACON_DRAG_NODE
        taunts = [(1000, 1), (1000, 2), (1000, 3), (20000, 1)]
        moves = {1: [(900, node), (1250, node), (27000, node)], 2: [(1200, "station"), (4100, node)]}
        self.assertEqual(yogg_saron.walks_after_taunt(taunts, moves), (2, 1, [250, 3100]))
        self.assertEqual(yogg_saron.walks_after_taunt([], moves), (0, 0, []))

    def test_shot_bands_split_hunter_shots_by_the_pile_and_count_failed_heals(self):
        shots = [(9.0, 4), (17.9, 2), (18.0, 3), (26.0, 0), (None, 0)]
        self.assertEqual(yogg_saron.shot_bands(shots),
                         {"under 18 yd": (2, 1), "18-26": (1, 1), "26+": (2, 0)})
        self.assertEqual(yogg_saron.shot_bands([]), {"under 18 yd": (0, 0), "18-26": (0, 0), "26+": (0, 0)})

    def test_save_cover_counts_covered_steps_and_the_longest_bare_stretch(self):
        wanted = list(range(0, 2000, 250)) + list(range(5000, 6000, 250))
        covers = [(0, 1000, "Shield Wall"), (5500, 9000, "Hand of Sacrifice")]
        self.assertEqual(yogg_saron.save_cover(wanted, covers, 250), (3.0, 1.5, 1.0))
        self.assertEqual(yogg_saron.save_cover([], covers, 250), (0.0, 0.0, 0.0))

    def test_danger_turns_want_both_the_weight_and_two_full_guardians(self):
        samples = [(0, 450, 1), (250, 449, 2), (500, 450, 2), (750, 600, 3), (3750, 450, 2), (7000, 450, 2)]
        self.assertEqual(yogg_saron.danger_turns(samples), [(500, 3750), (7000, 7000)])
        self.assertEqual(yogg_saron.danger_turns([]), [])

    def test_cooling_saves_are_the_presses_a_cooldown_still_covers(self):
        presses = {1: [(1000, 871)], 2: [(1000, 498), (200000, 498)], 3: [(1000, 33206)]}
        cooldowns = {871: 300000, 498: 180000, 33206: 180000}
        self.assertEqual(yogg_saron.cooling_saves(presses, cooldowns, 210000), [(1, 871), (2, 498)])
        self.assertEqual(yogg_saron.cooling_saves(presses, cooldowns, 1000), [])

    def test_burn_melee_split_takes_a_gaze_before_a_heal(self):
        steps = [(0, "yogg", 10), (5000, "guardian", 20), (5250, "guardian", 30), (9000, "yogg", 40),
                 (26000, "none", 0)]
        self.assertEqual(yogg_saron.burn_melee_split(steps, [5000], [(8000, 12000)]),
                         {"rest": {"yogg": (1, 10), "none": (1, 0)}, "heal": {"guardian": (2, 50)},
                          "gaze": {"yogg": (1, 40)}})
        self.assertEqual(yogg_saron.burn_melee_split([], [], []), {})

    def test_save_reason_names_why_a_save_went_out(self):
        self.assertEqual(yogg_saron.save_reason(80.0, True, False, ""), "tank")
        self.assertEqual(yogg_saron.save_reason(80.0, True, True, ""), "tank after a heal")
        self.assertEqual(yogg_saron.save_reason(24.9, True, True, ""), "tank under 25%")
        self.assertEqual(yogg_saron.save_reason(24.9, True, True, "", True), "tank under 25%")
        self.assertEqual(yogg_saron.save_reason(80.0, True, True, "", True), "tank in danger")
        self.assertEqual(yogg_saron.save_reason(24.9, False, False, ""), "non-tank")
        self.assertEqual(yogg_saron.save_reason(None, True, False, "dragger after its heal"), "dragger after its heal")

    def test_drag_stage_splits_a_drag_at_its_release(self):
        own = [(1000, "claim"), (1100, "taunt"), (11000, "release"), (50000, "claim"), (52000, "missed"),
               (90000, "claim")]
        self.assertEqual(yogg_saron.drag_stage(own, 900), "")
        self.assertEqual(yogg_saron.drag_stage(own, 10900), "dragger before its heal")
        self.assertEqual(yogg_saron.drag_stage(own, 11000 + yogg_saron.BEACON_RETURN_MS), "dragger after its heal")
        self.assertEqual(yogg_saron.drag_stage(own, 11001 + yogg_saron.BEACON_RETURN_MS), "")
        self.assertEqual(yogg_saron.drag_stage(own, 51000), "dragger before its heal")
        self.assertEqual(yogg_saron.drag_stage(own, 52000), "")
        self.assertEqual(yogg_saron.drag_stage(own, 90001 + yogg_saron.DRAG_CLAIM_CAP_MS), "")
        held = [(1000, "claim"), (11000, "release"), (12000, "wait"), (50000, "claim")]
        self.assertEqual(yogg_saron.drag_stage(held, 28000), "dragger after its heal")
        self.assertEqual(yogg_saron.drag_stage(held, 28001), "")

    def test_dragger_saves_counts_the_claims_a_heal_followed(self):
        covers = [(1000, 1, "bare 80"), (1000, 2, "covered 70"), (50000, 1, "covered 30")]
        died_at = {1: [10000], 2: [12000]}
        saves = [(5000, 1), (5000, 3)]
        self.assertEqual(yogg_saron.dragger_saves(covers, [11000], saves, died_at), (2, 1, 1, 1))
        self.assertEqual(yogg_saron.dragger_saves(covers, [], saves, died_at), (0, 0, 0, 0))

    def test_stacked_saves_counts_a_save_on_top_of_a_running_one(self):
        covers = {1: [(1000, 9000, "Pain Suppression"), (4000, 14000, "Guardian Spirit")]}
        self.assertEqual(yogg_saron.stacked_saves([(1000, 1), (4000, 1), (20000, 1), (4000, 2)], covers), 1)

    def test_ready_saves_reads_each_spell_off_its_last_press(self):
        presses = [(10000, 498), (400000, 6940)]
        self.assertEqual(yogg_saron.ready_saves(presses, {498: 180000, 6940: 120000}, 450000), [498])
        self.assertEqual(yogg_saron.ready_saves(presses, {498: 180000, 6940: 120000}, 520000), [498, 6940])
        self.assertEqual(yogg_saron.ready_saves([], {498: 180000}, 0), [498])

    def test_heal_cut_seconds_holds_each_sample_until_the_next(self):
        samples = [(0, "hot 0/3 drain 0/1"), (2000, "hot 1/3 drain 1/2"), (5000, "hot 0/0 drain 0/0")]
        # 1-2 s of the first, 3 s of the second, the last one adds nothing.
        self.assertEqual(yogg_saron.heal_cut_seconds(samples, 1000, 8000), (3.0, 12.0, 3.0, 7.0))
        self.assertEqual(yogg_saron.heal_cut_seconds([], 0, 8000), (0.0, 0.0, 0.0, 0.0))
        self.assertEqual(yogg_saron.heal_cut_seconds([(0, "garbled")], 0, 8000), (0.0, 0.0, 0.0, 0.0))

    def test_heal_cut_line_skips_what_never_healed(self):
        self.assertEqual(yogg_saron.heal_cut_line((3.0, 12.0, 3.0, 7.0)),
                         "beacon heal 25% of 12 Guardian-s, Drain Life 43% of 7 Guardian-s")
        self.assertEqual(yogg_saron.heal_cut_line((0.0, 0.0, 1.0, 4.0)), "Drain Life 25% of 4 Guardian-s")
        self.assertEqual(yogg_saron.heal_cut_line((0.0, 0.0, 0.0, 0.0)), "nothing healing")

    def test_beacon_heal_rises_counts_heals_a_tentacle_climbed_after(self):
        # 1791489397's leftover Corruptor: 25% to 93% after the first heal, then two more back to full.
        series = [(0, 25.0), (9000, 93.0), (30000, 55.0), (40000, 100.0), (70000, 83.0), (75000, 99.7),
                  (100000, 60.0)]
        self.assertEqual(yogg_saron.beacon_heal_rises(series, [500, 31000, 71000]), 3)
        # Falling the whole time is not a heal, and a heal before the first sample has nothing to compare.
        self.assertEqual(yogg_saron.beacon_heal_rises([(0, 80.0), (10000, 60.0)], [500, -5000]), 0)

    def test_weighted_counts_split_pet_seconds_at_the_first_mark(self):
        stamps = [0, 250, 500, 3500, 3750]
        counts = [2, 2, 1, 3, 9]
        before, after = yogg_saron.weighted_counts(stamps, counts, 500)
        self.assertAlmostEqual(before, 1.0)
        self.assertAlmostEqual(after, 1.0 + 0.75)
        self.assertEqual(yogg_saron.weighted_counts([], [], 0), (0.0, 0.0))

    def test_pet_target_kind_names_yogg_guardians_and_leftovers(self):
        self.assertEqual(yogg_saron.pet_target_kind(None), "none")
        self.assertEqual(yogg_saron.pet_target_kind(yogg_saron.NPC_YOGG_SARON), "Yogg")
        self.assertEqual(yogg_saron.pet_target_kind(yogg_saron.NPC_MARKED_IMMORTAL_GUARDIAN), "Guardian")
        self.assertEqual(yogg_saron.pet_target_kind(yogg_saron.NPC_CORRUPTOR_TENTACLE), "Corruptor")
        self.assertEqual(yogg_saron.pet_target_kind(1), "other")

    def test_phase3_leftovers_keep_one_first_seen_after_the_open(self):
        rows = {1: [[0, 1, 0.0, 0.0, 0.0, 0, 80.0], [9000, 1, 0.0, 0.0, 0.0, 0, 60.0]],
                2: [[6000, 2, 0.0, 0.0, 0.0, 0, 100.0], [9000, 2, 0.0, 0.0, 0.0, 0, 99.0]],
                3: [[0, 3, 0.0, 0.0, 0.0, 0, 0.0], [9000, 3, 0.0, 0.0, 0.0, 0, 0.0]],
                4: [[0, 4, 0.0, 0.0, 0.0, 0, 50.0]]}
        left = {guid: (at[6], last[6], late) for guid, at, last, late in yogg_saron.phase3_leftovers(rows, 5000)}
        self.assertEqual(left, {1: (80.0, 60.0, False), 2: (100.0, 99.0, True)})

    def test_charges_onto_take_the_bots_target_from_the_act_on(self):
        crusher, guardian = 900, 901
        targets = {1: [[1000, 1, 0.0, 0.0, 0.0, 0, 100.0, 0, guardian], [1200, 1, 0.0, 0.0, 0.0, 0, 100.0, 0, crusher],
                       [1400, 1, 0.0, 0.0, 0.0, 0, 100.0, 0, crusher]],
                   2: [[1000, 2, 0.0, 0.0, 0.0, 0, 100.0, 0, crusher], [1200, 2, 0.0, 0.0, 0.0, 0, 100.0, 0, 0]]}
        acts = [(1100, 1, "OK"), (900, 1, "OK"), (1500, 1, "IMPOSSIBLE"), (1000, 2, "IMPOSSIBLE"), (1100, 2, "OK"),
                (1100, 3, "OK")]
        self.assertEqual(yogg_saron.charges_onto(acts, targets, crusher),
                         [(1100, 1, "OK"), (1500, 1, "IMPOSSIBLE"), (1000, 2, "IMPOSSIBLE")])

    def test_pet_skips_far_only_a_corruptor_over_half_out_of_the_stations_reach(self):
        spot = yogg_saron.PHASE_3_RANGED_SPOT[:2]
        far = (spot[0] - 72.0, spot[1])
        near = (spot[0] - 40.0, spot[1])
        self.assertTrue(yogg_saron.pet_skips_far(yogg_saron.NPC_CORRUPTOR_TENTACLE, 100.0, far))
        self.assertFalse(yogg_saron.pet_skips_far(yogg_saron.NPC_CORRUPTOR_TENTACLE, 48.5, far))
        self.assertFalse(yogg_saron.pet_skips_far(yogg_saron.NPC_CORRUPTOR_TENTACLE, 100.0, near))
        self.assertFalse(yogg_saron.pet_skips_far(yogg_saron.NPC_CONSTRICTOR_TENTACLE, 100.0, far))
        self.assertFalse(yogg_saron.pet_skips_far(yogg_saron.NPC_CORRUPTOR_TENTACLE, 100.0, far, thorim=True))

    def test_pet_seconds_holds_each_sample_to_the_next_capped(self):
        samples = [(0, ["Yogg", "Guardian"]), (250, ["Yogg", "Yogg"]), (3250, ["Corruptor"])]
        split = yogg_saron.pet_seconds(samples, 3500)
        self.assertAlmostEqual(split["Yogg"], 0.25 + 2.0)
        self.assertAlmostEqual(split["Guardian"], 0.25)
        self.assertAlmostEqual(split["Corruptor"], 0.25)
        self.assertEqual(yogg_saron.pet_seconds([], 1000), {})

    def test_sacrifice_outcomes_sum_the_transfer_and_the_caster_death_inside_the_hand(self):
        casts = [(1000, 7), (30000, 7), (5000, 8)]
        moved = {7: [(900, 50), (2000, 6000), (13000, 4000), (13100, 99)], 8: [(6000, 300)]}
        died = {7: [12900], 8: [20000]}
        rows = yogg_saron.sacrifice_outcomes(casts, moved, died)
        self.assertEqual(rows, [(1000, 7, 10000, True), (30000, 7, 0, False), (5000, 8, 300, False)])
        self.assertEqual(yogg_saron.sacrifice_outcomes([], moved, died), [])

    def test_drag_wave_runs_to_the_last_release_and_counts_raiders_dead_in_it(self):
        tanks = {1, 2}
        claims = [(1000, 3), (1100, 1), (1200, 2), (60000, 3)]
        releases = [(500, 1), (11000, 1), (11700, 3), (12000, 2)]
        deaths = [(900, 5), (3000, 5), (5000, 1), (11900, 6), (12500, 7)]
        who, end, dead = yogg_saron.drag_wave(claims, releases, deaths, tanks, 1000, 1200, 15000)
        self.assertEqual(who, [3, 1, 2])
        self.assertEqual(end, 12000)
        self.assertEqual(dead, [5, 6])

    def test_drag_wave_holds_an_unreleased_dragger_open_to_the_cap(self):
        _, end, _ = yogg_saron.drag_wave([(1000, 4)], [], [], {1, 2}, 1000, 1000, 15000)
        self.assertEqual(end, 16000)

    def test_drag_wave_ends_each_claim_at_its_own_release(self):
        who, end, _ = yogg_saron.drag_wave([(1000, 1), (4000, 1)], [(2500, 1), (14000, 1)], [], {1, 2}, 1000, 4000,
                                           15000)
        self.assertEqual((who, end), ([1, 1], 14000))

    def test_in_front_is_the_tanks_front_half(self):
        self.assertTrue(yogg_saron.in_front((0.0, 0.0), 0.0, (3.0, 2.9)))
        self.assertFalse(yogg_saron.in_front((0.0, 0.0), 0.0, (-3.0, 0.5)))
        self.assertTrue(yogg_saron.in_front((0.0, 0.0), math.pi, (-3.0, 0.5)))
        self.assertTrue(yogg_saron.in_front((10.0, 10.0), -math.pi / 2, (10.5, 5.0)))

    def test_facing_split_adds_seconds_and_hits_per_side(self):
        samples = [(False, True, 250), (False, True, 250), (False, False, 500), (True, False, 1000)]
        hits = [(False, True, 9000), (False, False, 12000), (False, False, 8000)]
        self.assertEqual(yogg_saron.facing_split(samples, hits),
                         {(False, True): (0.5, 1, 9000), (False, False): (0.5, 2, 20000),
                          (True, False): (1.0, 0, 0)})
        self.assertEqual(yogg_saron.facing_split([], []), {})

    def test_pet_piles_count_guardians_on_a_draggers_summons_only(self):
        victims = {50: 101, 51: 101, 52: 102, 53: 3, 54: 201}
        owners = {101: 4, 102: 4, 201: 9}
        self.assertEqual(yogg_saron.pet_piles(victims, owners, {3, 4}), {4: 3})

    def test_drag_exposure_counts_only_the_window_after_the_heal(self):
        hits = [(900, 7, 2000), (1500, 7, 9000), (4000, 7, 36000), (5000, 8, 26000), (30000, 7, 40000)]
        self.assertEqual(yogg_saron.drag_exposure(hits, 1000, 20000), {7: (45000, 36000, 2), 8: (26000, 26000, 1)})
        self.assertEqual(yogg_saron.drag_exposure([], 1000, 20000), {})

    def test_nova_warning_is_measured_from_the_first_sample_past_the_gate(self):
        series = [(0, 100.0), (1000, 45.0), (2000, 24.0), (3000, 18.0), (4000, 6.0)]
        # 1790877348's last pair gave 11.2 s at the 20% gate and 5.6 s at 10%, which is why the long
        # buttons go at 20% and the 5 s ones wait.
        self.assertAlmostEqual(yogg_saron.nova_warning(series, 20.0, 5000), 2.0)
        self.assertAlmostEqual(yogg_saron.nova_warning(series, 10.0, 5000), 1.0)
        # A sample past the nova does not count, and a Guardian that never got there gives nothing.
        self.assertIsNone(yogg_saron.nova_warning(series, 10.0, 3500))
        self.assertIsNone(yogg_saron.nova_warning(series, 5.0, 5000))
        # A dead Guardian reads 0, which is not "under the gate".
        self.assertIsNone(yogg_saron.nova_warning([(0, 0.0)], 20.0, 1000))

    def test_nova_cover_reports_every_buff_up_at_that_instant(self):
        spans = [(0, 5000, "shamanistic rage"), (4000, 9000, "pain suppression"),
                 (6000, 7000, "barkskin")]
        self.assertEqual(yogg_saron.nova_cover(spans, 4500), ["pain suppression", "shamanistic rage"])
        self.assertEqual(yogg_saron.nova_cover(spans, 9500), [])
        # The edges count: a button applied on the same tick as the nova still absorbed it.
        self.assertEqual(yogg_saron.nova_cover(spans, 5000), ["pain suppression", "shamanistic rage"])

    def test_nova_preresist_counts_the_hits_that_resisted_nothing(self):
        # 1790928932: 9 of 138 hits resisted nothing and the worst of those was 26,692, which is the
        # figure the ladder has to plan against rather than the 17,717 median after resistance.
        rows = [{"a": 17717, "rs": 2572}, {"a": 26692, "rs": 0}, {"a": 25490},
                {"a": 41832, "rs": 10458}]
        self.assertEqual(yogg_saron.nova_preresist(rows), (4, 2, 26692))
        # A missing `rs` is no resist, same as zero: both say the hit landed whole.
        self.assertEqual(yogg_saron.nova_preresist([{"a": 100}]), (1, 1, 100))
        # Nothing unresisted leaves no worst, and an empty list must not raise.
        self.assertEqual(yogg_saron.nova_preresist([{"a": 100, "rs": 5}]), (1, 0, 0))
        self.assertEqual(yogg_saron.nova_preresist([]), (0, 0, 0))

    def test_stalled_damage_only_counts_frozen_damage_while_the_bot_moves(self):
        # 1790958937: Bulwark dealt nothing for 93.2 s of a 168.7 s phase 1, walked somewhere on every
        # tick of it, because its target was 45-48 yd away and two nodes took turns on it.
        samples = [(0, 100, 1), (1000, 100, 1), (2000, 100, 1), (3000, 250, 1), (4000, 250, 1)]
        self.assertEqual(yogg_saron.stalled_damage(samples), (2000, 3000))
        # Standing still breaks the run rather than joining the two halves, so a bot that stops often
        # never reads as one long stall even with its damage flat throughout.
        still = [(0, 100, 1), (1000, 100, 1), (2000, 100, 0), (3000, 100, 1), (4000, 100, 1)]
        self.assertEqual(yogg_saron.stalled_damage(still), (2000, 3000))
        # Damage going up every tick is a bot that is swinging, however much it moves.
        self.assertEqual(yogg_saron.stalled_damage([(0, 100, 1), (1000, 200, 1), (2000, 300, 1)]), (0, 0))
        self.assertEqual(yogg_saron.stalled_damage([]), (0, 0))

    def test_move_tug_counts_reversals_not_handoffs(self):
        # The 1.6 Hz signature: reach spell steps out, the control node walks back, repeat.
        rows = [(0, "reach spell"), (600, "control"), (1600, "reach spell"), (2200, "control"),
                (3200, "reach spell")]
        self.assertEqual(yogg_saron.move_tug(rows), [("control", "reach spell", 3)])
        # One handoff is a bot being walked somewhere once, which is not a tug.
        self.assertEqual(yogg_saron.move_tug([(0, "a"), (1000, "b")]), [])
        self.assertEqual(yogg_saron.move_tug([(0, "a"), (1000, "a"), (2000, "a")]), [])

    def test_summon_bands_names_the_orbits_that_can_reach_a_radius(self):
        self.assertEqual(yogg_saron.summon_bands(0.0), ())
        self.assertEqual(yogg_saron.summon_bands(2.8), ())
        self.assertEqual(yogg_saron.summon_bands(6.7), ())
        self.assertEqual(yogg_saron.summon_bands(6.9), (1,))
        self.assertEqual(yogg_saron.summon_bands(12.5), (1, 2))
        self.assertEqual(yogg_saron.summon_bands(yogg_saron.RANGED_STATION), (1, 2, 3))
        self.assertEqual(yogg_saron.summon_bands(20.5), (1, 2, 3))
        self.assertEqual(yogg_saron.summon_bands(22.5), (1, 2, 3))
        self.assertEqual(yogg_saron.summon_bands(31.0), (3,))
        self.assertEqual(yogg_saron.summon_bands(62.5), (6,))
        self.assertEqual(yogg_saron.summon_bands(yogg_saron.P1_ROOM_RADIUS + 1.0), ())

    def test_orbit_labels_follow_the_measured_radii(self):
        self.assertEqual(yogg_saron.orbit_label(3.0), "clear")
        self.assertEqual(yogg_saron.orbit_label(21.5), "orbit1+orbit2+orbit3")
        self.assertEqual(yogg_saron.orbit_label(31.0), "orbit3")
        self.assertEqual(yogg_saron.orbit_of(15.6), 1)
        self.assertEqual(yogg_saron.orbit_of(54.0), 6)
        self.assertEqual(yogg_saron.orbit_of(60.8), 0)
        self.assertEqual(yogg_saron.orbit_of(11.6), 0)
        self.assertEqual(yogg_saron.inner_orbits(), [1, 2])
        self.assertAlmostEqual(yogg_saron.orbit_lap_s(1), 48.1, places=1)
        self.assertAlmostEqual(yogg_saron.orbit_lap_s(6), 170.0, places=0)

    def test_entries_counts_each_pass_once(self):
        self.assertEqual(yogg_saron.entries([]), 0)
        self.assertEqual(yogg_saron.entries([False, False]), 0)
        self.assertEqual(yogg_saron.entries([True, True, False]), 1)
        self.assertEqual(yogg_saron.entries([False, True, True, False, True]), 2)

    def test_station_reach_needs_a_back_line_bot_at_the_spot(self):
        spot = yogg_saron.RANGED_SPOT
        self.assertTrue(yogg_saron.station_reach((spot[0] + 8.0, spot[1]), [spot]))
        self.assertFalse(yogg_saron.station_reach((spot[0] + 9.0, spot[1]), [spot]))
        away = (spot[0], spot[1] + 6.0)
        self.assertFalse(yogg_saron.station_reach(away, [away]))
        self.assertFalse(yogg_saron.station_reach(spot, []))

    def test_carrier_wait_reads_the_first_carrier_still_below(self):
        below = {1: [(1000, 30000)], 2: [(5000, 30000)], 3: [(0, 2000)]}
        stacks = {1: [(0, 20000)], 2: [(0, 20000)], 3: [(0, 20000)]}
        self.assertEqual(yogg_saron.carrier_wait(below, stacks, 9000), 8000)
        self.assertEqual(yogg_saron.carrier_wait(below, {2: [(7000, 20000)]}, 9000), 2000)
        self.assertIsNone(yogg_saron.carrier_wait(below, stacks, 25000))
        self.assertIsNone(yogg_saron.carrier_wait({}, stacks, 9000))

    def test_dodge_followups_counts_clouds_woken_by_the_bot_own_step_out(self):
        # 1790966646: Shadow stepped out 11 times and 9 of its 10 cloud dodges came within 20 s of one.
        self.assertEqual(yogg_saron.dodge_followups([(0, "nova"), (5000, "cloud")], 20000), (1, 1))
        self.assertEqual(yogg_saron.dodge_followups([(0, "fervor"), (5000, "cloud")], 20000), (1, 1))
        # Past the window the cloud is the orbit coming round, not the step-out that just happened.
        self.assertEqual(yogg_saron.dodge_followups([(0, "nova"), (30000, "cloud")], 20000), (1, 0))
        # A cloud dodge with no step-out before it is a bot the orbit reached where it stood, which is
        # what every melee that never steps out has exactly one of.
        self.assertEqual(yogg_saron.dodge_followups([(0, "cloud")], 20000), (1, 0))
        self.assertEqual(yogg_saron.dodge_followups([(0, "nova"), (1000, "fervor")], 20000), (0, 0))
        self.assertEqual(yogg_saron.dodge_followups([], 20000), (0, 0))
        # Out of order in, same answer out: the notes arrive per bot, not globally sorted.
        self.assertEqual(yogg_saron.dodge_followups([(5000, "cloud"), (0, "nova")], 20000), (1, 1))

    def test_beyond_reach_counts_spots_no_healer_can_cover(self):
        # 1790975740 at the ring: the front line sat 32.5 yd from the nearest healer on median and ten
        # of eleven passed 38.5 at some point in the next 15 s.
        self.assertEqual(yogg_saron.beyond_reach([(0.0, 0.0)], [(0.0, 30.0)], 38.5), (0, 1))
        self.assertEqual(yogg_saron.beyond_reach([(0.0, 0.0)], [(0.0, 40.0)], 38.5), (1, 1))
        # Exactly at the reach still counts as covered, the way GetExactDist2d <= range does.
        self.assertEqual(yogg_saron.beyond_reach([(0.0, 0.0)], [(0.0, 38.5)], 38.5), (0, 1))
        # The nearest healer is the one that matters, not the first.
        self.assertEqual(yogg_saron.beyond_reach([(0.0, 0.0)], [(0.0, 50.0), (0.0, 10.0)], 38.5), (0, 1))
        # No healer left standing covers nobody.
        self.assertEqual(yogg_saron.beyond_reach([(0.0, 0.0)], [], 38.5), (1, 1))
        self.assertEqual(yogg_saron.beyond_reach([], [(0.0, 0.0)], 38.5), (0, 0))

    def test_cooldown_gap_says_how_late_the_raid_button_was(self):
        # 1790975740: Divine Sacrifice went at 0:22.4, 0:32.9 and 1:13.2, and the nova that killed five
        # landed at 2:14.2, which is 8.2 s before the first of them came back.
        self.assertEqual(yogg_saron.cooldown_gap([22435, 32892, 73193], 120000, 134229), 8206)
        # One already off cooldown means the raid had it and did not use it.
        self.assertIsNone(yogg_saron.cooldown_gap([22435], 120000, 150000))
        # Nothing spent is the same answer: the button was in hand.
        self.assertIsNone(yogg_saron.cooldown_gap([], 120000, 134229))

    def test_dodge_zone_splits_the_room_by_what_can_summon_there(self):
        self.assertEqual(yogg_saron.dodge_zone(1.0), "core")
        self.assertEqual(yogg_saron.dodge_zone(6.7), "core")
        self.assertEqual(yogg_saron.dodge_zone(12.0), "inner orbit")
        self.assertEqual(yogg_saron.dodge_zone(21.5), "inner orbit")
        self.assertEqual(yogg_saron.dodge_zone(23.7), "inner orbit")
        self.assertEqual(yogg_saron.dodge_zone(23.9), "beyond")

    def test_crossings_counts_a_walk_once_and_a_tick_trade_every_time(self):
        # Walking to the anchor and staying there is one crossing.
        self.assertEqual(yogg_saron.crossings([1.0, 8.0, 21.0, 21.5], 2.8, 20.5), 1)
        # The shape Bulwark made in 1791019084, where the handover walk and the control walk cancelled
        # each other: three crossings in one 18 s window and no arrival.
        self.assertEqual(yogg_saron.crossings([1.1, 21.5, 0.9, 20.6, 1.0, 21.3], 2.8, 20.5), 3)
        # Turning back short of the far bound is not a crossing.
        self.assertEqual(yogg_saron.crossings([1.1, 19.5, 0.9], 2.8, 20.5), 0)
        # Never reaching either end is no crossing at all.
        self.assertEqual(yogg_saron.crossings([8.0, 12.0, 15.0], 2.8, 20.5), 0)
        self.assertEqual(yogg_saron.crossings([], 2.8, 20.5), 0)

    def test_nearest_over_track_reports_the_walk_back_as_well_as_the_gap(self):
        blast = (1980.0, -25.0)
        # 1791390301's 2:24.790 healers: out to 19.8 yd from the Guardian, then back to 4.8.
        near, cleared = yogg_saron.nearest_over_track(
            [(1982.0, -25.0), (1999.8, -25.0), (1984.8, -25.0)], blast, 20.0)
        self.assertAlmostEqual(near, 2.0)
        self.assertFalse(cleared)
        # Past the clear radius counts as having been out; exactly on it does not, the test is strict.
        self.assertTrue(yogg_saron.nearest_over_track(
            [(1982.0, -25.0), (2000.1, -25.0)], blast, 20.0)[1])
        self.assertFalse(yogg_saron.nearest_over_track(
            [(1982.0, -25.0), (2000.0, -25.0)], blast, 20.0)[1])
        # A bot that never left, and one the snapshot never sampled.
        self.assertEqual(yogg_saron.nearest_over_track([(1982.0, -25.0)], blast, 20.0), (2.0, False))
        self.assertEqual(yogg_saron.nearest_over_track([], blast, 20.0), (None, False))
        self.assertEqual(yogg_saron.nearest_over_track([None, None], blast, 20.0), (None, False))

    def test_sector_share_buckets_bearings_and_wraps_at_360(self):
        origin = (0.0, 0.0)
        # Due east is sector 0, due north 90, due west 180, due south 270.
        self.assertEqual(yogg_saron.sector_share([(1.0, 0.0)], origin, 30), {0: 1.0})
        self.assertEqual(yogg_saron.sector_share([(0.0, 1.0)], origin, 30), {90: 1.0})
        self.assertEqual(yogg_saron.sector_share([(-1.0, 0.0)], origin, 30), {180: 1.0})
        # Just short of due east from below wraps to the last sector, never to 360.
        self.assertEqual(yogg_saron.sector_share([(1.0, -0.001)], origin, 30), {330: 1.0})
        # Shares, not counts, and the keys come out in order.
        self.assertEqual(yogg_saron.sector_share([(1.0, 0.0), (1.0, 0.0), (0.0, 1.0)], origin, 30),
                         {0: 2 / 3, 90: 1 / 3})
        # Nothing to bucket, a width that cannot bucket, and a sample the snapshot missed.
        self.assertEqual(yogg_saron.sector_share([], origin, 30), {})
        self.assertEqual(yogg_saron.sector_share([(1.0, 0.0)], origin, 0), {})
        self.assertEqual(yogg_saron.sector_share([None], origin, 30), {})

    def test_ranged_past_free_low_counts_only_a_low_one_free_to_kill(self):
        low, fresh, other = 1, 2, 3
        # 1791542813's handover: all ranged on a 99% Guardian beside one at 23.7%.
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 23.7), (fresh, 99.0)], [fresh] * 10, False), 10)
        # Inside the gap the low one waits by design, so working the next one is fine.
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 23.7), (fresh, 99.0)], [fresh] * 10, True), 0)
        # Nobody under the floor, nothing to come back to.
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 30.0), (fresh, 99.0)], [fresh] * 10, False), 0)
        # Two low ones side by side: the lowest is free, and the higher of the pair counts against it.
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 5.0), (other, 20.0)], [other, other], False), 2)
        # On the low one itself, on nothing, or on a Guardian that just died.
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 5.0), (fresh, 99.0)], [low, 0, 0], False), 0)
        self.assertEqual(yogg_saron.ranged_past_free_low([(low, 5.0), (fresh, 0.0)], [fresh, fresh, fresh], False), 0)
        self.assertEqual(yogg_saron.ranged_past_free_low([], [fresh], False), 0)

    def test_unparked_rows_drop_a_low_guardian_off_the_stack(self):
        low, parked, fresh = 1, 2, 3
        rows = [(low, 2.2, 3.1), (parked, 20.0, 12.0), (fresh, 38.9, 2.1)]
        self.assertEqual(yogg_saron.unparked_rows(rows), [(low, 2.2), (fresh, 38.9)])
        self.assertEqual(yogg_saron.ranged_past_free_low(yogg_saron.unparked_rows(rows), [fresh] * 8, False), 8)
        self.assertEqual(yogg_saron.unparked_rows([(fresh, 30.0, 40.0)]), [(fresh, 30.0)])
        self.assertEqual(yogg_saron.unparked_rows([(low, 29.9, 6.6)]), [])
        self.assertEqual(yogg_saron.unparked_rows([(low, 29.9, 6.5)]), [(low, 29.9)])

    def test_runs_into_pairs_counts_runs_a_pair_began_in_or_soon_after(self):
        runs = [(112202, 116949), (122932, 123943), (40949, 47401)]
        self.assertEqual(yogg_saron.runs_into_pairs(runs, [124800]), 1)
        self.assertEqual(yogg_saron.runs_into_pairs(runs, [130000]), 0)
        self.assertEqual(yogg_saron.runs_into_pairs(runs, [112202]), 1)
        self.assertEqual(yogg_saron.runs_into_pairs(runs, []), 0)
        self.assertEqual(yogg_saron.runs_into_pairs([], [124800]), 0)

    def test_moving_at_needs_two_samples_and_more_than_a_shuffle(self):
        # 1791373666's 0:49.185 cloud: four of the five melee on it had stepped 1.5-2.6 yd.
        self.assertTrue(yogg_saron.moving_at((1980.0, -22.0), (1978.0, -22.0), 0.3))
        # Exactly the threshold is standing, since the test is strictly greater.
        self.assertFalse(yogg_saron.moving_at((1980.0, -22.0), (1980.3, -22.0), 0.3))
        self.assertFalse(yogg_saron.moving_at((1980.0, -22.0), (1980.0, -22.0), 0.3))
        # A bot the snapshot missed counts as standing: not knowing is not evidence of a walk.
        self.assertFalse(yogg_saron.moving_at(None, (1978.0, -22.0), 0.3))
        self.assertFalse(yogg_saron.moving_at((1980.0, -22.0), None, 0.3))

    def test_rez_pairs_matches_each_death_to_the_rez_that_answered_it(self):
        # Totemist's Reincarnation 0.3 s after it died, and Assasin's Rebirth 1.3 s after.
        self.assertEqual(yogg_saron.rez_pairs([(40347, 5127)], [40640], 5000),
                         [(40347, 5127, 40640)])
        self.assertEqual(yogg_saron.rez_pairs([(52146, 5135)], [53424], 5000),
                         [(52146, 5135, 53424)])
        # A rez past the window belongs to a later death, and one before it to an earlier one.
        self.assertEqual(yogg_saron.rez_pairs([(40347, 5127)], [45348], 5000),
                         [(40347, 5127, None)])
        self.assertEqual(yogg_saron.rez_pairs([(40347, 5127)], [40000], 5000),
                         [(40347, 5127, None)])
        # Exactly the window still counts.
        self.assertEqual(yogg_saron.rez_pairs([(40347, 5127)], [45347], 5000),
                         [(40347, 5127, 45347)])
        # The same bot twice takes the nearer rez each time, and out of order in means ordered out.
        self.assertEqual(yogg_saron.rez_pairs([(52146, 5135), (40347, 5127)], [53424, 40640], 5000),
                         [(40347, 5127, 40640), (52146, 5135, 53424)])
        # Nobody came, and nobody died.
        self.assertEqual(yogg_saron.rez_pairs([(112904, 5127)], [], 5000), [(112904, 5127, None)])
        self.assertEqual(yogg_saron.rez_pairs([], [40640], 5000), [])

    def test_resisted_share_is_the_part_of_one_hit_resistance_took(self):
        # 1791318599's worst hit on Angry: 21,770 landed against 5,442 resisted.
        self.assertAlmostEqual(yogg_saron.resisted_share(21770, 5442), 0.2, places=3)
        # A clean roll, which is the one the gate's 28,600 plans against.
        self.assertEqual(yogg_saron.resisted_share(28600, 0), 0.0)
        # A full resist is the whole hit, and a row with neither is not a divide by zero.
        self.assertEqual(yogg_saron.resisted_share(0, 24000), 1.0)
        self.assertEqual(yogg_saron.resisted_share(0, 0), 0.0)

    def test_chain_pairs_counts_the_middle_nova_in_both_of_its_chains(self):
        # 1791318444's pair that killed three melee at once, 2.7 s apart.
        self.assertEqual(yogg_saron.chain_pairs([69565, 72306], 6000), [(69565, 72306)])
        # Three inside the window is two pairs: the middle one ends the first and starts the second.
        self.assertEqual(yogg_saron.chain_pairs([0, 3000, 6000], 6000), [(0, 3000), (3000, 6000)])
        # Exactly the window still counts, a hair past it does not.
        self.assertEqual(yogg_saron.chain_pairs([0, 6000], 6000), [(0, 6000)])
        self.assertEqual(yogg_saron.chain_pairs([0, 6001], 6000), [])
        # Out of order in, ordered out. A lone nova has nothing to pair with.
        self.assertEqual(yogg_saron.chain_pairs([72306, 69565], 6000), [(69565, 72306)])
        self.assertEqual(yogg_saron.chain_pairs([69565], 6000), [])
        self.assertEqual(yogg_saron.chain_pairs([], 6000), [])

    def test_stun_window_ends_at_induce_madness_or_phase_3(self):
        # 1789568759: wave 1 ran its full stun, wave 6 lost it to phase 3 at +49.8 s.
        self.assertEqual(yogg_saron.stun_window(192654, 224354, 644834), (224354, 252654))
        self.assertEqual(yogg_saron.stun_window(595034, 623820, 644834), (623820, 644834))
        self.assertEqual(yogg_saron.stun_window(595034, 623820, None), (623820, 655034))
        self.assertIsNone(yogg_saron.stun_window(595034, 623820, 620000))

    def test_hp_removed_counts_drops_inside_the_window_only(self):
        samples = [(0, 100.0), (1000, 90.0), (2000, 95.0), (3000, 80.0), (4000, 50.0)]
        # The drop across the start counts from the sample before it, a rise counts for nothing, and
        # anything after the end is left out.
        self.assertAlmostEqual(yogg_saron.hp_removed(samples, 1000, 500, 3000), 250.0)
        self.assertAlmostEqual(yogg_saron.hp_removed(samples, 1000, 0, 4000), 550.0)
        self.assertEqual(yogg_saron.hp_removed(samples, 1000, 5000, 6000), 0.0)

    def test_closest_approach_clamps_to_the_walk(self):
        # 1789581096's phase 3 opening: surfaced west of Yogg, walked to the melee spot east of him.
        self.assertLess(yogg_saron.closest_approach((1924.7, -25.4), (1998.54, -22.9), yogg_saron.BODY), 2.1)
        # A walk that stops short is judged from its end, not from the line carried on.
        self.assertAlmostEqual(yogg_saron.closest_approach((0.0, 0.0), (10.0, 0.0), (20.0, 0.0)), 10.0)
        self.assertAlmostEqual(yogg_saron.closest_approach((5.0, 5.0), (5.0, 5.0), (8.0, 9.0)), 5.0)

    def test_a_body_launch_is_the_switch_to_effect_motion_near_the_body(self):
        body_x, body_y = yogg_saron.BODY

        def row(t, distance, z, movegen):
            return [t, 1, body_x + distance, body_y, z, 0.0, 100.0, 100.0, 0, 1, movegen, 0, 0]

        rows = [row(0, 10.0, 324.9, 8), row(223, 12.8, 327.3, 16), row(446, 15.7, 328.8, 16),
                row(669, 30.0, 324.9, 8), row(892, 30.0, 324.9, 16), row(1115, 9.0, 237.5, 8),
                row(1338, 9.0, 237.5, 16)]
        # Only the first sample of a flight, only near the body, only on the platform: the brain room
        # sits under it at z 237.
        self.assertEqual([hit[0] for hit in yogg_saron.body_launches(rows)], [223])

    def test_first_off_tank_skips_tank_victims_and_no_victim(self):
        rows = [[0, 9, 0, 0, 0, 0, 100.0, 0, 0], [100, 9, 0, 0, 0, 0, 100.0, 0, 5105],
                [200, 9, 0, 0, 0, 0, 100.0, 0, 5131], [300, 9, 0, 0, 0, 0, 100.0, 0, 5105]]
        self.assertEqual(yogg_saron.first_off_tank(rows, {5105, 256463})[0], 200)
        self.assertIsNone(yogg_saron.first_off_tank(rows[:2], {5105}))

    def test_a_surfacing_is_read_off_the_last_sample_below_the_level(self):
        def row(t, z):
            return [t, 5124, 1978.3, -25.4, z, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]

        rows = [row(0, 239.7), row(1000, 265.0), row(2000, 328.5), row(3000, 328.5), row(4000, 240.0),
                row(5000, 328.5)]
        self.assertEqual(yogg_saron.surfacings(rows, yogg_saron.BRAIN_LEVEL_Z),
                         [(1000, 1978.3, -25.4, 265.0), (4000, 1978.3, -25.4, 240.0)])
        self.assertEqual(yogg_saron.surfacings([row(0, 239.7)], yogg_saron.BRAIN_LEVEL_Z), [])

    def test_the_teleport_out_is_the_ascent_a_charm_follows(self):
        # 1790410693: Ecoterrorist went up at 4:10.458 and was Insane at 4:12.048, while the eight that
        # clicked a portal went up at 4:07 and were never charmed.
        surfaced = [(247990, 5135, 1947.5, -23.8, 242.1), (250458, 5124, 1978.3, -25.4, 265.0)]
        clean, caught = yogg_saron.madness_teleports(surfaced, {5124: 252048}, yogg_saron.MADNESS_CHARM_MS)
        self.assertEqual([row[1] for row in clean], [5135])
        self.assertEqual([row[1] for row in caught], [5124])
        # A charm from an earlier wave says nothing about a later exit.
        clean, caught = yogg_saron.madness_teleports(surfaced, {5124: 100000}, yogg_saron.MADNESS_CHARM_MS)
        self.assertEqual(caught, [])

    def test_held_still_measures_back_from_the_spot_it_ended_on(self):
        def row(t, x):
            return [t, 5124, x, 0.0, 265.0, 0.0, 100.0, 100.0, 0, 0, 0, 0, 0]

        rows = [row(0, 0.0), row(1000, 10.0), row(2000, 20.0), row(3000, 20.2), row(4000, 20.1)]
        self.assertAlmostEqual(yogg_saron.held_still(rows, 4000, 1.0), 2.0)
        self.assertAlmostEqual(yogg_saron.held_still(rows, 1000, 1.0), 0.0)

    def test_a_walk_that_never_reported_arriving_is_told_apart_from_one_that_did(self):
        walks = [(5124, "illusion walking"), (5124, "illusion gaveup"), (5131, "healer walking"),
                 (5131, "healer arrived"), (5124, "brainspot walking")]
        out = yogg_saron.walk_outcomes(walks, [])
        self.assertEqual(out[(5124, "illusion")]["branches"], {"walking": 1, "gaveup": 1})
        self.assertEqual(out[(5131, "healer")]["branches"], {"walking": 1, "arrived": 1})
        self.assertEqual(out[(5124, "illusion")]["short"], [])

    def test_every_stall_release_counts_because_the_probe_is_not_emit_on_change(self):
        steps = [(5131, "healer 31 yd short"), (5131, "healer 29 yd short"), (5124, "illusion 2 yd short")]
        out = yogg_saron.walk_outcomes([], steps)
        self.assertEqual(out[(5131, "healer")]["short"], [31.0, 29.0])
        self.assertEqual(out[(5124, "illusion")]["short"], [2.0])
        # A node with releases but no yogg.walk rows still gets a row, so a walk nothing reported on is
        # not silently dropped.
        self.assertEqual(out[(5124, "illusion")]["branches"], {})

    def test_a_bot_whose_portal_node_never_ran_is_not_counted_as_having_walked(self):
        class FakeTrace:
            def __init__(self, acts):
                self.acts = acts

            def of(self, *events):
                return list(self.acts)

        trace = FakeTrace([
            {"t": 1000, "g": 5124, "a": "yogg-saron move to enter portal action"},
            {"t": 1000, "g": 5131, "a": "yogg-saron use portal action"},
            {"t": 90000, "g": 5135, "a": "yogg-saron move to enter portal action"},
        ])
        # 5131 only ran the click node and 5135 ran outside the window, so neither walked for this wave.
        self.assertEqual(yogg_saron.walked_for_a_portal(trace, {5124, 5131, 5135}, 0, 30000), {5124})

    def test_only_a_death_below_that_reflect_and_gaze_mostly_caused_is_a_reprisal_death(self):
        reflect, gaze, squeeze = yogg_saron.SPELL_GRIM_REPRISAL, yogg_saron.SPELL_LUNATIC_GAZE_SKULL, 64126
        deaths = [
            {"g": 1, "t": 10000, "z": 239.7},
            {"g": 2, "t": 10000, "z": 239.7},
            {"g": 3, "t": 10000, "z": 325.0},
        ]
        hits = [
            {"d": 1, "t": 8000, "sp": reflect, "a": 6000},
            {"d": 1, "t": 9000, "sp": gaze, "a": 1750},
            {"d": 1, "t": 9500, "sp": squeeze, "a": 3000},
            # outside the window, so it cannot tip the share
            {"d": 2, "t": 1000, "sp": reflect, "a": 90000},
            {"d": 2, "t": 9000, "sp": squeeze, "a": 9000},
            {"d": 3, "t": 9000, "sp": reflect, "a": 9000},
        ]
        killed = yogg_saron.reprisal_deaths(deaths, hits)
        self.assertEqual([death["g"] for death in killed], [1])

    def test_a_hold_is_measured_and_one_the_bot_died_in_is_counted(self):
        spans = {
            1: [("1", 1000, 5000), ("0", 5000, 20000), ("1", 20000, 22000)],
            2: [("1", 3000, 9000)],
        }
        summary = yogg_saron.hold_summary(spans, [{"g": 2, "t": 8000}, {"g": 1, "t": 30000}])
        self.assertEqual(summary["holds"], 3)
        self.assertEqual(summary["bots"], 2)
        self.assertAlmostEqual(summary["median"], 4.0)
        self.assertEqual(summary["died"], 1)
        self.assertIsNone(yogg_saron.hold_summary({}, [])["median"])

    def test_a_crush_is_read_off_the_sample_facing_the_bot_it_landed_on(self):
        # [t, guid, x, y, z, facing, hp, mana, target]: the tentacle faces somebody north of it before
        # the swing and has turned onto a pet due east of it just after.
        rows = [
            [1000, 9, 0.0, 0.0, 0.0, math.pi / 2, 50.0, 0.0, 7],
            [1300, 9, 0.0, 0.0, 0.0, 0.0, 50.0, 0.0, 8],
        ]
        self.assertEqual(yogg_saron.crush_aim_row(rows, 1200, (15.0, 0.5))[8], 8)
        self.assertEqual(yogg_saron.crush_aim_row(rows, 1200, (0.5, 15.0))[8], 7)
        # the sample after is too late to be the swing's, so only the one before is left
        self.assertEqual(yogg_saron.crush_aim_row(rows, 1200, (15.0, 0.5), lag_ms=50)[8], 7)
        self.assertIsNone(yogg_saron.crush_aim_row([], 1200, (15.0, 0.5)))

    def test_a_crush_is_blamed_on_a_walk_still_running_and_never_on_an_old_one(self):
        spot = (0.0, 0.0)
        walks = [
            {"g": 1, "t": 1000, "x": 30.0, "y": 0.0, "by": "follow"},
            {"g": 2, "t": 50000, "x": 20.0, "y": 0.0, "by": "reach melee"},
            {"g": 2, "t": 58000, "x": 21.0, "y": 0.0, "by": "reach spell", "r": "wait"},
            {"g": 3, "t": 59000, "x": 20.0, "y": 0.0, "by": "phase 2 spacing"},
            {"g": 4, "t": 59000, "x": 5.0, "y": 0.0, "by": "malady"},
        ]
        self.assertIsNone(yogg_saron.crush_blame(walks, 1, 60000, spot, False))
        # issued 10 s before, but a walk refused behind it 2 s before the hit says it was still going
        self.assertEqual(yogg_saron.crush_blame(walks, 2, 60000, spot, False)["by"], "reach melee")
        self.assertEqual(yogg_saron.crush_blame(walks, 3, 60000, spot, False)["by"], "phase 2 spacing")
        # the tentacle's own victim only counts a walk that ended in its reach
        self.assertIsNone(yogg_saron.crush_blame(walks, 3, 60000, spot, True))
        self.assertEqual(yogg_saron.crush_blame(walks, 4, 60000, spot, True)["by"], "malady")

    def test_a_trip_below_reads_sanity_going_down_its_lowest_and_coming_up(self):
        heights = [(0, 330.0), (1000, 240.0), (2000, 240.0), (3000, 330.0), (4000, 240.0), (5000, 240.0)]
        sanity = [(0, 100), (1500, 80), (2500, 70), (3500, 90), (4500, 60)]
        self.assertEqual(yogg_saron.sanity_trips(heights, sanity, 300.0),
                         [(1000, 3000, 100, 70, 70), (4000, 5000, 90, 60, 60)])
        self.assertEqual(yogg_saron.sanity_trips([(0, 330.0)], sanity, 300.0), [])

    def test_an_exit_is_charged_for_refused_walks_casts_and_going_back_to_safe(self):
        verdicts = [(-5000, "late"), (1000, "safe"), (50000, "leaving"), (52000, "safe"), (54000, "leaving")]
        walks = [(50000, "wait"), (51000, "wait"), (53000, "dup"), (55000, "wait")]
        casting = [(50000, 0), (51000, 12051), (53000, 12051), (55000, 0)]
        # the late from the cast before is outside this one, and a refusal still running at the end counts
        self.assertEqual(yogg_saron.exit_losses(verdicts, walks, casting, 60000), (10.0, 1, 8.0, 4.0))
        self.assertEqual(yogg_saron.exit_losses([(50000, "safe")], walks, casting, 60000), (None, 0, 0.0, 0.0))

    def test_plan_rounds_fold_a_rebuild_that_crosses_a_millisecond(self):
        rows = [(1000, 1, 0), (1000, 2, 1), (1001, 3, 2), (21000, 1, 3)]
        self.assertEqual(yogg_saron.plan_rounds(rows), {1000: {1: 0, 2: 1, 3: 2}, 21000: {1: 3}})

    def test_heals_during_holds_count_only_the_held_bots_room(self):
        holds = {1: [(1000, 5000)]}
        rooms = {1: [("icecrown", 0, 9000)], 2: [("icecrown", 0, 9000)], 3: [("icecrown", 0, 9000)],
                 4: [("chamber", 0, 9000)], 5: [("arena", 0, 9000)]}
        heals = [{"t": 1500, "s": 2, "d": 1}, {"t": 2000, "s": 2, "d": 3}, {"t": 2500, "s": 4, "d": 4},
                 {"t": 3000, "s": 5, "d": 5}, {"t": 6000, "s": 2, "d": 3}, {"t": 3500, "s": 3, "d": 1},
                 {"t": 4000, "s": 2, "d": 4}]
        self.assertEqual(yogg_saron.heals_during_holds(holds, rooms, heals, {2, 4, 5}), (1, 1))
        self.assertEqual(yogg_saron.heals_during_holds({}, rooms, heals, {2, 4, 5}), (0, 0))

    def test_a_heal_passes_over_a_held_mate_only_when_it_is_lower_held_and_in_heal_distance(self):
        healer = (0.0, 0.0, 0.0)
        self.assertTrue(yogg_saron.held_passed_over(healer, 80.0, [(15.0, 0.0, 0.0, 40.0)]))
        self.assertFalse(yogg_saron.held_passed_over(healer, 30.0, [(15.0, 0.0, 0.0, 40.0)]))
        self.assertFalse(yogg_saron.held_passed_over(healer, 90.0, [(15.0, 0.0, 0.0, 75.0)]))
        self.assertFalse(yogg_saron.held_passed_over(healer, 80.0, [(30.0, 30.0, 0.0, 40.0)]))
        self.assertFalse(yogg_saron.held_passed_over(healer, 80.0, []))

    def test_a_ray_hit_reads_the_cast_that_pinned_the_bot_and_whether_it_was_cut(self):
        casts = [(1000, 1500, 686), (5000, 8800, 982)]
        self.assertEqual(yogg_saron.cast_pinning(casts, [], 11000, 1500), (982, False))
        self.assertEqual(yogg_saron.cast_pinning(casts, [9000], 11000, 1500), (982, True))
        self.assertIsNone(yogg_saron.cast_pinning(casts[:1], [], 5000, 1500))
        self.assertIsNone(yogg_saron.cast_pinning(casts, [], 900, 1500))

    def test_a_cast_still_running_at_the_end_reads_when_it_began(self):
        casting = [(50000, 0), (54000, 982), (56000, 982), (59500, 982), (61000, 0)]
        self.assertEqual(yogg_saron.cast_at_end(casting, 60000), (982, 6.0))
        self.assertIsNone(yogg_saron.cast_at_end(casting[:1], 60000))
        self.assertIsNone(yogg_saron.cast_at_end([], 60000))

    def test_exit_timing_reads_the_decision_and_the_surfacing(self):
        def row(t, x, z):
            return [t, 5, x, 0.0, z]

        walk = [row(53000, 0.0, 240.0), row(55000, 10.0, 240.0), row(57000, 20.0, 240.0)]
        self.assertEqual(yogg_saron.exit_timing(walk + [row(57500, 20.0, 330.0)], 54000, 60000, None),
                         (6.0, 2.5, 20.0, False))
        self.assertEqual(yogg_saron.exit_timing(walk + [row(60100, 20.0, 330.0)], 54000, 60000, 63000),
                         (6.0, None, 20.0, True))
        self.assertEqual(yogg_saron.exit_timing(walk + [row(57500, 20.0, 330.0)], 54000, 60000, 90000),
                         (6.0, 2.5, 20.0, False))
        self.assertEqual(yogg_saron.exit_timing(walk, 54000, 60000, None), (6.0, None, None, False))

    def test_diminish_power_reads_one_stack_per_crusher_and_multiplies(self):
        auras = [{"t": 1000, "sp": 64145, "d": 7, "s": 100}, {"t": 2000, "sp": 64145, "d": 7, "s": 200},
                 {"t": 3000, "sp": 64145, "d": 7, "s": 100, "r": 1}, {"t": 1500, "sp": 1, "d": 7, "s": 300}]
        windows = yogg_saron.source_windows(auras, 64145, 9000)
        self.assertEqual(sorted(windows[7]), [(1000, 3000), (2000, 9000)])
        self.assertEqual(yogg_saron.stacks_at(windows[7], 2500), 2)
        self.assertEqual(yogg_saron.stacks_at(windows[7], 500), 0)
        self.assertAlmostEqual(yogg_saron.diminished_damage(windows[7], 2000, 4000, 1000), (0.8 ** 2 + 0.8) / 2)
        self.assertIsNone(yogg_saron.diminished_damage(windows[7], 4000, 4000))

    def test_carried_ms_reads_until_the_last_stack_drops(self):
        windows = [(1000, 3000), (2000, 5200)]
        self.assertEqual(yogg_saron.carried_ms(windows, 1500, 9000), 4000)
        self.assertEqual(yogg_saron.carried_ms(windows, 1500, 4000), 2500)
        self.assertEqual(yogg_saron.carried_ms([], 1500, 4000), 0)

    def test_power_break_episodes_split_on_crusher_and_a_new_claim_after_out(self):
        spans = {7: [("none", 0, 1000), ("walk 101", 1000, 3000), ("hit 101", 3000, 4000), ("out 101", 4000, 5000),
                     ("walk 101", 5000, 6000), ("out 101", 6000, 7000), ("hit 202", 7000, 8000), ("none", 8000, 9000)]}
        self.assertEqual(yogg_saron.power_break_episodes(spans),
                         [(7, 101, 1000, 5000, {"walk", "hit", "out"}), (7, 101, 5000, 7000, {"walk", "out"}),
                          (7, 202, 7000, 8000, {"hit"})])

    def test_spread_line_reads_median_p10_p90_and_extremes(self):
        self.assertEqual(yogg_saron.spread_line([3.0, 1.0, 2.0]), "median 2.0 (p10 1.0, p90 2.0, 1.0-3.0)")
        self.assertEqual(yogg_saron.spread_line([4.0]), "median 4.0 (p10 4.0, p90 4.0, 4.0-4.0)")

    def test_cast_windows_split_on_the_samples_casting_the_spell(self):
        def row(t, spell):
            return [t, 9, 0.0, 0.0, 0.0, 0.0, 100.0, 0, 0, 0, 0, spell]

        rows = [row(0, 0), row(1000, 64059), row(2000, 64059), row(3000, 0), row(4000, 64059)]
        self.assertEqual(yogg_saron.cast_windows(rows, 64059), [(1000, 2000), (4000, 4000)])
        self.assertEqual(yogg_saron.cast_windows([row(0, 1)], 64059), [])

    def test_a_walk_to_the_brain_reads_its_speed_and_the_time_it_stood(self):
        def row(t, x, z=240.0, o=0.0):
            return [t, 9, x, 0.0, z, o]

        states = [(0, "fighting"), (1000, "tobrain"), (5000, "atbrain"), (6000, "tobrain")]
        rows = [row(1000, 0.0), row(2000, 10.0), row(3000, 10.0), row(4000, 20.0), row(5000, 30.0)]
        # the open tobrain at the end never arrived, so it is no walk
        self.assertEqual(yogg_saron.walk_speeds(states, rows), [(4.0, 30.0, 1.0)])
        self.assertEqual(yogg_saron.walk_speeds([(0, "tobrain")], rows), [])

    def test_a_bot_is_on_the_brain_once_it_stops_in_the_brain_room_holding_it(self):
        brain = 77

        def row(t, x, target, moving):
            return [t, 9, x, -27.85, 237.5, 0.0, 100.0, 100.0, target, moving]

        rows = [row(1000, 1980.0, brain, 0), row(3000, 2040.0, brain, 0), row(4000, 1990.0, brain, 1),
                row(5000, 1985.0, 5, 0), row(6000, 1985.0, brain, 0)]
        # before the door, too far out, still walking and on something else all miss
        self.assertEqual(yogg_saron.brain_arrival(rows, 2000, brain), 6000)
        self.assertIsNone(yogg_saron.brain_arrival(rows, 7000, brain))

    def test_only_a_turn_while_standing_below_counts_as_a_spin(self):
        def row(t, x, z, o):
            return [t, 9, x, 0.0, z, o]

        rows = [row(0, 0.0, 240.0, 1.13), row(250, 0.0, 240.0, 4.79), row(500, 0.0, 240.0, 1.13),
                row(750, 5.0, 240.0, 4.79), row(1000, 5.0, 330.0, 1.13), row(1250, 5.0, 240.0, 1.2)]
        # the third turn walked, the fourth was up on the platform, the last was too small
        self.assertEqual(yogg_saron.facing_flips(rows, 300.0), 2)

    def test_a_res_counts_against_insane_only_on_a_corpse_with_no_sanity(self):
        casts = [(10000, 1, 2), (20000, 1, 3), (30000, 1, 4)]
        deaths = [(5000, 2, False), (15000, 3, True), (25000, 4, False)]
        insane = [(1000, 2), (16000, 2), (31000, 9)]
        self.assertEqual(yogg_saron.res_into_insane(casts, deaths, insane),
                         [(10000, 1, 2, 6.0), (30000, 1, 4, None)])

    def test_aura_seconds_clip_to_the_window_and_close_what_is_still_up(self):
        rows = [(0, 1, False), (4000, 1, True), (2000, 2, False), (9000, 3, False)]
        # 1: 1-4 s, 2: 2-10 s, 3: 9-10 s inside a 1-10 s window
        self.assertEqual(yogg_saron.aura_seconds(rows, 1000, 10000), 12.0)

    def test_decided_outside_counts_decisions_past_the_radius(self):
        rows = {1: [[0, 1, 0.0, 0.0], [5000, 1, 60.0, 0.0]], 2: [[0, 2, 10.0, 0.0]], 3: []}
        # 1 decided at 6 s from 60 yd out, 2 from 10 yd, 3 has no row to read
        self.assertEqual(yogg_saron.decided_outside({1: 6000, 2: 6000, 3: 6000}, rows, (0.0, 0.0), 50.0), 1)
        self.assertEqual(yogg_saron.decided_outside({1: 4000}, rows, (0.0, 0.0), 50.0), 0)

    def test_swings_in_gaze_count_taunts_since_the_turn_onto_that_victim(self):
        victims = {7: [(0, 100), (1000, 200), (2000, 200), (3000, 200)], 8: [(0, 300)]}
        gazes = [(1500, 5500)]
        swings = [(3500, 7, 200), (6000, 8, 300)]
        # a taunt before the turn onto 200 does not count, one after it does; the second swing is
        # outside the gaze
        self.assertEqual(yogg_saron.swings_in_gaze(swings, gazes, [(500, 7)], victims), (1, 0))
        self.assertEqual(yogg_saron.swings_in_gaze(swings, gazes, [(500, 7), (2500, 7)], victims), (1, 1))
        self.assertEqual(yogg_saron.swings_in_gaze(swings, gazes, [(2500, 8)], victims), (1, 0))

    def test_keepers_read_off_the_passives_in_script_order(self):
        self.assertEqual(yogg_saron.keepers_from_auras([62702, 62670, 62670, 12345]), ["Freya", "Thorim"])
        self.assertEqual(yogg_saron.keepers_from_auras([]), [])

    def test_drain_life_spans_pair_each_apply_with_its_remove(self):
        rows = [(1000, 7, 1, 0), (1300, 8, 2, 0), (1400, 7, 1, 1), (6300, 8, 2, 1), (9000, 7, 3, 0)]
        # 7 on 1 cut after 400 ms, 8 on 2 ran its 5 s, 7 on 3 never closed
        self.assertEqual(yogg_saron.drain_life_spans(rows), [400, 5000])
        self.assertEqual(yogg_saron.drain_life_channels(rows), [(1000, 7, 400), (1300, 8, 5000)])

    def test_idle_kicker_needs_the_kick_ready_and_the_channel_in_reach_all_through(self):
        # a 10-15 s channel against a 6 s, 25 yd kick, 6 yd slack
        self.assertTrue(yogg_saron.idle_kicker([1000], 6000, 25.0, 10000, 15000, [10.0, 20.0, 31.0, 12.0]))
        # still cooling down from 5 s, or kicked inside it
        self.assertFalse(yogg_saron.idle_kicker([5000], 6000, 25.0, 10000, 15000, [10.0] * 4))
        self.assertFalse(yogg_saron.idle_kicker([12000], 6000, 25.0, 10000, 15000, [10.0] * 4))
        # out of reach once, dead or unseen once, or never probed
        self.assertFalse(yogg_saron.idle_kicker([], 6000, 25.0, 10000, 15000, [10.0, 32.0, 10.0, 10.0]))
        self.assertFalse(yogg_saron.idle_kicker([], 6000, 25.0, 10000, 15000, [10.0, None, 10.0, 10.0]))
        self.assertFalse(yogg_saron.idle_kicker([], 6000, 25.0, 10000, 15000, []))

    def test_lock_overlap_counts_only_the_part_inside_the_window(self):
        spans = [(50000, 52000, "Bladestorm"), (38060, 44090, "Bladestorm"), (1000, 2000, "Killing Spree")]
        seconds, names = yogg_saron.lock_overlap(spans, 39102, 43988)
        self.assertAlmostEqual(seconds, 4.886)
        self.assertEqual(names, ["Bladestorm"])
        self.assertEqual(yogg_saron.lock_overlap(spans, 3000, 30000), (0.0, []))

    def test_exits_under_lock_flag_a_lock_up_between_the_decision_and_the_cast_end(self):
        spans = {1: [(38060, 44090, "Bladestorm")], 2: [(10000, 16000, "Killing Spree")],
                 4: [(25000, 31000, "Bladestorm")]}
        decisions = [(1, 39102, 45000), (2, 20000, 30000), (3, 20000, 30000), (4, 20000, 30000), (1, 60000, 70000)]
        # 1 spun from before it decided, 2's spree was over first, 3 had none, 4 spun after deciding,
        # 1's next exit was clean
        self.assertEqual(yogg_saron.exits_under_lock(decisions, spans),
                         [(1, 39102, "Bladestorm"), (4, 20000, "Bladestorm")])

    def test_handback_summary_groups_by_holder_kind_and_keeps_never_apart(self):
        classes = {1: 2, 2: 6, 3: 3, 4: 11, 5: 1, 9: 2}
        kinds = [yogg_saron.holder_kind(guid, {9}, classes) for guid in (1, 2, 3, 4, 5, 9)]
        self.assertEqual(kinds, ["taunt dragger", "taunt dragger", "hunter", "taunt dragger", "other", "tank"])
        handbacks = [("taunt dragger", 8.0), ("hunter", 1.0), ("taunt dragger", 2.0), ("taunt dragger", None),
                     ("tank", 0.0), ("hunter", 3.0), ("other", None)]
        self.assertEqual(yogg_saron.handback_summary(handbacks),
                         [("taunt dragger", 3, 5.0, 1), ("hunter", 2, 2.0, 0), ("tank", 1, 0.0, 0),
                          ("other", 1, None, 1)])

    def test_tank_on_drag_counts_fresh_living_tank_targets_while_a_dragger_holds_and_the_pull_back(self):
        def row(t, guid, victim, hp=50.0):
            return [t, guid, 0.0, 0.0, 0.0, 0.0, hp, 0.0, victim]

        mark = [row(1000, 7, 2), row(2000, 7, 3), row(3000, 7, 3), row(4000, 7, 1), row(9000, 7, 1)]
        tanks = {1: [row(1900, 1, 7), row(2950, 1, 7)], 5: [row(2000, 5, 7, hp=0.0), row(3000, 5, 0)]}
        self.assertEqual(yogg_saron.tank_on_drag(mark, tanks, {2, 3}, 1500, 8000), ({1}, True))
        self.assertEqual(yogg_saron.tank_on_drag(mark, tanks, {2, 3}, 1500, 3500), ({1}, False))
        stale = {1: [row(1000, 1, 7)]}
        self.assertEqual(yogg_saron.tank_on_drag(mark, stale, {2, 3}, 1500, 8000), (set(), False))

    def test_feint_hits_counts_hits_and_deaths_inside_a_feint_span_only(self):
        spans = [(1000, 7000, "feint"), (20000, 25000, "cloak of shadows")]
        hits = [(1500, False), (7000, True), (9000, True), (21000, False)]
        self.assertEqual(yogg_saron.feint_hits(hits, spans), (4, 2, 2, 1))
        self.assertEqual(yogg_saron.feint_hits([], spans), (0, 0, 0, 0))
        self.assertEqual(yogg_saron.feint_hits(hits, []), (4, 0, 2, 0))

    def test_burst_by_level_splits_on_the_platform_from_below_and_skips_unsampled(self):
        casts = [(1, 12292, 1000, 330.0), (2, 12472, 2000, 240.0), (3, 1719, 3000, None), (4, 3045, 4000, 241.0)]
        self.assertEqual(yogg_saron.burst_by_level(casts), (2, [(1, 12292, 1000)]))
        self.assertEqual(yogg_saron.burst_by_level([]), (0, []))

    def test_melee_constrictor_split_reads_only_platform_melee_busy_before_the_grab(self):
        def row(t, z, target, dealt):
            return [t, 1, 0.0, 0.0, z, 0.0, 100.0, 0, target, 0, 0, 0, dealt]

        rows = {
            # switched and kept dealing
            1: [row(7500, 330.0, 600, 100), row(9500, 330.0, 600, 200), row(10500, 330.0, 500, 200),
                row(12500, 330.0, 500, 400)],
            # switched and dealt nothing
            2: [row(7500, 330.0, 600, 100), row(9500, 330.0, 600, 300), row(10500, 330.0, 500, 300),
                row(12500, 330.0, 500, 300)],
            # kept its own target
            3: [row(7500, 330.0, 600, 0), row(9500, 330.0, 600, 50), row(12500, 330.0, 600, 150)],
            # dealt nothing before the grab, so not busy
            4: [row(7500, 330.0, 0, 100), row(9500, 330.0, 0, 100), row(10500, 330.0, 500, 100)],
            # in the brain room
            5: [row(7500, 240.0, 700, 0), row(9500, 240.0, 700, 90), row(10500, 240.0, 700, 120)],
        }
        split = yogg_saron.melee_constrictor_split(rows, 10000, 13000, {500})
        self.assertEqual(dict(split), {"hit": 1, "walked": 1, "stayed": 1})

    def test_kicks_before_channel_count_only_kicks_just_ahead_of_that_guardians_drain(self):
        opens = [(10000, 7), (20000, 8)]
        # 7 kicked 100 ms early, 7 kicked during, 8 kicked 400 ms early, 9 never drained
        kicks = [(9900, 7), (10500, 7), (19600, 8), (5000, 9)]
        self.assertEqual(yogg_saron.kicks_before_channel(kicks, opens), 1)
        self.assertEqual(yogg_saron.kicks_before_channel(kicks, opens, window_ms=500), 2)
        self.assertEqual(yogg_saron.kicks_before_channel([], opens), 0)

    def test_kick_ages_time_the_first_kick_inside_each_cut_channel(self):
        channels = [(1000, 7, 800), (3000, 8, 5000), (9000, 7, 2600), (20000, 9, 1500)]
        # 7's first channel cut at 0.8 s, 8 ran full, 7's second cut by the 2.6 s kick, nobody kicked 9
        kicks = [(1800, 7), (4000, 8), (11600, 7), (11700, 7)]
        self.assertEqual(yogg_saron.kick_ages(kicks, channels), [800, 2600])
        self.assertEqual(yogg_saron.kick_ages([], channels), [])

    def test_guardians_on_counts_fresh_rows_aimed_at_the_tank_over_the_floor(self):
        victims = {10: [[1000, 10, 0, 0, 0, 0, 80.0, 0, 5]],
                   11: [[1000, 11, 0, 0, 0, 0, 20.0, 0, 5]],
                   12: [[1000, 12, 0, 0, 0, 0, 90.0, 0, 6]],
                   13: [[-2000, 13, 0, 0, 0, 0, 90.0, 0, 5]]}
        self.assertEqual(yogg_saron.guardians_on(victims, 5, 1500), 2)
        self.assertEqual(yogg_saron.guardians_on(victims, 5, 1500, 30.0), 1)
        self.assertEqual(yogg_saron.guardians_on(victims, 6, 1500), 1)
        # 13's only row is too old to say where it is now
        self.assertEqual(yogg_saron.guardians_on(victims, 5, 3000), 0)

    def test_pile_takes_compare_the_taker_with_the_lightest_other_living_tank(self):
        def row(t, hp, victim):
            return [t, 0, 0, 0, 0, 0, hp, 0, victim]
        victims = {10: [row(1000, 90.0, 5), row(2000, 90.0, 5), row(3000, 90.0, 5), row(4000, 90.0, 5)],
                   11: [row(1500, 100.0, 77), row(2500, 100.0, 6)],
                   12: [row(3000, 100.0, 77), row(3500, 100.0, 5)],
                   13: [row(9000, 100.0, 6)]}
        tanks = {5: [row(0, 100.0, 0)], 6: [row(0, 100.0, 0)]}
        self.assertEqual(yogg_saron.pile_takes(victims, tanks, 8000),
                         [(1000, 5, 0, 0, 0, 0), (2500, 6, 0, 1, 0, 172), (3500, 5, 1, 1, 172, 172)])
        tanks[6] = [row(0, 100.0, 0), row(3000, 0.0, 0)]
        self.assertEqual(yogg_saron.pile_takes(victims, tanks, 8000),
                         [(1000, 5, 0, 0, 0, 0), (2500, 6, 0, 1, 0, 172)])

    def test_loose_takes_read_every_switch_off_a_raider_against_the_lightest_other_tank(self):
        def row(t, hp, victim):
            return [t, 0, 0, 0, 0, 0, hp, 0, victim]
        victims = {10: [row(1000, 100.0, 0), row(2000, 100.0, 77), row(3000, 100.0, 5), row(4000, 100.0, 77),
                        row(5000, 100.0, 6), row(6000, 100.0, 5)],
                   11: [row(when, 100.0, 6) for when in range(1000, 6000, 1000)],
                   12: [row(1000, 100.0, 77), row(2000, 5.0, 5)]}
        tanks = {5: [row(0, 100.0, 0)], 6: [row(0, 100.0, 0)]}
        self.assertEqual(yogg_saron.loose_takes(victims, tanks, 8000), [(3000, 5, 0, 172, 6), (5000, 6, 172, 0, 5)])
        self.assertEqual(yogg_saron.loose_takes(victims, tanks, 4000), [(3000, 5, 0, 172, 6)])
        tanks[7] = [row(0, 100.0, 0)]
        self.assertEqual(yogg_saron.loose_takes(victims, tanks, 4000), [(3000, 5, 0, 0, 7)])

    def test_heavier_takes_count_those_made_while_the_lighter_tank_could_not_taunt(self):
        takes = [(3000, 5, 0, 172, 6), (5000, 6, 172, 0, 5), (7000, 6, 172, 0, 5), (8000, 6, 172, 172, 5)]
        casts = {5: {62124: [1000], 31789: [6500]}}
        kits = {5: yogg_saron.PILE_SHARE_KITS[2], 6: yogg_saron.PILE_SHARE_KITS[11]}
        self.assertEqual(yogg_saron.heavier_takes(takes, casts, kits, {}), {6: (2, 1)})
        self.assertEqual(yogg_saron.PILE_SHARE_KITS[6], {56222: yogg_saron.TAUNT_COOLDOWN_MS})

    def test_pile_side_reads_the_pile_against_the_heaviest_other(self):
        self.assertEqual(yogg_saron.pile_side({5: 172, 6: 100, 7: 64}, 5), "heavier")
        self.assertEqual(yogg_saron.pile_side({5: 172, 6: 100, 7: 64}, 7), "lighter")
        self.assertEqual(yogg_saron.pile_side({5: 100, 6: 100}, 6), "tied")
        self.assertEqual(yogg_saron.pile_side({5: 100}, 5), "alone")
        self.assertEqual(yogg_saron.pile_side({5: 100, 6: 0}, 0), "off a pile")
        self.assertEqual(yogg_saron.pile_side({5: 100, 6: 0}, None), "off a pile")

    def test_ranged_pile_damage_credits_each_step_to_the_pile_its_target_sat_on(self):
        def row(t, hp, victim, dealt=0):
            return [t, 0, 0, 0, 0, 0, hp, 0, victim, 0, 0, 0, dealt]
        victims = {10: [row(when, 100.0, 5) for when in (1000, 2000, 3000)],
                   11: [row(when, 50.0, 6) for when in (1000, 2000, 3000)]}
        tanks = {5: [row(0, 100.0, 0)], 6: [row(0, 100.0, 0)]}
        ranged = {20: [row(1000, 100.0, 10, 0), row(2000, 100.0, 11, 50000), row(3000, 100.0, 11, 80000),
                       row(4000, 100.0, 11, 90000)],
                  21: [row(1000, 100.0, 99, 0), row(2000, 100.0, 10, 10000)]}
        self.assertEqual(yogg_saron.ranged_pile_damage(ranged, victims, tanks, 1000, 4000),
                         {"heavier": 50000, "lighter": 30000})
        tanks[6] = [row(0, 100.0, 0), row(1500, 0.0, 0)]
        self.assertEqual(yogg_saron.ranged_pile_damage(ranged, victims, tanks, 1000, 4000),
                         {"heavier": 50000, "off a pile": 30000})

    def test_form_gaps_skip_a_death_strip_and_end_at_the_next_death(self):
        rows = [(1000, True), (3000, False), (5000, True), (9000, True), (9200, False), (12000, True)]
        self.assertEqual(yogg_saron.form_gaps(rows, [9300], 20000), [(1000, 3000), (5000, 9200), (12000, 20000)])
        self.assertEqual(yogg_saron.form_gaps([(1000, True), (8000, False)], [6000], 20000), [(1000, 6000)])
        self.assertEqual(yogg_saron.form_gaps([(1000, True), (8000, False)], [1300], 20000), [])

    def test_phase_seconds_split_a_gap_across_phases_and_skip_phase_0(self):
        spans = [(0, 0, 2000), (1, 2000, 6000), (2, 6000, 10000)]
        self.assertEqual(yogg_saron.phase_seconds([(1000, 7000), (9000, 12000)], spans), {1: 4.0, 2: 2.0})

    def test_pile_weight_counts_empowered_stacks_and_skips_weakened_guardians(self):
        self.assertEqual(yogg_saron.guardian_weight(100.0), 172)
        self.assertEqual(yogg_saron.guardian_weight(95.0), 172)
        self.assertEqual(yogg_saron.guardian_weight(34.9), 64)
        self.assertEqual(yogg_saron.guardian_weight(5.0), 10)
        victims = {10: [[1000, 10, 0, 0, 0, 0, 100.0, 0, 5]],
                   11: [[1000, 11, 0, 0, 0, 0, 30.0, 0, 5]],
                   12: [[1000, 12, 0, 0, 0, 0, 9.9, 0, 5]],
                   13: [[1000, 13, 0, 0, 0, 0, 100.0, 0, 6]],
                   14: [[-2000, 14, 0, 0, 0, 0, 100.0, 0, 5]]}
        self.assertEqual(yogg_saron.pile_weight(victims, 5, 1500), 172 + 64)
        self.assertEqual(yogg_saron.pile_weight(victims, 6, 1500), 172)
        self.assertEqual(yogg_saron.lighter_split([(0, 172), (172, 172), (236, 172), (64, 10)]), (1, 1, 2))

    def test_pile_spot_gap_reads_the_assigned_spot_or_the_nearest(self):
        north, south = (spot for _, spot in yogg_saron.PHASE_3_PILE_SPOTS)
        rows = [[1000, 0, north[0] + 1.0, north[1], 0, 0, 90.0], [2000, 0, north[0], north[1] + 2.0, 0, 0, 90.0],
                [3000, 0, south[0], south[1], 0, 0, 0.0], [9000, 0, north[0] + 3.0, north[1], 0, 0, 90.0]]
        name, gap = yogg_saron.pile_spot_gap(rows, 0, 5000, None)
        self.assertEqual(name, "north")
        self.assertAlmostEqual(gap, 1.5)
        name, gap = yogg_saron.pile_spot_gap(rows, 0, 5000, "south")
        self.assertEqual(name, "south")
        self.assertGreater(gap, 13.0)
        self.assertIsNone(yogg_saron.pile_spot_gap(rows, 3000, 5000, None))

    def test_taunt_bounced_reads_the_victim_after_the_window(self):
        rows = [[1000, 9, 0, 0, 0, 0, 90.0, 0, 5], [3000, 9, 0, 0, 0, 0, 90.0, 0, 6],
                [5500, 9, 0, 0, 0, 0, 90.0, 0, 5]]
        tanks = {5, 6}
        # 4 s after the taunt it's on 6, which is a bounce for 5 and a hold for 6.
        self.assertTrue(yogg_saron.taunt_bounced(rows, 5, 1200, tanks))
        self.assertFalse(yogg_saron.taunt_bounced(rows, 6, 1200, tanks))
        # A non-tank victim is a loose Guardian, not a bounce, and no row after the taunt says nothing.
        self.assertFalse(yogg_saron.taunt_bounced([[1000, 9, 0, 0, 0, 0, 90.0, 0, 7]], 6, 500, tanks))
        self.assertFalse(yogg_saron.taunt_bounced(rows, 6, 6000, tanks))

    def test_taunts_run_short_counts_a_fade_far_off_the_tank_and_who_paid(self):
        tanks = {5, 6}
        rows = {9: [[1000, 9, 0.0, 0.0, 0, 0, 90.0, 0, 7], [3500, 9, 20.0, 0.0, 0, 0, 90.0, 0, 5]],
                8: [[1000, 8, 0.0, 0.0, 0, 0, 90.0, 0, 7], [3500, 8, 36.0, 0.0, 0, 0, 90.0, 0, 5]],
                5: [[1000, 5, 40.0, 0.0, 0, 0, 90.0, 0, 9]], 6: [[1000, 6, 40.0, 0.0, 0, 0, 90.0, 0, 8]]}
        taunts = [(1000, 5, 9), (1000, 5, 8)]
        hits = [(3900, 9, 7), (4100, 8, 6)]
        self.assertEqual(yogg_saron.taunts_run_short(taunts, rows, tanks, hits, [(3950, 7)]), (1, 0, 1, 1))
        chained = taunts + [(3200, 6, 9)]
        walked = {**rows, 9: rows[9] + [[5800, 9, 40.0, 0.0, 0, 0, 90.0, 0, 6]]}
        self.assertEqual(yogg_saron.taunts_run_short(chained, walked, tanks, [], []), (1, 1, 0, 0))
        loose = {**rows, 9: [[1000, 9, 0.0, 0.0, 0, 0, 90.0, 0, 7], [3500, 9, 20.0, 0.0, 0, 0, 90.0, 0, 7]]}
        self.assertEqual(yogg_saron.taunts_run_short(taunts, loose, tanks, hits, []), (0, 0, 0, 0))

    def test_fresh_on_raider_counts_raider_time_until_a_tank_first_holds_it(self):
        tanks, raiders = {5, 6}, {7, 8}
        rows = [[0, 9, 0, 0, 0, 0, 100.0, 0, 0], [4000, 9, 0, 0, 0, 0, 100.0, 0, 7],
                [5000, 9, 0, 0, 0, 0, 100.0, 0, 30], [6000, 9, 0, 0, 0, 0, 100.0, 0, 8],
                [7500, 9, 0, 0, 0, 0, 100.0, 0, 5], [9000, 9, 0, 0, 0, 0, 100.0, 0, 7]]
        self.assertEqual(yogg_saron.fresh_on_raider(rows, tanks, raiders, 20000), (2500, True))
        self.assertEqual(yogg_saron.fresh_on_raider(rows, tanks, raiders, 6500), (1500, False))
        self.assertEqual(yogg_saron.fresh_on_raider(rows[:2], tanks, raiders, 20000), (0, False))

    def test_killed_by_fresh_skips_a_guardian_a_tank_already_held(self):
        tanks = {5, 6}
        rows = {9: [[0, 9, 0, 0, 0, 0, 100.0, 0, 7]],
                10: [[0, 10, 0, 0, 0, 0, 100.0, 0, 5], [3000, 10, 0, 0, 0, 0, 100.0, 0, 8]]}
        deaths = [(2000, 7, 9), (4000, 8, 10), (4500, 5, 9), (9000, 8, 9), (2500, 7, 77)]
        self.assertEqual(yogg_saron.killed_by_fresh(deaths, rows, tanks, 8000), [(2000, 7, 9)])

    def test_return_taunts_need_a_mark_still_on_a_dragger_released_within_the_return(self):
        rows = {9: [[0, 9, 0, 0, 0, 0, 100.0, 0, 7]], 10: [[0, 10, 0, 0, 0, 0, 100.0, 0, 8]],
                11: [[0, 11, 0, 0, 0, 0, 100.0, 0, 5]]}
        releases = [(1000, 7), (1000, 8)]
        taunts = [(3000, 9), (9500, 10), (3000, 11), (500, 9), (4000, 77)]
        self.assertEqual(yogg_saron.return_taunt_times(taunts, rows, releases), [3000])
        self.assertEqual(yogg_saron.return_taunt_times(taunts, rows, releases, waits={8: [1500]}), [3000, 9500])

    def test_spawns_at_returns_splits_spawns_by_a_return_taunt_at_their_wake(self):
        born = {9: 0, 10: 20000, 11: 40000, 12: 58000}
        returns = [3000, 30500, 50500]
        deaths = [(6000, 7, 9), (7000, 8, 9), (13000, 6, 9), (25000, 7, 10), (45000, 8, 11), (61000, 7, 12)]
        near, rest = yogg_saron.spawns_at_returns(born, returns, deaths, 60000)
        self.assertEqual(near, (1, 1, 2))
        self.assertEqual(rest, (2, 2, 2))

    def test_draggers_killed_counts_a_guardian_kill_inside_the_look_after_a_release_up_to_the_stop(self):
        releases = [(1000, 7), (1000, 8), (1000, 6), (20000, 5)]
        deaths = [(9000, 7, 9), (14000, 8, 9), (5000, 6, 77), (4000, 3, 9), (25000, 5, 9)]
        self.assertEqual(yogg_saron.draggers_killed(releases, deaths, {9}, 24000), 1)
        self.assertEqual(yogg_saron.draggers_killed(releases, deaths, {9}, 30000), 2)

    def test_stasis_release_needs_a_non_tank_first_victim_inside_the_stasis(self):
        tanks, owners = {5}, {70: 7, 50: 5}

        def rows(*victims):
            return [[1000 + 1000 * index, 9, 0, 0, 0, 0, 100.0, 0, victim] for index, victim in enumerate(victims)]

        self.assertEqual(yogg_saron.stasis_release(rows(0, 0, 7, 7), tanks, owners), (3000, 7))
        self.assertEqual(yogg_saron.stasis_release(rows(0, 70, 70), tanks, owners), (2000, 70))
        self.assertIsNone(yogg_saron.stasis_release(rows(0, 0, 0, 0, 7), tanks, owners))
        self.assertIsNone(yogg_saron.stasis_release(rows(0, 5, 7), tanks, owners))
        self.assertIsNone(yogg_saron.stasis_release(rows(0, 50, 7), tanks, owners))
        self.assertIsNone(yogg_saron.stasis_release(rows(7, 7, 7), tanks, owners))
        self.assertIsNone(yogg_saron.stasis_release(rows(0, 7), tanks, owners))

    def test_shed_openings_needs_a_raider_victim_the_line_and_a_ready_taunt(self):
        def row(t, guid, x, hp, victim):
            return [t, guid, x, 0.0, 0, 0, hp, 0, victim]
        rows = {5: [row(0, 5, 0.0, 90.0, 0), row(3000, 5, 0.0, 60.0, 0), row(6000, 5, 0.0, 80.0, 0)],
                9: [row(1000, 9, 20.0, 100.0, 7), row(4000, 9, 15.0, 100.0, 7)],
                10: [row(3500, 10, 10.0, 100.0, 7)],
                11: [row(1000, 11, 10.0, 100.0, 6)],
                12: [row(9500, 12, 10.0, 100.0, 7)]}
        always = lambda at, guardian, mine: True  # noqa: E731
        self.assertEqual(yogg_saron.shed_openings(500, 5, rows, {9, 10, 11, 12}, {7, 8}, always), {9: 1000})
        late = lambda at, guardian, mine: at >= 4000  # noqa: E731
        self.assertEqual(yogg_saron.shed_openings(500, 5, rows, {9, 10, 11, 12}, {7, 8}, late), {})
        self.assertEqual(yogg_saron.shed_openings(500, 5, rows, {9}, {7}, always, line=95.0), {})

    def test_drag_spans_runs_from_the_claim_to_the_release_plus_the_return(self):
        notes = [{"t": 1000, "g": 7, "txt": "claim"}, {"t": 1000, "g": 7, "txt": "taunt"},
                 {"t": 1100, "g": 8, "txt": "claim"}, {"t": 2000, "g": 9, "txt": "claim"},
                 {"t": 3000, "g": 8, "txt": "missed"}, {"t": 11000, "g": 7, "txt": "release"},
                 {"t": 40000, "g": 9, "txt": "release"}]
        taunts = [(1010, 7, 50), (1200, 8, 51), (2000, 9, 52), (9000, 7, 53)]
        self.assertEqual(dict(yogg_saron.drag_spans(notes, taunts)),
                         {50: [(1000, 19000)], 51: [(1100, 3000)], 52: [(2000, 25000)]})
        self.assertEqual(dict(yogg_saron.drag_spans(notes, taunts, waits={7: [12000], 9: [60000]})),
                         {50: [(1000, 28000)], 51: [(1100, 3000)], 52: [(2000, 25000)]})

    def test_return_end_runs_a_held_return_past_its_wait(self):
        self.assertEqual(yogg_saron.return_end(1000, []), 9000)
        self.assertEqual(yogg_saron.return_end(1000, [500, 10000]), 9000)
        self.assertEqual(yogg_saron.return_end(1000, [2000]), 18000)
        self.assertEqual(yogg_saron.return_wait(1000, [500, 9000, 9500]), 9000)

    def test_held_returns_times_each_wait_to_a_tank_taunt_off_its_dragger(self):
        rows = {9: [[0, 9, 0, 0, 0, 0, 100.0, 0, 7]], 10: [[0, 10, 0, 0, 0, 0, 100.0, 0, 8]],
                11: [[0, 11, 0, 0, 0, 0, 100.0, 0, 6]]}
        waits = [(1000, 7), (1000, 8), (1000, 6)]
        taunts = [(6000, 9), (500, 10), (30000, 10), (9000, 11)]
        deaths = [(4000, 8, 10), (9500, 6, 11)]
        self.assertEqual(yogg_saron.held_returns(waits, taunts, rows, deaths), [(5000, False), (None, True),
                                                                                 (8000, False)])

    def test_taunt_takeovers_count_a_tank_to_raider_flip_after_a_taunt_and_its_kills(self):
        def own(guid, *victims):
            return [[1000 * index, guid, 0, 0, 0, 0, 100.0, 0, victim] for index, victim in enumerate(victims)]

        rows = {9: own(9, 0, 5, 5, 5, 7), 10: own(10, 5, 5, 5, 8), 11: own(11, 0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 7),
                12: own(12, 5, 5, 5, 5, 5, 5, 5, 7)}
        taunts = {9: [1000], 10: [500], 11: [1000], 12: [6000]}
        hits = {9: [2500], 10: [200], 12: [6500]}
        deaths = [(4100, 7, 9), (3500, 8, 10), (20000, 7, 11), (8000, 7, 12)]
        self.assertEqual(yogg_saron.taunt_takeovers(rows, taunts, hits, {5}, {7, 8}, deaths, 60000), (3, 2, 2, 1))
        self.assertEqual(yogg_saron.taunt_takeovers(rows, taunts, hits, {5}, {7, 8}, deaths, 3500), (1, 0, 0, 1))

    def test_deferred_tank_deaths_ties_a_death_to_the_last_deferral_on_that_tank(self):
        defers = [(1000, "Tank", 48), (6000, "Tank", 41), (6500, "Other", 44)]
        deaths = [(9000, "Tank"), (9500, "Other"), (30000, "Tank")]
        self.assertEqual(yogg_saron.deferred_tank_deaths(defers, deaths),
                         [(9000, "Tank", 6000, 41), (9500, "Other", 6500, 44)])
        self.assertEqual(yogg_saron.deferred_tank_deaths([], deaths), [])

    def test_spot_bands_split_inside_the_station_the_taunt_reach_and_beyond(self):
        self.assertEqual(yogg_saron.spot_bands([5.0, 15.0, 20.0, 31.0]), (0.5, 0.25, 0.25))
        self.assertEqual(yogg_saron.spot_bands([]), (0.0, 0.0, 0.0))

    def test_ray_hit_movers_names_the_last_walk_and_the_dodgers_that_tried(self):
        moves = [(500, "yogg-saron body detour action", True), (1500, "avoid aoe", False),
                 (2500, "yogg-saron phase 2 spacing action", False), (2600, "avoid aoe", True),
                 (2700, "reach spell", True), (4500, "yogg-saron portal walk", True)]
        mover, tried = yogg_saron.ray_hit_movers(moves, 3000)
        self.assertEqual(mover, "reach spell")
        self.assertEqual(tried, {"avoid aoe": True, "yogg-saron phase 2 spacing action": False})
        self.assertEqual(yogg_saron.ray_hit_movers(moves, 1000), ("yogg-saron body detour action", {}))
        self.assertEqual(yogg_saron.ray_hit_movers([], 3000), ("-", {}))

    def test_ray_walk_in_skips_the_dodges_and_reads_back_four_seconds(self):
        walks = [(500, "yogg-saron move to enter portal action", 1.0, 2.0), (2000, "reach spell", 3.0, 4.0),
                 (3500, "yogg-saron phase 2 spacing action", 5.0, 6.0), (3700, "avoid aoe", 7.0, 8.0)]
        self.assertEqual(yogg_saron.ray_walk_in(walks, 4000), (2000, "reach spell", 3.0, 4.0))
        self.assertEqual(yogg_saron.ray_walk_in(walks, 4400), (2000, "reach spell", 3.0, 4.0))
        self.assertEqual(yogg_saron.ray_walk_in(walks[:1], 4400), (500, "yogg-saron move to enter portal action",
                                                                   1.0, 2.0))
        self.assertIsNone(yogg_saron.ray_walk_in(walks[:1], 4600))
        self.assertIsNone(yogg_saron.ray_walk_in(walks[2:], 4000))

    def test_ray_hit_channel_reads_only_a_still_bots_channel(self):
        spells = {75: "Auto Shot", 47450: "Heroic Strike", 53023: "Mind Sear", 49050: "Aimed Shot"}

        def rows(*samples):
            return [[t, 1, 0.0, 0.0, 330.0, 0.0, 100, 100, 0, moving, 0, spell] for t, moving, spell in samples]

        self.assertEqual(yogg_saron.ray_hit_channel(rows((0, 0, 75), (200, 0, 53023), (400, 0, 53023)), spells),
                         "Mind Sear")
        self.assertIsNone(yogg_saron.ray_hit_channel(rows((0, 0, 75), (200, 0, 75), (400, 0, 47450)), spells))
        self.assertIsNone(yogg_saron.ray_hit_channel(rows((0, 0, 53023), (200, 1, 53023), (400, 0, 0)), spells))
        self.assertIsNone(yogg_saron.ray_hit_channel([], spells))

    def test_ray_hit_cause_ranks_the_grip_and_the_casts_before_the_walk(self):
        self.assertEqual(yogg_saron.ray_hit_cause(True, "cast", None, "reach spell", True), "grabbed")
        self.assertEqual(yogg_saron.ray_hit_cause(False, "cast", None, "reach spell", True), "casting")
        self.assertEqual(yogg_saron.ray_hit_cause(False, None, "Mind Sear", "reach spell", True), "channelling")
        self.assertEqual(yogg_saron.ray_hit_cause(False, None, None, "reach spell", True), "walked in by reach spell")
        self.assertEqual(yogg_saron.ray_hit_cause(False, None, None, None, True), "dodge too late")
        self.assertEqual(yogg_saron.ray_hit_cause(False, None, None, None, False), "standing")

    def test_guardian_power_splits_full_and_weakened(self):
        self.assertEqual(yogg_saron.guardian_power_shares([100.0, 95.0, 50.0, 9.9]), (0.5, 0.25))
        self.assertEqual(yogg_saron.guardian_power_shares([]), (0.0, 0.0))

    def test_ranged_station_steps_off_a_live_crusher(self):
        self.assertEqual(yogg_saron.ranged_station([]), ("ranged spot", yogg_saron.PHASE_3_RANGED_SPOT))
        # the leftover Crusher of 2026-10-06, 7.3 yd from the ranged spot: -15 is 17.4 yd off it, +15 4.9
        self.assertEqual(yogg_saron.ranged_station([(2019.9, -11.7)])[0], "-30")
        # nothing clears two Crushers this close, so the furthest from the nearer one
        name, _ = yogg_saron.ranged_station([(2019.9, -11.7), (2017.0, -37.0)])
        self.assertEqual(name, "+30")

    def test_nova_gaps_measure_consecutive_deaths(self):
        self.assertEqual(yogg_saron.nova_gaps([13819, 10000, 15686]), [3819, 1867])
        self.assertEqual(yogg_saron.nova_gaps([5000]), [])

    def test_beacon_splash_takes_guardians_inside_the_radius_of_any_caster(self):
        casters = [(1996.0, 0.5), (1995.3, 2.4)]
        others = {7: (2001.5, -16.3), 8: (2010.0, -16.0), 9: (1975.5, 21.2)}
        self.assertEqual(yogg_saron.beacon_splash(casters, others), [7])
        self.assertEqual(yogg_saron.beacon_splash(casters, others, 22.0), [7, 8])
        self.assertEqual(yogg_saron.beacon_splash([], others), [])

    def test_guardian_spawn_ignores_the_teleport_at_the_wipe(self):
        self.assertEqual(yogg_saron.guardian_spawn(467199, [467308, 542783]), 467308)
        self.assertEqual(yogg_saron.guardian_spawn(467199, [466900]), 466900)
        self.assertEqual(yogg_saron.guardian_spawn(456153, [542781]), 456153)
        self.assertEqual(yogg_saron.guardian_spawn(456153, []), 456153)

    def test_skull_ticks_read_what_the_victim_was_doing(self):
        rows = {1: [[0, 1, 0, 0, 0, 0, 100, 0, 0, 1], [2000, 1, 0, 0, 0, 0, 100, 0, 55, 0]],
                2: [[0, 2, 0, 0, 0, 0, 100, 0, 0, 0]]}
        states = yogg_saron.skull_tick_states([(1000, 1), (2500, 1), (1000, 2), (1000, 3)], rows)
        self.assertEqual(states, {"walking": 1, "still with a target": 1, "still without": 1})

    def test_a_taunt_is_down_for_eight_seconds_after_its_last_cast(self):
        casts = [1000, 20000]
        self.assertFalse(yogg_saron.cooling_since(casts, [], 500, 8000))
        self.assertTrue(yogg_saron.cooling_since(casts, [], 8999, 8000))
        self.assertFalse(yogg_saron.cooling_since(casts, [], 9000, 8000))
        self.assertTrue(yogg_saron.cooling_since(casts, [], 20000, 8000))

    def test_a_tank_is_out_of_taunts_only_when_its_whole_kit_cools(self):
        paladin = yogg_saron.TANK_TAUNT_KITS[2]
        casts = {62124: [1000], 31789: [5000]}
        self.assertFalse(yogg_saron.taunts_cooling(casts, paladin, 500))
        self.assertTrue(yogg_saron.taunts_cooling(casts, paladin, 6000))
        self.assertFalse(yogg_saron.taunts_cooling(casts, paladin, 9500))
        self.assertTrue(yogg_saron.taunts_cooling({355: [1000]}, yogg_saron.TANK_TAUNT_KITS[1], 8000))
        self.assertFalse(yogg_saron.taunts_cooling({56222: [1000]}, yogg_saron.TANK_TAUNT_KITS[6], 2000))
        self.assertFalse(yogg_saron.taunts_cooling({}, {}, 2000))

    def test_a_vigilance_reset_frees_the_warriors_taunt(self):
        warrior = yogg_saron.TANK_TAUNT_KITS[1]
        casts = {355: [1000]}
        self.assertTrue(yogg_saron.taunts_cooling(casts, warrior, 3000, {355: [500]}))
        self.assertFalse(yogg_saron.taunts_cooling(casts, warrior, 3000, {355: [2000]}))
        self.assertTrue(yogg_saron.taunts_cooling(casts, warrior, 3000, {355: [4000]}))

    def test_phase_one_ends_where_phase_two_starts(self):
        spans = [(1, 0, 157629), (2, 157629, 644303), (1, 644303, 648355)]
        self.assertEqual(yogg_saron.phase1_end(spans), 157629)

    def test_a_lost_opening_mark_does_not_make_the_wipe_tail_phase_one(self):
        # Sara respawns after a wipe and the latch goes back to 1, which is all that is left when the
        # trace never recorded the phase 1 it opened on.
        spans = [(2, 131198, 181581), (1, 181581, 181753)]
        self.assertEqual(yogg_saron.phase1_end(spans), 131198)

    def test_a_pull_that_never_left_phase_one(self):
        self.assertEqual(yogg_saron.phase1_end([(1, 0, 90000)]), 90000)
        self.assertIsNone(yogg_saron.phase1_end([]))

    def test_back_to_back_pairs_only_neighbours_inside_the_window(self):
        # The 2026-09-16 wipe: a same-tick pair on the melee, a 2.5 s pair on the station, then a gap.
        deaths = [(70800, 17.9), (44556, 6.2), (44573, 2.3), (68300, 16.1), (78300, 3.3)]
        self.assertEqual(yogg_saron.back_to_back(deaths),
                         [((44556, 6.2), (44573, 2.3)), ((68300, 16.1), (70800, 17.9))])
        self.assertEqual(yogg_saron.back_to_back([(0, 1.0)]), [])

    def test_kill_kind_reads_how_many_bots_were_on_the_guardian(self):
        # The 2026-09-16 17:25 pull: a focus kill, a Guardian nobody was on, and the earlier split.
        self.assertEqual(yogg_saron.kill_kind(22, 23), "focus")
        self.assertEqual(yogg_saron.kill_kind(1, 23), "splash")
        self.assertEqual(yogg_saron.kill_kind(0, 23), "splash")
        self.assertEqual(yogg_saron.kill_kind(10, 23), "split")

    def test_interpolate_puts_a_running_bot_between_its_snapshots(self):
        self.assertEqual(yogg_saron.interpolate((0, 0.0, 0.0), (200, 4.0, 2.0), 50), (1.0, 0.5))
        self.assertEqual(yogg_saron.interpolate((0, 3.0, 4.0), None, 50), (3.0, 4.0))

    def test_lower_neighbour_takes_the_lowest_low_guardian_in_chain_range(self):
        dying = (1, 0.0, 0.0, 1.8)
        others = [dying, (2, 13.8, 0.0, 0.9), (3, 5.0, 0.0, 12.0), (4, 30.0, 0.0, 0.5), (5, 2.0, 0.0, 45.0)]
        # 1789581096 at 1:13.582: the one at 0.9% 13.8 yd away, not the dying one, not one out of range.
        self.assertEqual(yogg_saron.lower_neighbour(dying, others), (2, 0.9, 13.8))
        self.assertIsNone(yogg_saron.lower_neighbour(dying, [dying, (5, 2.0, 0.0, 45.0), (6, 1.0, 0.0, 0.0)]))

    def test_home_ground_is_the_station_band_or_the_leash(self):
        self.assertTrue(yogg_saron.home_ground("ranged", 22.8))
        self.assertFalse(yogg_saron.home_ground("heal", 27.3))
        self.assertTrue(yogg_saron.home_ground("melee", 6.1))
        self.assertFalse(yogg_saron.home_ground("tank", 9.4))

    def test_came_back_needs_the_run_to_get_out_first(self):
        series = [(0, 10.0), (200, 18.0), (400, None), (600, 17.5), (800, 15.0), (1000, 14.0), (1200, 19.0)]
        self.assertEqual(yogg_saron.came_back(series), (800, 0.4))
        # Never past the trigger radius: a bot still standing in it has not come back.
        self.assertEqual(yogg_saron.came_back([(0, 10.0), (200, 12.0)]), (None, 0.0))
        self.assertEqual(yogg_saron.came_back([(0, 10.0), (200, 20.0), (400, 19.0)]), (None, 0.0))

    def test_merge_spans_folds_one_channel_seen_on_many_raiders(self):
        # One Diminish Power channel lands on every raider a few ms apart, so the per-raider windows
        # overlap. A break and re-cast is a real gap and stays two spans.
        spans = [(1200, 5000), (1000, 5000), (1100, 4990), (6500, 9000), (9000, 9500)]
        self.assertEqual(yogg_saron.merge_spans(spans), [(1000, 5000), (6500, 9500)])
        self.assertEqual(yogg_saron.merge_spans([]), [])

    def test_group_runs_splits_on_a_missed_snapshot_gap_and_drops_blips(self):
        # Snapshots every ~250 ms; a tentacle sampled once in between splits the run, and a lone empty
        # snapshot is not a window.
        stamps = [1000, 1250, 1500, 1750, 2000, 2250, 2500, 2750, 4000, 9000]
        self.assertEqual(yogg_saron.group_runs(stamps, 600, 1500), [(1000, 2750)])
        self.assertEqual(yogg_saron.group_runs(stamps, 600, 0), [(1000, 2750), (4000, 4000), (9000, 9000)])
        self.assertEqual(yogg_saron.group_runs([], 600, 0), [])

    def test_target_split_reads_a_pack_and_a_spread(self):
        self.assertEqual(yogg_saron.target_split([7, 7, 7, 7]), (1, 1.0))
        self.assertEqual(yogg_saron.target_split([7, 7, 8, 9]), (3, 0.5))

    def test_separation_is_the_smaller_angle_either_way_round(self):
        self.assertAlmostEqual(yogg_saron.separation((0, 0), (1, 0), (0, 1)), 90.0)
        self.assertAlmostEqual(yogg_saron.separation((0, 0), (1, 0), (-1, 0)), 180.0)
        # -170 and 170 degrees are 20 apart, not 340.
        self.assertAlmostEqual(yogg_saron.separation((0, 0), (-1, -0.176327), (-1, 0.176327)), 20.0, places=3)

    def test_facing_away_puts_the_source_outside_the_front_half(self):
        # Yogg due east of a bot at the origin.
        self.assertFalse(yogg_saron.facing_away(0.0, (0, 0), (10, 0)))
        self.assertFalse(yogg_saron.facing_away(math.radians(80), (0, 0), (10, 0)))
        self.assertTrue(yogg_saron.facing_away(math.radians(100), (0, 0), (10, 0)))
        self.assertTrue(yogg_saron.facing_away(math.pi, (0, 0), (10, 0)))

    def test_target_kind_sorts_the_phase_3_targets(self):
        self.assertEqual(yogg_saron.target_kind(0, None), "none")
        self.assertEqual(yogg_saron.target_kind(5, yogg_saron.NPC_IMMORTAL_GUARDIAN), "guardian")
        self.assertEqual(yogg_saron.target_kind(5, yogg_saron.NPC_CORRUPTOR_TENTACLE), "tentacle")
        self.assertEqual(yogg_saron.target_kind(5, yogg_saron.NPC_YOGG_SARON), "yogg")
        self.assertEqual(yogg_saron.target_kind(5, 1234), "other")


class DuplicateDeaths(unittest.TestCase):
    """Yogg's Insane kills its owner when it comes off, and dying takes it off."""

    class FakeTrace:
        def __init__(self, deaths):
            self.deaths = deaths

        def of(self, *events):
            return list(self.deaths)

    def test_a_blow_and_the_real_killer_become_one_record(self):
        trace = self.FakeTrace([
            {"t": 322890, "g": 7, "killer": 7, "blow": [99, 457]},
            {"t": 322891, "g": 7, "killer": 99},
        ])
        folded = death_records(trace)
        self.assertEqual(len(folded), 1)
        self.assertEqual(folded[0]["killer"], 99)
        self.assertEqual(folded[0]["blow"], [99, 457])

    def test_a_wipe_keeps_its_cause(self):
        trace = self.FakeTrace([
            {"t": 614012, "g": 7, "killer": 7, "cause": "reset"},
            {"t": 614013, "g": 7, "killer": 7, "cause": "self"},
        ])
        self.assertEqual([d["cause"] for d in death_records(trace)], ["reset"])
        self.assertEqual(combat_deaths(trace), [])

    def test_a_real_second_death_is_kept(self):
        trace = self.FakeTrace([
            {"t": 475069, "g": 7, "killer": 99, "blow": [99, 30984]},
            {"t": 478045, "g": 7, "killer": 99, "blow": [99, 30663]},
        ])
        self.assertEqual(len(death_records(trace)), 2)

    def test_the_fold_leaves_the_record_it_read_alone(self):
        first = {"t": 10, "g": 7, "killer": 7, "blow": [99, 1]}
        death_records(self.FakeTrace([first, {"t": 11, "g": 7, "killer": 99}]))
        self.assertEqual(first["killer"], 7)


class OwnBlows(unittest.TestCase):
    """A killing blow from the victim itself: a fall, lava or .die, or a tick it cast on itself."""

    def test_a_self_cast_tick_is_named_by_its_spell(self):
        death = {"g": 5, "blow": [5, 544], "rewind": [[100, 9, 64545, 3104], [226809, 9, 64545, 3104],
                                                       [226809, 5, 62188, 544]]}
        self.assertTrue(own_blow(death))
        self.assertEqual(own_blow_spell(death), 62188)

    def test_a_fall_after_an_earlier_tick_names_none(self):
        self.assertEqual(own_blow_spell({"g": 5, "blow": [5, 30000], "rewind": [[100, 5, 62188, 544]]}), 0)
        self.assertEqual(own_blow_spell({"g": 5, "blow": [5, 544], "rewind": [[100, 5, 62188, 544],
                                                                               [200, 9, 64545, 3104]]}), 0)
        self.assertEqual(own_blow_spell({"g": 5, "blow": [5, 39878]}), 0)

    def test_a_blow_from_someone_else_is_not_an_own_blow(self):
        death = {"g": 5, "blow": [9, 544], "rewind": [[200, 5, 62188, 544]]}
        self.assertFalse(own_blow(death))
        self.assertEqual(own_blow_spell(death), 0)
        self.assertFalse(own_blow({"g": 5, "cause": "self"}))


class ShortRows(unittest.TestCase):
    """Columns 8 to 11 arrived in v8, so an older row raises if one is read without checking."""

    def test_the_flame_leviathan_frame_survives_a_pre_v8_row(self):
        snap = {"t": 0, "u": [[1, 1.0, 2.0, 3.0, 0.4, 100.0], [2, 5.0, 6.0, 0.0, 0.1, 80.0]]}
        frame = flame_leviathan.Frame(snap, {1: flame_leviathan.BOSS_ENTRY, 2: flame_leviathan.SIEGE}, set())
        self.assertEqual(frame.boss, (1.0, 2.0, 0.4, 0))
        self.assertEqual(frame.hulls[2], (5.0, 6.0, 80.0, flame_leviathan.SIEGE, 0, None, 0.1))

    def test_idle_windows_ignore_a_row_with_no_target_column(self):
        trace = rich()
        for snap in trace.of("snap"):
            snap["u"] = [r[:6] for r in snap["u"]]
        self.assertEqual(idle_windows(trace, 1), [])


class PoolChanges(unittest.TestCase):
    LEDGER = "`dmg.hp` reads as the health the hit landed on"

    def load(self, records: list) -> Trace:
        roster = [{"g": guid, "n": f"Bot{guid}", "r": "melee"} for guid in range(1, 5)]
        rows = [{"e": "hdr", "v": 19, "boss": "pools", "roster": roster}] + records
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "631_1_pools_1796650000.ndjson"
            path.write_text("\n".join(json.dumps(row) for row in rows) + "\n", encoding="utf-8")
            return Trace(path)

    def trace(self, resized: bool) -> Trace:
        rows = []
        for guid in range(1, 5):
            rows.append({"t": -500, "e": "unit", "g": guid, "n": f"Bot{guid}", "mhp": 10000})
            if resized:
                rows.append({"t": 0, "e": "mhp", "g": guid, "mhp": 13000})
            rows += [{"t": 100 * hit + guid, "e": "dmg", "s": 99, "d": guid, "sp": 0, "a": 520,
                      "hp": 100.0 - 4.0 * hit} for hit in range(20)]
        return self.load(rows)

    def failed(self, trace: Trace) -> list:
        return [label for label, count, _ in verify_checks(trace) if count]

    def test_a_pair_spanning_a_pool_change_is_not_read(self):
        rows = []
        for guid in range(1, 5):
            rows.append({"t": -500, "e": "unit", "g": guid, "n": f"Bot{guid}", "mhp": 12500})
            for pair in range(60):
                start, after = 1000 * pair + guid, 99.6
                if pair % 4:
                    rows += [{"t": start - 400, "e": "mhp", "g": guid, "mhp": 10000},
                             {"t": start + 50, "e": "mhp", "g": guid, "mhp": 12500}]
                    after = 79.6
                rows += [{"t": start, "e": "dmg", "s": 99, "d": guid, "sp": 0, "a": 50, "hp": 100.0},
                         {"t": start + 100, "e": "dmg", "s": 99, "d": guid, "sp": 0, "a": 50, "hp": after}]
        self.assertNotIn(self.LEDGER, self.failed(self.load(rows)))

    def test_a_pool_row_names_its_guid(self):
        trace = self.load([{"t": 0, "e": "mhp", "g": 7, "mhp": 9000}])
        self.assertIn("every guid referenced is named", self.failed(trace))

    def test_the_pool_follows_the_mhp_rows(self):
        trace = self.trace(True)
        trace.pools[1].append((5000, 9000))
        self.assertEqual([trace.maxhp_at(1, when) for when in (-100, 0, 4999, 5000)], [10000, 13000, 13000, 9000])
        self.assertEqual(trace.maxhp_at(7, 0), None)

    def test_hits_are_read_against_the_pool_of_their_time(self):
        self.assertNotIn(self.LEDGER, self.failed(self.trace(True)))

    def test_the_first_sight_pool_alone_drifts(self):
        self.assertIn(self.LEDGER, self.failed(self.trace(False)))


class Idle(unittest.TestCase):
    def found(self, extra: list) -> list:
        # Target held from 0 to 30 s, casts at 2 s and 5 s: quiet for 25 s from 5 s, not from 0.
        rows = [{"e": "hdr", "v": 12, "boss": "idle", "roster": [{"g": 1, "n": "Still", "r": "ranged"}]}]
        rows += [{"t": when, "e": "snap", "u": [[1, 0.0, 0.0, 0.0, 0.0, 100.0, 100.0, 99, 0, 0, 0, 0]]}
                 for when in range(0, 30001, 1000)]
        rows += [{"t": when, "e": "cast", "s": 1, "sp": 100, "tgt": 99} for when in (2000, 5000)]
        with tempfile.TemporaryDirectory() as folder:
            path = pathlib.Path(folder) / "603_4_idle_1789500000.ndjson"
            path.write_text("\n".join(json.dumps(row) for row in rows + extra) + "\n", encoding="utf-8")
            return idle_windows(Trace(path), 10000)

    def test_the_window_starts_where_the_silence_did(self):
        self.assertEqual(self.found([]), [{"guid": 1, "start": 5000, "quiet": 25000}])

    def test_an_untargeted_proc_does_not_break_the_silence(self):
        proc = {"t": 15000, "e": "cast", "s": 1, "sp": 12536, "tgt": 0, "tr": 1}
        self.assertEqual(self.found([proc]), [{"guid": 1, "start": 5000, "quiet": 25000}])

    def test_a_targeted_proc_does(self):
        proc = {"t": 15000, "e": "cast", "s": 1, "sp": 20267, "tgt": 99, "tr": 1}
        self.assertEqual(self.found([proc]), [{"guid": 1, "start": 15000, "quiet": 15000}])


class Renderers(unittest.TestCase):
    """Every printing entry point, against a fixture carrying one of every record.

    These do not check what is printed - they check that it prints. An undefined name inside a
    renderer is invisible to every test of the pure functions under it, and this is what catches it.
    """

    def run_quiet(self, call):
        buffer = io.StringIO()
        with contextlib.redirect_stdout(buffer), contextlib.redirect_stderr(io.StringIO()):
            call()
        return buffer.getvalue()

    def test_every_renderer_runs(self):
        trace = rich()
        calls = {
            "show_bot": lambda: timeline.show_bot(trace, "Bulwark"),
            "show_track": lambda: timeline.show_track(trace, "Bulwark"),
            "show_notes": lambda: timeline.show_notes(trace),
            "show_notes_prefix": lambda: timeline.show_notes(trace, "fixture."),
            "show_stalls": lambda: stuck.show_stalls(trace, 1000),
            "show_idle": lambda: stuck.show_idle(trace, 1),
            "show_vetoes": lambda: stuck.show_vetoes(trace),
            "show_clump": lambda: space.show_clump(trace, 10.0),
            "show_clump_during": lambda: space.show_clump(trace, 10.0, "fixture.phase=2"),
            "show_clump_never_held": lambda: space.show_clump(trace, 10.0, "fixture.phase=9"),
            "show_verify": lambda: verify.show_verify(trace),
            "show_coverage": lambda: coverage.show_coverage(trace),
            "show_coverage_by_bot": lambda: coverage.show_coverage(trace, None, True),
            "show_probes": lambda: probes.show_probes(trace),
            "show_probes_key": lambda: probes.show_probes(trace, "fixture.phase"),
            "show_probes_during": lambda: probes.show_probes(trace, None, "fixture.phase=1"),
            "summarise": lambda: deathreport.summarise(trace),
            "show_death": lambda: deathreport.show_death(trace, 0),
            "show_threat": lambda: space.show_threat(trace),
            "show_threat_entry": lambda: space.show_threat(trace, 33999),
            "show_moves": lambda: space.show_moves(trace, None, "entry:33999"),
            "show_moves_action": lambda: space.show_moves(trace, "flee", "entry:33999", "15"),
            "show_moves_unknown_anchor": lambda: space.show_moves(trace, None, "NO_SUCH_ANCHOR"),
            "show_where_death": lambda: space.show_where(trace, "death", "entry:33999"),
            "show_where_cast": lambda: space.show_where(trace, "cast:100", "entry:33999", "15"),
            "show_where_bad_spec": lambda: space.show_where(trace, "nonsense", "entry:33999"),
            "show_validity": lambda: validity.show_validity(trace),
            "show_validity_hardmode": lambda: validity.show_validity(trace, None, True),
            **{f"flame_leviathan --{flag}": (lambda show=show: show(Trace(FULL_V13)))
               for flag, _, show in flame_leviathan.SECTIONS},
            "hodir banner": lambda: hodir.show_banner(Trace(FULL_V13)),
            **{f"hodir --{flag}": (lambda show=show: show(Trace(FULL_V13)))
               for flag, _, show in hodir.SECTIONS},
        }
        for name, call in calls.items():
            with self.subTest(renderer=name):
                self.assertTrue(self.run_quiet(call), f"{name} printed nothing")

    def test_the_ones_that_answer_on_stderr_still_return(self):
        trace = rich()
        self.assertEqual(self.run_quiet(lambda: timeline.show_bot(trace, "Nobody")), "")
        self.assertEqual(self.run_quiet(lambda: timeline.show_track(trace, "Nobody")), "")
        self.run_quiet(lambda: deathreport.show_death(trace, 99))

    def test_the_smoke_test_catches_a_broken_renderer(self):
        def broken():
            print(undefined_name)  # noqa: F821

        with self.assertRaises(NameError):
            self.run_quiet(broken)

    def test_a_renderer_survives_a_trace_with_nothing_in_it(self):
        with tempfile.TemporaryDirectory() as folder:
            bare = pathlib.Path(folder) / "603_4_bare_1789500000.ndjson"
            bare.write_text(json.dumps({"e": "hdr", "v": 12, "boss": "bare", "roster": []}) + "\n",
                            encoding="utf-8")
            trace = Trace(bare)
            for call in (lambda: timeline.show_notes(trace),
                         lambda: stuck.show_vetoes(trace),
                         lambda: stuck.show_idle(trace, 1000),
                         lambda: space.show_threat(trace),
                         lambda: deathreport.summarise(trace)):
                self.run_quiet(call)


class DuringScope(unittest.TestCase):
    @staticmethod
    def args(**given):
        views = {view: None for view in postmortem.DURING_VIEWS}
        return argparse.Namespace(during="fixture.phase=2", **{**views, **given})

    def test_a_view_that_would_read_the_whole_pull_refuses_it(self):
        self.assertTrue(postmortem.ignores_during(self.args(stalls=6000)))

    def test_every_view_that_scopes_takes_it_even_given_bare(self):
        # --probes and --moves arrive as "" and --threat as 0 when named without a value
        for view, bare in (("probes", ""), ("where", "death"), ("moves", ""), ("threat", 0), ("clump", 10.0)):
            with self.subTest(view=view):
                self.assertFalse(postmortem.ignores_during(self.args(**{view: bare})))


class RichFixture(unittest.TestCase):
    """The thin coverage fixture leaves most invariants iterating an empty list."""

    def test_every_check_passes_on_a_trace_that_exercises_them(self):
        failed = [name for name, count, _ in verify_checks(rich()) if count]
        self.assertEqual(failed, [])

    def test_the_combat_checks_are_actually_reached(self):
        trace = rich()
        self.assertTrue(trace.of("dmg"))
        self.assertTrue(trace.of("death"))
        self.assertTrue(trace.of("move"))
        self.assertTrue(trace.of("veto"))
        self.assertTrue(trace.of("aura"))
        self.assertTrue(trace.of("haz"))

    def test_a_blow_with_no_damage_row_is_caught(self):
        trace = rich()
        victims = {death["g"] for death in trace.of("death")}
        trace.records = [rec for rec in trace.records
                         if not (rec.get("e") == "dmg" and rec.get("d") in victims)]
        failed = [name for name, count, _ in verify_checks(trace) if count]
        self.assertIn("every blow has a damage row behind it", failed)

    def test_a_blow_from_the_victim_needs_no_damage_row(self):
        # .die on yourself, falls and lava never reach the combat log
        trace = rich()
        death = trace.of("death")[0]
        death["blow"] = [death["g"], 9000]
        trace.records = [rec for rec in trace.records
                         if not (rec.get("e") == "dmg" and rec.get("d") == death["g"])]
        failed = [name for name, count, _ in verify_checks(trace) if count]
        self.assertNotIn("every blow has a damage row behind it", failed)

        buffer = io.StringIO()
        with contextlib.redirect_stdout(buffer):
            deathreport.death_block(trace, death, 0, True)
        self.assertIn("killed by its own blow: .die, a fall or lava", buffer.getvalue())

    def test_a_blow_from_a_spell_the_victim_cast_on_itself_names_the_spell(self):
        trace = rich()
        trace.spells[62188] = "Biting Cold"
        death = trace.of("death")[0]
        death["blow"] = [death["g"], 1087]
        death["rewind"] = [[1500, 4294967400, 104, 12000], [1890, death["g"], 62188, 1087]]
        buffer = io.StringIO()
        with contextlib.redirect_stdout(buffer):
            deathreport.death_block(trace, death, 0, True)
        self.assertIn("killed by its own Biting Cold 62188\n", buffer.getvalue())
        self.assertNotIn("own blow", buffer.getvalue())

    def test_a_script_kill_by_another_unit_names_its_killer(self):
        trace = rich()
        death = trace.of("death")[0]
        killer = next(guid for guid in trace.names if guid != death["g"])
        death.pop("blow", None)
        death["killer"] = killer
        death["cause"] = "script"
        failed = [name for name, count, _ in verify_checks(trace) if count]
        self.assertNotIn("a death carries a blow or a cause, never both", failed)

        buffer = io.StringIO()
        with contextlib.redirect_stdout(buffer):
            deathreport.death_block(trace, death, 0, True)
        self.assertIn(f"killed by {trace.name(killer)} through a script", buffer.getvalue())

    def test_a_death_written_twice_is_caught(self):
        trace = rich()
        death = trace.of("death")[0]
        at = trace.records.index(death)
        trace.records.insert(at + 1, {**death, "t": death["t"] + 1})
        failed = [name for name, count, _ in verify_checks(trace) if count]
        self.assertIn("no death is recorded twice", failed)

    def test_a_dealt_column_going_backwards_is_caught(self):
        trace = rich()
        snaps = trace.of("snap")
        for row in snaps[-1]["u"]:
            row[11] = 0
        failed = [name for name, count, _ in verify_checks(trace) if count]
        self.assertIn("cumulative `dealt` never decreases", failed)


class ReaderProcesses(unittest.TestCase):
    def test_two_beside_raids_and_eight_without(self):
        with tempfile.TemporaryDirectory() as folder, mock.patch("os.cpu_count", return_value=32):
            with mock.patch.object(corpus, "SERVER_LOCK", pathlib.Path(folder)):
                self.assertEqual(corpus.readers(), 2)
            with mock.patch.object(corpus, "SERVER_LOCK", pathlib.Path(folder) / "gone"):
                self.assertEqual(corpus.readers(), 8)

    def test_no_script_starts_a_process_per_core(self):
        tools = pathlib.Path(__file__).resolve().parents[2]
        self.assertEqual([path.name for path in sorted(tools.rglob("*.py")) if path != pathlib.Path(__file__).resolve()
                          and "ProcessPoolExecutor()" in path.read_text(encoding="utf-8")], [],
                         "pass raidobs.corpus.readers(): a process per core starves the raid server")


if __name__ == "__main__":
    unittest.main()
