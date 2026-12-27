"""Tests for the Thorim reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic phase 2 pins one tank trade, a Chain Lightning cast from both tanks into slot 2, the waiting tank
on the off-tank spot, the hazards on each tank and a healer's mana; a Sif Blizzard over slot 2 pins the ring
Blizzard section; a second cast from the camp through a stepped slot 0 into slot 2 pins the chains section, and slot 0
solved 36 deg off slot 2 its close-slot count; one lit
orb with a slowed camp bot dying short of its row in the live cone and another on a cone step pins the shelters
section; the same orb over a held ring walk and a ring Blizzard step across the cone dying past reach pins the ring
cone section; that orb with the stepping caster's cast broken and its shelter called 1.2 s late, and the dying walker's
re-target refused by its own walk, pins the reaction section; a cone cast record that hit nobody pins the cone
windows; Sif landing by the camp, one caster stepping out on a broken cast and a rooted bot the cone kills, pins the
Frost Nova section, a chain from the other camp spot onto the stepping caster its camp hops, and a Blizzard step
inside her radius before the root its Blizzard count; a Runic Colossus Smash
over a healer on his
target and one behind him pins the colossus section; orb 1 with two camp walks held until the chain lands pins the
chain wait section; a ring walk held until that chain lands and a ring step released by the cap pin the ring wait
section; that chain cast 0.4 s after its lit orb and a second 1.8 s late killing a camp bot pin the chain timing
section; a camp walk refused for 3 s under the cone and a chain, a short ring stall and the waiting tank's charge
pin the stalled section; a slot 0 bot walked 40 deg off its slot by reach melee and later stepped out pins the drift
section; Thorim's swings on a tank 0.8 s apart with three melee in his front half and 2 s apart with none, then a
Lightning Charge stack that leaves a 1.1 s gap uncut, pin the swings section, and both tanks' holds with a melee start,
a stopped swing, two taunts (one a Hand of Reckoning with its damage rider), an Icy Touch and a Seal of Vengeance proc
its hold line; a corridor with the lever, a Colossus, a Rune Giant and Touch of Dominion pins the gauntlet section, a
Giant last seen at 6% and one still in the last snapshot its death mark, and a guard dead 7 s before the Colossus with
the lead's walks and a smash dodge between them its approach line, dropped while a guard of the other pack lives to
the end; an Opening cast on the lever half a second after the last start-pack mob, with one damage dealer at the gate
when it opened and one 2.5 s late, pins its lever
lines; a ranged bot on the balcony holding Thorim 6 s before its opening hold's release pins the high victim section;
two casts of `thorim.ahead`, one through and one let go, a spike answer, a swing and a strike either side of them and a
tank dead in three hits from 80% pin the heals ahead section;
Thorim 40 yd off the tank spot until +30 s with a swing on a melee, and one lit orb whose cone kills a camp bot that
avoid aoe walked, pin the opening and camp cone sections;
Polymorphs either side of phase 2, a triggered root and a mob's Fear pin the crowd control section; a gauntlet melee
left 3 s without a target
where set behind walked it beside the Giant, then stepped out, with a ranged bot's one-snapshot gap and a set-behind
hold veto, pins the giant sight section; an Iron Ring Guard back at full health on a Felguard while two bots near it
stand without a target, with and without a pet recall naming it and a tank's unreachable step, pins the evade section;
a Soldier following a fled ranged bot onto the rim and left unhurt there until sought pins the start pack section;
a Runic Smash over a tank with no dodge, a melee who charged and was stunned after his dodge, a caster dying on a
Fireball and a healer whose re-target was refused pins the runic smash section; two corridor packs, a melee walked
back out of the smash after its set behind and a ranged crossing, with a guard on the tank half its time in the middle
band, the second pack's Acolyte in it throughout, a melee standing off it and a reach hold veto, pin the corridor
section; two Iron Honor Guards, one dragged within 50 yd of the Rune Giant at his engage, an Acolyte dead before it and
a guard he summons pin the ramp section; a tank backing the Colossus to 10 yd of his doors with one step taken facing
away, the last guard dead and then the tank at the Giant's doors under `thorim.giantclimb`, two damage dealers' gaps
without a target, and one Smash, Charge and Stomp each pin the doors section; the two packs, the Colossus and the
Giant in turn, a melee at the balcony trigger 6 s ahead of the tank, their boots and a caster stunned in a Paralytic
Field pin the pace section; a tank death after the chain death
pins the deaths before it; a Spirit Wolf's Twin Howl before phase 2 and one that pulls him onto it and then its owner
before a tank takes him back pin the pet taunts section; Unbalancing Strikes before and after +85 s, one killing a
tank and one a melee, with healer casts and the strike heal probe before them, pin the strikes section; a healer's
heal on the holder, Cleanse, Smite on Thorim, wand and heal on another while the holder sits under 50%, then a heal
with him at 90%, and a dispel hold veto, pin the holder heals section; a swap at 95%, then a tank death, that tank's
swap at 15% on the holder's 4.8 s old strike and its pickup before it dies again, with the swap hold probe holding
two strikes, pin the takes section; eight Lightning Charge stacks before the trade, the taker's Divine Protection and
a Pain Suppression on it, with a Shield Wall and a Guardian Spirit on a ranged bot before, pin the late holds section,
and the taker's swings, a heal and a dip to 30% the holds section, a druid's Barkskin and Frenzied Regeneration its
openers; that trade without a taunt onto a tank just struck, with and without the holder's Divine Shield, pins the
flips section.
The shared v14 fixture shows every section reads empty elsewhere.
"""
from __future__ import annotations

import contextlib
import io
import json
import math
import pathlib
import sys
import tempfile
import unittest
from concurrent.futures import ThreadPoolExecutor
from unittest import mock

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from bosses import thorim  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

TANK_A = 8801
TANK_B = 8802
MELEE = 8803
RANGED = 8804
HEALER = 8805
THORIM = (1 << 32) | 1
GUARD = (1 << 32) | 2
SOLDIER = (1 << 32) | 32

TANK_SPOT = (2110.75, -252.65)
OFFTANK_SPOT = (2107.25, -252.65)
BOSS = (2115.5, -256.5)
FACING = math.atan2(TANK_SPOT[1] - BOSS[1], TANK_SPOT[0] - BOSS[0])


def snap(t: int) -> dict:
    holder, waiting = (TANK_A, TANK_B) if t < 20000 else (TANK_B, TANK_A)
    melee_hp = 100 if t < 30000 else 0
    units = [
        [THORIM, BOSS[0], BOSS[1], 419.5, FACING, 100 - (t - 1000) / 1000, 0, holder],
        [holder, TANK_SPOT[0], TANK_SPOT[1], 419.44, 0, 90, 0, THORIM],
        [waiting, OFFTANK_SPOT[0], OFFTANK_SPOT[1], 419.37, 0, 95, 0, THORIM],
        [MELEE, 2121.0, -249.0, 419.6, 0, melee_hp, 0, THORIM],
        [RANGED, 2135.0, -265.0, 419.8, 0, 100, 80, THORIM],
    ]
    return {"t": t, "e": "snap", "u": units}


def pull() -> list[dict]:
    roster = [{"g": TANK_A, "n": "Anvil", "r": "tank", "c": 1, "h": 0},
              {"g": TANK_B, "n": "Bulwark", "r": "tank", "c": 2, "h": 0},
              {"g": MELEE, "n": "Cleaver", "r": "melee", "c": 4, "h": 0},
              {"g": RANGED, "n": "Darter", "r": "ranged", "c": 3, "h": 0},
              {"g": HEALER, "n": "Mender", "r": "heal", "c": 5, "h": 0}]
    records = [
        {"e": "hdr", "v": 14, "ts": 1795381228000, "map": 603, "inst": 4, "diff": 1, "boss": "thorim",
         "bin": 1795380000000, "cfg": {"cheats": "", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": roster},
        {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
        {"t": 0, "e": "unit", "g": GUARD, "en": 32874, "n": "Iron Ring Guard"},
        {"t": 0, "e": "spell", "sp": 62331, "n": "Impale"},
        {"t": 0, "e": "pull", "boss": "thorim", "src": "step"},
        {"t": 500, "e": "death", "g": HEALER, "killer": GUARD, "x": 2220.0, "y": -300.0, "z": 412.1,
         "blow": [GUARD, 9000], "rewind": [[500, GUARD, 62331, 9000]]},
        {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
        {"t": 1000, "e": "note", "g": MELEE, "k": "thorim.ringspot", "txt": "slot 2 bearing 44 solved 44"},
        {"t": 2000, "e": "note", "g": RANGED, "k": "thorim.sifjoined", "txt": 1},
        {"t": 10000, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 62602, "a": 4500, "ok": 0, "hp": 90.0},
        {"t": 17000, "e": "move", "g": TANK_B, "k": "point", "ok": 1, "by": "thorim phase 2 positioning action"},
        {"t": 18000, "e": "dmg", "s": THORIM, "d": TANK_A, "sp": 64390, "a": 5000, "ok": 0, "hp": 85.0},
        {"t": 18001, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 64390, "a": 7500, "ok": 0, "hp": 88.0},
        {"t": 18002, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 64390, "a": 11250, "ok": 0, "hp": 70.0},
        {"t": 19000, "e": "aura", "d": TANK_A, "s": THORIM, "sp": 62130, "r": 0, "st": 1, "dur": 15000, "p": 0},
        {"t": 20000, "e": "move", "g": MELEE, "k": "point", "ok": 1, "by": "thorim phase 2 positioning action"},
        {"t": 25000, "e": "move", "g": TANK_A, "k": "point", "ok": 1, "by": "reach melee"},
        {"t": 30000, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 62466, "a": 20000, "ok": 0, "hp": 60.0},
        {"t": 30000, "e": "death", "g": MELEE, "killer": THORIM, "x": 2121.0, "y": -249.0, "z": 419.6,
         "blow": [THORIM, 11250], "rewind": [[30000, THORIM, 64390, 11250]]},
    ]
    records += [snap(t) for t in range(1000, 40001, 1000)]
    records.append({"t": 40000, "e": "end", "out": "kill"})
    return records


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "603_4_thorim_1795381228.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


class Phase2(unittest.TestCase):
    def setUp(self):
        self.text = printed(thorim.show_phase2, load(pull()))

    def test_header_and_hard_mode(self):
        self.assertIn("from 0:01.000, hard mode, 39.0 s on the floor; settled snapshots with a tank holding him 25",
                      self.text)

    def test_chain_lightning_from_the_tanks_into_slot_2(self):
        self.assertIn("casts 1, hits on players 3; on tanks 2 (12k), on slot 0/1/2 0/0/1 (slot 2 11k); "
                      "tank-to-ring hops 1; deaths 1", self.text)

    def test_thorim_spot_and_facing(self):
        self.assertIn("off the tank spot p50 6.1 p90 6.1 yd; facing off the tank-spot axis p50 0.0 p90 0.0 deg, "
                      "over 20 deg 0.0%", self.text)

    def test_trade_and_swap(self):
        self.assertIn("1 tank-to-tank, Thorim moved p50 0.0 p90 0.0 yd across one; strike to swap p50 1.0 max 1.0 s, "
                      "0 unanswered; on a non-tank with a tank up 0.0 s", self.text)

    def test_pickup_at_the_landing(self):
        self.assertIn("pickup            a tank on him at +0.0 s; before it Thorim's melee on non-tanks 0k from 0 swings",
                      self.text)

    def test_healer_mana_and_the_tanks_intake(self):
        records = pull()
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"].append([HEALER, 2135.0, -270.0, 419.8, 0, 100, 80 - (rec["t"] - 1000) / 1000, THORIM])
        records += [{"t": 12000, "e": "heal", "s": HEALER, "d": TANK_A, "sp": 2061, "a": 9000, "oh": 1200,
                     "hp": 90.0},
                    {"t": 13000, "e": "abs", "d": TANK_B, "s": HEALER, "sp": 48066, "a": 3900}]
        text = printed(thorim.show_phase2, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("healers           mana at +0/+60/+120/+180 s 80/-/-/-% (alive 1/-/-/-); on the tanks to the "
                      "first tank death 0.9k/s taken, 0.2k/s healed, 0.1k/s absorbed", text)

    def test_pickup_after_a_loose_landing(self):
        records = pull()
        for rec in records:
            if rec.get("e") == "snap" and rec["t"] <= 3000:
                rec["u"][0][7] = RANGED
        records.append({"t": 2500, "e": "dmg", "s": THORIM, "d": RANGED, "a": 21000, "ok": 0, "hp": 5.0})
        records.sort(key=lambda rec: rec.get("t", -1))
        text = printed(thorim.show_phase2, load(records))
        self.assertIn("pickup            a tank on him at +3.0 s; before it Thorim's melee on non-tanks 21k from 1 swing",
                      text)

    def test_opening_trade_from_the_off_tank_spot(self):
        self.assertIn("opening           first trade +19.0 s, the taker 3.5 yd off the tank spot, Thorim up to 6.1 yd "
                      "off it in the next 8 s; 1.00 %/s over the first 30 s; Heroism -, corridor ranged down -",
                      self.text)

    def test_heroism_against_the_gauntlet_coming_down(self):
        records = pull()
        records += [{"t": 1500, "e": "note", "g": RANGED, "k": "thorim.squad", "txt": "2"},
                    {"t": 4000, "e": "cast", "s": HEALER, "sp": 32182, "tgt": HEALER}]
        text = printed(thorim.show_phase2, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("; Heroism +3.0 s, corridor ranged down +", text)

    def test_waiting_tank_on_the_off_tank_spot(self):
        self.assertIn("offset from the tank spot (-3.5, +0.0) yd, on the holder 0.0%, from Thorim p50 9.1 p90 9.1 yd, "
                      "past 9.0 yd 100.0%; moves: thorim phase 2 positioning action 1, reach melee 1", self.text)

    def test_bridges_ring_and_camp(self):
        self.assertIn("waiting tank within 8 yd of a non-tank body 0.0%, of a ring body 0.0%, of slot 2 0.0%; "
                      "holder of a ring body 0.0%", self.text)
        self.assertIn("off Thorim p50 9.3 yd, in his front arc 100.0%, two slots within 8 yd -, on Thorim to +100 s "
                      "100.0%, moves per ring bot a minute 2.5", self.text)
        self.assertIn("off Thorim p50 21.3 yd, a camp body within 8 yd of a tank 0.0%", self.text)

    def test_hazards_split_by_holder(self):
        self.assertIn("holder / waiting: Blizzard 0 (0k) / 1 (4k), Lightning Charge 1 (20k) / 0 (0k), "
                      "Frost Nova 0 (0k) / 0 (0k)", self.text)
        self.assertIn("100.0% to 61.0%, 1.00 %/s", self.text)

    def test_untouchable_without_the_probe(self):
        self.assertIn("untouchable       no thorim.unreach probe (a build before it); "
                      "held without losing health 0x, 0.0 s", self.text)

    def test_untouchable_flag_and_held_stretch(self):
        records = pull()
        for rec in records:
            if rec.get("e") == "snap" and 5000 <= rec["t"] <= 9000:
                rec["u"][0][5] = 96.0
        records += [
            {"t": 5000, "e": "note", "k": "thorim.unreach", "txt": str(TANK_A)},
            {"t": 6500, "e": "move", "g": TANK_A, "k": "point", "ok": 1, "by": "thorim unreachable step action"},
            {"t": 9000, "e": "note", "k": "thorim.unreach", "txt": "0"},
        ]
        text = printed(thorim.show_phase2, load(records))
        self.assertIn("untouchable       cannot-reach flag 1x, 4.0 s, longest 4.0 s (Anvil 1), 0.0 s of it naming "
                      "someone he was not on; step moves 1, 1 by his victim; held without losing health 1x, 4.0 s; "
                      "+4.0..+8.0 s 96.0% to max 96.0%", text)

    def test_untouchable_flag_left_on_the_waiting_tank(self):
        records = pull() + [
            {"t": 5000, "e": "note", "k": "thorim.unreach", "txt": str(TANK_B)},
            {"t": 6500, "e": "move", "g": TANK_B, "k": "point", "ok": 1, "by": "thorim unreachable step action"},
            {"t": 7500, "e": "move", "g": TANK_A, "k": "point", "ok": 1, "by": "thorim unreachable step action"},
            {"t": 9000, "e": "note", "k": "thorim.unreach", "txt": "0"},
        ]
        text = printed(thorim.show_phase2, load(records))
        self.assertIn("cannot-reach flag 1x, 4.0 s, longest 4.0 s (Bulwark 1), 4.0 s of it naming someone he was not "
                      "on; step moves 2, 1 by his victim", text)

    def test_no_phase_2(self):
        records = [rec for rec in pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_phase2, load(records)))


BUNNY = (1 << 32) | 3
ZONE = (2125.0, -245.0)


def blizzard_pull() -> list[dict]:
    records = pull()
    for rec in records:
        if rec.get("e") != "snap":
            continue
        if 20000 <= rec["t"] <= 25000:
            rec["u"].append([BUNNY, 2130.0, -240.0, 419.5, 0, 100, 0, 0])
        if 20000 <= rec["t"] <= 27000:
            rec["hz"] = [[62602, ZONE[0], ZONE[1], 419.5, 8.0, 1]]
        if rec["t"] >= 28000:
            rec["u"][3][1:3] = [2120.0, -250.0]
    records += [
        {"t": 0, "e": "unit", "g": BUNNY, "en": 32879, "n": "Thorim Controller"},
        {"t": 20500, "e": "note", "g": MELEE, "k": "thorim.ringstep", "txt": "1"},
        {"t": 20600, "e": "move", "g": MELEE, "k": "point", "ok": 1, "by": "thorim sif blizzard action"},
        {"t": 27500, "e": "note", "g": MELEE, "k": "thorim.ringstep", "txt": "0"},
    ]
    records += [{"t": t, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 62602, "a": 4500, "ok": 0, "hp": 90.0}
                for t in (21000, 22000, 23000)]
    return sorted(records, key=lambda rec: rec.get("t", 0))


class RingBlizzard(unittest.TestCase):
    def test_one_blizzard_on_slot_2(self):
        text = printed(thorim.show_blizzard, load(blizzard_pull()))
        self.assertIn("blizzard 1 +19.0..+34.0 s: slot points covered 2 7.0 s; in it Cleaver 7.0 s (1x, longest "
                      "7.0 s, 3 ticks 13k); deaths 0; steps 1 (0 onto the bunny's path ahead, 0 under a zone within "
                      "8 s, 0 across it), stepped 7.0 bot-s, out of reach 7.0 of them, in another slot's jump 0.0; "
                      "walk back p50 0.5 max 0.5 s, 0 ticks on the way", text)
        self.assertIn("all: ring melee in a zone 7.0 bot-s, stays p50 7.0 max 7.0 s, 3 ticks 13k, deaths 0; steps 1 "
                      "(0 onto the bunny's path ahead, 0 under a zone within 8 s, 0 across it), stepped 7.0 bot-s, "
                      "out of reach 7.0, in another slot's jump 0.0; walk back p50 0.5 max 0.5 s, 0 ticks on the way",
                      text)

    def test_stepped_in_another_slots_jump(self):
        records = blizzard_pull()
        records[0]["roster"].append({"g": MELEE_B, "n": "Edge", "r": "melee", "c": 4, "h": 0})
        for rec in records:
            if rec.get("e") == "snap":
                spot = (2127.0, -251.0) if rec["t"] <= 24000 else (2140.0, -265.0)
                rec["u"].append([MELEE_B, spot[0], spot[1], 419.6, 0, 100, 0, THORIM])
        records.append({"t": 1000, "e": "note", "g": MELEE_B, "k": "thorim.ringspot",
                        "txt": "slot 0 bearing 200 solved 200"})
        text = printed(thorim.show_blizzard, load(sorted(records, key=lambda rec: rec.get("t", 0))))
        self.assertIn("stepped 7.0 bot-s, out of reach 7.0 of them, in another slot's jump 4.0;", text)

    def test_a_dead_slots_point_leaves_the_jump(self):
        records = blizzard_pull()
        records[0]["roster"].append({"g": MELEE_B, "n": "Edge", "r": "melee", "c": 4, "h": 0})
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"].append([MELEE_B, 2140.0, -265.0, 419.6, 0, 100 if rec["t"] <= 24000 else 0, 0, THORIM])
        records.append({"t": 1000, "e": "note", "g": MELEE_B, "k": "thorim.ringspot",
                        "txt": "slot 0 bearing 54 solved 54"})
        text = printed(thorim.show_blizzard, load(sorted(records, key=lambda rec: rec.get("t", 0))))
        self.assertIn("stepped 7.0 bot-s, out of reach 7.0 of them, in another slot's jump 4.0;", text)

    def test_step_points_on_the_bunny_path_and_under_a_zone(self):
        records = blizzard_pull()
        for rec in records:
            if rec.get("e") == "snap" and 20000 <= rec["t"] <= 25000:
                rec["u"][-1][1:3] = [2123.35, -235.35]
            if rec.get("by") == "thorim sif blizzard action":
                rec.update(x=2135.0, y=-234.0)
        records.append({"t": 22100, "e": "move", "g": MELEE, "k": "point", "ok": 1, "x": 2120.0, "y": -247.0,
                        "by": "thorim sif blizzard action"})
        text = printed(thorim.show_blizzard, load(sorted(records, key=lambda rec: rec.get("t", 0))))
        self.assertIn("steps 2 (1 onto the bunny's path ahead, 1 under a zone within 8 s, 0 across it)", text)

    def test_a_step_across_the_bunny_path(self):
        records = blizzard_pull()
        for rec in records:
            if rec.get("e") == "snap" and 20000 <= rec["t"] <= 25000:
                rec["u"][-1][1:3] = [2110.0, -245.77]
            if rec.get("by") == "thorim sif blizzard action":
                rec.update(x=2120.0, y=-225.0)
        text = printed(thorim.show_blizzard, load(records))
        self.assertIn("1 across it with the bunny p50 13.7 yd short of the crossing, 3 ticks before the next order",
                      text)

    def test_without_the_probe(self):
        records = [rec for rec in blizzard_pull() if rec.get("k") != "thorim.ringstep"]
        self.assertIn("deaths 0; no thorim.ringstep probe (a build before it)",
                      printed(thorim.show_blizzard, load(records)))

    def test_normal_mode(self):
        self.assertIn("no Sif Blizzard in phase 2", printed(thorim.show_blizzard, load(pull())))


MELEE_B = 8806


def chain_pull() -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": MELEE_B, "n": "Edge", "r": "melee", "c": 4, "h": 0})
    for rec in records:
        if rec.get("e") == "snap":
            rec["u"].append([MELEE_B, 2128.0, -258.0, 419.6, 0, 100, 0, THORIM])
    records += [
        {"t": 1000, "e": "note", "g": MELEE_B, "k": "thorim.ringspot", "txt": "slot 0 bearing 200 solved 200"},
        {"t": 26000, "e": "aura", "d": RANGED, "s": RANGED, "sp": 32182, "r": 0, "st": 1, "dur": 40000, "p": 1},
        {"t": 26000, "e": "aura", "d": MELEE_B, "s": RANGED, "sp": 32182, "r": 0, "st": 1, "dur": 40000, "p": 1},
        {"t": 28000, "e": "note", "g": MELEE_B, "k": "thorim.ringstep", "txt": "1"},
        {"t": 29000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 64390, "a": 4000, "ok": 0, "hp": 100.0},
        {"t": 29001, "e": "dmg", "s": THORIM, "d": MELEE_B, "sp": 64390, "a": 6000, "ok": 0, "hp": 100.0},
        {"t": 29002, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 64390, "a": 9000, "ok": 0, "hp": 100.0},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Chains(unittest.TestCase):
    def setUp(self):
        self.text = printed(thorim.show_chains, load(chain_pull()))

    def test_each_cast_hop_by_hop(self):
        self.assertIn("+17.0 s: 3 hits, 0 dead; tank x2, 14.2 yd to slot 2 x1", self.text)
        self.assertIn("+28.0 s: 3 hits, 1 dead; camp x1, 9.9 yd (lust) to slot 0 stepped x1, 11.4 yd to slot 2 x1 "
                      "1 dead", self.text)

    def test_deaths_by_crossing(self):
        self.assertIn("all: casts 2, hits 6, deaths 1, 1 before the first tank death (after slot to slot 1; "
                      "through a stepped slot: slot to slot 1); crossings tank to slot 1, camp to slot 1, slot to slot "
                      "1; through a stepped slot: camp to slot 1, slot to slot 1", self.text)

    def test_casts_with_two_slots_solved_too_close(self):
        self.assertIn("casts with two slots solved under 60 deg apart 0 (slot to slot crossings 0)", self.text)
        records = chain_pull()
        records.append({"t": 27000, "e": "note", "g": MELEE_B, "k": "thorim.ringspot",
                        "txt": "slot 0 bearing 200 solved 80"})
        text = printed(thorim.show_chains, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("casts with two slots solved under 60 deg apart 1 (slot to slot crossings 1)", text)

    def test_walking_back_still_counts_as_stepped(self):
        records = chain_pull()
        records.append({"t": 28500, "e": "note", "g": MELEE_B, "k": "thorim.ringstep", "txt": "0"})
        text = printed(thorim.show_chains, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("to slot 0 stepped x1", text)

    def test_no_phase_2(self):
        records = [rec for rec in chain_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_chains, load(records)))


CASTER = 8807
ORB = (1 << 32) | 4


def shelter_pull(orb=(2115.5, -206.5)) -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": CASTER, "n": "Flicker", "r": "ranged", "c": 8, "h": 0})
    for rec in records:
        if rec.get("e") == "snap":
            rec["u"].append([CASTER, 2140.0, -255.0, 419.7, 0, 100, 80, THORIM])
            rec["u"].append([ORB, orb[0], orb[1], 433.3, 0, 100, 0, 0])
    records += [
        {"t": 1000, "e": "note", "g": RANGED, "k": "thorim.rangedslot", "txt": "5"},
        {"t": 1000, "e": "note", "g": CASTER, "k": "thorim.rangedslot", "txt": "4"},
        {"t": 5000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(ORB)},
        {"t": 5050, "e": "note", "g": RANGED, "k": "thorim.campspot", "txt": "slot 5 2113 -227"},
        {"t": 5050, "e": "note", "g": CASTER, "k": "thorim.campspot", "txt": "slot 4 2142 -255"},
        {"t": 5100, "e": "note", "g": RANGED, "k": "thorim.shelter", "txt": "slot 5 orb 0"},
        {"t": 5100, "e": "move", "g": RANGED, "k": "point", "ok": 1, "x": 2125.0, "y": -250.0,
         "by": "thorim phase 2 positioning action"},
        {"t": 5200, "e": "note", "g": CASTER, "k": "thorim.shelter", "txt": "slot 4 orb 0 step"},
        {"t": 5200, "e": "move", "g": CASTER, "k": "point", "ok": 1, "x": 2140.0, "y": -255.0,
         "by": "thorim phase 2 positioning action"},
        {"t": 6000, "e": "aura", "d": RANGED, "s": THORIM, "sp": 62604, "r": 0, "st": 1, "dur": 4000, "p": 0},
        {"t": 10000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 62466, "a": 24000, "ok": 2000, "hp": 100.0},
        {"t": 10000, "e": "death", "g": RANGED, "killer": THORIM, "x": 2135.0, "y": -265.0, "z": 419.8,
         "blow": [THORIM, 24000], "rewind": [[10000, THORIM, 62466, 24000]]},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Shelters(unittest.TestCase):
    def test_a_slowed_walk_short_of_its_row_in_the_live_cone_and_a_step_there(self):
        text = printed(thorim.show_shelters, load(shelter_pull()))
        self.assertIn("+4.0 s: walks 2 (steps 1), there 1, hit 1, dead 1; camp hit off a walk 0; rows in the live "
                      "cone 1 (stepped 0, hit 1); Darter row 18.0 yd short 18.0 slowed Volley dead", text)
        self.assertIn("all: walks 2 (steps 1), there 1, hit 1 (1 slowed), dead 1; camp hit off a walk 0, dead 0; "
                      "rows in the live cone 1 (stepped 0, hit 1, dead 1); before the first tank death walks 2 "
                      "(steps 1), hit 1, dead 1; cone exits 0 (hit 0, dead 0; before the first tank death 0, hit 0, "
                      "dead 0)", text)

    def test_a_cone_exit_past_the_reach(self):
        records = shelter_pull()
        for rec in records:
            if rec.get("g") == RANGED and rec.get("k") == "thorim.shelter":
                rec["txt"] = "slot 5 orb 0 exit"
        text = printed(thorim.show_shelters, load(records))
        self.assertIn("+4.0 s: walks 2 (steps 2), there 1, hit 1, dead 1; camp hit off a walk 0; rows in the live "
                      "cone 1 (stepped 1, hit 1); cone exits 1 (hit 1); Darter exit 18.0 yd short 18.0 slowed Volley "
                      "dead", text)
        self.assertIn("cone exits 1 (hit 1, dead 1; before the first tank death 1, hit 1, dead 1)", text)

    def test_a_step_taken_at_once_from_a_row_in_the_live_cone(self):
        text = printed(thorim.show_shelters, load(shelter_pull(orb=(2165.5, -256.5))))
        self.assertIn("camp hit off a walk 0; rows in the live cone 1 (stepped 1, hit 0); Darter row", text)
        self.assertIn("rows in the live cone 1 (stepped 1, hit 0, dead 0)", text)

    def test_a_row_outside_the_live_cone(self):
        self.assertIn("rows in the live cone 0 (stepped 0, hit 0, dead 0)",
                      printed(thorim.show_shelters, load(shelter_pull(orb=(2115.5, -306.5)))))

    def test_the_walk_judge_gets_the_cone_from_him_towards_the_lit_orb(self):
        area, = thorim.walk_areas(load(shelter_pull()))
        self.assertEqual(("Lightning Charge", 10000), (area.name, area.start))
        boss = thorim.at(load(shelter_pull()), THORIM, 10000, thorim.NEAREST)
        self.assertTrue(area.covers((2115.5, -206.5), 10000))
        self.assertFalse(area.covers((2 * boss[0] - 2115.5, 2 * boss[1] + 206.5), 10000))
        self.assertEqual([], thorim.walk_areas(load(pull())))

    def test_without_the_probe(self):
        self.assertIn("no thorim.lightningorb probe or no lit orb in phase 2",
                      printed(thorim.show_shelters, load(pull())))


def slow_dispel_pull(dispel: bool = True, lifted: bool = True, rooted: bool = False) -> list[dict]:
    records = shelter_pull(orb=(2165.5, -256.5))
    if dispel:
        records.append({"t": 6500, "e": "note", "g": HEALER, "k": "thorim.slowdispel", "txt": str(RANGED)})
    if lifted:
        records.append({"t": 6600, "e": "aura", "d": RANGED, "s": THORIM, "sp": 62604, "r": 1})
    if rooted:
        records.append({"t": 5500, "e": "aura", "d": RANGED, "s": THORIM, "sp": 62605, "r": 0, "st": 1, "dur": 6000,
                        "p": 0})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class SlowDispel(unittest.TestCase):
    def test_a_slowed_bot_in_the_cone_dispelled(self):
        text = printed(thorim.show_slowdispel, load(slow_dispel_pull()))
        self.assertIn("+4.0 s: slowed in the cone 1, dispelled 1 (took the slow 1), hit 1 (dispelled 1), dead 1 "
                      "(dispelled 1); Darter by Mender +1.5 s dead", text)
        self.assertIn("all: orbs 1, slowed in the cone 1, dispelled 1 (took the slow 1, off the slowed 0, p50 +1.5 s "
                      "after the lit), hit 1 (dispelled 1), dead 1 (dispelled 1); before the first tank death orbs 1, "
                      "slowed 1, dispelled 1, hit 1 (dispelled 1), dead 1 (dispelled 1)\n", text)

    def test_a_dispel_that_left_the_slow(self):
        self.assertIn("Darter by Mender +1.5 s slow kept dead",
                      printed(thorim.show_slowdispel, load(slow_dispel_pull(lifted=False))))

    def test_a_rooted_bot_is_not_counted(self):
        text = printed(thorim.show_slowdispel, load(slow_dispel_pull(rooted=True)))
        self.assertIn("slowed in the cone 0, dispelled 1 (took the slow 1), hit 0 (dispelled 1), dead 0 (dispelled 1); "
                      "Darter by Mender +1.5 s off the slowed dead", text)

    def test_without_the_probe(self):
        text = printed(thorim.show_slowdispel, load(slow_dispel_pull(dispel=False, lifted=False)))
        self.assertIn("+4.0 s: slowed in the cone 1, dispelled 0 (took the slow 0), hit 1 (dispelled 0), dead 1", text)
        self.assertIn("; no thorim.slowdispel probe", text)

    def test_without_a_lit_orb(self):
        self.assertIn("no thorim.lightningorb probe or no lit orb in phase 2",
                      printed(thorim.show_slowdispel, load(pull())))


def reaction_pull() -> list[dict]:
    records = shelter_pull()
    for rec in records:
        if rec.get("g") == CASTER and rec.get("k") == "thorim.shelter":
            rec["t"] = 6200
    records += [
        {"t": 5300, "e": "note", "g": CASTER, "k": "thorim.castbreak", "txt": "Fireball"},
        {"t": 7000, "e": "move", "g": RANGED, "k": "point", "ok": 0, "r": "wait", "x": 2130.0, "y": -262.0,
         "by": "thorim phase 2 positioning action", "pr": "combat", "hpr": "combat", "hms": 3000},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Reaction(unittest.TestCase):
    def test_a_late_caster_broken_and_a_prompt_walker_refused_its_re_target(self):
        text = printed(thorim.show_reaction, load(reaction_pull()))
        self.assertIn("+4.0 s: shelters 2, reaction p50 0.1 max 1.2 s, past 0.8 s 1; cast breaks 1, re-targets "
                      "refused 1; hit 1 (0 late), dead 1 (0 late)", text)
        self.assertIn("all: shelters 2, reaction p50 0.1 p90 0.1 s, past 0.8 s 1 (50.0%); cast breaks 1 (Fireball 1); "
                      "re-targets refused by the bot's own walk 1; cone hits late 0 / prompt 1, dead 0 / 1", text)
        self.assertIn("before the first tank death: shelters 2, past 0.8 s 1; cast breaks 1; re-targets refused 1; "
                      "cone hits late 0 / prompt 1, dead 0 / 1", text)

    def test_without_the_probe(self):
        self.assertIn("no thorim.lightningorb probe or no lit orb in phase 2",
                      printed(thorim.show_reaction, load(pull())))


class ConeCasts(unittest.TestCase):
    def test_the_cast_record_counts_a_cone_that_hit_nobody(self):
        records = pull()
        records.insert(-1, {"t": 33000, "e": "cast", "s": THORIM, "sp": 62466, "tgt": GUARD, "tr": 1})
        self.assertEqual([33000], thorim.cone_casts(load(records), 1000))

    def test_damage_stands_in_without_cast_records(self):
        self.assertEqual([30000], thorim.cone_casts(load(pull()), 1000))


def nova_pull() -> list[dict]:
    records = shelter_pull()
    for rec in records:
        if rec.get("e") != "snap":
            continue
        rec["u"].append([SIF, 2148.3, -297.85, 438.33, 0, 100, 0, 0] if rec["t"] < 3000
                        else [SIF, 2132.0, -262.0, 420.02, 0, 100, 0, 0])
        if rec["t"] >= 4000:
            for row in rec["u"]:
                if row[0] == CASTER:
                    row[1] = 2150.0
    records += [
        {"t": 0, "e": "unit", "g": SIF, "en": 33196, "n": "Sif"},
        {"t": 3200, "e": "note", "g": CASTER, "k": "thorim.novastep", "txt": "step"},
        {"t": 3300, "e": "note", "g": CASTER, "k": "thorim.novabreak", "txt": "Shadow Bolt"},
        {"t": 5500, "e": "cast", "s": SIF, "sp": 62605, "ct": 2500},
        {"t": 8000, "e": "aura", "d": RANGED, "s": SIF, "sp": 62605, "dur": 5983, "p": 0},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class FrostNova(unittest.TestCase):
    def test_a_stepping_caster_clears_and_a_rooted_bot_dies_to_the_cone(self):
        text = printed(thorim.show_frostnova, load(nova_pull()))
        self.assertIn("+2.0 s at (2132, -262): nova +2.5 s, root +5.0 s; camp within 16 yd 2 (stepped 1, of them "
                      "still 2.5 s on 0 (rooted 0), past 15 yd at the root 1, rooted 1), camp rooted 1 (after a "
                      "Blizzard step inside 16 yd 0); casts broken 1; rooted camp hit by the cone 1, dead 1", text)
        self.assertIn("before the first tank death: landings 1, camp within 16 yd 2 (stepped 1, of them still 2.5 s on "
                      "0 (rooted 0), past 15 yd at the root 1, rooted 1), camp rooted 1 (after a Blizzard step inside "
                      "16 yd 0); casts broken 1; rooted camp hit by the cone 1, dead 1", text)

    def test_a_blizzard_step_inside_her_radius_before_the_root(self):
        step = {"g": RANGED, "k": "point", "ok": 1, "x": 2128.0, "y": -255.0,
                "by": "thorim sif blizzard action"}
        records = nova_pull() + [dict(step, t=6500, e="move"),
                                 dict(step, t=7000, e="move", x=2120.0, y=-240.0)]
        text = printed(thorim.show_frostnova, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("camp rooted 1 (after a Blizzard step inside 16 yd 1)", text)
        late = nova_pull() + [dict(step, t=8500, e="move")]
        text = printed(thorim.show_frostnova, load(sorted(late, key=lambda rec: rec.get("t", -1))))
        self.assertIn("camp rooted 1 (after a Blizzard step inside 16 yd 0)", text)

    def test_a_stepper_that_never_moves_is_rooted(self):
        records = nova_pull() + [{"t": 8000, "e": "aura", "d": CASTER, "s": SIF, "sp": 62605, "dur": 5983, "p": 0}]
        for rec in records:
            for row in rec.get("u", []) if rec.get("e") == "snap" else []:
                if row[0] == CASTER:
                    row[1] = 2140.0
        text = printed(thorim.show_frostnova, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("camp within 16 yd 2 (stepped 1, of them still 2.5 s on 1 (rooted 1), past 15 yd at the root 0, "
                      "rooted 2), camp rooted 2", text)

    def test_a_chain_from_another_camp_spot_onto_the_stepper(self):
        records = nova_pull() + [
            {"t": 9000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 64390, "a": 4000, "ok": 0, "hp": 100.0},
            {"t": 9001, "e": "dmg", "s": THORIM, "d": CASTER, "sp": 64390, "a": 6000, "ok": 0, "hp": 10.0},
            {"t": 9500, "e": "death", "g": CASTER, "killer": THORIM, "x": 2150.0, "y": -255.0, "z": 419.7,
             "blow": [THORIM, 6000], "rewind": [[9001, THORIM, 64390, 6000]]},
        ]
        text = printed(thorim.show_frostnova, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("chain hops between camp spots through a stepper 1, dead 1", text)
        same_spot = [dict(rec, txt="5") if rec.get("g") == CASTER and rec.get("k") == "thorim.rangedslot" else rec
                     for rec in records]
        text = printed(thorim.show_frostnova, load(sorted(same_spot, key=lambda rec: rec.get("t", -1))))
        self.assertIn("chain hops between camp spots through a stepper 0, dead 0", text)

    def test_a_chain_on_a_walk_back_and_one_held_for_it(self):
        chain = [
            {"t": 9000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 64390, "a": 4000, "ok": 0, "hp": 100.0},
            {"t": 9001, "e": "dmg", "s": THORIM, "d": CASTER, "sp": 64390, "a": 6000, "ok": 0, "hp": 10.0},
            {"t": 9500, "e": "death", "g": CASTER, "killer": THORIM, "x": 2150.0, "y": -255.0, "z": 419.7,
             "blow": [THORIM, 6000], "rewind": [[9001, THORIM, 64390, 6000]]},
        ]
        walked = nova_pull() + chain + [{"t": 8900, "e": "note", "g": CASTER, "k": "thorim.novastep", "txt": "none"}]
        text = printed(thorim.show_frostnova, load(sorted(walked, key=lambda rec: rec.get("t", -1))))
        self.assertIn("walks back 1 (held for the chain 0), chain hits on them in flight 1, dead 1", text)
        held = nova_pull() + chain + [{"t": 8900, "e": "note", "g": CASTER, "k": "thorim.novastep", "txt": "wait"},
                                      {"t": 9600, "e": "note", "g": CASTER, "k": "thorim.novastep", "txt": "none"}]
        text = printed(thorim.show_frostnova, load(sorted(held, key=lambda rec: rec.get("t", -1))))
        self.assertIn("walks back 1 (held for the chain 1), chain hits on them in flight 0, dead 0", text)

    def test_normal_mode(self):
        self.assertIn("Sif never landed on the floor in phase 2 (normal mode)",
                      printed(thorim.show_frostnova, load(shelter_pull())))


def ring_cone_pull(step=(2108.3, -266.1)) -> list[dict]:
    records = chain_pull()
    for rec in records:
        if rec.get("e") == "snap":
            rec["u"].append([ORB, 2135.2, -302.5, 433.3, 0, 100, 0, 0])
    records += [
        {"t": 5000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(ORB)},
        {"t": 5200, "e": "note", "g": MELEE, "k": "thorim.ringconehold", "txt": "hold"},
        {"t": 6000, "e": "move", "g": MELEE_B, "k": "point", "ok": 1, "x": step[0], "y": step[1],
         "by": "thorim sif blizzard action"},
        {"t": 9500, "e": "note", "g": MELEE, "k": "thorim.ringconehold", "txt": "none"},
        {"t": 10000, "e": "dmg", "s": THORIM, "d": MELEE_B, "sp": 62466, "a": 26000, "ok": 4000, "hp": 100.0},
        {"t": 10000, "e": "death", "g": MELEE_B, "killer": THORIM, "x": 2128.0, "y": -258.0, "z": 419.6,
         "blow": [THORIM, 26000], "rewind": [[10000, THORIM, 62466, 26000]]},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class RingCone(unittest.TestCase):
    def test_a_step_across_the_cone_dies_past_reach_and_a_held_walk_stays_clear(self):
        text = printed(thorim.show_ringcone, load(ring_cone_pull()))
        self.assertIn("+4.0 s: ring hit 1, dead 1; held 1 (0 hit); Blizzard steps across it 1 (1 hit); Edge walking "
                      "(thorim sif blizzard action), past reach, dead", text)
        self.assertIn("all: ring hit 1 (blocked 0, walking 1, held 0, standing 0; past reach 1), dead 1; held walks "
                      "1, 0 hit; Blizzard steps across the lit cone 1, 1 hit; before the first tank death hit 1, "
                      "dead 1", text)

    def test_a_step_on_its_own_side_of_the_cone(self):
        text = printed(thorim.show_ringcone, load(ring_cone_pull(step=(2131.0, -258.0))))
        self.assertIn("+4.0 s: ring hit 1, dead 1; held 1 (0 hit); Edge walking", text)
        self.assertIn("Blizzard steps across the lit cone 0, 0 hit", text)

    def test_without_the_hold_probe(self):
        records = [rec for rec in ring_cone_pull() if rec.get("k") != "thorim.ringconehold"]
        self.assertIn("dead 1; no thorim.ringconehold probe (a build before it)",
                      printed(thorim.show_ringcone, load(records)))


COLOSSUS = (1 << 32) | 3
COLOSSUS_AT = (2230.4, -385.4)
COLOSSUS_FACING = math.radians(255)
HEALER_B = 8806


def colossus_pull() -> list[dict]:
    roster = [{"g": TANK_A, "n": "Anvil", "r": "tank", "c": 1, "h": 0},
              {"g": HEALER, "n": "Mender", "r": "heal", "c": 5, "h": 0},
              {"g": HEALER_B, "n": "Soother", "r": "heal", "c": 11, "h": 0}]
    front = (COLOSSUS_AT[0] + 4.4 * math.cos(COLOSSUS_FACING), COLOSSUS_AT[1] + 4.4 * math.sin(COLOSSUS_FACING))
    behind = (COLOSSUS_AT[0] - 10.6 * math.cos(COLOSSUS_FACING), COLOSSUS_AT[1] - 10.6 * math.sin(COLOSSUS_FACING))
    records = [
        {"e": "hdr", "v": 14, "ts": 1795381228000, "map": 603, "inst": 4, "diff": 1, "boss": "thorim",
         "bin": 1795380000000, "cfg": {"cheats": "", "mapthreads": 6, "hardmode": {}, "iccbuffs": 0},
         "roster": roster},
        {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
        {"t": 0, "e": "unit", "g": COLOSSUS, "en": 32872, "n": "Runic Colossus"},
        {"t": 0, "e": "pull", "boss": "thorim", "src": "step"},
        {"t": 1000, "e": "move", "g": HEALER, "k": "point", "ok": 1, "x": front[0], "y": front[1],
         "by": "thorim gauntlet positioning action"},
        {"t": 1000, "e": "move", "g": HEALER_B, "k": "point", "ok": 1, "x": behind[0], "y": behind[1],
         "by": "thorim gauntlet positioning action"},
        {"t": 5000, "e": "cast", "s": COLOSSUS, "sp": 62339, "ct": 3000},
        {"t": 8000, "e": "dmg", "s": COLOSSUS, "d": TANK_A, "sp": 62339, "a": 9000, "ok": 0, "hp": 90.0},
        {"t": 8000, "e": "dmg", "s": COLOSSUS, "d": HEALER, "sp": 62339, "a": 26000, "ok": 3000, "hp": 100.0},
        {"t": 8000, "e": "death", "g": HEALER, "killer": COLOSSUS, "x": front[0], "y": front[1], "z": 412.1,
         "blow": [COLOSSUS, 26000], "rewind": [[8000, COLOSSUS, 62339, 26000]]},
    ]
    for t in range(2000, 9001, 1000):
        records.append({"t": t, "e": "snap", "u": [
            [COLOSSUS, COLOSSUS_AT[0], COLOSSUS_AT[1], 412.1, COLOSSUS_FACING, 80, 0, TANK_A],
            [TANK_A, front[0], front[1], 412.1, 0, 90, 0, COLOSSUS],
            [HEALER, front[0], front[1], 412.1, 0, 100 if t < 8000 else 0, 90, 0],
            [HEALER_B, behind[0], behind[1], 412.1, 0, 100, 90, 0]]})
    records.append({"t": 9000, "e": "end", "out": "wipe"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Colossus(unittest.TestCase):
    def test_a_healer_on_his_target_dies_and_one_behind_him_stays_clear(self):
        text = printed(thorim.show_colossus, load(colossus_pull()))
        self.assertIn("0:05.000 on Anvil (tank): Mender 4.4 yd 0 deg, 0.0 yd off his target, dead (thorim gauntlet "
                      "positioning action); Soother 10.6 yd 180 deg, 15.0 yd off his target (thorim gauntlet "
                      "positioning action)", text)
        self.assertIn("all: casts 1, healers within 20 yd 2, within 6 yd of his target 1, hit 1, dead 1", text)

    def test_no_cast(self):
        self.assertIn("no Smash cast", printed(thorim.show_colossus, load(pull())))


THUNDER_ORB = (1 << 32) | 5


def chain_wait_pull() -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": CASTER, "n": "Flicker", "r": "ranged", "c": 8, "h": 0})
    for rec in records:
        if rec.get("e") == "snap":
            rec["u"].append([CASTER, 2132.5, -257.5, 419.8, 0, 100, 80, THORIM])
            rec["u"].append([THUNDER_ORB, 2164.2, -233.47, 433.3, 0, 100, 0, 0])
    records += [
        {"t": 0, "e": "unit", "g": THUNDER_ORB, "en": 33378, "n": "Thunder Orb"},
        {"t": 1000, "e": "note", "g": RANGED, "k": "thorim.rangedslot", "txt": "4"},
        {"t": 1000, "e": "note", "g": CASTER, "k": "thorim.rangedslot", "txt": "3"},
        {"t": 5000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(THUNDER_ORB)},
        {"t": 5100, "e": "note", "g": CASTER, "k": "thorim.shelter", "txt": "slot 3 orb 1 wait"},
        {"t": 5100, "e": "note", "g": RANGED, "k": "thorim.shelter", "txt": "slot 4 orb 1 wait"},
        {"t": 6000, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 64390, "a": 4000, "ok": 0, "hp": 100.0},
        {"t": 6001, "e": "dmg", "s": THORIM, "d": CASTER, "sp": 64390, "a": 6000, "ok": 0, "hp": 100.0},
        {"t": 6200, "e": "note", "g": CASTER, "k": "thorim.shelter", "txt": "slot 3 orb 1"},
        {"t": 6200, "e": "note", "g": RANGED, "k": "thorim.shelter", "txt": "slot 4 orb 1 step"},
        {"t": 9900, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 62466, "a": 18000, "ok": 0, "hp": 100.0},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class ChainWait(unittest.TestCase):
    def test_two_waits_released_by_the_landing(self):
        text = printed(thorim.show_chainwait, load(chain_wait_pull()))
        self.assertIn("+4.0 s orb 1: chain camp hops 2, 0 dead; waits 2 (released by the landing 2, by the cap 0); "
                      "waiters hit by the chain standing 1 / walking 0, dead 0; by the cone 1, dead 0; steps 1", text)
        self.assertIn("all: orbs 0-2 lit 1, chains with 4+ camp hits 0, camp chain deaths 0 (0 before the first tank "
                      "death); waits 2 (released by the landing 2, by the cap 0), wait p50 1.1 max 1.1 s; waiters hit "
                      "by the chain standing 1 / walking 0, dead 0; by the cone 1, dead 0 (0 before the first tank "
                      "death); steps after a wait 1", text)
        self.assertIn("orb 1: lit 1, camp chain deaths 0 (0 before the first tank death); waits 2 (2 before it); "
                      "waiters hit by the chain standing 1 / walking 0, dead 0; by the cone 1, dead 0 (0 before it)",
                      text)

    def test_without_the_walk_probe(self):
        text = printed(thorim.show_chainwait, load(chain_wait_pull()))
        self.assertIn("waits guarding a cone step - (no thorim.campchainwait probe, a build before it)", text)
        self.assertNotIn("guarding a cone step 0", text)

    def test_a_wait_guarding_a_cone_step(self):
        records = chain_wait_pull() + [
            {"t": 5100, "e": "note", "g": RANGED, "k": "thorim.campchainwait", "txt": "wait step"},
            {"t": 5100, "e": "note", "g": CASTER, "k": "thorim.campchainwait", "txt": "wait row"},
            {"t": 6200, "e": "note", "g": RANGED, "k": "thorim.campchainwait", "txt": "none"},
            {"t": 6200, "e": "note", "g": CASTER, "k": "thorim.campchainwait", "txt": "none"},
        ]
        text = printed(thorim.show_chainwait, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("by the cone 1, dead 0; steps 1, guarding a cone step 1", text)
        self.assertIn("steps after a wait 1; waits guarding a cone step 1", text)

    def test_orb_0_holds_the_walk_too(self):
        records = chain_wait_pull()
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"][-1][1:3] = [2145.5, -222.62]
        text = printed(thorim.show_chainwait, load(records))
        self.assertIn("+4.0 s orb 0: chain camp hops 2, 0 dead; waits 2", text)
        self.assertIn("all: orbs 0-2 lit 1", text)
        self.assertIn("orb 0: lit 1, camp chain deaths 0", text)

    def test_an_orb_that_holds_no_walk_is_left_out(self):
        records = chain_wait_pull()
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"][-1][1:3] = [2092.95, -263.0]
        text = printed(thorim.show_chainwait, load(records))
        self.assertIn("all: orbs 0-2 lit 0", text)
        self.assertNotIn("orb 4", text)

    def test_without_the_probe(self):
        self.assertIn("no thorim.lightningorb probe or no lit orb in phase 2",
                      printed(thorim.show_chainwait, load(pull())))


def ring_wait_pull() -> list[dict]:
    records = chain_wait_pull()
    records += [
        {"t": 5100, "e": "note", "g": MELEE, "k": "thorim.ringchainwait", "txt": "wait walk"},
        {"t": 6100, "e": "note", "g": MELEE, "k": "thorim.ringchainwait", "txt": "none"},
        {"t": 10500, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": "0"},
        {"t": 20000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(THUNDER_ORB)},
        {"t": 20200, "e": "note", "g": MELEE, "k": "thorim.ringchainwait", "txt": "wait step"},
        {"t": 21000, "e": "note", "g": MELEE, "k": "thorim.ringchainwait", "txt": "none"},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class RingWait(unittest.TestCase):
    def test_one_wait_released_by_the_landing_and_one_by_the_cap(self):
        text = printed(thorim.show_ringwait, load(ring_wait_pull()))
        self.assertIn("+4.0 s: waits 1 (walk 1, step 0; released by the landing 1, by the cap 0); waiters hit by the "
                      "chain standing 1 / walking 0, dead 0; by the cone 0, dead 0", text)
        self.assertIn("+19.0 s: waits 1 (walk 0, step 1; released by the landing 0, by the cap 1)", text)
        self.assertIn("all: lit orbs 2, with a wait 2; waits 2 (walk 1, step 1; released by the landing 1, by the cap "
                      "1), wait p50 0.8 max 1.0 s; waiters hit by the chain standing 1 / walking 0, dead 0 (0 before "
                      "the first tank death); by the cone 0, dead 0 (0 before the first tank death)", text)

    def test_without_the_probe(self):
        self.assertIn("no thorim.ringchainwait probe (a build before it)",
                      printed(thorim.show_ringwait, load(chain_wait_pull())))


def chain_timing_pull() -> list[dict]:
    records = chain_wait_pull()
    records += [
        {"t": 5400, "e": "cast", "s": THORIM, "sp": 64390, "tgt": MELEE, "ct": 500},
        {"t": 10500, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": "0"},
        {"t": 20000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(THUNDER_ORB)},
        {"t": 21800, "e": "cast", "s": THORIM, "sp": 64390, "tgt": CASTER, "ct": 500},
        {"t": 22400, "e": "dmg", "s": THORIM, "d": CASTER, "sp": 64390, "a": 30000, "ok": 0, "hp": 100.0},
        {"t": 22400, "e": "death", "g": CASTER, "killer": THORIM, "x": 2132.5, "y": -257.5, "z": 419.8,
         "blow": [THORIM, 30000], "rewind": [[22400, THORIM, 64390, 30000]]},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class ChainTiming(unittest.TestCase):
    def test_a_cast_on_time_and_one_late(self):
        text = printed(thorim.show_chaintiming, load(chain_timing_pull()))
        self.assertIn("lit orbs 2, with a cast 2, without 0; cast start after the lit p50 0.4 p90 0.4 max 1.8 s, "
                      "landing p50 1.0 p90 1.0 max 2.4 s", text)
        self.assertIn("starts by 1.0 s 1, 1.0-1.5 s 0, past 1.5 s 1; chain deaths before the first tank death 1, 1 in "
                      "casts started past 1.0 s", text)
        self.assertIn("each cast past a whole 15 s cycle after the one before: p50 1.4 p90 1.4 max 1.4 s over 1 gaps",
                      text)

    def test_without_the_probe(self):
        self.assertIn("no thorim.lightningorb probe or no lit orb in phase 2",
                      printed(thorim.show_chaintiming, load(pull())))


def spree_pull() -> list[dict]:
    records = chain_pull()
    records += [
        {"t": 27000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(ORB)},
        {"t": 28500, "e": "aura", "d": MELEE_B, "s": MELEE_B, "sp": 51690, "r": 0, "st": 1, "dur": 2000, "p": 1},
        {"t": 31000, "e": "note", "g": RANGED, "k": "thorim.lightningorb", "txt": str(ORB)},
        {"t": 35000, "e": "aura", "d": MELEE_B, "s": MELEE_B, "sp": 51690, "r": 0, "st": 1, "dur": 2000, "p": 1},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Spree(unittest.TestCase):
    def test_a_spree_on_the_chain_and_one_in_the_window_past_a_re_emitted_orb_note(self):
        text = printed(thorim.show_spree, load(spree_pull()))
        self.assertIn("+27.5 s Edge: 1.5 s after the lit; chain hop 2 of 3, at a crossing, 1 dead past it; cone no",
                      text)
        self.assertIn("+34.0 s Edge: 8.0 s after the lit; no chain; cone no", text)
        self.assertIn("all: sprees 2 (before the first lit orb 0, 5.5-9.0 s after the lit 1); in a chain 1 (at a "
                      "crossing 1, 1 dead past it, 1 before the first tank death); in the cone 0", text)

    def test_no_spree(self):
        self.assertIn("no Killing Spree from a ring bot in phase 2", printed(thorim.show_spree, load(chain_pull())))


def stalled_pull() -> list[dict]:
    records = pull()
    for rec in records:
        if rec.get("e") != "snap":
            continue
        for row in rec["u"]:
            if row[0] == RANGED:
                row.append(1 if rec["t"] >= 8000 else 0)
            elif row[0] == MELEE:
                row.append(1 if rec["t"] == 24000 else 0)
    mover = "thorim phase 2 positioning action"
    records += [
        {"t": 3000, "e": "move", "g": RANGED, "k": "point", "ok": 1, "x": 2125.0, "y": -250.0, "by": mover},
        {"t": 3300, "e": "move", "g": RANGED, "k": "point", "ok": 0, "r": "dup", "x": 2125.0, "y": -250.0, "by": mover},
        {"t": 3500, "e": "act", "g": RANGED, "a": "healing potion", "rel": 21.0, "vd": "OK"},
        {"t": 4000, "e": "move", "g": RANGED, "k": "point", "ok": 0, "r": "dup", "x": 2125.0, "y": -250.0, "by": mover},
        {"t": 5000, "e": "move", "g": RANGED, "k": "point", "ok": 0, "r": "dup", "x": 2125.0, "y": -250.0, "by": mover},
        {"t": 5500, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 62466, "a": 20000, "ok": 0, "hp": 50.0},
        {"t": 5600, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 64390, "a": 4000, "ok": 0, "hp": 40.0},
        {"t": 5601, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 64390, "a": 6000, "ok": 0, "hp": 0.0},
        {"t": 5700, "e": "death", "g": MELEE, "killer": THORIM, "x": 2121.0, "y": -249.0, "z": 419.6,
         "blow": [THORIM, 6000], "rewind": [[5601, THORIM, 64390, 6000]]},
        {"t": 6000, "e": "move", "g": RANGED, "k": "point", "ok": 0, "r": "dup", "x": 2125.0, "y": -250.0, "by": mover},
        {"t": 12000, "e": "act", "g": TANK_B, "a": "feral charge - bear", "rel": 18.0, "vd": "OK"},
        {"t": 22000, "e": "move", "g": MELEE, "k": "point", "ok": 1, "x": 2128.0, "y": -249.0, "by": mover},
        {"t": 22700, "e": "move", "g": MELEE, "k": "point", "ok": 0, "r": "dup", "x": 2128.0, "y": -249.0, "by": mover},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Stalled(unittest.TestCase):
    def test_a_refused_walk_under_the_cone_and_the_chain_and_a_short_one(self):
        text = printed(thorim.show_stalled, load(stalled_pull()))
        self.assertIn("+3.0 s Darter (ranged): 3.0 s 18.0 yd short (refused 3, re-issued 0) after healing potion", text)
        self.assertNotIn("Cleaver (melee)", text)
        self.assertIn("all: stalls 2 (3.3 bot-s; refused 4, re-issued 0), 1.0 s or longer 1 (ranged 1; 1 before the "
                      "first tank death); cone hits on a stalled bot 1, deaths while stalled 0; chains through a "
                      "stalled bot 1, 1 dead past it; charges from a tank while the other held him 1", text)

    def test_snapshots_without_the_moving_flag(self):
        self.assertIn("all: stalls 0 (0.0 bot-s; refused 0, re-issued 0)", printed(thorim.show_stalled, load(pull())))


SLOT_0_POINT = (2107.23, -259.51)
SLOT_0_OFF = (2111.1, -264.12)


def drift_pull() -> list[dict]:
    records = pull()
    records[0]["roster"].append({"g": MELEE_B, "n": "Edge", "r": "melee", "c": 4, "h": 0})
    for rec in records:
        if rec.get("e") != "snap":
            continue
        spot = SLOT_0_POINT
        if 20000 <= rec["t"] <= 24000:
            spot = SLOT_0_OFF
        elif 32000 <= rec["t"] <= 33000:
            spot = (2100.0, -270.0)
        rec["u"].append([MELEE_B, spot[0], spot[1], 419.6, 0, 100, 0, THORIM])
    records += [
        {"t": 1000, "e": "note", "g": MELEE_B, "k": "thorim.ringspot", "txt": "slot 0 bearing 200 solved 200"},
        {"t": 19500, "e": "move", "g": MELEE_B, "k": "point", "ok": 1, "x": SLOT_0_OFF[0], "y": SLOT_0_OFF[1],
         "by": "reach melee"},
        {"t": 24500, "e": "move", "g": MELEE_B, "k": "point", "ok": 1, "x": SLOT_0_POINT[0], "y": SLOT_0_POINT[1],
         "by": "thorim phase 2 positioning action"},
        {"t": 31500, "e": "note", "g": MELEE_B, "k": "thorim.ringstep", "txt": "1"},
        {"t": 33500, "e": "note", "g": MELEE_B, "k": "thorim.ringstep", "txt": "0"},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Drift(unittest.TestCase):
    def test_a_reach_walk_off_the_slot_and_a_step_left_out(self):
        text = printed(thorim.show_drift, load(drift_pull()))
        self.assertIn("+15 s to the end: ring melee not stepped out 37.0 bot-s; past 20 deg off their slot's solved "
                      "bearing 13.5% (last moved by reach melee 13.5%), past 30 deg 13.5%; past 9.0 yd from him 37.8%",
                      text)
        self.assertIn("phase 2 to the end: reach melee moves 1, 1 ending past 20 deg off the slot", text)

    def test_without_the_probe(self):
        records = [rec for rec in pull() if rec.get("k") != "thorim.ringspot"]
        self.assertIn("no thorim.ringspot probe", printed(thorim.show_drift, load(records)))


MELEE_C = 8808


def ring_point(off_deg: float) -> tuple[float, float]:
    angle = FACING + math.radians(off_deg)
    return BOSS[0] + 8.0 * math.cos(angle), BOSS[1] + 8.0 * math.sin(angle)


def swing(t: int, victim: int) -> dict:
    return {"t": t, "e": "dmg", "s": THORIM, "d": victim, "sp": 0, "a": 9000, "ok": 0, "ab": 1000, "hp": 100.0}


def swings_pull() -> list[dict]:
    records = pull()
    records[0]["roster"] += [{"g": MELEE_B, "n": "Edge", "r": "melee", "c": 4, "h": 0},
                             {"g": MELEE_C, "n": "Fang", "r": "melee", "c": 4, "h": 0}]
    for rec in records:
        if rec.get("e") != "snap":
            continue
        front = rec["t"] <= 27000
        for guid, off in ((MELEE_B, 60.0 if front else 150.0), (MELEE_C, -60.0 if front else -150.0)):
            spot = ring_point(off)
            rec["u"].append([guid, spot[0], spot[1], 419.6, 0, 100, 0, THORIM])
    records += [swing(t, TANK_B) for t in (20000, 20800, 21600, 22400, 31000, 33000, 35000, 36300, 37400)]
    records.append(swing(25000, MELEE))
    records += [
        {"t": 0, "e": "spell", "sp": 49909, "n": "Icy Touch"},
        {"t": 0, "e": "spell", "sp": 42463, "n": "Seal of Vengeance"},
        {"t": 0, "e": "spell", "sp": 67485, "n": "Hand of Reckoning"},
        {"t": 34000, "e": "cast", "s": THORIM, "sp": 62279},
        {"t": 1000, "e": "note", "g": TANK_B, "k": "thorim.tankhold", "txt": "hold"},
        {"t": 10000, "e": "act", "g": TANK_B, "a": "melee", "vd": "OK"},
        {"t": 15000, "e": "act", "g": TANK_A, "a": "melee", "vd": "OK"},
        {"t": 19500, "e": "cast", "s": TANK_B, "sp": 56222, "tgt": THORIM},
        {"t": 20000, "e": "note", "g": TANK_B, "k": "thorim.tankhold", "txt": "free"},
        {"t": 20000, "e": "note", "g": TANK_A, "k": "thorim.tankhold", "txt": "hold"},
        {"t": 20100, "e": "act", "g": TANK_A, "a": "thorim waiting tank stop swing action", "vd": "OK"},
        {"t": 22000, "e": "cast", "s": TANK_A, "sp": 49909, "tgt": THORIM},
        {"t": 23000, "e": "cast", "s": TANK_B, "sp": 49909, "tgt": THORIM},
        {"t": 24000, "e": "cast", "s": TANK_A, "sp": 42463, "tgt": THORIM, "tr": 1},
        {"t": 30000, "e": "cast", "s": TANK_A, "sp": 62124, "tgt": THORIM},
        {"t": 30000, "e": "cast", "s": TANK_A, "sp": 67485, "tgt": THORIM, "tr": 1},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Swings(unittest.TestCase):
    def test_parry_cut_gaps_with_melee_in_his_front_half(self):
        text = printed(thorim.show_swings, load(swings_pull()))
        self.assertIn("+15 s to the end: landed swings on the tanks 9, 0.38/s, 10.0k each with absorbs; Lightning "
                      "Charge stacks 1; gaps on one tank 7, parry-cut 42.9% (under 0.8 of his 1.5 s swing hasted 15% "
                      "a stack), mean 1.26 s; one-swing gaps 3, at a slowed pace 66.7%", text)
        self.assertIn("melee within 9.6 yd in his front half 0 / 1-2 / 3+: gaps 57.1% / 0.0% / 42.9%, mean "
                      "1.60 / - / 0.80 s, parry-cut 0.0% / - / 100.0%; the waiting tank there in 100.0% of the gaps",
                      text)

    def test_the_waiting_tank_hold(self):
        text = printed(thorim.show_swings, load(swings_pull()))
        self.assertIn("waiting tank hold: 39.0 s over 2 holds; in them melee started 1x, swings stopped 1x, taunts 2, "
                      "other casts on him 1 (Icy Touch 1), procs on him 1 (Seal of Vengeance 1)", text)

    def test_without_the_hold_probe(self):
        records = [rec for rec in swings_pull() if rec.get("k") != "thorim.tankhold"]
        self.assertIn("waiting tank hold: no thorim.tankhold probe", printed(thorim.show_swings, load(records)))

    def test_without_phase_2(self):
        records = [rec for rec in swings_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_swings, load(records)))


COLOSSUS = (1 << 32) | 4
GIANT = (1 << 32) | 5
SIF = (1 << 32) | 6
CORRIDOR_GUARD = (1 << 32) | 46


def gauntlet_pull(giant_last_hp: float = 1, giant_until: int = 28000, pack: bool = True) -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": COLOSSUS, "en": 32872, "n": "Runic Colossus"},
               {"t": 0, "e": "unit", "g": GIANT, "en": 32873, "n": "Ancient Rune Giant"},
               {"t": 0, "e": "unit", "g": SIF, "en": 33196, "n": "Sif"},
               {"t": 0, "e": "unit", "g": CORRIDOR_GUARD, "en": 32874, "n": "Iron Ring Guard"},
               {"t": 2000, "e": "note", "g": TANK_A, "k": "thorim.leverpulled", "txt": 1},
               {"t": 4000, "e": "cast", "s": SIF, "sp": 62507, "tgt": THORIM, "ct": 0},
               {"t": 33000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 33000},
               {"t": 33500, "e": "note", "g": RANGED, "k": "thorim.sifjoined", "txt": 1}]
    for t, guid, mover in ((3000, TANK_A, "thorim gauntlet lead action"),
                           (6000, TANK_A, "thorim gauntlet lead action"),
                           (7000, TANK_A, "thorim runic smash action"),
                           (7500, MELEE, "thorim runic smash action"),
                           (8000, TANK_A, "thorim gauntlet lead action"),
                           (12000, TANK_A, "thorim runic smash action")):
        records.append({"t": t, "e": "move", "g": guid, "k": "point", "x": 2235.4, "y": -329.0, "ok": 1, "by": mover})
    for t in range(1000, 40001, 1000):
        units = [[THORIM, BOSS[0], BOSS[1], 419.5, FACING, 100, 0, 0]]
        if pack and t <= 5000:
            units.append([CORRIDOR_GUARD, 2228.0, -330.0, 412.1, 0, 100 if t == 1000 else (0 if t == 5000 else 50), 0,
                          TANK_A])
        if t <= 18000:
            units.append([COLOSSUS, 2227.5, -396.2, 412.2, 0, 100 if t <= 10000 else (2 if t == 18000 else 60), 0, 0])
        if t <= giant_until:
            hp = 100 if t <= 22000 else (giant_last_hp if t == giant_until else 50)
            units.append([GIANT, 2187.8, -432.8, 427.0, 0, hp, 0, 0])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 40000, "e": "end", "out": "kill"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Gauntlet(unittest.TestCase):
    def test_the_corridor_clock(self):
        text = printed(thorim.show_gauntlet, load(gauntlet_pull()))
        self.assertIn("lever 0:02.000; Colossus engaged 9.0 s after it, dead after 7.0 s; Giant engaged 5.0 s later, "
                      "dead after 5.0 s; phase 2 5.0 s after his death", text)
        self.assertIn("Touch of Dominion to phase 2 29.0 s of its 150 s, hard mode", text)

    def test_a_giant_burst_down_between_snapshots(self):
        text = printed(thorim.show_gauntlet, load(gauntlet_pull(giant_last_hp=6.3)))
        self.assertIn("Giant engaged 5.0 s later, dead after 5.0 s; phase 2 5.0 s after his death", text)

    def test_a_giant_in_the_last_snapshot_lives(self):
        text = printed(thorim.show_gauntlet, load(gauntlet_pull(giant_until=40000)))
        self.assertIn("Giant engaged 5.0 s later, dead after - s; phase 2 - s after his death", text)

    def test_no_phase_2(self):
        records = [rec for rec in gauntlet_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("Touch of Dominion to phase 2 - s of its 150 s, never started",
                      printed(thorim.show_gauntlet, load(records)))

    def test_the_lead_walk_to_the_colossus(self):
        text = printed(thorim.show_gauntlet, load(gauntlet_pull()))
        self.assertIn("Colossus engaged 7.0 s after the last corridor pack died; the lead Anvil walked 2x, "
                      "`thorim runic smash action` 1x", text)

    def test_no_lead_walk_after_the_packs(self):
        records = [rec for rec in gauntlet_pull() if rec.get("by") != "thorim gauntlet lead action"]
        self.assertIn("Colossus engaged 7.0 s after the last corridor pack died; no lead walk",
                      printed(thorim.show_gauntlet, load(records)))

    def test_no_corridor_pack(self):
        self.assertNotIn("after the last corridor pack died", printed(thorim.show_gauntlet,
                                                                      load(gauntlet_pull(pack=False))))

    def test_a_corridor_pack_alive_at_the_end(self):
        records = gauntlet_pull()
        records.append({"t": 0, "e": "unit", "g": CORRIDOR_GUARD + 1, "en": 32874, "n": "Iron Ring Guard"})
        for rec in records:
            if rec.get("e") == "snap":
                rec["u"].append([CORRIDOR_GUARD + 1, 2230.0, -300.0, 412.1, 0, 100 if rec["t"] == 1000 else 40, 0,
                                 TANK_A])
        records.sort(key=lambda rec: rec.get("t", -1))
        self.assertNotIn("after the last corridor pack died", printed(thorim.show_gauntlet, load(records)))


def lever_pull(caster: int = TANK_A) -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": SOLDIER, "en": 32885, "n": "Captured Mercenary Soldier"},
               {"t": 0, "e": "note", "g": MELEE, "k": "thorim.squad", "txt": "2"},
               {"t": 0, "e": "note", "g": RANGED, "k": "thorim.squad", "txt": "2"},
               {"t": 10500, "e": "cast", "s": caster, "sp": 68398, "ct": 10000},
               {"t": 20500, "e": "note", "g": TANK_A, "k": "thorim.leverpulled", "txt": 1}]
    for t in range(0, 26001, 500):
        units = [[THORIM, 2131.0, -297.7, 438.3, 1.7, 100, 0, 0],
                 [MELEE, 2172.0 if t >= 13000 else 2140.0, -258.0 if t >= 13000 else -250.0, 418.5, 0, 100, 0, 0],
                 [RANGED, 2171.0 if t >= 23000 else 2140.0, -257.0 if t >= 23000 else -245.0, 418.5, 0, 100, 80, 0]]
        if t <= 10000:
            units.append([SOLDIER, 2146.0, -240.0, 419.5, 0, 100 - t / 200, 0, MELEE])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 26000, "e": "end", "out": "reset"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Lever(unittest.TestCase):
    def test_the_opening_cast_and_the_squad_at_the_gate(self):
        text = printed(thorim.show_gauntlet, load(lever_pull()))
        self.assertIn("Opening cast 0:10.500 by Anvil (tank), 0.5 s after the last start-pack mob alive", text)
        self.assertIn("gate opened 10.5 s after the last start-pack mob alive, 1 of 2 gauntlet damage dealers within "
                      "12 yd of it; after: Darter +2.5 s; never: -", text)

    def test_a_player_casting_it(self):
        records = lever_pull(caster=TANK_B)
        records[0] = {**records[0], "roster": [{**member, "h": 1} if member["g"] == TANK_B else member
                                               for member in records[0]["roster"]]}
        self.assertIn("Opening cast 0:10.500 by Bulwark (tank, player)",
                      printed(thorim.show_gauntlet, load(records)))

    def test_a_gate_never_opened(self):
        records = [rec for rec in lever_pull() if rec.get("k") != "thorim.leverpulled"]
        text = printed(thorim.show_gauntlet, load(records))
        self.assertIn("Opening cast 0:10.500 by Anvil (tank), 0.5 s after", text)
        self.assertNotIn("gate opened", text)


PACK_GUARD = (1 << 32) | 40
PACK_ACOLYTE = (1 << 32) | 41


def corridor_pull() -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": PACK_GUARD, "en": 32874, "n": "Iron Ring Guard"},
               {"t": 0, "e": "unit", "g": PACK_ACOLYTE, "en": 33110, "n": "Dark Rune Acolyte"},
               {"t": 0, "e": "note", "g": TANK_A, "k": "thorim.squad", "txt": "2"},
               {"t": 0, "e": "note", "g": MELEE, "k": "thorim.squad", "txt": "2"},
               {"t": 0, "e": "note", "g": RANGED, "k": "thorim.squad", "txt": "2"},
               {"t": 2500, "e": "move", "g": MELEE, "k": "point", "x": 2233.0, "y": -298.0, "ok": 1,
                "by": "set behind"},
               {"t": 3000, "e": "move", "g": MELEE, "k": "point", "x": 2235.4, "y": -297.0, "ok": 1,
                "by": "thorim runic smash action"},
               {"t": 4000, "e": "move", "g": RANGED, "k": "point", "x": 2235.4, "y": -297.0, "ok": 1,
                "by": "thorim runic smash action"},
               {"t": 8000, "e": "move", "g": MELEE, "k": "point", "x": 2221.6, "y": -318.0, "ok": 1,
                "by": "thorim runic smash action"},
               {"t": 12000, "e": "veto", "g": MELEE, "m": "thorim runic smash reach hold", "a": "reach melee"}]
    for t in range(1000, 20001, 1000):
        units = [[THORIM, 2131.0, -297.7, 438.3, 1.7, 100, 0, 0],
                 [TANK_A, 2238.0, -297.0, 412.1, 0, 100, 0, 0, 0, 0, 0, 0],
                 [MELEE, 2234.0, -297.0, 412.1, 0, 100, 0, PACK_ACOLYTE if t >= 10000 else 0,
                  1 if t == 3000 else 0, 0, 0, t * 10],
                 [RANGED, 2222.0 if t <= 4000 else 2235.4, -297.0, 412.1, 0, 100, 80, 0, 1 if t == 4000 else 0, 0,
                  0, 0]]
        if t <= 6000:
            hp = 100 if t < 2000 else (0 if t == 6000 else 50)
            units.append([PACK_GUARD, 2232.0 if t <= 3000 else 2237.0, -297.0 if t > 1000 else -298.0, 412.1, 0, hp,
                          0, TANK_A])
        if t <= 14000:
            units.append([PACK_ACOLYTE, 2227.5, -337.0, 412.1, 0, 100 if t < 10000 else 40, 0, RANGED])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 20000, "e": "end", "out": "kill"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Corridor(unittest.TestCase):
    def test_each_pack(self):
        text = printed(thorim.show_corridor, load(corridor_pull()))
        self.assertIn("pack 1 engaged 0:02.000, dead after 3.0 s, squad 10.0k/s, damage dealers moving 25%, melee "
                      "standing off the Acolyte 0.0 bot-s", text)
        self.assertIn("pack 2 engaged 0:10.000, dead after 4.0 s, squad 10.0k/s, damage dealers moving 0%, melee "
                      "standing off the Acolyte 4.0 bot-s", text)

    def test_dodges_and_the_middle_band(self):
        text = printed(thorim.show_corridor, load(corridor_pull()))
        self.assertIn("Runic Smash dodges in the pack fights: crossings 1 (ranged 1), short re-dodges 1 (melee 1); "
                      "the move before a re-dodge: set behind 1", text)
        self.assertIn("in the middle band both smashes reach: guards on a tank 50% of 4 rows, the acolyte 100% of 5 "
                      "rows; `thorim runic smash behind hold` vetoes 0, `thorim runic smash reach hold` vetoes 1", text)

    def test_no_pack_fought(self):
        records = [rec for rec in corridor_pull() if rec.get("e") != "snap"]
        self.assertIn("no corridor pack fought", printed(thorim.show_corridor, load(records)))


def pace_pull(second_pack: int = 24000, release: int | None = 1, released: int = 68000) -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": COLOSSUS, "en": 32872, "n": "Runic Colossus"},
               {"t": 0, "e": "unit", "g": GIANT, "en": 32873, "n": "Ancient Rune Giant"},
               {"t": 0, "e": "unit", "g": PACK_GUARD, "en": 32874, "n": "Iron Ring Guard"},
               {"t": 0, "e": "unit", "g": PACK_ACOLYTE, "en": 33110, "n": "Dark Rune Acolyte"},
               {"t": 2000, "e": "note", "g": TANK_A, "k": "thorim.leverpulled", "txt": 1},
               {"t": 4000, "e": "cast", "s": SIF, "sp": 62507, "tgt": THORIM, "ct": 0},
               {"t": 50500, "e": "aura", "d": TANK_A, "s": TANK_A, "sp": 54861, "dur": 5000},
               {"t": 50500, "e": "aura", "d": MELEE, "s": MELEE, "sp": 54861, "dur": 5000},
               {"t": 55500, "e": "aura", "d": MELEE, "s": MELEE, "sp": 54861, "r": 1, "dur": 0},
               {"t": 55600, "e": "aura", "d": MELEE, "s": MELEE, "sp": 11305, "dur": 15000},
               {"t": 60000, "e": "aura", "d": RANGED, "s": THORIM, "sp": 62241, "dur": 15000},
               {"t": 70000, "e": "note", "g": MELEE, "k": "thorim.p2start", "txt": 70000},
               {"t": 70500, "e": "note", "g": MELEE, "k": "thorim.sifjoined", "txt": 1}]
    records += [{"t": 0, "e": "note", "g": guid, "k": "thorim.squad", "txt": "2"} for guid in (TANK_A, MELEE, RANGED)]
    if release is not None:
        records += [{"t": 0, "e": "note", "g": TANK_A, "k": "thorim.balconyrelease", "txt": 0},
                    {"t": released, "e": "note", "g": MELEE, "k": "thorim.balconyrelease", "txt": release}]
    for t in range(1000, 80001, 1000):
        tank = ([2235.4, -295.0, 412.1] if t < 22000 else [2235.4, -337.0, 412.1] if t < 50000 else
                [2151.0, -365.0, 438.7] if t < 68000 else [2137.1, -291.2, 438.2] if t < 72000 else
                [2125.0, -270.0, 419.5])
        melee = [2235.4, -295.0, 412.1] if t < 62000 else [2137.5, -318.0, 438.2]
        units = [[THORIM, 2131.0, -297.7, 438.3, 1.7, 100, 0, 0],
                 [TANK_A, *tank, 0, 100, 0, 0], [MELEE, *melee, 0, 100, 0, 0],
                 [RANGED, 2148.5, -392.5, 438.2, 0, 100, 80, 0]]
        for guid, y, hurt, last in ((PACK_GUARD, -298.0, 12000, 20000), (PACK_ACOLYTE, -345.0, second_pack, 30000),
                                    (COLOSSUS, -396.2, 36000, 40000), (GIANT, -432.8, 42000, 50000)):
            if t <= last:
                units.append([guid, 2228.0, y, 412.1, 0, 100 if t < hurt else (2 if t == last else 50), 0, TANK_A])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 80000, "e": "end", "out": "kill"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Pace(unittest.TestCase):
    def test_the_corridor_gaps(self):
        text = printed(thorim.show_pace, load(pace_pull()))
        self.assertIn("gate to pack 1 10.0 s; pack 1 dead to pack 2 4.0 s; pack 2 dead to the Colossus 6.0 s", text)
        self.assertIn("two packs up 0.0 s; the tank's y pack 1 -295, pack 2 -337", text)

    def test_the_run_and_the_wait_for_the_tank(self):
        text = printed(thorim.show_pace, load(pace_pull()))
        self.assertIn("Giant dead to the first bot at the trigger 12.0 s (Cleaver), to the tank at the jump 18.0 s "
                      "(Anvil)", text)
        self.assertIn("phase 2 started for the tank at the jump; the first bot waited 8.0 s for it, the tank in the "
                      "arena 2.0 s after it; Touch of Dominion to phase 2 66.0 s, hard mode", text)
        self.assertIn("on the run: Nitro Boosts 2, Sprint 1, Dash 0; caught in a Paralytic Field: Darter at "
                      "(2148.5, -392.5); deaths before phase 2: 0", text)

    def test_two_packs_up(self):
        self.assertIn("two packs up 5.0 s", printed(thorim.show_pace, load(pace_pull(second_pack=15000))))

    def test_the_timer_and_a_hit_before_the_release(self):
        self.assertIn("phase 2 started for Sif about to leave;", printed(thorim.show_pace, load(pace_pull(release=2))))
        self.assertIn("phase 2 started before the wait ended;",
                      printed(thorim.show_pace, load(pace_pull(released=71000))))

    def test_a_wait_that_went_on_after_sif_left(self):
        records = pace_pull() + [{"t": 62000, "e": "note", "g": MELEE, "k": "thorim.balconyrelease", "txt": 2},
                                 {"t": 66000, "e": "note", "g": MELEE, "k": "thorim.balconyrelease", "txt": 0}]
        self.assertIn("phase 2 started for the tank at the jump;",
                      printed(thorim.show_pace, load(sorted(records, key=lambda rec: rec.get("t", -1)))))
        early = [rec for rec in records if rec.get("txt") != 1 or rec.get("k") != "thorim.balconyrelease"]
        self.assertIn("phase 2 started before the wait ended;",
                      printed(thorim.show_pace, load(sorted(early, key=lambda rec: rec.get("t", -1)))))

    def test_without_the_probe(self):
        self.assertIn("phase 2 started, no `thorim.balconyrelease` probe;",
                      printed(thorim.show_pace, load(pace_pull(release=None))))

    def test_a_pull_that_never_got_there(self):
        records = [rec for rec in pace_pull() if rec.get("t", 0) < 30000]
        text = printed(thorim.show_pace, load(records))
        self.assertIn("pack 2 dead to the Colossus - s", text)
        self.assertIn("phase 2 never started; the first bot waited - s for it", text)


def high_victim_pull() -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
               {"t": 8000, "e": "note", "g": RANGED, "k": "thorim.openingreleased", "txt": "1"}]
    for t in range(1000, 12001, 500):
        victim = RANGED if 3000 <= t <= 9000 else (MELEE if t == 10000 else TANK_A)
        spot = (2150.0, -260.0) if t == 6000 else BOSS
        records.append({"t": t, "e": "snap", "u": [
            [THORIM, spot[0], spot[1], 419.5, FACING, 100, 0, victim],
            [TANK_A, TANK_SPOT[0], TANK_SPOT[1], 419.44, 0, 90, 0, THORIM],
            [MELEE, 2137.0, -300.0, 438.2, 0, 100, 0, THORIM],
            [RANGED, 2138.0, -296.0, 438.2, 0, 100, 80, THORIM]]})
    records.append({"t": 12000, "e": "end", "out": "reset"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class HighVictim(unittest.TestCase):
    def test_a_balcony_bot_holding_him(self):
        text = printed(thorim.show_highvictim, load(high_victim_pull()))
        self.assertIn("+2.0 s Darter (ranged) at z 438.2 held him 6.0 s, he went 39.9 yd off the tank spot; released "
                      "from the opening hold +7.0 s", text)
        self.assertNotIn("Cleaver", text)
        self.assertIn("all: 1 stretches of 1 s or more, 6.0 s, longest 6.0 s", text)

    def test_no_release(self):
        records = [rec for rec in high_victim_pull() if rec.get("k") != "thorim.openingreleased"]
        self.assertIn("6.0 s, he went 39.9 yd off the tank spot; no release",
                      printed(thorim.show_highvictim, load(records)))

    def test_no_phase_2(self):
        records = [rec for rec in high_victim_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_highvictim, load(records)))


def opening_pull(late: bool = True) -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "spell", "sp": 57934, "n": "Tricks of the Trade"},
               {"t": 0, "e": "spell", "sp": 34477, "n": "Misdirection"},
               {"t": 0, "e": "spell", "sp": 32182, "n": "Heroism"},
               {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
               {"t": 3000, "e": "cast", "s": MELEE, "sp": 57934, "tgt": RANGED, "ct": 0},
               {"t": 4000, "e": "cast", "s": RANGED, "sp": 34477, "tgt": TANK_A, "ct": 0},
               {"t": 5000, "e": "dmg", "s": THORIM, "d": MELEE, "a": 9000, "hp": 80},
               {"t": 5500, "e": "dmg", "s": THORIM, "d": TANK_A, "a": 9000, "hp": 80},
               {"t": 6000, "e": "move", "g": TANK_A, "k": "point", "ok": 1, "x": 0, "y": 0, "by": "tank face"},
               {"t": 31000, "e": "cast", "s": RANGED, "sp": 32182, "tgt": 0, "ct": 0}]
    for t in range(1000, 62000, 500):
        far = t < (31000 if late else 9000)
        records.append({"t": t, "e": "snap", "u": [
            [THORIM, TANK_SPOT[0] + (40.0 if far else 5.0), TANK_SPOT[1], 419.5, FACING, 100, 0, TANK_A]]})
    records.append({"t": 62000, "e": "end", "out": "reset"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Opening(unittest.TestCase):
    def test_a_late_opening(self):
        text = printed(thorim.show_opening, load(opening_pull()))
        self.assertIn("for good at a median +29.5 s, after +20 s in 1 of 1 pulls; off it after +10 s 20.0 s a pull", text)
        self.assertIn("swings and strikes on a non-tank to +45 s 1, raiders but tanks dead 0", text)
        self.assertIn("Heroism at a median +30.0 s, after +20 s in 1", text)
        self.assertIn("on a tank 1, on anybody else 1; tank face walks 1", text)

    def test_a_prompt_one(self):
        self.assertIn("for good at a median +7.5 s, after +20 s in 0 of 1 pulls; off it after +10 s 0.0 s a pull",
                      printed(thorim.show_opening, load(opening_pull(late=False))))

    def test_no_phase_2(self):
        records = [rec for rec in opening_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_opening, load(records)))


def camp_cone_pull() -> list[dict]:
    return [pull()[0],
            {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
            {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
            {"t": 1000, "e": "note", "g": RANGED, "k": "thorim.p2role", "txt": "ranged"},
            {"t": 1000, "e": "note", "g": MELEE, "k": "thorim.p2role", "txt": "melee"},
            {"t": 20000, "e": "note", "g": TANK_A, "k": "thorim.lightningorb", "txt": "77"},
            {"t": 24000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 62466, "a": 20000, "hp": 100},
            {"t": 60000, "e": "note", "g": TANK_A, "k": "thorim.lightningorb", "txt": "78"},
            {"t": 61000, "e": "move", "g": RANGED, "k": "point", "ok": 1, "x": 0, "y": 0, "by": "avoid aoe"},
            {"t": 61500, "e": "move", "g": MELEE, "k": "point", "ok": 1, "x": 0, "y": 0, "by": "avoid aoe"},
            {"t": 62000, "e": "note", "g": RANGED, "k": "thorim.novastep", "txt": "none"},
            {"t": 62000, "e": "note", "g": RANGED, "k": "thorim.conestay", "txt": "stay"},
            {"t": 64800, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 62466, "a": 30000, "hp": 60},
            {"t": 64800, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 62466, "a": 30000, "hp": 60},
            {"t": 64900, "e": "death", "g": RANGED},
            {"t": 70000, "e": "end", "out": "reset"}]


class CampCone(unittest.TestCase):
    def test_a_camp_bot_walked_back_by_a_class_rule(self):
        text = printed(thorim.show_campcone, load(camp_cone_pull()))
        self.assertIn("1 lit orbs after +40 s: Lightning Charge hit 1 camp bots, 1 dead", text)
        self.assertIn("reach party member to heal) 1, as a Frost Nova step ended 1", text)
        self.assertIn("under a lit orb 1; stood where they were outside the cone 1", text)


def camp_pull() -> list[dict]:
    healers = [8901, 8902, 8903]
    header = pull()[0]
    header["roster"] = [{"g": RANGED, "n": "Darter", "r": "ranged", "c": 3, "h": 0}] + [
        {"g": guid, "n": f"Mender {guid}", "r": "heal", "c": 5, "h": 0} for guid in healers]
    places = {t: 2120.0 + min(max(t - 30000, 0) // 1000, 4) * 5.0 for t in range(1000, 51000, 500)}
    records = [header, {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 1000, "e": "note", "g": RANGED, "k": "thorim.p2start", "txt": 1000},
               {"t": 1500, "e": "note", "g": RANGED, "k": "thorim.sifjoined", "txt": 1},
               {"t": 15000, "e": "note", "g": RANGED, "k": "thorim.openingreleased", "txt": "1"},
               {"t": 15000, "e": "note", "g": RANGED, "k": "thorim.campspot", "txt": "slot 0 2120 -260"},
               {"t": 30000, "e": "note", "g": RANGED, "k": "thorim.campspot", "txt": "slot 0 2140 -260"},
               {"t": 40000, "e": "dmg", "s": THORIM, "d": RANGED, "sp": 64390, "a": 9000, "ok": 100, "hp": 40},
               {"t": 40100, "e": "death", "g": RANGED},
               {"t": 45000, "e": "dmg", "s": THORIM, "d": healers[0], "sp": 62466, "a": 9000, "ok": 100, "hp": 40},
               {"t": 45100, "e": "death", "g": healers[0]},
               {"t": 50500, "e": "end", "out": "kill"}]
    for t, x in places.items():
        records.append({"t": t, "e": "snap", "u": [
            [RANGED, x, -260.0, 419.7, 0, 100 if t < 40100 else 0, 80, THORIM],
            [healers[0], 2120.0, -260.0, 419.7, 0, 100 if t < 45100 else 0, 80, THORIM],
            [healers[1], 2120.0, -260.0, 419.7, 0, 100, 80, THORIM],
            [healers[2], 2175.0, -260.0, 419.7, 0, 100, 80, THORIM]]})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class CampSpots(unittest.TestCase):
    def test_the_walk_the_deaths_and_the_healers(self):
        row = thorim.camp_row(load(camp_pull()))
        self.assertEqual((1, 1, 1, True), (row["chain"], row["cone"], row["moves"], row["kill"]))
        self.assertAlmostEqual(0.5, row["walk"])
        self.assertGreater(row["far"], 0)
        self.assertLess(row["far"], row["seen"])
        text = printed(thorim.show_camp, load(camp_pull()))
        self.assertIn("walking after the opening 0.5 s a camp bot (was 23.2; aim 16 or less", text)
        self.assertIn("Chain Lightning after +13.5 s 1, to Lightning Charge 1: 2.00 a pull", text)
        self.assertIn("hard kills 1 of 1", text)
        self.assertIn("camp spots moved 1.0 times a pull", text)

    def test_no_phase_2(self):
        records = [rec for rec in camp_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_camp, load(records)))


class NovaRoots(unittest.TestCase):
    def test_a_bot_that_stood_clear_and_walked_back_in(self):
        records = nova_pull() + [
            {"t": 3000, "e": "note", "g": CASTER, "k": "thorim.novahold", "txt": "hold"},
            {"t": 7000, "e": "move", "g": CASTER, "k": "point", "ok": 1, "x": 2136.0, "y": -258.0,
             "by": "thorim phase 2 positioning action"},
            {"t": 8000, "e": "aura", "d": CASTER, "s": SIF, "sp": 62605, "dur": 5983, "p": 0}]
        for rec in records:
            if rec.get("e") == "snap" and rec["t"] >= 7500:
                for row in rec["u"]:
                    if row[0] == CASTER:
                        row[1], row[2] = 2136.0, -258.0
        text = printed(thorim.show_novaroots, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("camp bots rooted 2, of them back in after they stood clear 1 (thorim phase 2 positioning "
                      "action 1); the cone hit 0 of those, 0 dead; walks held for the root 1", text)

    def test_a_bot_rooted_where_it_always_stood(self):
        self.assertIn("rooted 1, of them back in after they stood clear 0 (none)",
                      printed(thorim.show_novaroots, load(nova_pull())))


class Rebirths(unittest.TestCase):
    TRIES = [{"t": 5000, "e": "act", "g": CASTER, "a": "rebirth", "rel": 29.0, "vd": "FAILED"},
             {"t": 6000, "e": "act", "g": CASTER, "a": "thorim rebirth form action", "rel": 29.5, "vd": "FAILED"}]

    def test_a_druid_that_tried_and_never_cast(self):
        text = printed(thorim.show_rebirths, load(sorted(shelter_pull() + self.TRIES, key=lambda rec: rec.get("t", -1))))
        self.assertIn("Rebirth cast 0 (out of a form 0), failed tries 2, pulls with a druid that tried and never cast 1",
                      text)

    def test_a_cast_out_of_the_form(self):
        records = shelter_pull() + self.TRIES + [
            {"t": 0, "e": "spell", "sp": 48477, "n": "Rebirth"},
            {"t": 7000, "e": "cast", "s": CASTER, "sp": 48477, "tgt": RANGED, "ct": 2000},
            {"t": 7000, "e": "note", "g": CASTER, "k": "raid.rebirthform", "txt": "moonkin form"}]
        text = printed(thorim.show_rebirths, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("Rebirth cast 1 (out of a form 1), failed tries 2, pulls with a druid that tried and never cast 0",
                      text)


def cc_pull() -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": GUARD, "en": 32874, "n": "Iron Ring Guard"},
               {"t": 0, "e": "spell", "sp": 12826, "n": "Polymorph"},
               {"t": 0, "e": "spell", "sp": 19970, "n": "Entangling Roots"},
               {"t": 0, "e": "spell", "sp": 6215, "n": "Fear"},
               {"t": 500, "e": "cast", "s": RANGED, "sp": 12826, "tgt": GUARD, "ct": 1500},
               {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
               {"t": 2000, "e": "cast", "s": RANGED, "sp": 12826, "tgt": GUARD, "ct": 1500},
               {"t": 2500, "e": "cast", "s": MELEE, "sp": 19970, "tgt": GUARD, "ct": 0, "tr": 1},
               {"t": 2600, "e": "cast", "s": GUARD, "sp": 6215, "tgt": MELEE, "ct": 1500},
               {"t": 3000, "e": "cast", "s": RANGED, "sp": 12826, "tgt": GUARD, "ct": 1500},
               {"t": 4000, "e": "veto", "g": RANGED, "m": "thorim phase 2 cc hold", "a": "polymorph"},
               {"t": 5000, "e": "end", "out": "reset"}]
    return records


class CrowdControl(unittest.TestCase):
    def test_casts_by_phase_and_the_hold(self):
        text = printed(thorim.show_cc, load(cc_pull()))
        self.assertIn("phase 1: Darter Polymorph on Iron Ring Guard x1", text)
        self.assertIn("phase 2: Darter Polymorph on Iron Ring Guard x2", text)
        self.assertNotIn("Entangling Roots", text)
        self.assertNotIn("Fear", text)
        self.assertIn("all: phase 1 1, phase 2 2; `thorim phase 2 cc hold` vetoes 1", text)


def start_pack_pull(stalled: bool = True) -> list[dict]:
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": SOLDIER, "en": 32885, "n": "Captured Mercenary Soldier"},
               {"t": 2500, "e": "move", "g": RANGED, "k": "point", "ok": 1, "x": 2166.0, "y": -229.5, "by": "flee"},
               {"t": 2600, "e": "veto", "g": MELEE, "m": "thorim rim flee hold", "a": "flee"}]
    if stalled:
        records += [
            {"t": 12000, "e": "note", "g": TANK_A, "k": "thorim.packseek", "txt": str(SOLDIER)},
            {"t": 12500, "e": "move", "g": MELEE, "k": "point", "ok": 1, "by": "thorim pack seek action"},
            {"t": 20000, "e": "note", "g": TANK_A, "k": "thorim.packseek", "txt": "0"},
            {"t": 20500, "e": "move", "g": MELEE, "k": "jump", "ok": 1, "by": "thorim rim drop action"}]
    records.append({"t": 22000, "e": "note", "g": TANK_A, "k": "thorim.leverpulled", "txt": 1})
    for t in range(0, 24001, 500):
        units = [[THORIM, 2131.0, -297.7, 438.3, 1.7, 100, 0, 0],
                 [MELEE, 2167.7, -247.6, 420.2, 0, 100, 0, 0]]
        up = stalled and 3000 <= t <= 8000
        units.append([RANGED, 2167.1 if up else 2148.1, -228.6 if up else -239.7, 428.9 if up else 419.4, 0,
                      0 if stalled and t > 8000 else 100, 80, SOLDIER])
        if t <= 20000:
            hp = 100 - t / 1000 if t <= 8000 else (92 if stalled and t <= 18000 else 110 - t / 500)
            rim = stalled and t >= 4000
            units.append([SOLDIER, 2167.2 if rim else 2146.0, -228.9 if rim else -240.0, 428.9 if rim else 419.5, 0,
                          max(hp, 1), 0, RANGED])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 24000, "e": "end", "out": "reset"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class StartPack(unittest.TestCase):
    def test_a_mob_and_a_bot_on_the_rim_and_the_stall(self):
        text = printed(thorim.show_startpack, load(start_pack_pull()))
        self.assertIn("lever 0:22.000; last pack mob alive 0:20.000", text)
        self.assertIn("0:03.000-0:08.000 Darter (ranged) 5.0 s on the rim, up to z 428.9 at (2167.1, -228.6), after flee",
                      text)
        self.assertIn("0:04.000-0:20.000 Captured Mercenary Soldier 16.0 s on the rim", text)
        self.assertIn("0:08.500-0:18.000 no pack mob losing health 9.5 s, alive: Captured Mercenary Soldier", text)
        self.assertIn("on the rim mobs 1, 16.0 s, bots 1, 5.0 s; stalls of 6 s 1, 9.5 s; `thorim.packseek` latches 1, "
                      "`thorim pack seek action` moves 1, `thorim rim drop action` jumps 1, `thorim rim flee hold` "
                      "vetoes 1", text)

    def test_a_pack_on_the_floor(self):
        text = printed(thorim.show_startpack, load(start_pack_pull(stalled=False)))
        self.assertNotIn("0:03.000-", text)
        self.assertIn("on the rim mobs 0, 0.0 s, bots 0, 0.0 s; stalls of 6 s 0, 0.0 s; `thorim.packseek` latches 0",
                      text)

    def test_a_lever_never_pulled(self):
        records = [rec for rec in start_pack_pull() if rec.get("k") != "thorim.leverpulled"]
        self.assertIn("lever never pulled; last pack mob alive 0:20.000",
                      printed(thorim.show_startpack, load(records)))


def giant_sight_pull() -> list[dict]:
    giant_at = (2188.8, -432.6, 425.8)
    pocket = (giant_at[0] - 2.5, giant_at[1] + 2.5, 427.8)
    records = [rec for rec in gauntlet_pull() if rec.get("e") != "snap"]
    records += [{"t": 1, "e": "note", "g": guid, "k": "thorim.squad", "txt": squad}
                for guid, squad in ((MELEE, "2"), (RANGED, "2"), (TANK_A, "2"), (TANK_B, "1"), (HEALER, "2"))]
    records += [
        {"t": 24000, "e": "move", "g": MELEE, "k": "point", "ok": 1, "x": pocket[0], "y": pocket[1],
         "by": "set behind"},
        {"t": 24500, "e": "veto", "g": RANGED, "m": "thorim giant sight hold", "a": "set behind"},
        {"t": 26500, "e": "move", "g": MELEE, "k": "point", "ok": 1, "x": giant_at[0] + 4.0, "y": giant_at[1],
         "by": "thorim giant sight step action"},
    ]
    for t in range(1000, 40001, 1000):
        units = [[THORIM, BOSS[0], BOSS[1], 419.5, FACING, 100, 0, 0]]
        if t <= 18000:
            units.append([COLOSSUS, 2227.5, -396.2, 412.2, 0, 100 if t <= 10000 else (2 if t == 18000 else 60), 0, 0])
        if t <= 28000:
            hp = 100 if t <= 22000 else (1 if t == 28000 else 50)
            units.append([GIANT, giant_at[0], giant_at[1], giant_at[2], 0, hp, 0, TANK_A])
            idle = 24000 <= t <= 27000
            units += [[MELEE, *(pocket if idle else (giant_at[0] + 4.0, giant_at[1], 425.0)), 0, 100, 0,
                       0 if idle else GIANT],
                      [RANGED, giant_at[0] + 20.0, giant_at[1], 418.0, 0, 100, 80, 0 if t == 25000 else GIANT],
                      [TANK_B, 2130.0, -260.0, 419.5, 0, 100, 0, 0]]
        records.append({"t": t, "e": "snap", "u": units})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class GiantSight(unittest.TestCase):
    def test_a_melee_set_behind_into_a_blind_spot(self):
        text = printed(thorim.show_giantsight, load(giant_sight_pull()))
        self.assertIn("Giant engaged 0:23.000, dead 0:28.000 (5.0 s); gauntlet damage dealers 2", text)
        self.assertIn("0:24.000-0:27.000 Cleaver (melee) 3.0 s, 3.5 yd from him at 135 deg, +2.0 yd up, after set "
                      "behind", text)
        self.assertNotIn("Darter", text)
        self.assertIn("all: stretches without a target over 3 s 1, 3.0 bot-seconds (melee 3.0, ranged 0.0); "
                      "`thorim giant sight step action` moves 1, `thorim giant sight hold` vetoes 1", text)

    def test_no_giant_fight(self):
        self.assertIn("no Rune Giant fight", printed(thorim.show_giantsight, load(pull())))


UPPER_GUARD = (1 << 32) | 42
FOOT_GUARD = (1 << 32) | 43
RAMP_ACOLYTE = (1 << 32) | 44
SUMMONED_GUARD = (1 << 32) | 45
LATE_SUMMON = (1 << 32) | 47


def ramp_pull() -> list[dict]:
    giant_at = (2134.57, -440.318, 438.331)
    records = [rec for rec in gauntlet_pull() if rec.get("e") != "snap"]
    records += [{"t": 0, "e": "unit", "g": guid, "en": entry, "n": name, "mhp": health}
                for guid, entry, name, health in ((UPPER_GUARD, 32875, "Iron Honor Guard", 235670),
                                                  (FOOT_GUARD, 32875, "Iron Honor Guard", 235670),
                                                  (RAMP_ACOLYTE, 33110, "Dark Rune Acolyte", 181285),
                                                  (SUMMONED_GUARD, 32875, "Iron Honor Guard", 235670))]
    for t in range(1000, 40001, 1000):
        units = []
        if t <= 18000:
            units.append([COLOSSUS, 2227.5, -396.2, 412.2, 0, 100 if t <= 10000 else (2 if t == 18000 else 60), 0, 0])
        if t <= 28000:
            hp = 100 if t <= 22000 else (1 if t == 28000 else 50)
            units.append([GIANT, *giant_at, 0, hp, 0, TANK_A if t >= 21000 else 0])
        if 19000 <= t <= 25000:
            upper = (2198.0, -428.8, 420.0) if t <= 20000 else (giant_at[0] + 20.0, giant_at[1], 436.0)
            units.append([UPPER_GUARD, *upper, 0, 100 if t <= 20000 else 80, 0, TANK_A])
        if 19000 <= t <= 21000:
            units.append([RAMP_ACOLYTE, 2198.3, -436.9, 420.0, 0, {19000: 100, 20000: 40}.get(t, 0), 0,
                          0 if t == 19000 else TANK_A])
        if 19000 <= t <= 24000:
            units.append([FOOT_GUARD, 2220.3, -436.2, 412.3, 0, 100 if t <= 20000 else (0 if t == 24000 else 60), 0,
                          MELEE if t >= 21000 else 0])
        if 24000 <= t <= 27000:
            units.append([SUMMONED_GUARD, 2136.0, -440.0, 438.3, 0, 100 if t == 24000 else 50, 0, RANGED])
        records.append({"t": t, "e": "snap", "u": units})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Ramp(unittest.TestCase):
    def test_each_ramp_add_against_the_fortification(self):
        text = printed(thorim.show_ramp, load(ramp_pull()))
        self.assertIn("Iron Honor Guard engaged +1.0 s on Anvil (tank); at the Giant's engage 20.0 yd off him at 80%, "
                      "Runic Fortification; dead +7.0 s", text)
        self.assertIn("Dark Rune Acolyte engaged +2.0 s on Anvil (tank); at the Giant's engage dead already; dead "
                      "+2.0 s", text)
        self.assertIn("Iron Honor Guard engaged +3.0 s on Cleaver (melee); at the Giant's engage 85.8 yd off him at "
                      "60%; dead +5.0 s", text)
        self.assertIn("summoned Iron Honor Guard engaged +6.0 s on Darter (ranged); at the Giant's engage not seen; "
                      "dead +9.0 s", text)

    def test_the_ramp_clock(self):
        text = printed(thorim.show_ramp, load(ramp_pull()))
        self.assertIn("from the Colossus's death: Giant engaged +3.0 s, ramp adds dead +7.0 s, Giant dead +10.0 s; "
                      "Runic Fortification on 1, +189k health; summoned by the Giant 1", text)

    def test_no_ramp_fight(self):
        self.assertIn("no ramp fight", printed(thorim.show_ramp, load(gauntlet_pull())))

    def test_the_giant_after_the_last_guard(self):
        self.assertIn("  Giant engaged 0.0 s after the last Iron Honor Guard engaged",
                      printed(thorim.show_ramp, load(ramp_pull())))

    def test_a_guard_summoned_where_the_walked_giant_stands(self):
        hold_spot = (2187.79, -432.78, 426.39)
        records = ramp_pull() + [{"t": 0, "e": "unit", "g": LATE_SUMMON, "en": 32875, "n": "Iron Honor Guard",
                                  "mhp": 235670}]
        for rec in records:
            if rec.get("e") != "snap" or rec["t"] < 26000:
                continue
            for row in rec["u"]:
                if row[0] == GIANT:
                    row[1:4] = hold_spot
            if rec["t"] == 26000:
                rec["u"].append([LATE_SUMMON, hold_spot[0] + 1.5, hold_spot[1], hold_spot[2], 0, 100, 0, RANGED])
        text = printed(thorim.show_ramp, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("summoned Iron Honor Guard engaged +8.0 s on Darter (ranged)", text)
        self.assertIn("summoned by the Giant 2", text)
        self.assertIn("  Giant engaged 0.0 s after the last Iron Honor Guard engaged", text)


def doors_pull() -> list[dict]:
    north, south = math.pi / 2, -math.pi / 2
    records = [rec for rec in gauntlet_pull(pack=False)
               if rec.get("e") not in ("snap", "end") and rec.get("k") not in ("thorim.p2start", "thorim.sifjoined")]
    records += [{"t": 0, "e": "note", "g": guid, "k": "thorim.squad", "txt": "2"}
                for guid in (TANK_A, MELEE, RANGED, HEALER)]
    records += [{"t": 0, "e": "unit", "g": FOOT_GUARD, "en": 32875, "n": "Iron Honor Guard", "mhp": 235670},
                {"t": 8000, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 62465, "a": 9000, "ok": 0, "hp": 70.0},
                {"t": 14000, "e": "dmg", "s": COLOSSUS, "d": TANK_A, "sp": 62339, "a": 40000, "ok": 0, "hp": 30.0},
                {"t": 16000, "e": "dmg", "s": COLOSSUS, "d": RANGED, "sp": 62614, "a": 6000, "ok": 0, "hp": 80.0},
                {"t": 15000, "e": "note", "g": RANGED, "k": "thorim.burst", "txt": "starfall"},
                {"t": 23500, "e": "note", "g": TANK_A, "k": "thorim.giantclimb", "txt": 1},
                {"t": 29000, "e": "note", "g": MELEE, "k": "thorim.burst", "txt": "bladestorm"},
                {"t": 40000, "e": "death", "g": MELEE, "killer": THORIM, "x": 2151.0, "y": -365.0, "z": 438.7},
                {"t": 52000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 52000},
                {"t": 52500, "e": "note", "g": RANGED, "k": "thorim.sifjoined", "txt": 1}]
    records += [{"t": 30000, "e": "dmg", "s": GIANT, "d": guid, "sp": 62413, "a": 14000, "ok": 0, "hp": 60.0}
                for guid in (TANK_A, MELEE, RANGED, HEALER)]
    for t in range(1000, 55001, 1000):
        if t <= 20000:
            tank = [2227.7, -408.0, 412.1, south if t == 15000 else north]
            fought = COLOSSUS if t <= 18000 else 0
        elif t < 28000:
            tank, fought = [2187.8, -432.8, 426.4, math.pi], GIANT
        elif t < 50000:
            tank, fought = [2139.0, -426.5, 438.2, 0], GIANT if t <= 34000 else 0
        else:
            tank, fought = [2137.1, -291.2, 438.2, 0], 0
        units = [[TANK_A, *tank, 100, 0, fought, 1 if 12000 <= t <= 15000 else 0],
                 [MELEE, *((2150.0, -430.0, 438.2) if 26000 <= t < 34000 else (2227.0, -398.0, 412.1)), 0, 100, 0,
                  0 if t in (12000, 13000) else fought, 0],
                 [RANGED, 2210.0, -430.0, 414.0, 0, 100, 80, 0 if 30000 <= t <= 32000 else fought, 0]]
        if t <= 18000:
            y = -396.2 if t < 12000 else -403.3
            units.append([COLOSSUS, 2227.7, y, 412.2, 0, 100 if t <= 10000 else (2 if t == 18000 else 60), 0, TANK_A,
                          0])
        if t <= 34000:
            spot = (2134.57, -440.318, 438.331) if t < 22000 else (2146.0, -430.0, 438.2)
            units.append([GIANT, *spot, 0, 100 if t <= 22000 else (1 if t == 34000 else 50), 0,
                          TANK_A if t >= 21000 else 0, 0])
        if 19000 <= t <= 24000:
            units.append([FOOT_GUARD, 2220.3, -436.2, 412.3, 0, 100 if t <= 20000 else (0 if t == 24000 else 60), 0,
                          MELEE if t >= 21000 else 0, 0])
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 55000, "e": "end", "out": "kill"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Doors(unittest.TestCase):
    def test_the_colossus_at_his_doors(self):
        text = printed(thorim.show_doors, load(doors_pull()))
        self.assertIn("  10.0 yd Colossus dead, from his doors; was 27.8, aim 12 at most\n"
                      "  7.0 s Colossus alive; was 19.7, aim 20 at most\n"
                      "  1.0 s without a target in it, each damage dealer; was 0.0, aim 1 at most\n"
                      "  75.0 % of the tank's steps on him facing him; was 84.7, aim 90 at least\n", text)

    def test_the_giant_at_his_doors(self):
        text = printed(thorim.show_doors, load(doors_pull()))
        self.assertIn("  16.3 yd Rune Giant dead, from his doors; was 53.7, aim 22 at most\n"
                      "  11.0 s Rune Giant alive; was 24.6, aim 25 at most\n"
                      "  11.0 s of that after the last ramp add's death; was 19.2, aim 20 at most\n"
                      "  1.5 s without a target in it, each damage dealer; was 0.6, aim 2 at most\n"
                      "  - % of the tank's steps on him facing him; was 86.9, aim 90 at least\n"
                      "  72.7 % of the melee's time in it within 11 yd of him; was 84.4, aim 75 at least\n"
                      "  72.7 % of the ranged's time in it standing with a target; was 93.6, aim 85 at least\n"
                      "  5.0 s last ramp add dead to the tank within 19 yd of the Giant's doors; was -, aim 14 at most\n",
                      text)
        self.assertIn("  2.00 cooldowns cast on both giants a pull; was 2.8, aim 3 at least\n", text)
        self.assertIn("  `thorim.burst`: starfall 1, bladestorm 1\n", text)
        self.assertIn("  `thorim.giantclimb` in 1 of 1 pull(s), 0.5 s after the last ramp add's death; hard mode kept "
                      "in 1 of 1\n", text)

    def test_the_walks_and_what_hit_the_squad(self):
        text = printed(thorim.show_doors, load(doors_pull()))
        self.assertIn("  3.0 s Colossus dead to the Giant on the tank; was 16.5, aim 13.5 at most\n"
                      "  16.0 s Giant dead to the tank at the jump; was 27.0, aim 21.5 at most\n"
                      "  32.0 s Colossus dead to the tank at the jump; was 74.2, aim 66 at most\n"
                      "  1.00 corridor Runic Smash hits a pull; was 1.69, aim no more\n"
                      "  1.00 Colossus Smash hits a pull; was 0.4, aim no more\n"
                      "  1.00 Colossus Charge hits a pull; was 0.21, aim no more\n"
                      "  2.00 Stomp hits on ranged and healers a pull; was 3.89, aim no more\n"
                      "  1.00 squad deaths before phase 2 a pull; was 0.08, aim no more\n", text)

    def test_a_pull_that_never_got_there(self):
        text = printed(thorim.show_doors, load([rec for rec in doors_pull() if rec.get("t", 0) < 15000]))
        self.assertIn("  - yd Colossus dead, from his doors; was 27.8, aim 12 at most\n", text)
        self.assertIn("  `thorim.giantclimb` in 0 of 1 pull(s); hard mode kept in 0 of 1\n", text)

    def test_a_window_reads_every_pull_its_reports_list(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            for index in (1, 2):
                (root / f"603_{index}_thorim_1789800000.ndjson").write_text(
                    "".join(json.dumps(rec) + "\n" for rec in doors_pull()), encoding="utf-8")
            report = root / "report.md"
            report.write_text("".join(f"| {index} | uld{index} ({comp}) | run | kill | 603_{index}_thorim_1789800000.ndjson"
                                      " |\n" for index, comp in ((1, "A"), (2, "B"), (3, "B"))), encoding="utf-8")
            with mock.patch.object(thorim, "ProcessPoolExecutor", ThreadPoolExecutor):
                text = printed(thorim.show_window, ["--doors", "--window", str(report), "--traces", str(root)])
        self.assertIn("DOORS over 2 of 3 pulls\n  10.0 yd Colossus dead, from his doors (p10 10.0, p90 10.0, n 2); was "
                      "27.8, aim 12 at most\n", text)
        self.assertIn("  B: 1 pulls, Colossus dead to the tank at the jump 32.0 s, hard mode kept in 1, squad deaths "
                      "before phase 2 1\n", text)


def ahead_pull() -> list[dict]:
    def told(when: int, key: str, text: str) -> dict:
        return {"t": when, "e": "note", "g": HEALER, "k": key, "txt": text}

    def heal(when: int, target: int, takes: int = 1000) -> dict:
        return {"t": when, "e": "cast", "s": HEALER, "sp": 48782, "tgt": target, "ct": takes}

    def hit(when: int, tank: int, size: int, spell: int = 0) -> dict:
        return {"t": when, "e": "dmg", "s": THORIM, "d": tank, "sp": spell, "a": size, "ok": 0, "hp": 50.0}

    health = {TANK_A: 80.0, TANK_B: 100.0, MELEE: 100.0, RANGED: 100.0, HEALER: 100.0}
    rows = [{"t": when, "e": "snap", "u": [[THORIM, *BOSS, 419.5, FACING, 60.0, 0, TANK_A],
                                           *([guid, *TANK_SPOT, 419.44, 0, pct, 40.0 - when / 10000, 0]
                                             for guid, pct in health.items())]}
            for when in (1000, 100000, 121000, 161000, 170000)]
    records = [*(rec for rec in pull()[:4]), {"t": 0, "e": "spell", "sp": 48782, "n": "Holy Light"},
               {"t": 0, "e": "spell", "sp": 48825, "n": "Holy Shock"},
               {"t": 0, "e": "pull", "boss": "thorim", "src": "step"},
               {"t": 1000, "e": "note", "g": TANK_A, "k": "thorim.p2start", "txt": 1000},
               {"t": 2000, "e": "note", "g": RANGED, "k": "thorim.sifjoined", "txt": 1},
               told(10000, "thorim.ahead", f"cast {TANK_A} by 1 size 20000 left 24"), heal(10000, TANK_A),
               hit(10800, TANK_A, 20000), told(11000, "thorim.ahead", f"through {TANK_A}"), hit(12500, TANK_A, 20000),
               told(20000, "thorim.ahead", f"cast {TANK_A} by 1 size 20000 left 30"), heal(20000, TANK_A),
               told(20500, "thorim.ahead", f"let go {TANK_A}"), hit(20800, TANK_A, 30000, 62130),
               told(21000, "thorim.spike", f"{TANK_A} with 48825 in 900 short 4000"),
               {"t": 90000, "e": "death", "g": MELEE, "killer": THORIM, "x": 0, "y": 0, "z": 0,
                "blow": [THORIM, 9000], "rewind": []},
               hit(172500, TANK_A, 20000), hit(173500, TANK_A, 20000), hit(174500, TANK_A, 15000),
               {"t": 174500, "e": "death", "g": TANK_A, "killer": THORIM, "x": 0, "y": 0, "z": 0,
                "blow": [THORIM, 15000], "rewind": []},
               {"t": 181000, "e": "end", "out": "kill"}, *rows]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class CommandLine(unittest.TestCase):
    def test_it_opens(self):
        with mock.patch.object(sys, "argv", ["thorim.py", "--help"]), \
                contextlib.redirect_stdout(io.StringIO()) as out, self.assertRaises(SystemExit) as left:
            thorim.main()
        self.assertEqual(left.exception.code, 0)
        self.assertIn("--ahead", out.getvalue())


class HealsAhead(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(thorim.show_ahead, load(ahead_pull())), (
            "HEALS AHEAD\n"
            "  heals ahead: 2 cast, 0.7 a minute; 1 through, 1 let go, 0 broken; the hit would have left a median 30%\n"
            "  casts ahead by healer: Mender 2\n"
            "  spike answers: Holy Shock 1; the tank a median 4k short\n"
            "  a cast heal under way at 16.7% of his 6 hits on a tank\n"
            "  to the first tank death, +174 s: healer mana at +120/+160 s 28/24%, 1 raid death(s)\n"
            "  tanks dead within 4 s from 60% or more, the raid up: 1\n"
            "    +173.5 s Anvil: 3 hits in 2.0 s for 55k, 55k his; no cast heal under way at the first\n"
            "  heals ahead landed on the tank they were for: 0, - overheal; - within 0.7 s of another healer's, - "
            "overheal\n"
            "  heals ahead let go: 1, 1 with the tank 20% or more down as they were due\n"
            "  heals ahead followed onto a later cast: 0 of 2, 0 of those let go\n"
            "  casts broken for a spike: 0\n"
            "  hits of 30% of a tank's health or more, the raid up: a cast heal under way at - of 0\n"
            "  Lightning Charge hits of that size: a heal ahead under way at - of 0, any cast heal at -\n"))

    def test_a_tank_dead_from_low_health_or_with_the_raid_down_is_left_out(self):
        low = [{**rec, "u": [[*row[:5], 50.0, *row[6:]] if row[0] == TANK_A else row for row in rec["u"]]}
               if rec.get("e") == "snap" else rec for rec in ahead_pull()]
        self.assertIn("the raid up: 0\n", printed(thorim.show_ahead, load(low)))
        down = ahead_pull() + [{"t": 90001, "e": "death", "g": RANGED, "killer": THORIM, "x": 0, "y": 0, "z": 0,
                                "blow": [THORIM, 9000], "rewind": []}]
        self.assertIn("the raid up: 0\n", printed(thorim.show_ahead, load(sorted(down, key=lambda rec: rec.get("t", -1)))))

    def test_a_pull_without_phase_2_reads_empty(self):
        records = [rec for rec in ahead_pull() if rec.get("k") != "thorim.p2start"]
        self.assertEqual(printed(thorim.show_ahead, load(records)), "HEALS AHEAD\n")

    def test_a_window(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            (root / "603_1_thorim_1789800000.ndjson").write_text(
                "".join(json.dumps(rec) + "\n" for rec in ahead_pull()), encoding="utf-8")
            report = root / "report.md"
            report.write_text("| 1 | uld1 (A) | run | kill | 603_1_thorim_1789800000.ndjson |\n", encoding="utf-8")
            with mock.patch.object(thorim, "ProcessPoolExecutor", ThreadPoolExecutor):
                text = printed(thorim.show_window, ["--ahead", "--window", str(report), "--traces", str(root)])
        self.assertIn("HEALS AHEAD over 1 of 1 pulls\n  a tank dead within 4 s from 60% or more, the raid up: 1 of 1 "
                      "pulls, 1 deaths; median 3 hits in 2.0 s for 55k, a cast heal under way at the first in 0; was ",
                      text)
        self.assertIn("  a cast heal under way at 16.7% of his 6 hits on a tank; was 33%, aim 60% at least\n", text)
        self.assertIn("at +120 s 28% (n 1), at +160 s 24% (n 1); was ", text)
        self.assertIn("  A: 1 pulls, 1 with such a death, 1 kills, 1 in hard mode\n", text)
        self.assertIn(f"any cast heal at -; {thorim.AHEAD_QUALITY['Lightning Charge']}\n", text)

    def test_a_window_with_the_setting_on_and_off(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            for inst, setting in ((1, 1), (2, 0)):
                records = ahead_pull()
                records[0] = {**records[0], "cfg": {"predictive-healing": setting}}
                (root / f"603_{inst}_thorim_1789800000.ndjson").write_text(
                    "".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
            report = root / "report.md"
            report.write_text("| 1 | uld1 (A) | run | kill | 603_1_thorim_1789800000.ndjson |\n"
                              "| 2 | uld2 (B) | run | kill | 603_2_thorim_1789800000.ndjson |\n", encoding="utf-8")
            with mock.patch.object(thorim, "ProcessPoolExecutor", ThreadPoolExecutor):
                text = printed(thorim.show_window, ["--ahead", "--window", str(report), "--traces", str(root)])
        self.assertIn("  with predictive-healing on: 1 pulls\n", text)
        self.assertIn("  A: 1 pulls, 1 with such a death, 1 kills, 1 in hard mode\n"
                      "  with predictive-healing off: 1 pulls\n", text)


FELGUARD = (2 << 32) | 7


def evade_pull(recall: bool = False) -> list[dict]:
    guard_at, pet_at = (2231.9, -282.9, 412.2), (2232.6, -280.5, 412.2)
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": GUARD, "en": 32874, "n": "Iron Ring Guard"},
               {"t": 0, "e": "unit", "g": FELGUARD, "en": 17252, "n": "Thooroon", "own": RANGED}]
    if recall:
        records.append({"t": 4500, "e": "note", "g": RANGED, "k": "thorim.petunreach", "txt": str(GUARD)})
        records.append({"t": 5000, "e": "move", "g": TANK_A, "k": "point", "ok": 1, "r": "",
                        "by": "thorim unreachable step action"})
    for t in range(1000, 16001, 1000):
        hp = 100 if t <= 1000 else (96 if t <= 3000 else (100 if t <= 11000 else 80))
        units = [[THORIM, BOSS[0], BOSS[1], 430.0, FACING, 100, 0, 0],
                 [GUARD, *guard_at, 0, hp, 0, FELGUARD if t <= 11000 else MELEE],
                 [FELGUARD, *pet_at, 0, 80, 0, GUARD],
                 [MELEE, guard_at[0] + 3.0, guard_at[1], guard_at[2], 0, 100, 0, 0 if 4000 <= t <= 11000 else GUARD],
                 [RANGED, guard_at[0] + 20.0, guard_at[1], guard_at[2], 0, 100, 80, 0 if 4000 <= t <= 11000 else GUARD],
                 [HEALER, guard_at[0] + 60.0, guard_at[1], guard_at[2], 0, 100, 80, 0]]
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 16000, "e": "end", "out": "wipe"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Evade(unittest.TestCase):
    def test_a_corridor_guard_regenerating_on_a_pet(self):
        text = printed(thorim.show_evade, load(evade_pull()))
        self.assertIn("0:02.000-0:11.000 Iron Ring Guard 9.0 s, full from 0:04.000, on Thooroon (Darter) (pet) 2.5 yd "
                      "off; bots within 40 yd without a target p50 2; `thorim.petunreach` recalls 0", text)
        self.assertIn("all: stretches 1, 9.0 s (on pets 1, 9.0 s); `thorim.petunreach` recalls 0", text)

    def test_the_recall_for_it(self):
        text = printed(thorim.show_evade, load(evade_pull(recall=True)))
        self.assertIn("`thorim.petunreach` recalls 1\n  all: stretches 1, 9.0 s (on pets 1, 9.0 s); "
                      "`thorim.petunreach` recalls 1; `thorim unreachable step action` moves 1", text)

    def test_a_guard_never_hurt_is_no_evade(self):
        records = [rec for rec in evade_pull() if rec.get("e") != "snap"]
        records += [{"t": t, "e": "snap", "u": [[GUARD, 2231.9, -282.9, 412.2, 0, 100, 0, FELGUARD]]}
                    for t in range(1000, 8001, 1000)]
        self.assertIn("all: stretches 0, 0.0 s", printed(thorim.show_evade, load(records)))


LEFT_HAND_BUNNY = (1 << 32) | 8
RIGHT_HAND_BUNNY = (1 << 32) | 9
FIREBALL = 42833
CHARGE = 11578
HEROIC_STRIKE = 47450


def runic_smash_pull() -> list[dict]:
    dodge = "thorim runic smash action"
    records = [pull()[0],
               {"t": 0, "e": "unit", "g": THORIM, "en": 32865, "n": "Thorim", "b": 1},
               {"t": 0, "e": "unit", "g": LEFT_HAND_BUNNY, "en": 33141, "n": "Thorim Golem Left Hand Bunny"},
               {"t": 0, "e": "unit", "g": RIGHT_HAND_BUNNY, "en": 33140, "n": "Thorim Golem Right Hand Bunny"},
               {"t": 0, "e": "spell", "sp": FIREBALL, "n": "Fireball"},
               {"t": 0, "e": "spell", "sp": CHARGE, "n": "Charge"},
               {"t": 0, "e": "spell", "sp": HEROIC_STRIKE, "n": "Heroic Strike"},
               {"t": 5500, "e": "move", "g": RANGED, "k": "point", "ok": 1, "r": "", "by": dodge},
               {"t": 6000, "e": "move", "g": MELEE, "k": "point", "ok": 1, "r": "", "by": dodge},
               {"t": 7000, "e": "cast", "s": MELEE, "sp": CHARGE, "tgt": GUARD},
               {"t": 7100, "e": "move", "g": MELEE, "k": "point", "ok": 0, "r": "blocked", "by": dodge},
               {"t": 10000, "e": "dmg", "s": LEFT_HAND_BUNNY, "d": RANGED, "sp": 62465, "a": 9000, "ok": 0, "hp": 40.0},
               {"t": 10001, "e": "dmg", "s": LEFT_HAND_BUNNY, "d": RANGED, "sp": 62465, "a": 9000, "ok": 1, "hp": 0.0},
               {"t": 10001, "e": "dmg", "s": LEFT_HAND_BUNNY, "d": MELEE, "sp": 62465, "a": 9000, "ok": 0, "hp": 70.0},
               {"t": 10002, "e": "dmg", "s": LEFT_HAND_BUNNY, "d": TANK_A, "sp": 62465, "a": 9000, "ok": 0, "hp": 80.0},
               {"t": 10005, "e": "death", "g": RANGED, "killer": LEFT_HAND_BUNNY, "x": 2214.0, "y": -307.0, "z": 412.1,
                "blow": [LEFT_HAND_BUNNY, 9000], "rewind": [[10001, LEFT_HAND_BUNNY, 62465, 9000]]},
               {"t": 13000, "e": "move", "g": HEALER, "k": "point", "ok": 1, "r": "", "by": dodge},
               {"t": 14000, "e": "move", "g": HEALER, "k": "point", "ok": 0, "r": "wait", "by": dodge},
               {"t": 18000, "e": "dmg", "s": RIGHT_HAND_BUNNY, "d": HEALER, "sp": 62465, "a": 10000, "ok": 0,
                "hp": 75.0},
               {"t": 18000, "e": "dmg", "s": RIGHT_HAND_BUNNY, "d": FELGUARD, "sp": 62465, "a": 10000, "ok": 0,
                "hp": 75.0}]
    for t in range(1000, 20001, 500):
        ranged_hp = 100 if t <= 10000 else 0
        units = [[THORIM, BOSS[0], BOSS[1], 430.0, FACING, 100, 0, 0, 0, 0, 0],
                 [RANGED, 2214.0, -307.0, 412.1, 0, ranged_hp, 80, GUARD, 0, 8, FIREBALL if 6000 <= t <= 9500 else 0],
                 [MELEE, 2216.0, -309.0, 412.1, 0, 100, 0, GUARD, 0, 8, HEROIC_STRIKE],
                 [TANK_A, 2220.0, -310.0, 412.1, 0, 100, 0, GUARD, 0, 0, 0],
                 [HEALER, 2238.0 - (t - 13000) / 1000.0, -300.0, 412.1, 0, 100, 80, 0, 1, 8, 0]]
        records.append({"t": t, "e": "snap", "u": units})
    records.append({"t": 20000, "e": "end", "out": "wipe"})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class RunicSmash(unittest.TestCase):
    def test_what_held_each_victim_in_the_lane(self):
        text = printed(thorim.show_runicsmash, load(runic_smash_pull()))
        self.assertIn("  0:10.000 right lane: Anvil (tank) 1 hit 9k: no dodge; Cleaver (melee) 1 hit 9k: dodge 4.0 s "
                      "before, Charge, stunned or rooted; Darter (ranged) 2 hit 18k, dead: dodge 4.5 s before, casting "
                      "Fireball\n", text)
        self.assertIn("  0:18.000 left lane: Mender (heal) 1 hit 10k: dodge 5.0 s before, re-target refused\n", text)
        self.assertIn("  all: landings with a hit 2, hits on players 5, players hit 4, dead 1; first hold in the lane: "
                      "no dodge 1, charge or leap 1, casting 1, re-target refused 1", text)

    def test_no_hit(self):
        records = [rec for rec in runic_smash_pull() if rec.get("sp") != 62465]
        self.assertIn("no Runic Smash hit on a player", printed(thorim.show_runicsmash, load(records)))


class Deaths(unittest.TestCase):
    def test_by_phase_and_mechanic(self):
        self.assertEqual(printed(thorim.show_deaths, load(pull())), (
            "DEATHS BY MECHANIC\n"
            "  phase 1    1  Iron Ring Guard Impale\n"
            "  phase 2    1  Chain Lightning\n"
            "  no tank death in phase 2\n"))

    def test_before_the_first_tank_death(self):
        records = pull()
        records.insert(-1, {"t": 36000, "e": "death", "g": TANK_A, "killer": THORIM, "x": 2110.75, "y": -252.65,
                            "z": 419.4, "blow": [THORIM, 20000], "rewind": [[36000, THORIM, 0, 20000]]})
        text = printed(thorim.show_deaths, load(records))
        self.assertIn("  phase 2    1  Thorim melee on a tank\n", text)
        self.assertIn("  before the first tank death (+35.0 s): Chain Lightning 1\n", text)
        self.assertIn("  healers dead before it: Mender -0.5 s Iron Ring Guard Impale\n", text)

    def test_banner(self):
        self.assertIn("outcome kill at 0:40.000, 2 death(s), phase 2 at 0:01.000, hard mode",
                      printed(thorim.show_banner, load(pull())))

    def test_banner_flags_a_starved_server(self):
        self.assertIn("server starved: 100% of the pull in snapshot gaps over 350 ms (~250 when it keeps up)",
                      printed(thorim.show_banner, load(pull())))

    def test_starved_share(self):
        self.assertAlmostEqual(thorim.starved_share([0, 250, 500, 1200, 1450]), 700 / 1450)
        self.assertEqual(thorim.starved_share([0, 250, 460, 750]), 0.0)
        self.assertEqual(thorim.starved_share([5]), 0.0)


WOLF = (1 << 32) | 7


def pet_taunt_pull() -> list[dict]:
    records = pull()
    for rec in records:
        if rec.get("e") == "snap" and rec["t"] in (13000, 14000):
            rec["u"][0][7] = WOLF if rec["t"] == 13000 else MELEE
    records += [
        {"t": 0, "e": "unit", "g": WOLF, "en": 29264, "n": "Spirit Wolf", "own": MELEE},
        {"t": 500, "e": "cast", "s": WOLF, "sp": 58857, "tgt": 0, "ct": 0},
        {"t": 12500, "e": "cast", "s": WOLF, "sp": 58857, "tgt": 0, "ct": 0},
        {"t": 12600, "e": "note", "g": MELEE, "k": "raid.guardiantaunt", "txt": "Twin Howl off"},
        {"t": 12600, "e": "note", "g": MELEE, "k": "raid.guardiantaunt", "txt": "Spirit Wolf Leap off"},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class PetTaunts(unittest.TestCase):
    def test_a_wolf_taunt_and_the_stretch_it_opens(self):
        text = printed(thorim.show_pettaunts, load(pet_taunt_pull()))
        self.assertIn("Twin Howl casts phase 1 / phase 2: 1 / 1; guardian taunt autocasts toggled Spirit Wolf Leap "
                      "off 1, Twin Howl off 1 (raid.guardiantaunt)", text)
        self.assertIn("phase 2: Thorim on a pet or guardian 1x; off the tanks after them 2.0 s, longest 2.0 s", text)
        self.assertIn("+  12.0 Spirit Wolf (Cleaver) 0.5 s after its Twin Howl, back on a tank after 2.0 s, on the "
                      "way Cleaver", text)

    def test_without_the_toggle_probe(self):
        records = [rec for rec in pet_taunt_pull() if rec.get("k") != "raid.guardiantaunt"]
        self.assertIn("toggled none, or no raid.guardiantaunt probe",
                      printed(thorim.show_pettaunts, load(records)))

    def test_without_phase_2(self):
        records = [rec for rec in pet_taunt_pull() if rec.get("k") != "thorim.p2start"]
        text = printed(thorim.show_pettaunts, load(records))
        self.assertIn("Twin Howl casts phase 1 / phase 2: 2 / 0", text)
        self.assertIn("phase 2 never started", text)


def strike_pull(probe: bool = True) -> list[dict]:
    records = pull()
    records.pop()
    records += [
        {"t": 9000, "e": "dmg", "s": THORIM, "d": TANK_A, "sp": 62130, "a": 15000, "ok": 0, "hp": 90.0},
        {"t": 87500, "e": "cast", "s": HEALER, "sp": 48782, "tgt": TANK_B, "ct": 2000},
        {"t": 88000, "e": "cast", "s": HEALER, "sp": 48785, "tgt": MELEE, "ct": 1500},
        {"t": 89000, "e": "heal", "s": HEALER, "d": TANK_B, "sp": 48782, "a": 9000, "oh": 1000, "hp": 80.0},
        {"t": 89500, "e": "cast", "s": HEALER, "sp": 48825, "tgt": TANK_B, "ct": 0},
        {"t": 90000, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 62130, "a": 30000, "ok": 0, "hp": 60.0},
        {"t": 110000, "e": "dmg", "s": THORIM, "d": TANK_A, "sp": 62130, "a": 30000, "ok": 5000, "hp": 40.0},
        {"t": 120000, "e": "dmg", "s": THORIM, "d": MELEE, "sp": 62130, "a": 30000, "ok": 9000, "hp": 50.0},
        {"t": 120000, "e": "end", "out": "wipe"},
    ]
    if probe:
        records += [{"t": t, "e": "note", "g": HEALER, "k": "thorim.strikeheal", "txt": txt}
                    for t, txt in ((87000, "holder"), (90100, "free"), (107500, "holder"), (110100, "free"))]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Strikes(unittest.TestCase):
    def test_each_strike_and_the_casts_before_it(self):
        text = printed(thorim.show_strikes, load(strike_pull()))
        self.assertIn("+   8.0 Anvil (tank) at 90%: 15.0k, 0.0k absorbed, lived; healer casts in the 3 s before 0 of 0 "
                      "aimed at him, 0.0k landed on him; strike heal on 0 healers", text)
        self.assertIn("+  89.0 Bulwark (tank) at 60%: 30.0k, 0.0k absorbed, lived; healer casts in the 3 s before 2 of "
                      "3 aimed at him, 8.0k landed on him; strike heal on 1 healers", text)
        self.assertIn("+ 109.0 Anvil (tank) at 40%: 30.0k, 0.0k absorbed, killed;", text)
        self.assertIn("+ 119.0 Cleaver (melee) at 50%: 30.0k, 0.0k absorbed, killed; healer casts in the 3 s before 0 "
                      "of 0 aimed at him, 0.0k landed on him; strike heal on 0 healers", text)

    def test_totals_before_and_from_85_s(self):
        text = printed(thorim.show_strikes, load(strike_pull()))
        self.assertIn("on tanks before +85 s: 1, the struck at the hit p50 90% min 90%, killed 0; healer casts in the "
                      "3 s before aimed at him 0 of 0; strike heal on p50 0 healers", text)
        self.assertIn("on tanks from +85 s: 2, the struck at the hit p50 40% min 40%, killed 1 (at 40%); healer casts "
                      "in the 3 s before aimed at him 2 of 3; strike heal on p50 1 healers", text)
        self.assertIn("on others: 1, killed 1", text)

    def test_the_phase_2_line(self):
        self.assertIn("strikes           on tanks from +85 s 2, the struck at the hit p50 40% min 40%, killed 1 (at "
                      "40%); healer casts in the 3 s before aimed at him 2 of 3; strike heal on p50 1 healers",
                      printed(thorim.show_phase2, load(strike_pull())))
        self.assertIn("strikes           on tanks from +85 s none", printed(thorim.show_phase2, load(pull())))

    def test_without_the_probe(self):
        text = printed(thorim.show_strikes, load(strike_pull(probe=False)))
        self.assertIn("+  89.0 Bulwark (tank) at 60%: 30.0k, 0.0k absorbed, lived; healer casts in the 3 s before 2 of "
                      "3 aimed at him, 8.0k landed on him\n", text)
        self.assertIn("aimed at him 2 of 3; no thorim.strikeheal probe", text)

    def test_without_phase_2(self):
        records = [rec for rec in strike_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_strikes, load(records)))


def holder_heal_pull() -> list[dict]:
    records = pull()
    for rec in records:
        if rec.get("e") == "snap" and 16000 <= rec["t"] <= 18000:
            rec["u"][1][5] = 40
    records += [
        {"t": 12000, "e": "cast", "s": HEALER, "sp": 48782, "tgt": TANK_A, "ct": 2000},
        {"t": 16500, "e": "cast", "s": HEALER, "sp": 48782, "tgt": TANK_A, "ct": 2000},
        {"t": 17000, "e": "cast", "s": HEALER, "sp": 4987, "tgt": RANGED, "ct": 0},
        {"t": 17000, "e": "veto", "g": HEALER, "m": "thorim healer dispel hold", "a": "cleanse magic on party"},
        {"t": 17200, "e": "cast", "s": HEALER, "sp": 48123, "tgt": THORIM, "ct": 2500},
        {"t": 17500, "e": "cast", "s": HEALER, "sp": 5019, "tgt": THORIM, "ct": 0},
        {"t": 17800, "e": "cast", "s": HEALER, "sp": 48785, "tgt": RANGED, "ct": 1500},
        {"t": 21000, "e": "cast", "s": HEALER, "sp": 48782, "tgt": TANK_B, "ct": 2000},
        {"t": 22000, "e": "cast", "s": HEALER, "sp": 20267, "tgt": TANK_B, "tr": 1},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class HolderHeals(unittest.TestCase):
    def test_casts_by_the_holders_health(self):
        text = printed(thorim.show_holderheals, load(holder_heal_pull()))
        self.assertIn("+15 s to the end, Thorim on a tank:", text)
        self.assertIn("holder under 50%: casts 5, on him 1 (20%), dispels 1, wand 1, on others 1 (their health p50 "
                      "100%), on enemies 1, untargeted 0\n    Mender (priest) 5: on him 1, dispels 1, wand 1", text)
        self.assertIn("holder 50-95%: casts 1, on him 1 (100%), dispels 0, wand 0, on others 0 (their health p50 -), "
                      "on enemies 0, untargeted 0", text)
        self.assertIn("holder 95% and up: casts 0, on him 0, dispels 0, wand 0", text)
        self.assertIn("`thorim healer dispel hold` veto rows in phase 2: 1", text)

    def test_the_phase_2_line(self):
        self.assertIn("holder casts      healer casts with the holder under 50% from +15 s to the first tank death 5: "
                      "on him 1, dispels 1, wand 1, others 1, enemies 1",
                      printed(thorim.show_phase2, load(holder_heal_pull())))

    def test_without_phase_2(self):
        records = [rec for rec in holder_heal_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_holderheals, load(records)))


def take_pull(probe: bool = True) -> list[dict]:
    records = pull()
    for rec in records:
        if rec.get("e") == "snap" and rec["t"] >= 25000:
            rec["u"][2][5] = 15 if 26000 <= rec["t"] < 28000 else 0
    records += [
        {"t": 19500, "e": "act", "g": TANK_B, "a": "thorim unbalancing strike swap action", "rel": 62.0, "vd": "OK"},
        {"t": 19500, "e": "cast", "s": TANK_B, "sp": 62124, "tgt": THORIM},
        {"t": 22000, "e": "aura", "d": TANK_B, "s": THORIM, "sp": 62130, "r": 0, "st": 1, "dur": 15000, "p": 0},
        {"t": 25000, "e": "death", "g": TANK_A, "killer": THORIM, "x": 2107.25, "y": -252.65, "z": 419.37,
         "blow": [THORIM, 30000], "rewind": [[25000, THORIM, 0, 30000]]},
        {"t": 26500, "e": "act", "g": TANK_A, "a": "thorim unbalancing strike swap action", "rel": 62.0, "vd": "OK"},
        {"t": 26800, "e": "cast", "s": TANK_A, "sp": 355, "tgt": THORIM},
        {"t": 27500, "e": "act", "g": TANK_A, "a": "thorim tank pickup action", "rel": 62.0, "vd": "OK"},
        {"t": 27500, "e": "cast", "s": TANK_A, "sp": 355, "tgt": THORIM},
        {"t": 28000, "e": "death", "g": TANK_A, "killer": THORIM, "x": 2107.25, "y": -252.65, "z": 419.37,
         "blow": [THORIM, 30000], "rewind": [[28000, THORIM, 0, 30000]]},
    ]
    if probe:
        records += [{"t": t, "e": "note", "g": TANK_A, "k": "thorim.swaphold", "txt": txt}
                    for t, txt in ((19400, "due"), (23000, "low"), (23500, "none"), (26200, "low"), (26600, "due"))]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Takes(unittest.TestCase):
    def test_each_take(self):
        text = printed(thorim.show_takes, load(take_pull()))
        self.assertIn("+  18.5 Bulwark (paladin) swap at 95%; from Anvil (tank) struck 0.5 s before; lived", text)
        self.assertIn("+  25.8 Anvil (warrior) swap at 15%, 1.8 s after its death; from Bulwark (tank) struck 4.8 s "
                      "before; dead 1.2 s later", text)
        self.assertIn("+  26.5 Anvil (warrior) pickup at 15%, 2.5 s after its death; from Bulwark (tank) struck 5.5 s "
                      "before; dead 0.5 s later", text)

    def test_totals(self):
        self.assertIn("all: takes 3; swaps 2, under 50% 1 (dead within 3 s 1); pickups 1, under 50% 1 (dead within "
                      "3 s 1); class taunts 0, under 50% 0 (dead within 3 s 0); within 10 s of the taker's death 2 "
                      "(dead within 3 s 2); swaps held for the taker's health 2",
                      printed(thorim.show_takes, load(take_pull())))

    def test_the_phase_2_line(self):
        self.assertIn("tank takes        swaps 2, under 50% 1 (dead within 3 s 1); pickups 1, under 50% 1 (dead within "
                      "3 s 1); swaps held for the taker's health 2", printed(thorim.show_phase2, load(take_pull())))

    def test_without_the_probe(self):
        self.assertIn("(dead within 3 s 2); no thorim.swaphold probe",
                      printed(thorim.show_takes, load(take_pull(probe=False))))

    def test_without_phase_2(self):
        records = [rec for rec in take_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_takes, load(records)))


def late_hold_pull(probe: bool = False, holder_dies: bool = False) -> list[dict]:
    records = pull()
    records += [{"t": t, "e": "cast", "s": THORIM, "sp": 62279, "tgt": THORIM} for t in range(2000, 10000, 1000)]
    records += [
        {"t": 5000, "e": "cast", "s": TANK_A, "sp": 871, "tgt": TANK_A},
        {"t": 6000, "e": "cast", "s": HEALER, "sp": 47788, "tgt": RANGED},
        {"t": 20200, "e": "cast", "s": TANK_B, "sp": 498, "tgt": TANK_B},
        {"t": 32000, "e": "cast", "s": HEALER, "sp": 33206, "tgt": TANK_B},
    ]
    if probe:
        records.append({"t": 20100, "e": "note", "g": TANK_B, "k": "thorim.holdcd", "txt": "none"})
    if holder_dies:
        records.append({"t": 36000, "e": "death", "g": TANK_B, "killer": THORIM, "x": 2110.75, "y": -252.65,
                        "z": 419.44, "blow": [THORIM, 30000], "rewind": [[36000, THORIM, 0, 30000]]})
    return sorted(records, key=lambda rec: rec.get("t", -1))


class LateHolds(unittest.TestCase):
    def test_each_late_hold(self):
        self.assertIn("+  19.0 Bulwark (paladin) at 90%, 8 stacks: opened Divine Protection +0.2 s; Pain Suppression "
                      "from Mender at 90% +12.0 s; held 20.0 s, lowest 90%",
                      printed(thorim.show_lateholds, load(late_hold_pull())))

    def test_a_paladin_saves_its_own_to_10_stacks(self):
        records = [rec for rec in late_hold_pull() if rec.get("sp") != 498]
        self.assertIn("8 stacks: its own saved; Pain Suppression", printed(thorim.show_lateholds, load(records)))
        records += [{"t": t, "e": "cast", "s": THORIM, "sp": 62279, "tgt": THORIM} for t in (10500, 11500)]
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("10 stacks: no cooldown in the opening; Pain Suppression", text)
        self.assertIn("late holds 1 from 6 stacks, opened with a cooldown 0 of 1 due (Barkskin or Frenzied Regeneration "
                      "0), an external 1, neither 0", text)

    def test_a_paladin_due_under_its_avenging_wrath(self):
        records = [rec for rec in late_hold_pull(holder_dies=True) if rec.get("sp") != 498]
        records += [{"t": t, "e": "cast", "s": THORIM, "sp": 62279, "tgt": THORIM} for t in (10500, 11500)]
        records.append({"t": 17000, "e": "cast", "s": TANK_B, "sp": 31884, "tgt": 0})
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("10 stacks: no cooldown in the opening (Avenging Wrath -3.0 s); Pain Suppression", text)
        self.assertIn("holder dead in its hold 1, past 12 s 1; paladins due under Avenging Wrath's marker 1", text)

    def test_the_first_hold_before_6_stacks_is_not_late(self):
        self.assertNotIn("Anvil (warrior) at", printed(thorim.show_lateholds, load(late_hold_pull())))

    def test_a_bear_opens_on_barkskin_and_frenzied_regeneration(self):
        records = [rec for rec in late_hold_pull() if rec.get("sp") != 498]
        next(rec for rec in records if rec.get("e") == "hdr")["roster"][1]["c"] = 11
        records += [{"t": 7000, "e": "cast", "s": TANK_B, "sp": 22812, "tgt": TANK_B},
                    {"t": 20300, "e": "cast", "s": TANK_B, "sp": 22812, "tgt": TANK_B},
                    {"t": 21600, "e": "cast", "s": TANK_B, "sp": 22842, "tgt": TANK_B}]
        trace = load(sorted(records, key=lambda rec: rec.get("t", -1)))
        text = printed(thorim.show_lateholds, trace)
        self.assertIn("Bulwark (druid) at 90%, 8 stacks: opened Barkskin +0.3 s, Frenzied Regeneration +1.6 s; Pain "
                      "Suppression", text)
        self.assertIn("opened with a cooldown 1 of 1 due (Barkskin or Frenzied Regeneration 1), an external 1, neither "
                      "0", text)
        self.assertIn("with two tanks up: Shield Wall by a tank 1, Guardian Spirit on a ranged 1; with fewer: none",
                      text)
        self.assertIn("; Barkskin, Frenzied Regeneration, Pain Suppression\n", printed(thorim.show_holds, trace))

    def test_totals_and_what_went_outside_them(self):
        text = printed(thorim.show_lateholds, load(late_hold_pull()))
        self.assertIn("late holds 1 from 6 stacks, opened with a cooldown 1 of 0 due (Barkskin or Frenzied Regeneration "
                      "0), an external 1, neither 0, holder dead in its hold 0, past 12 s 0; paladins due under "
                      "Avenging Wrath's marker 0; no thorim.holdcd probe", text)
        self.assertIn("phase 2 outside the late holds with two tanks up: Shield Wall by a tank 1, Guardian Spirit on a "
                      "ranged 1; with fewer: none", text)

    def test_frenzied_regeneration_and_divine_shield_outside_them(self):
        records = late_hold_pull() + [{"t": 7000, "e": "cast", "s": TANK_A, "sp": 22842, "tgt": TANK_A},
                                      {"t": 30000, "e": "cast", "s": TANK_B, "sp": 642, "tgt": TANK_B}]
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("Frenzied Regeneration by a tank 1", text)
        self.assertIn("Divine Shield by a tank 1", text)

    def test_what_went_outside_them_with_a_tank_down(self):
        records = late_hold_pull()
        for rec in records:
            if rec.get("e") == "snap" and rec["t"] >= 37000:
                rec["u"] = [row[:5] + [0] + row[6:] if row[0] == TANK_A else row for row in rec["u"]]
        records.append({"t": 38000, "e": "cast", "s": TANK_B, "sp": 48792, "tgt": TANK_B})
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("with two tanks up: Shield Wall by a tank 1, Guardian Spirit on a ranged 1; with fewer: "
                      "Icebound Fortitude by a tank 1", text)

    def test_the_holder_dying_and_the_probe(self):
        text = printed(thorim.show_lateholds, load(late_hold_pull(probe=True, holder_dies=True)))
        self.assertIn("from Mender at 90% +12.0 s; dead +16.0 s", text)
        self.assertIn("holder dead in its hold 1, past 12 s 1; paladins due under Avenging Wrath's marker 0; the "
                      "opening's pick none 1 (thorim.holdcd)", text)

    def test_a_missed_strike_starts_a_new_window_for_the_same_holder(self):
        records = [rec for rec in late_hold_pull() if rec.get("e") != "end"]
        records += [snap(t) for t in range(41000, 60001, 1000)] + [{"t": 60000, "e": "end", "out": "kill"}]
        records.append({"t": 40000, "e": "note", "g": TANK_B, "k": "thorim.holdextended", "txt": "3"})
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("+  19.0 Bulwark (paladin) at 90%, 8 stacks: opened Divine Protection +0.2 s; Pain Suppression "
                      "from Mender at 90% +12.0 s; held 20.0 s", text)
        self.assertIn("+  39.0 Bulwark (paladin) at 90%, 8 stacks, a missed strike later: its own saved; "
                      "no external; held 20.0 s", text)
        self.assertIn("late holds 2 from 6 stacks, opened with a cooldown 1 of 0 due (Barkskin or Frenzied Regeneration "
                      "0), an external 1, neither 1", text)
        self.assertIn("after a missed strike 1 (thorim.holdextended 1)", text)

    def test_a_dead_holder_starts_no_window(self):
        records = [rec for rec in late_hold_pull(holder_dies=True) if rec.get("e") != "end"]
        records += [snap(t) for t in range(41000, 60001, 1000)] + [{"t": 60000, "e": "end", "out": "wipe"}]
        for rec in records:
            if rec.get("e") == "snap" and rec["t"] >= 36000:
                rec["u"] = [row[:5] + [0] + row[6:] if row[0] == TANK_B else row for row in rec["u"]]
        self.assertNotIn("a missed strike later", printed(thorim.show_lateholds, load(records)))

    def test_a_holder_dead_before_the_late_holds(self):
        records = late_hold_pull() + [
            {"t": 15000, "e": "death", "g": TANK_A, "killer": THORIM, "x": 2110.75, "y": -252.65, "z": 419.44,
             "blow": [THORIM, 30000], "rewind": [[15000, THORIM, 0, 30000]]}]
        text = printed(thorim.show_lateholds, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("+   0.0 Anvil (warrior) at 90%, 0 stacks: begun before the late holds, own cooldowns spent in "
                      "phase 2 Shield Wall, healers' externals Guardian Spirit; dead +14.0 s", text)
        self.assertIn("holder dead in a hold begun before them 1", text)

    def test_the_elected_healer_when_no_external_went_out(self):
        records = [rec for rec in late_hold_pull() if rec.get("sp") != 33206]
        named = records + [{"t": 19000, "e": "note", "g": TANK_A, "k": "thorim.external", "txt": "0"},
                           {"t": 21000, "e": "note", "g": TANK_A, "k": "thorim.external", "txt": str(HEALER)}]
        nobody = records + [{"t": 19000, "e": "note", "g": TANK_A, "k": "thorim.external", "txt": "0"}]
        self.assertIn("no external (Mender elected); held 20.0 s",
                      printed(thorim.show_lateholds, load(sorted(named, key=lambda rec: rec.get("t", -1)))))
        self.assertIn("no external (nobody elected); held 20.0 s",
                      printed(thorim.show_lateholds, load(sorted(nobody, key=lambda rec: rec.get("t", -1)))))

    def test_the_phase_2_line(self):
        self.assertIn("late holds        1 from 6 stacks, opened with a cooldown 1 of 0 due (Barkskin or Frenzied "
                      "Regeneration 0), an external 1, neither 0, holder dead in its hold 0",
                      printed(thorim.show_phase2, load(late_hold_pull())))

    def test_without_phase_2(self):
        records = [rec for rec in late_hold_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_lateholds, load(records)))


def hold_pull(holder_dies: bool = False) -> list[dict]:
    records = late_hold_pull(holder_dies=holder_dies)
    for rec in records:
        if rec.get("e") == "snap" and rec["t"] == 26000:
            rec["u"] = [row[:5] + [30] + row[6:] if row[0] == TANK_B else row for row in rec["u"]]
    records += [
        {"t": 25000, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 0, "a": 18000, "ab": 2000, "ok": 0, "hp": 60.0},
        {"t": 26000, "e": "dmg", "s": THORIM, "d": TANK_B, "sp": 0, "a": 22000, "ab": 0, "ok": 0, "hp": 30.0},
        {"t": 27000, "e": "heal", "s": HEALER, "d": TANK_B, "sp": 48071, "a": 32000, "oh": 2000, "hp": 90.0},
    ]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Holds(unittest.TestCase):
    def test_each_hold(self):
        text = printed(thorim.show_holds, load(hold_pull()))
        self.assertIn("+   0.0 Anvil (warrior), 0 stacks, 19.0 s: swings landed 0, 0.3k/s taken, 0.0k/s absorbed, "
                      "0.0k/s healed; lowest 90%; Shield Wall\n", text)
        self.assertIn("+  19.0 Bulwark (paladin), 8 stacks, 20.0 s: swings landed 2, 3.0k/s taken, 0.1k/s absorbed, "
                      "1.5k/s healed; lowest 30%, under 40% from +6.0 s; Divine Protection, Pain Suppression\n", text)

    def test_the_holder_dying(self):
        self.assertIn("Divine Protection, Pain Suppression; dead +16.0 s",
                      printed(thorim.show_holds, load(hold_pull(holder_dies=True))))

    def test_without_phase_2(self):
        records = [rec for rec in hold_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_holds, load(records)))


def name_of(roster: list[dict], guid) -> str:
    return next(member["n"] for member in roster if member["g"] == guid)


def hand_pull(hand: bool = True, shield: bool = True, probe: bool = True, holder_dies: bool = False) -> list[dict]:
    records = [rec for rec in late_hold_pull(holder_dies=holder_dies) if rec.get("sp") != 498]
    roster = next(rec for rec in records if rec.get("e") == "hdr")["roster"]
    roster[1]["c"] = 11
    roster[2]["c"] = 2
    if shield:
        records.append({"t": 21000, "e": "cast", "s": MELEE, "sp": 642, "tgt": MELEE})
    if hand:
        records.append({"t": 22600, "e": "cast", "s": MELEE, "sp": 6940, "tgt": TANK_B})
    if probe:
        records += [{"t": 15000, "e": "note", "g": TANK_A, "k": "thorim.handreserve", "txt": str(MELEE)},
                    {"t": 15500, "e": "veto", "g": MELEE, "m": "thorim hand wrath hold", "a": "avenging wrath"},
                    {"t": 20200, "e": "note", "g": TANK_A, "k": "thorim.hand", "txt": str(MELEE)}]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Hands(unittest.TestCase):
    def test_a_shielded_hand(self):
        text = printed(thorim.show_hands, load(hand_pull()))
        self.assertIn("Bulwark (druid) at 90%, 8 stacks: Hand of Sacrifice from Cleaver (shielded damage dealer) at ",
                      text)
        self.assertIn(" +2.6 s, shielded -1.6 s, the holder at 90%; held 20.0 s, lowest 90%", text)
        self.assertIn("bare holds 1; a Hand 1 (shielded damage dealer 1, unshielded damage dealer 0, waiting tank 0), "
                      "p50 +2.6 s, holder dead 0, past 12 s 0; none 0, holder dead 0; a second Hand 0, holder dead 0",
                      text)
        self.assertIn("casters dead within 13 s 1; Divine Shields by a damage dealer 1, with no Hand within 6 s 0; "
                      "other Hands by these paladins from 6 stacks 0", text)
        self.assertIn("kept off Avenging Wrath first: Cleaver from +14.0 s; Avenging Wraths by a damage dealer from 5 "
                      "stacks 0; `thorim hand wrath hold` veto rows 1", text)

    def test_an_unshielded_hand_is_no_external(self):
        records = [rec for rec in hand_pull(shield=False) if rec.get("sp") != 33206]
        self.assertIn("unshielded damage dealer 1", printed(thorim.show_hands, load(records)))
        self.assertIn("an external 0, neither 1", printed(thorim.show_lateholds, load(records)))
        self.assertIn("; Hand of Sacrifice from a melee\n", printed(thorim.show_holds, load(records)))

    def test_no_hand(self):
        text = printed(thorim.show_hands, load(hand_pull(hand=False, holder_dies=True)))
        self.assertIn("8 stacks: no Hand (Cleaver elected); dead +16.0 s", text)
        self.assertIn("bare holds 1; a Hand 0 (shielded damage dealer 0, unshielded damage dealer 0, waiting tank 0), "
                      "p50 -, holder dead 0, past 12 s 0; none 1, holder dead 1; a second Hand 0, holder dead 0", text)
        self.assertIn("Divine Shields by a damage dealer 1, with no Hand within 6 s 1", text)
        self.assertIn("8 stacks: no Hand; held", printed(thorim.show_hands, load(hand_pull(hand=False, probe=False))))

    def test_a_second_hand_in_the_hold(self):
        records = hand_pull(holder_dies=True)
        records += [{"t": 30000, "e": "cast", "s": RANGED, "sp": 642, "tgt": RANGED},
                    {"t": 31500, "e": "cast", "s": RANGED, "sp": 6940, "tgt": TANK_B},
                    {"t": 15000, "e": "note", "g": TANK_A, "k": "thorim.handreserve2", "txt": str(RANGED)}]
        roster = next(rec for rec in records if rec.get("e") == "hdr")["roster"]
        next(member for member in roster if member["g"] == RANGED)["c"] = 2
        text = printed(thorim.show_hands, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn(f", again from {name_of(roster, RANGED)} +11.5 s; dead +16.0 s", text)
        self.assertIn("holder dead 1, past 12 s 1; none 0, holder dead 0; a second Hand 1, holder dead 1", text)
        self.assertIn("other Hands by these paladins from 6 stacks 0", text)
        self.assertIn(f"kept off Avenging Wrath first: Cleaver from +14.0 s, {name_of(roster, RANGED)} from +14.0 s",
                      text)

    def test_a_tank_with_its_own_or_a_paladin_is_not_bare(self):
        records = sorted(hand_pull() + [{"t": 20300, "e": "cast", "s": TANK_B, "sp": 61336, "tgt": TANK_B}],
                         key=lambda rec: rec.get("t", -1))
        self.assertIn("bare holds 0", printed(thorim.show_hands, load(records)))
        self.assertIn("bare holds 0", printed(thorim.show_hands, load(late_hold_pull())))

    def test_without_phase_2(self):
        records = [rec for rec in hand_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_hands, load(records)))


def innervate_pull() -> list[dict]:
    records = pull()
    records += [{"t": 5000, "e": "cast", "s": RANGED, "sp": 29166, "tgt": HEALER},
                {"t": 6000, "e": "cast", "s": HEALER, "sp": 29166, "tgt": HEALER},
                {"t": 4000, "e": "veto", "g": RANGED, "m": "thorim innervate hold", "a": "innervate"}]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Innervates(unittest.TestCase):
    def test_each_innervate(self):
        text = printed(thorim.show_innervates, load(innervate_pull()))
        self.assertIn("(ranged) at ", text)
        self.assertIn(" on Mender (heal) at ", text)
        self.assertIn(" on itself, ", text)
        self.assertIn("all: casts 2, on another healer 1 (by a ranged damage dealer 1), on itself 1; `thorim innervate "
                      "hold` veto rows 1", text)

    def test_without_phase_2(self):
        records = [rec for rec in innervate_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_innervates, load(records)))


def flip_pull(shield: bool = False) -> list[dict]:
    records = pull()
    records.append({"t": 19500, "e": "aura", "d": TANK_B, "s": THORIM, "sp": 62130, "r": 0, "st": 1, "dur": 15000,
                    "p": 0})
    if shield:
        records += [{"t": 18200, "e": "cast", "s": TANK_A, "sp": 642, "tgt": TANK_A},
                    {"t": 18200, "e": "aura", "d": TANK_A, "s": TANK_A, "sp": 642, "r": 0, "st": 1, "dur": 12000,
                     "p": 1}]
    return sorted(records, key=lambda rec: rec.get("t", -1))


class Flips(unittest.TestCase):
    def test_on_threat(self):
        text = printed(thorim.show_flips, load(flip_pull()))
        self.assertIn("+  19.0 Anvil (warrior) to Bulwark (paladin), struck 0.5 s before: on threat, held 20.0 s", text)
        self.assertIn("flips 1, from +85 s 0; under the holder's Divine Shield 0, onto a struck tank 1; Divine Shields "
                      "by a tank 0, while holding him 0", text)

    def test_under_divine_shield(self):
        text = printed(thorim.show_flips, load(flip_pull(shield=True)))
        self.assertIn("struck 0.5 s before: under the holder's Divine Shield, held 20.0 s", text)
        self.assertIn("under the holder's Divine Shield 1, onto a struck tank 1; Divine Shields by a tank 1, while "
                      "holding him 1", text)

    def test_a_taunt_is_no_flip(self):
        records = flip_pull() + [{"t": 19600, "e": "cast", "s": TANK_B, "sp": 62124, "tgt": THORIM}]
        text = printed(thorim.show_flips, load(sorted(records, key=lambda rec: rec.get("t", -1))))
        self.assertIn("flips 0, from +85 s 0", text)

    def test_without_phase_2(self):
        records = [rec for rec in flip_pull() if rec.get("k") != "thorim.p2start"]
        self.assertIn("phase 2 never started", printed(thorim.show_flips, load(records)))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_boss(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
            thorim.show_banner(trace)
            for _, _, section in thorim.SECTIONS:
                section(trace)
        self.assertIn("not a Thorim pull", out.getvalue())


if __name__ == "__main__":
    unittest.main()
