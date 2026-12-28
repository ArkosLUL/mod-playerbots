"""Tests for the Lich King reader.

    python -m unittest discover -s tools/botobs/tests

A synthetic 25H pull and the same pull on 25N pin each section. The banner reads a fixed declared set,
so the source can gain or lose keys under it, and the shared v14 fixture shows every section reads
empty on a trace that is not the Lich King rather than raising.
"""
from __future__ import annotations

import collections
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

from bosses import the_lich_king as lk  # noqa: E402
from raidobs import probes  # noqa: E402
from raidobs.trace import Trace  # noqa: E402

FULL_V14 = BOTOBS / "fixtures" / "full-v14.ndjson"

CREATURE = 1 << 32
LICH_KING = CREATURE | 970
GHOUL = CREATURE | 971
SHAMBLING = CREATURE | 972
TRAP = CREATURE | 973
SPHERE = CREATURE | 974
RAGING = CREATURE | 975
VALKYR_A = CREATURE | 976
VALKYR_B = CREATURE | 977
PUDDLE = CREATURE | 978
VILE = CREATURE | 979
WICKED = CREATURE | 980
BOMB = CREATURE | 981
SHAMBLING_B = CREATURE | 982
SHAMBLING_C = CREATURE | 983
VALKYR_C = CREATURE | 984
BULWARK = 7801  # tank
BASTION = 7802  # tank
MEND = 7803     # healer
SHIV = 7804     # melee
ARCANE = 7805   # ranged
ARKOS = 7806    # human melee

ROSTER = ((BULWARK, "Bulwark", "tank", 0), (BASTION, "Bastion", "tank", 0), (MEND, "Mend", "heal", 0),
          (SHIV, "Shiv", "melee", 0), (ARCANE, "Arcane", "ranged", 0), (ARKOS, "Arkos", "melee", 1))
UNITS = ((GHOUL, 37695, "Drudge Ghoul"), (SHAMBLING, 37698, "Shambling Horror"), (TRAP, 39137, "Shadow Trap"),
         (SPHERE, 36633, "Ice Sphere"), (RAGING, 36701, "Raging Spirit"), (VALKYR_A, 36609, "Val'kyr Shadowguard"),
         (VALKYR_B, 36609, "Val'kyr Shadowguard"), (PUDDLE, 38757, "Defile"), (VILE, 37799, "Vile Spirit"),
         (WICKED, 39190, "Wicked Spirit"), (BOMB, 39189, "Spirit Bomb"), (SHAMBLING_B, 37698, "Shambling Horror"),
         (SHAMBLING_C, 37698, "Shambling Horror"))

KEYS = ("lk.phase", "lk.tank", "lk.taunt", "lk.defensive", "lk.humancall", "lk.brake", "lk.addbrake",
        "lk.spiritbrake", "lk.spiritwait", "lk.infest", "lk.stand", "lk.plague",
        "lk.cure", "lk.enrage", "lk.stun", "lk.trap", "lk.silence", "lk.target", "lk.stack", "lk.defile",
        "lk.defilerun", "lk.valkyr", "lk.focus", "lk.siphon", "lk.side", "lk.vile", "lk.harvest", "lk.bombdodge",
        "lk.cover", "lk.external")
UNUSED_KEYS = ("lk.winterinbound", "lk.mtinbound", "lk.rangedinbound", "lk.sharedslot")
DECLARED = {key: (probes.HOLDER, "ICCHelpers_LichKing.cpp:1") for key in KEYS + UNUSED_KEYS}


def note(when: int, guid: int, key: str, value: str) -> dict:
    return {"t": when, "e": "note", "g": guid, "k": key, "txt": value}


def counter(guid: int) -> int:
    """The guid counter a probe value names a unit by."""
    return guid & 0xFFFFFFFF


def tag(rule: str, unit: int) -> str:
    return f"{rule} {counter(unit)}"


def aura(when: int, guid: int, spell: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": LICH_KING, "sp": spell, "r": removed, "st": 1}


def dmg(when: int, guid: int, spell: int, source: int = LICH_KING) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": guid, "sp": spell, "a": 10000}


def cast(when: int, source: int, spell: int, target: int | None = None) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target or source}


def cheat(when: int, guid: int, key: str, uses: int, target: int | None = None) -> dict:
    rec = {"t": when, "e": "cheat", "g": guid, "k": key, "n": uses}
    if target:
        rec["tgt"] = target
    return rec


def opening(diff: int) -> list[dict]:
    return [
        {"e": "hdr", "v": 14, "ts": 1789800000000, "map": 631, "inst": 5, "diff": diff, "boss": "the-lich-king",
         "bin": 1789799000000, "cfg": {"cheats": "food,taxi,raid", "mapthreads": 2, "iccbuffs": 1},
         "roster": [{"g": guid, "n": name, "r": role, "c": "warrior", "h": human}
                    for guid, name, role, human in ROSTER]},
        {"t": 0, "e": "pull", "boss": "the-lich-king", "src": "bossstate"},
        {"t": 1, "e": "spell", "sp": 871, "n": "Shield Wall"},
        {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King", "lvl": 83, "b": 1},
        *({"t": 1, "e": "unit", "g": guid, "en": entry, "n": name} for guid, entry, name in UNITS),
    ]


def phase_one() -> list[dict]:
    return [
        note(100, BULWARK, "lk.phase", "one"),
        note(110, MEND, "lk.phase", "one"),
        # Tanks: a taunt each, Shiv braked once, one Shield Wall window called to the human too.
        note(50, BULWARK, "lk.tank", "1"),
        note(50, BASTION, "lk.tank", "2"),
        note(100, BULWARK, "lk.defensive", "idle"),
        note(5000, BULWARK, "lk.taunt", tag("back", LICH_KING)),
        note(6000, BULWARK, "lk.taunt", "none"),
        note(15000, BASTION, "lk.taunt", tag("add", GHOUL)),
        note(16000, BASTION, "lk.taunt", "none"),
        note(30000, SHIV, "lk.brake", "1"),
        note(32000, SHIV, "lk.brake", "0"),
        note(50000, BULWARK, "lk.defensive", "shield wall"),
        note(50000, BULWARK, "lk.humancall", "Shield Wall"),
        cast(50500, BULWARK, 871),
        note(53000, BULWARK, "lk.defensive", "idle"),
        note(50, BULWARK, "lk.stand", "opening"),
        note(50, BASTION, "lk.stand", "opening"),
        note(50, MEND, "lk.stand", "opening"),
        note(50, ARCANE, "lk.stand", "opening"),
        note(4000, BULWARK, "lk.stand", "holder"),
        note(4000, BASTION, "lk.stand", "addtank"),
        note(4000, MEND, "lk.stand", "middle 1"),
        note(4000, ARCANE, "lk.stand", "middle 1"),
        note(100, MEND, "lk.target", "none"),
        note(4000, BULWARK, "lk.target", tag("boss", LICH_KING)),
        note(5000, SHIV, "lk.target", tag("boss", LICH_KING)),
        note(5000, ARCANE, "lk.target", tag("boss", LICH_KING)),
        note(15000, BASTION, "lk.target", tag("add", GHOUL)),
        # Plague: Mend delivers to a Shambling, Shiv is cured in an emergency, Bastion takes an add's.
        note(30200, MEND, "lk.plague", tag("walk", SHAMBLING)),
        note(33000, MEND, "lk.plague", tag("delivered", SHAMBLING)),
        note(33000, BASTION, "lk.cure", f"delivered {MEND}"),
        note(33500, BASTION, "lk.cure", "none"),
        note(34000, MEND, "lk.plague", "none"),
        note(45200, SHIV, "lk.plague", tag("walk", SHAMBLING)),
        dmg(46000, SHIV, 73914),
        note(46500, MEND, "lk.cure", f"emergency {SHIV}"),
        note(47000, MEND, "lk.cure", "none"),
        note(47000, SHIV, "lk.plague", "none"),
        note(50000, MEND, "lk.cure", f"addtank {BASTION}"),
        note(50500, MEND, "lk.cure", "none"),
        note(51500, MEND, "lk.cure", "totem"),
        note(52000, MEND, "lk.cure", "none"),
        dmg(51000, BASTION, 73914),
        # Adds: two Enrages called to Arcane, one Tranquilizing Shot, Shiv on the Frenzied Shambling.
        cast(20000, SHAMBLING, 72148),
        note(20100, ARCANE, "lk.enrage", str(counter(SHAMBLING))),
        cast(20500, ARCANE, 19801, SHAMBLING),
        note(20600, ARCANE, "lk.enrage", "none"),
        cast(42000, SHAMBLING, 72148),
        note(42100, ARCANE, "lk.enrage", str(counter(SHAMBLING))),
        note(42600, ARCANE, "lk.enrage", "none"),
        note(52000, SHIV, "lk.target", tag("frenzy", SHAMBLING)),
        note(56000, SHIV, "lk.target", tag("boss", LICH_KING)),
        note(53000, SHIV, "lk.addbrake", "1"),
        note(54500, SHIV, "lk.addbrake", "0"),
        note(100, BULWARK, "lk.infest", "1"),
        note(7000, BULWARK, "lk.infest", "0"),
        note(5100, MEND, "lk.cover", "1"),
        note(42050, SHIV, "lk.stun", str(SHAMBLING)),
        note(42400, SHIV, "lk.stun", "0"),
    ]


def heroic_one() -> list[dict]:
    return [
        # lk.stun is a traced map, so it names the whole guid
        cast(52000, SHAMBLING, 28747),
        note(52100, SHIV, "lk.stun", str(SHAMBLING)),
        note(53500, BULWARK, "lk.stun", str(SHAMBLING)),
        note(54000, SHIV, "lk.stun", "0"),
        note(56000, BULWARK, "lk.stun", "0"),
        note(25000, MEND, "lk.trap", tag("dodge", TRAP)),
        note(26500, MEND, "lk.trap", "none"),
        note(40000, ARCANE, "lk.trap", tag("dodge", TRAP)),
        note(41000, ARCANE, "lk.trap", "none"),
        note(41500, ARCANE, "lk.trap", tag("dodge", TRAP)),
        note(42500, ARCANE, "lk.trap", "none"),
        # Shiv's reach to him crosses the trap: it walks round, then waits with no clear spot
        note(43000, SHIV, "lk.trap", tag("reach", TRAP)),
        note(44500, SHIV, "lk.trap", tag("hold", TRAP)),
        note(46000, SHIV, "lk.trap", "none"),
        dmg(44000, ARKOS, 73529, TRAP),
        cheat(1000, BULWARK, "lk.heroicbuff", 4, ARKOS),
    ]


def winter_one() -> list[dict]:
    return [
        note(60000, BULWARK, "lk.phase", "winter1"),
        note(60500, BULWARK, "lk.stand", "gap"),
        note(60500, BASTION, "lk.stand", "gap"),
        note(60500, MEND, "lk.stand", "winter group 1"),
        note(60500, SHIV, "lk.stand", "winter group 1"),
        note(60500, ARCANE, "lk.stand", "winter guard 2"),
        note(61200, ARCANE, "lk.plague", "isolate"),
        note(64000, MEND, "lk.cure", f"isolated {ARCANE}"),
        note(64500, MEND, "lk.cure", "none"),
        note(64500, ARCANE, "lk.plague", "none"),
        # Both tanks take a spirit; Arcane shoots spheres, Shiv the spirits, Mend dispels two silences.
        note(64000, BULWARK, "lk.taunt", tag("spirit", RAGING)),
        note(64000, BULWARK, "lk.stand", "gap lead"),
        note(64000, BULWARK, "lk.target", tag("spirit", RAGING)),
        note(65000, BULWARK, "lk.taunt", "none"),
        note(65000, SHIV, "lk.target", tag("spirit", RAGING)),
        note(66000, BASTION, "lk.stand", "gap reach"),
        note(69000, ARCANE, "lk.target", tag("sphere", SPHERE)),
        note(70000, MEND, "lk.silence", str(ARCANE)),
        note(70500, MEND, "lk.silence", "none"),
        note(71000, ARCANE, "lk.target", "none"),
        note(72000, MEND, "lk.silence", str(SHIV)),
        note(72500, MEND, "lk.silence", "none"),
        note(76000, ARCANE, "lk.target", tag("sphere", SPHERE)),
        note(80000, SHIV, "lk.target", "none"),
        note(84000, BASTION, "lk.taunt", tag("spirit", RAGING)),
        note(85000, BASTION, "lk.taunt", "none"),
        note(85000, SHIV, "lk.target", tag("spirit", RAGING)),
        note(70000, SHIV, "lk.spiritbrake", "1"),
        note(71500, SHIV, "lk.spiritbrake", "0"),
        note(64000, SHIV, "lk.spiritwait", "1"),
        note(65000, SHIV, "lk.spiritwait", "0"),
        note(64000, ARCANE, "lk.spiritwait", "1"),
        note(68500, ARCANE, "lk.spiritwait", "0"),
        note(118000, BULWARK, "lk.stand", "quake"),
        note(118000, SHIV, "lk.stand", "quake"),
        note(118200, ARCANE, "lk.stand", "quake"),
    ]


def phase_two() -> list[dict]:
    return [
        note(125000, BULWARK, "lk.phase", "two"),
        *(note(125000, guid, "lk.stand", "none") for guid in (BULWARK, BASTION, MEND, SHIV, ARCANE)),
        *(note(125000, guid, "lk.target", tag("boss", LICH_KING)) for guid in (BULWARK, BASTION, SHIV, ARCANE)),
        note(125500, ARCANE, "lk.stack", "p2 1"),
        note(125500, MEND, "lk.stack", "p2 2"),
        note(125500, SHIV, "lk.stack", "p2 3"),
        note(130000, ARCANE, "lk.target", tag("spirit", RAGING)),
        note(131000, SHIV, "lk.stack", "p2 spirit"),
        note(135000, SHIV, "lk.stack", "p2 3"),
        note(140000, ARCANE, "lk.brake", "1"),
        note(140000, ARCANE, "lk.target", tag("boss", LICH_KING)),
        note(141500, ARCANE, "lk.brake", "0"),
        note(150000, ARCANE, "lk.brake", "1"),
        note(151000, ARCANE, "lk.brake", "0"),
        # Two Val'kyrs: Arcane and Shiv on the first, Bastion on the second.
        note(150000, 0, "lk.focus", str(VALKYR_A)),
        note(160000, 0, "lk.focus", "0"),
        note(150000, ARCANE, "lk.valkyr", tag("dps", VALKYR_A)),
        note(150000, SHIV, "lk.valkyr", tag("dps", VALKYR_A)),
        note(150000, BASTION, "lk.valkyr", tag("dps", VALKYR_B)),
        note(150000, ARCANE, "lk.target", tag("valkyr", VALKYR_A)),
        note(150000, SHIV, "lk.target", tag("valkyr", VALKYR_A)),
        note(151000, SHIV, "lk.valkyr", tag("stun", VALKYR_A)),
        note(151500, ARCANE, "lk.valkyr", tag("slow", VALKYR_A)),
        note(152000, SHIV, "lk.valkyr", tag("dps", VALKYR_A)),
        note(152500, ARCANE, "lk.valkyr", tag("dps", VALKYR_A)),
        note(153000, BASTION, "lk.valkyr", tag("stun", VALKYR_B)),
        note(153500, SHIV, "lk.valkyr", tag("round", VALKYR_A)),
        note(154000, BASTION, "lk.valkyr", tag("dps", VALKYR_B)),
        *(note(160000, guid, "lk.valkyr", "none") for guid in (ARCANE, SHIV, BASTION)),
        note(150100, MEND, "lk.external", str(counter(BULWARK))),
        note(160000, ARCANE, "lk.target", tag("boss", LICH_KING)),
        note(160000, SHIV, "lk.target", tag("boss", LICH_KING)),
        # Defile on Arcane: Arcane runs, Mend and Shiv clear off it, the human stands in the puddle.
        note(170000, ARCANE, "lk.defile", "72762"),
        note(170100, ARCANE, "lk.defilerun", "run"),
        note(170200, MEND, "lk.defilerun", "clear"),
        note(170250, SHIV, "lk.defilerun", "clear"),
        note(172000, MEND, "lk.defilerun", "none"),
        note(172000, SHIV, "lk.defilerun", "none"),
        note(172500, ARCANE, "lk.defilerun", "none"),
        dmg(176000, ARKOS, 73710, PUDDLE),
        dmg(177000, ARKOS, 73710, PUDDLE),
        note(180000, ARCANE, "lk.defilerun", tag("puddle", PUDDLE)),
        note(181000, ARCANE, "lk.defilerun", "none"),
        # Soul Reaper with no button ready: Bastion taunts and the roles flip.
        note(200000, BASTION, "lk.taunt", tag("reaper", LICH_KING)),
        note(200000, BASTION, "lk.tank", "1"),
        note(200000, BULWARK, "lk.tank", "2"),
        note(200500, BASTION, "lk.taunt", "none"),
    ]


def heroic_two() -> list[dict]:
    return [
        cheat(130000, BULWARK, "lk.empoweredblood", 2, ARKOS),
        cheat(150500, MEND, "lk.valkyrstun", 2, VALKYR_A),
        note(175000, BASTION, "lk.siphon", str(counter(VALKYR_A))),
        note(175500, BASTION, "lk.siphon", "none"),
        note(178000, BASTION, "lk.siphon", str(counter(VALKYR_B))),
        note(178500, BASTION, "lk.siphon", "none"),
    ]


def winter_two_and_three() -> list[dict]:
    return [
        note(300000, BULWARK, "lk.phase", "winter2"),
        *(note(300000, guid, "lk.stack", "none") for guid in (ARCANE, MEND, SHIV)),
        note(300500, ARCANE, "lk.stand", "winter guard 2"),
        note(305000, ARCANE, "lk.target", tag("sphere", SPHERE)),
        note(310000, BASTION, "lk.silence", str(MEND)),
        note(310500, BASTION, "lk.silence", "none"),
        note(358000, ARCANE, "lk.stand", "quake"),
        note(358000, BULWARK, "lk.side", "1"),
        note(365000, ARCANE, "lk.stand", "none"),
        note(365000, BULWARK, "lk.phase", "three"),
        note(365000, ARCANE, "lk.target", tag("boss", LICH_KING)),
        note(366000, ARCANE, "lk.stack", "p3 1 1"),
        note(366000, MEND, "lk.stack", "p3 1 2"),
        # Two Vile Spirits casts, each flipping the side; Bulwark soaks both, Arcane traps the first.
        cast(370000, LICH_KING, 70498),
        note(370200, BULWARK, "lk.vile", "soak"),
        note(370300, ARCANE, "lk.vile", "trap"),
        note(370500, BULWARK, "lk.side", "2"),
        note(371000, ARCANE, "lk.stack", "p3 2 1"),
        note(371500, ARCANE, "lk.vile", "none"),
        note(375000, SHIV, "lk.defile", "72762"),
        note(375100, SHIV, "lk.defilerun", "run"),
        dmg(376000, SHIV, 73808, VILE),
        note(377500, SHIV, "lk.defilerun", "none"),
        note(378000, BULWARK, "lk.vile", "none"),
        note(378500, MEND, "lk.defilerun", tag("puddle", PUDDLE)),
        dmg(379000, MEND, 73710, PUDDLE),
        note(379500, MEND, "lk.defilerun", "none"),
        cast(419500, LICH_KING, 70498),
        note(419600, BULWARK, "lk.vile", "soak"),
        note(420000, BULWARK, "lk.side", "1"),
        note(428000, BULWARK, "lk.vile", "none"),
        note(480000, BULWARK, "lk.phase", "outro"),
        *(note(480500, guid, "lk.target", tag("outro", LICH_KING)) for guid in (BULWARK, SHIV, ARCANE)),
        cheat(200000, SHIV, "sg.flares", 1),
    ]


def heroic_frostmourne() -> list[dict]:
    return [
        note(380000, SHIV, "lk.phase", "frostmourne"),
        *(note(380000, guid, "lk.stack", "fm") for guid in (ARCANE, MEND, SHIV)),
        note(381000, BULWARK, "lk.bombdodge", "safe"),
        note(383000, BULWARK, "lk.bombdodge", "dodge"),
        note(385000, BULWARK, "lk.bombdodge", "safe"),
        note(387000, BULWARK, "lk.bombdodge", "stuck"),
        note(389000, BULWARK, "lk.bombdodge", "safe"),
        dmg(392000, ARKOS, 73805, BOMB),
        note(395000, ARCANE, "lk.target", tag("wicked", WICKED)),
        dmg(395000, MEND, 73808, WICKED),
        note(440000, SHIV, "lk.phase", "three"),
        note(440000, BULWARK, "lk.bombdodge", "none"),
        note(440000, ARCANE, "lk.stack", "p3 2 1"),
        note(440000, ARCANE, "lk.target", tag("boss", LICH_KING)),
    ]


def normal_harvest() -> list[dict]:
    return [
        aura(380000, SHIV, 74325),
        note(386500, SHIV, "lk.harvest", "warden"),
        note(390000, SHIV, "lk.harvest", "kick"),
        note(391000, SHIV, "lk.harvest", "warden"),
        note(420000, SHIV, "lk.harvest", "none"),
        aura(455000, MEND, 74325),
        note(461500, MEND, "lk.harvest", "heal"),
        note(465000, MEND, "lk.harvest", "dispel"),
        note(466000, MEND, "lk.harvest", "heal"),
        note(475000, MEND, "lk.harvest", "none"),
    ]


def ghoul_holder() -> list[dict]:
    """Shiv holds the ghouls through the end of phase one."""
    return [
        note(55000, SHIV, "lk.tank", "3"),
        note(56000, SHIV, "lk.taunt", tag("add", GHOUL)),
        note(56500, SHIV, "lk.taunt", "none"),
        note(60000, SHIV, "lk.tank", "0"),
    ]


def pull(diff: int = 3) -> list[dict]:
    heroic = diff in (2, 3)
    return [
        *opening(diff),
        *phase_one(),
        *(heroic_one() if heroic else []),
        *winter_one(),
        *phase_two(),
        *(heroic_two() if heroic else []),
        *winter_two_and_three(),
        *(heroic_frostmourne() if heroic else normal_harvest()),
        {"t": 500000, "e": "end", "out": "kill"},
    ]


def phase_one_only() -> list[dict]:
    return [rec for rec in pull() if rec.get("t", 0) < 60000] + [{"t": 60000, "e": "end", "out": "wipe"}]


def load(records: list[dict]) -> Trace:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / f"631_5_{records[0]['boss']}_1789800000.ndjson"
        path.write_text("".join(json.dumps(rec) + "\n" for rec in records), encoding="utf-8")
        return Trace(path)


def printed(show, *args) -> str:
    out = io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(io.StringIO()):
        show(*args)
    return out.getvalue()


def banner(records: list[dict], declared: dict = DECLARED) -> str:
    with mock.patch.object(probes, "declared_keys", return_value=declared):
        return printed(lk.show_banner, load(records))


class Units(unittest.TestCase):
    def test_a_counter_or_a_whole_guid_names_the_unit(self):
        trace = load(pull())
        self.assertEqual(lk.unit_of(trace, str(counter(SHAMBLING))), SHAMBLING)
        self.assertEqual(lk.unit_of(trace, str(SHAMBLING)), SHAMBLING)
        self.assertEqual(lk.unit_of(trace, str(MEND), creature=False), MEND)
        self.assertIsNone(lk.unit_of(trace, "spirit"))


class Phases(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_phases, load(pull())), (
            "PHASES\n"
            "  lk.phase, each step from the first bot to note it\n"
            "\n"
            "         from       held  phase\n"
            "     0:00.100   0:59.900  one\n"
            "     1:00.000   1:05.000  winter1\n"
            "     2:05.000   2:55.000  two\n"
            "     5:00.000   1:05.000  winter2\n"
            "     6:05.000   0:15.000  three\n"
            "     6:20.000   1:00.000  frostmourne\n"
            "     7:20.000   0:40.000  three\n"
            "     8:00.000   0:20.000  outro\n"))


class Tanks(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_tanks, load(pull())), (
            "TANKS\n"
            "  lk.tank per tank: its role, from when\n"
            "    Bastion  free 0:00.050, holder 3:20.000\n"
            "    Bulwark  holder 0:00.050, free 3:20.000\n"
            "  phase one holder swaps to the free tank: 0\n"
            "  Challenging Shout and Roar: 0 cast(s), 0 with him within 15.5 yd\n"
            "  lk.taunt per bot: taunts by rule, the units taunted\n"
            "    Bastion  add 1, reaper 1, spirit 1  on Drudge Ghoul, Raging Spirit, The Lich King\n"
            "    Bulwark  back 1, spirit 1  on The Lich King, Raging Spirit\n"
            "  lk.brake per bot: times braked, time held\n"
            "    Arcane  2, 0:02.500\n"
            "    Shiv  1, 0:02.000\n"
            "  lk.defensive, each window: the tank, how long, what it offered and cast\n"
            "    0:50.000  Bulwark     0:03.000  offered shield wall; cast Shield Wall +0.5s\n"
            "  calls to a human tank  Shield Wall 0:50.000\n"
            "  no Soul Reaper cast; externals cast by phase: none\n"
            "  externals by their target's lk.tank role: none\n"
            "  Beacon of Light time by its target's lk.tank role: none\n"
            "  phase two holder flips: the Raging Spirits on the new holder, how long until each left it or died\n"
            "    3:20.000  Bastion  none\n"
            "  phase two pickup from 2:05.000: 0 tank death(s) within 15 s; in 8 s the tanks took 0k and tank"
            " healers healed them 0k; 0 of 0 tank healer(s) held the stack walk to heal\n"))

    def test_phase_two_pickup_reads_tank_deaths_heals_and_heal_holds(self):
        records = pull() + [note(50, MEND, "lk.healer", "1"), note(50, ARCANE, "lk.healer", "3"),
                            dmg(126000, BULWARK, 72350), dmg(127000, BULWARK, 72350), dmg(134000, BASTION, 72350),
                            dmg(120000, BULWARK, 72350), heal(126500, MEND, BULWARK, 6000),
                            heal(126600, ARCANE, BULWARK, 9000), heal(127000, MEND, SHIV, 9000),
                            heal(134000, MEND, BULWARK, 9000), note(126000, MEND, "lk.stack", "p2 2 heal"),
                            note(127000, ARCANE, "lk.stack", "p2 1 heal"),
                            {"t": 128800, "e": "death", "g": BULWARK, "killer": LICH_KING},
                            {"t": 141000, "e": "death", "g": BASTION, "killer": LICH_KING}]
        self.assertIn("  phase two pickup from 2:05.000: 1 tank death(s) within 15 s, the first at +3.8 s; in 8 s the"
                      " tanks took 20k and tank healers healed them 6k; 1 of 1 tank healer(s) held the stack walk to"
                      " heal\n", printed(lk.show_tanks, load(records)))

    def test_phase_two_pickup_stays_silent_without_phase_two(self):
        self.assertNotIn("phase two pickup", printed(lk.show_tanks, load(phase_one_only())))

    def test_reaper_takers_read_health_button_death_and_tank_healer_heals(self):
        records = pull() + [note(50, MEND, "lk.healer", "1"), note(50, ARCANE, "lk.healer", "3"),
                            snap(199000, BASTION, 0, 60.0), aura(199800, BULWARK, 73799),
                            heal(196000, MEND, BASTION, 6000), heal(197000, ARCANE, BASTION, 9000),
                            heal(193000, MEND, BASTION, 9000), cast(200100, BASTION, 871),
                            {"t": 207000, "e": "death", "g": BASTION, "killer": LICH_KING}]
        self.assertIn("  Soul Reaper takeovers: the taker's health at its reaper taunt, its button, its death within"
                      " 15 s, tank healers' healing on it in the 5 s before\n"
                      "    3:20.000  Bastion     60%  Shield Wall, died at +7.2 s; healed 6k\n",
                      printed(lk.show_tanks, load(records)))

    def test_reaper_takers_skip_a_soul_reaper_nobody_taunted_off(self):
        records = pull() + [aura(100000, BULWARK, 73799)]
        self.assertNotIn("Soul Reaper takeovers", printed(lk.show_tanks, load(records)))

    def test_externals_count_by_their_targets_role(self):
        records = pull() + [cast(20000, MEND, 6940, BULWARK), cast(130000, LICH_KING, 73799, BULWARK),
                            cast(132000, MEND, 33206, BULWARK), cast(140000, MEND, 47788, BASTION),
                            cast(141000, MEND, 47788, SHIV)]
        self.assertIn("  externals by their target's lk.tank role: holder otherwise 1, holder under Soul Reaper 1,"
                      " free 1, non-tank 1\n", printed(lk.show_tanks, load(records)))

    def test_beacon_time_splits_by_its_targets_role(self):
        records = pull() + [aura(190000, BULWARK, 53563) | {"s": MEND}, aura(210000, BULWARK, 53563, 1) | {"s": MEND},
                            aura(30000, SHIV, 53563) | {"s": MEND}, aura(35000, SHIV, 53563, 1) | {"s": MEND}]
        self.assertIn("  Beacon of Light time by its target's lk.tank role: holder 0:10.000, free 0:10.000,"
                      " non-tank 0:05.000\n", printed(lk.show_tanks, load(records)))

    def test_externals_before_the_first_soul_reaper_count_by_phase(self):
        records = pull() + [cast(20000, MEND, 47788, BULWARK), cast(61000, MEND, 47788, SHIV),
                            cast(70000, MEND, 33206, BASTION), cast(130000, MEND, 6940, BULWARK),
                            cast(130000, MEND, 6940, BULWARK), cast(149000, LICH_KING, 73799, BULWARK),
                            cast(150000, MEND, 33206, BULWARK), cast(180000, LICH_KING, 73799, BASTION)]
        self.assertIn("  externals cast before the first Soul Reaper (2:29.000), by phase: Guardian Spirit one 1,"
                      " winter1 1; Hand of Sacrifice two 1; Pain Suppression winter1 1\n",
                      printed(lk.show_tanks, load(records)))

    def test_a_spirit_on_the_new_holder_reads_its_lag(self):
        records = pull() + [frame(200500, ((RAGING, spot(0, 20), BASTION, 80.0),)),
                            frame(203000, ((RAGING, spot(0, 20), BULWARK, 70.0),))]
        self.assertIn("    3:20.000  Bastion  3.0 s\n", printed(lk.show_tanks, load(records)))

    def test_a_spirit_left_on_the_new_holder_reads_never(self):
        records = pull() + [frame(200500, ((RAGING, spot(0, 20), BASTION, 80.0),))]
        self.assertIn("    3:20.000  Bastion  never\n", printed(lk.show_tanks, load(records)))

    def test_a_phase_one_swap_counts(self):
        records = pull() + [note(20000, BULWARK, "lk.tank", "2"), note(20000, BASTION, "lk.tank", "1"),
                            note(21000, BULWARK, "lk.tank", "1"), note(21000, BASTION, "lk.tank", "2")]
        self.assertIn("  phase one holder swaps to the free tank: 2\n", printed(lk.show_tanks, load(records)))

    def test_an_area_taunt_counts_him_in_reach(self):
        records = pull() + [unit_row(20000, LICH_KING, 500.0, -2124.0), unit_row(20000, BASTION, 492.0, -2124.0),
                            unit_row(20000, BULWARK, 480.0, -2124.0), cast(20500, BASTION, 5209),
                            cast(20600, BULWARK, 1161)]
        self.assertIn("  Challenging Shout and Roar: 2 cast(s), 1 with him within 15.5 yd\n",
                      printed(lk.show_tanks, load(records)))

    def test_a_damage_dealer_holds_the_ghouls(self):
        out = printed(lk.show_tanks, load(pull() + ghoul_holder()))
        self.assertIn("    Shiv  ghouls 0:55.000, off 1:00.000\n", out)
        self.assertIn("    Shiv  add 1  on Drudge Ghoul\n", out)


class Stands(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_stands, load(pull())), (
            "STANDS\n"
            "  lk.stand per bot: the phase one and winter stands held in order (moves between two)\n"
            "    Arcane  opening/middle 1/winter guard 2/quake (moved 4)\n"
            "    Bastion  opening/addtank/gap/gap reach (moved 3)\n"
            "    Bulwark  opening/holder/gap/gap lead/quake (moved 4)\n"
            "    Mend  opening/middle 1/winter group 1 (moved 2)\n"
            "    Shiv  winter group 1/quake (moved 1)\n"
            "  lk.stack per bot: the phase two, three and Frostmourne stacks held in order (moves between two)\n"
            "    Arcane  p2 1/p3 1 1/p3 2 1/fm (moved 3)\n"
            "    Mend  p2 2/p3 1 2/fm (moved 1)\n"
            "    Shiv  p2 3/p2 spirit/fm (moved 2)\n"
            "  lk.side, the phase three side: east 5:58.000 -> west 6:10.500 -> east 7:00.000\n"))


class Plague(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_plague, load(pull())), (
            "PLAGUE\n"
            "  lk.plague per carrier: each plague's steps\n"
            "    Arcane  isolate\n"
            "    Mend  walk Shambling Horror -> delivered Shambling Horror\n"
            "    Shiv  walk Shambling Horror\n"
            "  lk.cure per bot: cures by rule, the carriers\n"
            "    Bastion  delivered 1  on Mend\n"
            "    Mend  addtank 1, emergency 1, isolated 1, totem 1  on Shiv, Bastion, Arcane\n"
            "  Necrotic Plague ticks taken: Bastion 1, Shiv 1\n"))

    def test_a_jumped_plague_tick_counts(self):
        records = pull() + [dmg(30000, ARCANE, 73787, SHAMBLING)]
        self.assertIn("Arcane 1", printed(lk.show_plague, load(records)))


class Adds(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_adds, load(pull())), (
            "ADDS\n"
            "  Shambling Enrage 2 time(s), Tranquilizing Shot cast 1 time(s), Frenzy 1 time(s)\n"
            "  lk.enrage per bot: Enrage calls, the Shamblings\n"
            "    Arcane  2  on Shambling Horror\n"
            "  lk.stun per bot: stuns called on an Enrage cast, an unanswered Enrage or Frenzy, the units\n"
            "    Bulwark  1  on Shambling Horror\n"
            "    Shiv  2  on Shambling Horror\n"
            "  lk.stand cover: no hunter covered a Shambling\n"))

    def test_normal_reads_its_enrage_stuns(self):
        self.assertIn("    Shiv  1  on Shambling Horror\n", printed(lk.show_adds, load(pull(diff=1))))

    def test_open_enrage_reach_and_the_cover_hunter(self):
        records = phase_one_only()
        records[0] = {**records[0], "roster": [{**member, "c": 3 if member["g"] == ARCANE else member["c"]}
                                               for member in records[0]["roster"]]}
        add = spot(160, 30)
        records += [
            note(25000, ARCANE, "lk.stand", tag("cover", SHAMBLING)),
            note(28000, ARCANE, "lk.stand", "square 2"),
            frame(25000, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(160, 6), 0, 100.0))),
            frame(29000, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(0, 10), 0, 100.0))),
            frame(33000, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(0, 10), 0, 100.0))),
            cast(30000, SHAMBLING, 72148),
        ]
        shown = printed(lk.show_adds, load(records))
        self.assertIn(
            "  open Enrages: when, the Shambling's distance from C, each hunter's distance at the cast;"
            " 1 of 1 with every living hunter past 35 yd\n"
            "    0:30.000  30 yd from C; Arcane 40 yd\n"
            "  lk.stand cover per hunter: covers, its distance to the Shambling each second while covering"
            " (median, share within 30 yd)\n"
            "    Arcane  1 cover(s), median 24 yd, 100% within\n", shown)

    def test_open_enrage_counts_a_revived_hunter_living(self):
        records = phase_one_only()
        records[0] = {**records[0], "roster": [{**member, "c": 3 if member["g"] == ARCANE else member["c"]}
                                               for member in records[0]["roster"]]}
        add = spot(160, 30)
        records += [
            blow(10000, ARCANE, SHAMBLING),
            frame(10500, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(0, 10), 0, 0.0))),
            frame(29000, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(0, 10), 0, 100.0))),
            frame(33000, ((SHAMBLING, add, BASTION, 100.0), (ARCANE, spot(0, 10), 0, 100.0))),
            cast(30000, SHAMBLING, 72148),
        ]
        self.assertIn(" 1 of 1 with every living hunter past 35 yd\n    0:30.000  30 yd from C; Arcane 40 yd\n",
                      printed(lk.show_adds, load(records)))


def snap(when: int, unit: int, victim: int, health: float = 100.0) -> dict:
    return {"t": when, "e": "snap",
            "u": [[unit, 500.0, -2120.0, 840.86, 0.0, health, 0.0, victim, 0, 0, 0, 0, 1, 0.0]]}


def shambling_pull() -> list[dict]:
    return pull() + [
        {"t": 1, "e": "spell", "sp": 47836, "n": "Seed of Corruption"},
        {"t": 1, "e": "spell", "sp": 5019, "n": "Shoot"},
        snap(16000, SHAMBLING, 0),
        snap(21000, SHAMBLING, ARCANE),
        snap(23000, SHAMBLING, BASTION),
        snap(29000, SHAMBLING, MEND),
        snap(31000, SHAMBLING, BASTION),
        snap(35000, SHAMBLING, BASTION, 4.0),
        cast(17000, ARCANE, 47836, SHAMBLING),
        cast(18500, ARCANE, 47836, SHAMBLING),
        cast(19000, BULWARK, 47836, SHAMBLING),
        cast(24000, MEND, 5019, GHOUL),
    ]


class Shamblings(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_shamblings, load(shambling_pull())), (
            "SHAMBLINGS\n"
            "  each Shambling: its first victim, time on tanks / non-tanks / others, victim changes; then the DPS"
            " bots that picked it, and its end\n"
            "    0:21.000  Shambling Horror 972  first Arcane (ranged); 0:10.000 / 0:04.000 / 0:00.000; 3 change(s)\n"
            "      1 DPS from 0:52.000; gone 0:35.000 at 4%\n"
            "  lk.addbrake: 1 DPS braked on a Shambling 1 time(s), 0:01.500 in all\n"
            "  non-tank casts on Shamblings: ranged 3\n"
            "    most: Arcane Seed of Corruption 2, Arcane 19801 1\n"
            "  non-tank casts on ghouls: heal 1\n"))

    def test_a_shambling_alive_at_the_end_reads_so(self):
        records = phase_one_only() + [snap(21000, SHAMBLING, BASTION), snap(59500, SHAMBLING, BASTION, 40.0)]
        self.assertIn("      1 DPS from 0:52.000; 40% at the end\n", printed(lk.show_shamblings, load(records)))

    def test_a_shambling_alive_when_the_next_emerges_counts(self):
        records = phase_one_only() + [snap(21000, SHAMBLING, BASTION), snap(50000, SHAMBLING, BASTION, 40.0),
                                      snap(45000, SHAMBLING_B, BASTION), snap(55000, SHAMBLING_B, BASTION)]
        self.assertIn("  emerges with an earlier Shambling still alive: 1 of 1\n",
                      printed(lk.show_shamblings, load(records)))

    def test_a_shambling_dead_before_the_next_emerges_does_not_count(self):
        records = phase_one_only() + [snap(21000, SHAMBLING, BASTION), snap(40000, SHAMBLING, BASTION, 0.0),
                                      snap(45000, SHAMBLING_B, BASTION), snap(55000, SHAMBLING_B, BASTION)]
        self.assertIn("  emerges with an earlier Shambling still alive: 0 of 1\n",
                      printed(lk.show_shamblings, load(records)))

    def test_an_older_shambling_outliving_the_previous_one_counts(self):
        records = phase_one_only() + [snap(21000, SHAMBLING, MEND), snap(58000, SHAMBLING, MEND, 40.0),
                                      snap(30000, SHAMBLING_B, BASTION), snap(40000, SHAMBLING_B, BASTION, 0.0),
                                      snap(50000, SHAMBLING_C, BASTION), snap(55000, SHAMBLING_C, BASTION)]
        self.assertIn("  emerges with an earlier Shambling still alive: 2 of 2\n",
                      printed(lk.show_shamblings, load(records)))

    def test_no_brake_says_so(self):
        records = [rec for rec in shambling_pull() if rec.get("k") != "lk.addbrake"]
        self.assertIn("  lk.addbrake: no DPS braked on a Shambling\n", printed(lk.show_shamblings, load(records)))

    def test_only_a_frenzy_pick_counts_as_dps_on_it(self):
        records = [rec for rec in shambling_pull() if not (rec.get("k") == "lk.target" and rec.get("g") == SHIV
                                                           and rec["t"] == 52000)]
        records.append(note(25000, ARCANE, "lk.target", tag("loose", SHAMBLING)))
        self.assertIn("      no DPS; gone 0:35.000 at 4%\n", printed(lk.show_shamblings, load(records)))

    def test_a_focus_pick_counts_as_dps_on_it(self):
        records = shambling_pull() + [note(25000, ARCANE, "lk.target", tag("focus", SHAMBLING))]
        self.assertIn("      2 DPS from 0:25.000; gone 0:35.000 at 4%\n", printed(lk.show_shamblings, load(records)))

    def test_a_pull_with_no_snapshot_says_so(self):
        self.assertIn("  no Shambling in the snapshots\n", printed(lk.show_shamblings, load(pull())))

    def test_summary_prints_it(self):
        self.assertIn("shamblings", lk.SUMMARY)


LEFTOVER = CREATURE | 982


def leftover_pull(*rows: dict) -> list[dict]:
    return pull() + [
        snap(57000, LICH_KING, BULWARK, 70.3), snap(57000, GHOUL, BASTION), snap(62000, GHOUL, BASTION),
        {"t": 1, "e": "unit", "g": LEFTOVER, "en": 37698, "n": "Shambling Horror"},
        snap(57000, LEFTOVER, 0), snap(62000, LEFTOVER, BASTION), *rows,
    ]


class Leftovers(unittest.TestCase):
    def test_section(self):
        records = leftover_pull(snap(63000, LEFTOVER, ARCANE), snap(130000, LEFTOVER, BASTION))
        self.assertEqual(printed(lk.show_leftovers, load(records)), (
            "LEFTOVERS\n"
            "  first winter at 1:00.000: 1 Shambling(s) alive into it; each: first seen, him then, its first-winter"
            " snapshots on a tank and on anyone else, alive into phase two\n"
            "    Shambling Horror 982 first seen 0:57.000, him at 70.3%; on a tank 1, else 1; alive in phase two\n"))

    def test_one_dead_in_the_winter_is_not_seen_in_phase_two(self):
        records = leftover_pull(snap(70000, LEFTOVER, BASTION, 0.0), snap(130000, LEFTOVER, BASTION, 0.0))
        self.assertIn("on a tank 1, else 0; not seen in phase two\n", printed(lk.show_leftovers, load(records)))

    def test_a_pull_short_of_the_winter_says_so(self):
        self.assertIn("  first winter not reached\n", printed(lk.show_leftovers, load(phase_one_only())))


def placed(when: int, rows: tuple, facing: float = 0.0) -> dict:
    return {"t": when, "e": "snap",
            "u": [[guid, x, -2120.0, 840.86, facing, 100.0, 0.0, victim, 0, 0, 0, 0, 1, 0.0]
                  for guid, x, victim in rows]}


def shockwave_pull() -> list[dict]:
    return phase_one_only() + [
        {"t": 1, "e": "spell", "sp": 73794, "n": "Shockwave"},
        placed(29000, ((SHAMBLING, 500.0, BASTION), (BASTION, 503.0, 0), (SHIV, 501.0, SHAMBLING),
                       (MEND, 495.0, 0), (ARCANE, 490.0, LICH_KING))),
        {"t": 30000, "e": "cast", "s": SHAMBLING, "sp": 73794, "tgt": 0, "ct": 1250},
        dmg(31250, BASTION, 73794, SHAMBLING),
        dmg(31250, SHIV, 73794, SHAMBLING),
        dmg(31250, MEND, 73794, SHAMBLING),
        dmg(31250, ARCANE, 73794, SHAMBLING),
        {"t": 31500, "e": "death", "g": SHIV, "killer": SHAMBLING},
        placed(50000, ((SHAMBLING, 500.0, BASTION),), facing=2.2),
        {"t": 52000, "e": "cast", "s": SHAMBLING, "sp": 73794, "tgt": 0, "ct": 1250},
        dmg(53250, BASTION, 73794, SHAMBLING),
        note(25000, SHIV, "lk.boundary", tag("step", SHAMBLING)),
        note(26000, SHIV, "lk.boundary", "none"),
        note(40000, SHIV, "lk.boundary", tag("cone", SHAMBLING)),
        note(41000, SHIV, "lk.boundary", "none"),
    ]


class Shockwave(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_shockwave, load(shockwave_pull())), (
            "SHOCKWAVE\n"
            "  each Shockwave past its victim: the victim and its distance, others hit inside the 2 yd boundary and"
            " in the cone, deaths\n"
            "    0:30.000  Shambling Horror 972 on Bastion (tank) 3.0 yd off; 1 inside, 2 in the cone, 1 died\n"
            "    1 more hit only its victim\n"
            "  hits past the victim by its victim's lk.tank duty: free 2 cast(s), 3 hit (1 inside, 1 in it within"
            " 8 yd, 1 past)\n"
            "  the free tank's casts by how far the cone points off the nearer camp in degrees: up to 60 1,"
            " 60-120 0, past 120 1\n"
            "  free tank casts over 8 yd off it: 0, 0 hit past it, 0 died\n"
            "  lk.boundary: 1 melee DPS stepped out of a Shambling's boundary 1 time(s), out of its cone 1 time(s)\n"
            "  lk.stand addtank fetch walks: 0\n"
            "  the free tank's turns between addtank and addtank face: 0, 0 within 3 s of the last\n"
            "  the free tank's stand moves: 0 issued, 0 refused while its last one ran\n"))

    def test_the_free_tanks_turns_between_its_two_stands(self):
        stands = ((30000, "addtank"), (32000, "addtank face"), (34000, "addtank"), (40000, "addtank fetch"),
                  (44000, "addtank"), (50000, "addtank face"))
        records = shockwave_pull() + [note(when, BASTION, "lk.stand", value) for when, value in stands]
        self.assertIn("  the free tank's turns between addtank and addtank face: 3, 1 within 3 s of the last\n",
                      printed(lk.show_shockwave, load(records)))
        holder = shockwave_pull() + [note(when, BULWARK, "lk.stand", value) for when, value in stands]
        self.assertIn(" addtank face: 0, 0 within 3 s", printed(lk.show_shockwave, load(holder)))

    def test_the_free_tanks_stand_moves_count_issued_and_refused(self):
        refused = {**walk(33000, BASTION, lk.STAND_WALK), "ok": 0, "r": "wait"}
        records = shockwave_pull() + [walk(32000, BASTION, lk.STAND_WALK), refused,
                                      walk(32500, BULWARK, lk.STAND_WALK),
                                      {**walk(33500, BASTION, "icc lich king plague walk"), "ok": 0, "r": "wait"}]
        out = printed(lk.show_shockwave, load(records))
        self.assertIn("  the free tank's stand moves: 1 issued, 1 refused while its last one ran\n", out)

    def test_a_far_free_tank_cast_and_a_fetch_count(self):
        records = shockwave_pull() + [placed(29500, ((BASTION, 512.0, 0),)),
                                      note(32000, BASTION, "lk.stand", "addtank fetch"),
                                      note(34000, BASTION, "lk.stand", "addtank")]
        out = printed(lk.show_shockwave, load(records))
        self.assertIn("  free tank casts over 8 yd off it: 2, 3 hit past it, 1 died\n", out)
        self.assertIn("  lk.stand addtank fetch walks: 1\n", out)

    def test_casts_split_by_the_victims_duty_at_the_landing(self):
        out = printed(lk.show_shockwave, load(shockwave_pull() + [note(51000, BASTION, "lk.tank", "1")]))
        self.assertIn("  hits past the victim by its victim's lk.tank duty: free 1 cast(s), 3 hit (1 inside, 1 in it"
                      " within 8 yd, 1 past); holder 1 cast(s), 0 hit\n", out)
        self.assertIn("in degrees: up to 60 0, 60-120 0, past 120 1\n", out)

    def test_the_cone_is_measured_to_the_nearer_camp(self):
        records = shockwave_pull() + [placed(31000, ((LICH_KING, 510.0, BULWARK),))]
        self.assertIn("in degrees: up to 60 2, 60-120 0, past 120 0\n", printed(lk.show_shockwave, load(records)))

    def test_a_victim_off_tank_duty_keeps_its_cast(self):
        out = printed(lk.show_shockwave, load(shockwave_pull() + [note(51000, BASTION, "lk.tank", "0")]))
        self.assertIn("by its victim's lk.tank duty: free 1 cast(s), 3 hit (1 inside, 1 in it within 8 yd, 1 past);"
                      " off 1 cast(s), 0 hit\n", out)

    def test_a_walk_out_from_behind_a_shard_is_counted(self):
        records = phase_one_only() + [note(25000, SHIV, "lk.boundary", "sight"),
                                      note(26000, SHIV, "lk.boundary", "none")]
        self.assertIn("  lk.boundary sight: 1 melee DPS walked out from behind an ice shard 1 time(s)\n",
                      printed(lk.show_shockwave, load(records)))

    def test_a_pull_with_no_shockwave_says_so(self):
        out = printed(lk.show_shockwave, load(phase_one_only()))
        self.assertIn("  no Shockwave cast\n", out)
        self.assertNotIn("hits past the victim by", out)
        self.assertIn("  lk.boundary: no melee DPS stepped out of a Shambling's boundary or cone\n", out)

    def test_summary_prints_it(self):
        self.assertIn("shockwave", lk.SUMMARY)


def proc(when: int, guid: int, spell: int, source: int, removed: int = 0) -> dict:
    return {"t": when, "e": "aura", "d": guid, "s": source, "sp": spell, "r": removed, "dur": -1 if removed else 0}


def redirect_pull() -> list[dict]:
    return phase_one_only() + [
        snap(6000, LICH_KING, BULWARK),
        proc(7000, SHIV, 57933, ARKOS),
        snap(8000, LICH_KING, SHIV),
        cast(9000, ARCANE, 34477, BULWARK),
        snap(9500, SHAMBLING, BASTION),
        proc(10000, ARCANE, 35079, ARCANE),
        snap(11000, SHAMBLING, BULWARK),
        proc(12000, SHIV, 57933, ARKOS, removed=1),
        snap(20000, SHAMBLING, BASTION),
        proc(30000, BASTION, 57933, SHIV),
    ]


class Redirects(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_redirects, load(redirect_pull())), (
            "REDIRECTS\n"
            "  windows by recipient: Misdirection holder 1; Tricks of the Trade melee 1, tank 1\n"
            "  turns of him, a Shambling or a Raging Spirit onto a window's recipient:\n"
            "    0:08.000  The Lich King onto Shiv (melee), Arkos's Tricks of the Trade\n"
            "    0:11.000  Shambling Horror 972 onto Bulwark (holder), Arcane's Misdirection\n"))

    def test_a_turn_with_no_window_is_not_listed(self):
        records = [rec for rec in redirect_pull() if rec.get("sp") != 35079 and rec.get("t") != 8000]
        self.assertIn("  no turn of him, a Shambling or a Raging Spirit onto a window's recipient\n",
                      printed(lk.show_redirects, load(records)))

    def test_a_pull_with_no_redirect_says_so(self):
        self.assertIn("  no Misdirection or Tricks of the Trade window\n",
                      printed(lk.show_redirects, load(phase_one_only())))


def mana(when: int, healer: int, pct: float, health: float = 100.0) -> dict:
    return {"t": when, "e": "snap", "u": [[healer, 500.0, -2120.0, 840.86, 0.0, health, pct, 0, 0, 0, 0, 0, 0, pct]]}


def shield(when: int, priest: int, member: int, removed: int = 0) -> list[dict]:
    if removed:
        return [{"t": when, "e": "abs", "d": member, "s": priest, "sp": 48066, "a": 9000},
                {"t": when, "e": "aura", "d": member, "s": priest, "sp": 48066, "r": 1}]
    return [{"t": when, "e": "cast", "s": priest, "sp": 48066, "tgt": member},
            {"t": when, "e": "aura", "d": member, "s": priest, "sp": 48066}]


def infest_pull() -> list[dict]:
    return pull() + [
        {"t": 1, "e": "spell", "sp": 73781, "n": "Infest"},
        {"t": 1, "e": "spell", "sp": 48066, "n": "Power Word: Shield"},
        note(0, MEND, "lk.infest", "1"),
        *shield(1000, MEND, MEND),
        *shield(1500, MEND, SHIV),
        *shield(2000, MEND, ARCANE),
        mana(4000, MEND, 80.0),
        {"t": 5000, "e": "cast", "s": LICH_KING, "sp": 73781, "tgt": LICH_KING, "ct": 2000},
        *shield(6000, MEND, ARCANE, removed=1),
        aura(7050, BULWARK, 73781),
        aura(7050, MEND, 73781),
        note(7050, MEND, "lk.infest", "0"),
        *shield(7055, MEND, SHIV, removed=1),
        aura(7060, SHIV, 73781),
        aura(7060, ARCANE, 73781),
        *shield(15000, MEND, BULWARK),
        note(23000, MEND, "lk.infest", "1"),
        *shield(24000, MEND, SHIV),
        aura(8050, BULWARK, 73781, removed=1),
        aura(10050, MEND, 73781, removed=1),
        aura(12000, SHIV, 73781, removed=1),
        {"t": 12000, "e": "death", "g": SHIV, "killer": LICH_KING},
        mana(27000, MEND, 60.0),
        {"t": 27500, "e": "cast", "s": LICH_KING, "sp": 73781, "tgt": LICH_KING, "ct": 2000},
        aura(29550, BULWARK, 73781),
        note(29550, MEND, "lk.infest", "0"),
        aura(31550, BULWARK, 73781, removed=1),
        mana(40000, MEND, 0.0, health=0.0),
        {"t": 50000, "e": "cast", "s": LICH_KING, "sp": 73781, "tgt": LICH_KING, "ct": 2000},
    ]


class Infest(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_infest, load(infest_pull())), (
            "INFEST\n"
            "  each Infest that killed or was held at the end: when it landed, members hit and shielded at the hit,"
            " members warded at the landing, cleared past 90% (median and longest hold), died with it on, healer"
            " mana at the cast\n"
            "    0:07.000  4 hit, 2 shielded, 0 warded, 2 cleared (3.0 s, 3.0 s), 1 died with it, 1 held it at the"
            " end; healer mana 80-80%\n"
            "    1 more everyone cleared (2.0 s, 2.0 s), 1 shielded, 0 warded; healer mana 60-60%\n"
            "  lk.infest 1, the shield window before each Infest: 2 window(s), 4 Power Word: Shield cast(s)"
            " on members inside\n"))

    def test_a_shield_gone_without_an_absorb_on_the_hit_does_not_count(self):
        records = [rec for rec in infest_pull() if not (rec.get("t") == 7055 and rec.get("e") == "abs")]
        self.assertIn("    0:07.000  4 hit, 1 shielded,", printed(lk.show_infest, load(records)))

    def test_a_ward_up_at_the_landing_counts_hit_or_not(self):
        records = infest_pull() + [aura(6000, BULWARK, 48707), aura(6000, BASTION, 48707),
                                   aura(11000, BULWARK, 48707, removed=1), aura(11000, BASTION, 48707, removed=1),
                                   aura(6500, ARCANE, 47891), aura(6900, ARCANE, 47891, removed=1),
                                   aura(28000, BULWARK, 47891)]
        out = printed(lk.show_infest, load(records))
        self.assertIn("    0:07.000  4 hit, 2 shielded, 2 warded,", out)
        self.assertIn("    1 more everyone cleared (2.0 s, 2.0 s), 1 shielded, 1 warded;", out)

    def test_a_pull_without_the_window_says_so(self):
        records = [rec for rec in infest_pull() if rec.get("k") != "lk.infest"]
        self.assertIn("  lk.infest, the shield window before each Infest: never\n",
                      printed(lk.show_infest, load(records)))

    def test_a_harvest_window_prints_apart(self):
        records = infest_pull() + [note(40000, MEND, "lk.infest", "2"), *shield(41000, MEND, ARCANE),
                                   note(45000, MEND, "lk.infest", "0")]
        self.assertIn("  lk.infest 2, the shield window before each heroic Harvest Souls: 1 window(s), 1 Power Word:"
                      " Shield cast(s) on members inside\n", printed(lk.show_infest, load(records)))

    def test_a_pull_with_no_infest_says_so(self):
        self.assertIn("  no Infest cast\n", printed(lk.show_infest, load(pull())))

    def test_summary_prints_it(self):
        self.assertEqual(lk.SUMMARY, ("shamblings", "shockwave", "spirits", "shriek", "infest"))


CENTRE = (503.63, -2124.66)


def spot(degrees: float, radius: float) -> tuple[float, float]:
    angle = math.radians(degrees)
    return CENTRE[0] + radius * math.cos(angle), CENTRE[1] + radius * math.sin(angle)


def frame(when: int, rows: tuple) -> dict:
    return {"t": when, "e": "snap",
            "u": [[guid, x, y, 840.86, 0.0, health, 0.0, victim, 0, 0, 0, 0, 1, 0.0]
                  for guid, (x, y), victim, health in rows]}


def walk(when: int, guid: int, by: str) -> dict:
    return {"t": when, "e": "move", "g": guid, "k": "point", "x": 0.0, "y": 0.0, "z": 840.86, "ok": 1, "r": "",
            "by": by, "pr": 0}


def blow(when: int, guid: int, source: int, spell: int = 0) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": source, "rewind": [[when, source, spell, 30000]]}


def spirit_pull() -> list[dict]:
    middle = spot(0, 51)
    return pull() + [
        frame(60000, ((BULWARK, spot(-7, 62), 0, 100.0), (BASTION, spot(7, 62), 0, 100.0),
                      (MEND, middle, 0, 100.0))),
        frame(64000, ((RAGING, middle, 0, 100.0),)),
        frame(67500, ((RAGING, middle, ARCANE, 100.0),)),
        frame(68000, ((RAGING, middle, BULWARK, 90.0),)),
        frame(72000, ((RAGING, middle, SHIV, 60.0),)),
        frame(73000, ((RAGING, middle, BULWARK, 50.0),)),
        frame(90000, ((RAGING, middle, BULWARK, 2.0),)),
        blow(67800, ARCANE, RAGING),
        blow(72500, SHIV, RAGING),
        blow(100000, BASTION, RAGING),
        {"t": 70000, "e": "heal", "s": MEND, "d": BULWARK, "sp": 48782, "a": 70000, "oh": 5000},
        {"t": 71000, "e": "heal", "s": ARCANE, "d": BASTION, "sp": 48782, "a": 9000, "oh": 0},
    ]


class Spirits(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_spirits, load(spirit_pull())), (
            "SPIRITS\n"
            "  each Raging Spirit: how long until a tank held it and until the first DPS bot picked it, the members"
            " it left a live tank for, its end\n"
            "    1:04.000  Raging Spirit 975  on a tank after 4.0 s; 2 DPS after 1.0 s; 1 flip(s) to melee 1;"
            " gone 1:30.000\n"
            "  deaths to spirits: 1 before a tank held it, 1 after it left a live tank, 1 while a tank held it\n"
            "  spirit tanks per winter: healing from healers, the nearest living healer (median), death\n"
            "    winter1  Bulwark at (-7, 62) 1.0k/s, healer 13 yd; Bastion at (7, 62) 0.0k/s, healer 13 yd,"
            " died 1:40.000\n"
            "  lk.spiritbrake: 1 DPS braked on a spirit 1 time(s), 0:01.500 in all\n"
            "  lk.spiritwait: 2 DPS waited for a spirit to settle 2 time(s), 0:05.500 in all\n"))

    def test_a_spirit_whose_tank_died_reads_so(self):
        records = spirit_pull() + [frame(95000, ((BULWARK, spot(-7, 62), 0, 0.0),)),
                                   frame(96000, ((RAGING, spot(0, 51), MEND, 2.0),)), blow(97000, MEND, RAGING)]
        self.assertIn("1 after it left a live tank, 2 after its tank died\n", printed(lk.show_spirits, load(records)))

    def test_a_spirit_only_its_tank_picked_has_no_dps(self):
        records = [rec for rec in spirit_pull() if not (rec.get("k") == "lk.target" and rec.get("g") in (SHIV, ARCANE)
                                                        and str(rec.get("txt", "")).startswith("spirit"))]
        self.assertIn("  on a tank after 4.0 s; no DPS; 1 flip(s)", printed(lk.show_spirits, load(records)))

    def test_a_pull_with_no_spirit_says_so(self):
        out = printed(lk.show_spirits, load(phase_one_only()))
        self.assertIn("  no Raging Spirit in the snapshots\n  deaths to spirits: none\n", out)
        self.assertIn("  lk.spiritbrake: no DPS braked on a spirit\n"
                      "  lk.spiritwait: no DPS waited for a spirit to settle\n", out)


def shriek(when: int, hit: tuple) -> list[dict]:
    return [{"t": when, "e": "cast", "s": RAGING, "sp": 73800, "ct": 500},
            *(dmg(when + 500, guid, 73800, RAGING) for guid in hit)]


def shriek_pull() -> list[dict]:
    return pull() + [
        {"t": 1, "e": "spell", "sp": 73800, "n": "Soul Shriek"},
        frame(69000, ((RAGING, spot(0, 51), BULWARK, 100.0), (BULWARK, spot(-7, 62), 0, 100.0))),
        *shriek(70000, (BULWARK,)),
        *shriek(100000, (BULWARK, SHIV)),
        {"t": 100700, "e": "death", "g": SHIV, "killer": RAGING},
        frame(139000, ((RAGING, spot(4, 22), BASTION, 80.0), (BASTION, spot(4, 20), 0, 100.0))),
        *shriek(140000, (BASTION, MEND, ARCANE)),
        {"t": 140800, "e": "death", "g": ARCANE, "killer": RAGING},
        {"t": 143000, "e": "death", "g": MEND, "killer": LICH_KING},
        *shriek(155000, (BASTION,)),
    ]


class Shriek(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_shriek, load(shriek_pull())), (
            "SHRIEK\n"
            "  per phase: casts, those past the victim, members hit past it and dead within 1 s; phase two's median"
            " spirit and victim spots\n"
            "    winter1  2 cast(s), 1 past the victim: 1 hit, 1 died\n"
            "    two  2 cast(s), 1 past the victim: 2 hit, 1 died; spirit (4, 22), victim (4, 20)\n"))

    def test_a_pull_with_no_shriek_says_so(self):
        self.assertIn("  no Soul Shriek cast\n", printed(lk.show_shriek, load(pull())))

    def test_summary_prints_it(self):
        self.assertIn("shriek", lk.SUMMARY)


class Traps(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_traps, load(pull())), (
            "TRAPS\n"
            "  lk.trap per bot: dodges, walks on for a step, reach walks and holds, the traps\n"
            "    Arcane  dodge 2  on Shadow Trap\n"
            "    Mend  dodge 1  on Shadow Trap\n"
            "    Shiv  hold 1, reach 1  on Shadow Trap\n"
            "  fresh dodges by the last walk in the 1.5 s before: none 1\n"
            "  Shadow Trap hits: Arkos human 1\n"))

    def test_the_walk_back_into_a_trap_names_the_fresh_dodge(self):
        records = pull() + [walk(40500, ARCANE, "set behind"), walk(41200, ARCANE, "icc lich king stand"),
                            walk(41400, ARCANE, "icc lich king shadow trap")]
        self.assertEqual(lk.trap_returns(load(records)), {"icc lich king stand": 1})

    def test_a_walk_before_the_look_back_is_not_the_return(self):
        records = pull() + [walk(39000, ARCANE, "set behind")]
        self.assertEqual(lk.trap_returns(load(records)), {"none": 1})

    def test_normal_has_none(self):
        self.assertEqual(printed(lk.show_traps, load(pull(diff=1))), "TRAPS\n  Shadow Traps are heroic only\n")


NO_TOLL = ("his strip hit a median 0 over 0 cast(s), killed 0; Shamblings killed 0, spirits 0, Ice Burst 0;"
           " 0 of 0 sphere(s) burst")


class Winters(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_winters, load(pull())), (
            "WINTERS\n"
            "  2 winter(s): sphere guards, sphere and spirit picks per bot from lk.target, silence dispels, "
            "the Quake hold\n"
            "\n"
            "  winter1  1:00.000  held 1:05.000\n"
            "    sphere guards  Arcane\n"
            "    sphere picks  Arcane 2\n"
            "    spirit picks  Shiv 2, Bulwark 1\n"
            "    silence dispels  Mend on Arcane, Shiv\n"
            "    Quake hold  Bulwark 1:58.000, Shiv 1:58.000, Arcane 1:58.200\n"
            f"    tolls  {NO_TOLL}\n"
            "\n"
            "  winter2  5:00.000  held 1:05.000\n"
            "    sphere guards  Arcane\n"
            "    sphere picks  Arcane 1\n"
            "    spirit picks  none\n"
            "    silence dispels  Bastion on Mend\n"
            "    Quake hold  Arcane 5:58.000\n"
            f"    tolls  {NO_TOLL}\n"))


class WinterTolls(unittest.TestCase):
    def toll(self, *records: dict) -> dict:
        return lk.winter_tolls(load(winter_pull(*records)))[0]

    def test_a_strip_counts_its_direct_hits_and_leaves_the_ticks_out(self):
        toll = self.toll(dmg(62000, MEND, 73790), dmg(62090, SHIV, 73790), dmg(62090, MEND, 73790),
                         {**dmg(63000, MEND, 73790), "a": 900, "rs": 300}, dmg(65000, ARCANE, 73790),
                         dmg(20000, ARCANE, 73790))
        self.assertEqual(toll["strips"], [2, 1])

    def test_a_shambling_death_names_what_the_free_tank_was_on(self):
        up = frame(61000, ((BASTION, spot(227.75, 62), 0, 100.0),))
        for value, told in ((tag("spirit", RAGING), "a spirit"), (tag("leftover", SHAMBLING), "a Shambling"),
                            (tag("leftover", GHOUL), "a ghoul"), ("winter", "nothing")):
            toll = self.toll(up, note(62000, BASTION, "lk.target", value), blow(63000, MEND, SHAMBLING))
            self.assertEqual(dict(toll["shambling"]), {told: 1})
        dead = frame(62500, ((BASTION, spot(227.75, 62), 0, 0.0),))
        self.assertEqual(dict(self.toll(up, dead, blow(63000, MEND, SHAMBLING))["shambling"]), {"dead": 1})

    def test_the_other_deaths_split_by_what_dealt_them(self):
        toll = self.toll(blow(62000, MEND, RAGING), blow(63000, SHIV, SPHERE), blow(64000, ARCANE, LICH_KING, 73790),
                         blow(65000, ARKOS, LICH_KING, 1))
        self.assertEqual((toll["spirit"], toll["burst"], toll["strip"], sum(toll["shambling"].values())), (1, 1, 1, 0))

    def test_a_sphere_burst_or_killed_and_how_far_off_its_target(self):
        chased = [frame(when, ((SPHERE, spot(240, r), MEND, 100.0), (MEND, spot(240, 54), 0, 100.0)))
                  for when, r in ((62000, 20), (64000, 38))]
        self.assertEqual([round(gap) for gap in self.toll(*chased)["killed"]], [16])
        toll = self.toll(*chased, dmg(64500, SHIV, 73775, SPHERE))
        self.assertEqual((toll["killed"], toll["burst_spheres"]), ([], 1))
        self.assertIn("1 of 1 sphere(s) burst", lk.toll_text([toll]))

    def test_the_spheres_left_at_the_quake_count_apart(self):
        other = SPHERE + 1
        named = {"t": 1, "e": "unit", "g": other, "en": 36633, "n": "Ice Sphere", "mhp": 20000}
        toll = self.toll(named, frame(62000, ((SPHERE, spot(240, 20), 0, 100.0),)),
                         cast(63000, LICH_KING, 72262), frame(64000, ((other, spot(240, 20), 0, 100.0),)),
                         dmg(64500, SHIV, 73775, other))
        self.assertEqual(toll["late"], (1, 1))
        self.assertIn("0 of 1 sphere(s) burst before the Quake, 1 of 1 after it", lk.second_winter_text([toll]))

    def test_aims_sums_them(self):
        lines = lk.aims_text([lk.aims_row(load(winter_pull(dmg(62000, MEND, 73790), blow(62500, MEND, RAGING))))] * 2)
        self.assertIn("winter1, 2 pull(s): his strip hit a median 1 over 2 cast(s), killed 0; Shamblings killed 0,"
                      " spirits 2, Ice Burst 0; 0 of 0 sphere(s) burst", lines)


def late_pull(*records: dict) -> list[dict]:
    """Phase one to 60 s, a second winter to 70 s, then phase three to the pull's end at 90 s."""
    return short_pull(note(60000, BULWARK, "lk.phase", "winter2"), note(70000, BULWARK, "lk.phase", "three"), *records)


class SecondWinter(unittest.TestCase):
    def test_the_deaths_by_cause_and_the_side(self):
        toll, = lk.winter_tolls(load(late_pull(
            note(60000, BULWARK, "lk.winterdeg", "90"), blow(62000, MEND, RAGING, 73800), blow(63000, SHIV, RAGING),
            blow(64000, ARCANE, PUDDLE, 72754), blow(75000, ARKOS, PUDDLE))))
        self.assertEqual([toll[key] for key in ("all", "puddle", "spirit", "shriek", "up", "side")], [3, 1, 2, 1, 2, "90"])
        self.assertEqual(lk.second_winter_text([toll]),
                         "second winter deaths 3.0 each, 3 in its first 12 s, a puddle's 1; Raging Spirits killed 2, 2 with"
                         " two thirds of the raid up, 1 by Soul Shriek; 0 of 0 sphere(s) burst before the Quake, 0 of 0 after it;"
                         " groups at 90 deg 1")

    def test_only_the_first_seconds_deaths_are_the_way_outs(self):
        toll, = lk.winter_tolls(load(late_pull(
            note(52000, BULWARK, "lk.phase", "winter2"), blow(64000, MEND, PUDDLE), blow(64100, SHIV, PUDDLE))))
        self.assertEqual((toll["run"], toll["all"]), (1, 2))

    def test_shrieks_from_the_second_quake_on(self):
        self.assertIsNone(lk.late_shrieks(load(late_pull())))
        told = lk.late_shrieks(load(late_pull(
            cast(62000, RAGING, 73800), dmg(62500, SHIV, 73800, RAGING), cast(65000, LICH_KING, 72262),
            cast(72000, RAGING, 73800), dmg(72500, SHIV, 73800, RAGING), blow(72600, SHIV, RAGING, 73800))))
        self.assertEqual(told, {"casts": 1, "hit": 1, "died": 1, "opens": [0, 0, 0]})

    def test_a_shriek_as_the_second_quake_begins_counts_apart(self):
        told = lk.late_shrieks(load(late_pull(
            cast(65000, LICH_KING, 72262), cast(64800, RAGING, 73800), dmg(65300, SHIV, 73800, RAGING),
            blow(65400, SHIV, RAGING, 73800), cast(70000, RAGING, 73800))))
        self.assertEqual(told["opens"], [1, 1, 1])

    def test_the_sixth_death(self):
        self.assertIsNone(lk.sixth_after_winter(load(short_pull())))
        self.assertTrue(lk.sixth_after_winter(load(late_pull(blow(62000, MEND, RAGING)))))
        dead = [blow(62000, guid, RAGING) for guid in (BULWARK, BASTION, MEND, SHIV, ARCANE, ARKOS)]
        self.assertFalse(lk.sixth_after_winter(load(late_pull(*dead))))


class VileWaves(unittest.TestCase):
    def test_a_burst_on_three_and_the_soul_reaper_the_soaker_covers(self):
        records = late_pull(
            cast(71000, LICH_KING, 70498), note(71500, BASTION, "lk.vile", "soak"), aura(78000, BULWARK, 73799),
            *(dmg(80000, guid, 73808, VILE) for guid in (MEND, SHIV, ARCANE)), dmg(81000, BASTION, 73808, VILE),
            blow(80100, MEND, VILE, 73808), blow(82000, BULWARK, LICH_KING), blow(83000, BASTION, VILE, 73808))
        wave, = lk.vile_waves(load(records))
        self.assertEqual(wave, {"soaker": "tank", "bursts": [3, 1], "died": 2, "free": True, "covered": [True]})
        self.assertEqual(lk.vile_text([[wave], []]),
                         "Vile Spirits, 1 wave(s) in 1 pull(s): soaked by tank 1; 2 burst(s), 1 on 3 or more at once, 2"
                         " killed (1.0 a pull, 2.00 a wave); the free tank dead in 1, his tank in 1 of 1 Soul Reaper(s) it"
                         " kept him for")
        self.assertEqual(lk.guide_reaper_swap(load(records))[1], None)

    def test_a_lost_soaker_old_spirits_and_who_still_crosses(self):
        x, y = lk.LK_CENTRE
        raid = [(guid, (x, y + 27.0), 0, 100.0) for guid in (MEND, SHIV, ARCANE)]
        records = late_pull(
            note(70000, BULWARK, "lk.side", "2"), frame(70500, tuple(raid)), cast(71000, LICH_KING, 70498),
            note(71000, BULWARK, "lk.side", "1"), note(71200, BASTION, "lk.vile", "soak"),
            frame(73000, ((VILE, (x, y), 0, 100.0),)), cast(78000, LICH_KING, 70498),
            *(dmg(79000, guid, 73808, VILE) for guid in (MEND, BASTION)), blow(79050, MEND, VILE, 73808),
            note(80000, BASTION, "lk.vile", "none"), frame(85500, tuple(raid)))
        first, second = lk.vile_crossings(load(records))
        self.assertEqual(first, {"soaked": True, "lost": False, "early": [], "taunts": 0, "free": False, "late": [1],
                                 "died": 1, "crossing": 1.0})
        self.assertEqual(second, {"soaked": False, "lost": False, "early": [], "taunts": 0, "free": False, "late": [],
                                  "died": 0, "crossing": None})
        self.assertEqual(lk.crossing_text([[first, second], []]),
                         "Vile Spirits waves with 18 in 25 of the raid alive: 0 of 2 without a soaker 18 s in though two"
                         " tanks live; 1 soaked: 1 burst(s) after the next cast hit 1.00 of the raid each and killed 1;"
                         " a quarter of it still crossing as the spirits wake in 1 of 1")

    def test_nobody_soaks_as_the_spirits_wake(self):
        wave, = lk.vile_crossings(load(late_pull(cast(71000, LICH_KING, 70498))))
        self.assertTrue(wave["lost"])
        wave, = lk.vile_crossings(load(late_pull(cast(71000, LICH_KING, 70498), cast(85000, LICH_KING, 74297))))
        self.assertFalse(wave["lost"])

    def test_bursts_on_the_soaker_his_taunts_and_his_death(self):
        records = late_pull(
            cast(71000, LICH_KING, 70498), note(71200, BASTION, "lk.vile", "soak"),
            frame(73000, tuple((VILE + index, lk.LK_CENTRE, 0, 100.0) for index in range(2))),
            cast(76000, BASTION, 62124, VILE), cast(76500, BASTION, 62124, RAGING),
            dmg(77000, BASTION, 73808, VILE), dmg(78000, SHIV, 73808, VILE + 1),
            blow(78500, BASTION, VILE, 73808))
        trace = load(records)
        trace.entries[VILE + 1] = lk.VILE_SPIRIT
        wave, = lk.vile_crossings(trace)
        self.assertEqual((wave["early"], wave["taunts"], wave["free"]), ([True, False], 1, True))
        self.assertEqual(lk.soaked_text([[wave], []]),
                         "their 2 burst(s) before the next cast: 50% on a tank; 1 taunt(s) on a Vile Spirit; the free tank"
                         " killed by a burst in 1 of 1")

    def test_the_aims_carry_them(self):
        told = lk.aims_text([lk.aims_row(load(late_pull(cast(65000, LICH_KING, 72262), cast(71000, LICH_KING, 70498))))])
        for head in ("second winter deaths 0.0 each", "sixth death after the second winter in 1 of 1",
                     "Soul Shrieks within 40 s of the second Quake, 1 pull(s): 0 cast(s)", "Vile Spirits, 1 wave(s)"):
            self.assertTrue(any(line.startswith(head) for line in told), head)


class Valkyrs(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_valkyrs, load(pull())), (
            "VALKYRS\n"
            "  lk.valkyr, each Val'kyr from its first call: its DPS bucket, then the walks round puddles, stuns and "
            "slows per bot\n"
            "     2:30.000  Val'kyr Shadowguard 976  dps Arcane, Shiv  round Shiv 1  stun Shiv 1  slow Arcane 1\n"
            "     2:30.000  Val'kyr Shadowguard 977  dps Bastion  round -  stun Bastion 1  slow -\n"
            "  lk.siphon per bot: siphon taunts, the Val'kyrs\n"
            "    Bastion  2  on Val'kyr Shadowguard\n"))

    def test_normal_has_no_siphon(self):
        self.assertNotIn("lk.siphon", printed(lk.show_valkyrs, load(pull(diff=1))))


class Defile(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_defile, load(pull())), (
            "DEFILE\n"
            "  2 Defile cast(s): the target, its lk.defilerun steps, the others who cleared off it\n"
            "     2:50.000  Arcane  run  cleared Mend, Shiv\n"
            "     6:15.000  Shiv  run  cleared nobody\n"
            "  puddle step-outs: Arcane 1, Mend 1\n"
            "  Defile hits: Arkos human 2, Mend 1\n"))

    def test_the_others_hit_as_it_lands_and_the_walk_round_it(self):
        records = two_pull(cast(50000, LICH_KING, 72762, ARCANE), dmg(53000, ARCANE, 73710, PUDDLE),
                           dmg(53000, MEND, 73710, PUDDLE), dmg(53200, SHIV, 73710, PUDDLE),
                           dmg(54000, BULWARK, 73710, PUDDLE),
                           *(frame(when, ((MEND, (500.0 + yards, -2120.0), 0, 100.0), (SHIV, CENTRE, 0, 100.0)))
                             for when, yards in ((45000, 0.0), (47000, 0.0), (52000, 6.0), (58000, 0.0), (70000, 9.0))))
        self.assertEqual([(land["others"], land["yards"]) for land in lk.defile_lands(load(records))], [(2, 6.0)])
        self.assertIn("  others hit as each lands: 2; yards walked a member round it: 6\n",
                      printed(lk.show_defile, load(records)))
        self.assertIn("2 others hit as 1 Defile(s) land  [1 a Defile or fewer]  FAIL", guide_line(records, "defile others"))

    def test_a_target_carried_back_into_the_raid(self):
        spree = {"t": 1, "e": "spell", "sp": 51690, "n": "Killing Spree"}
        near = [(guid, (500.0 + step, -2120.0), 0, 100.0) for step, guid in enumerate((SHIV, MEND, ARCANE, BULWARK))]
        records = two_pull(spree, cast(49000, SHIV, 51690), cast(50000, LICH_KING, 72762, SHIV), frame(51900, near),
                           cast(80000, LICH_KING, 72762, MEND), frame(81900, [(MEND, (540.0, -2120.0), 0, 100.0), *near[2:]]))
        rows = lk.defile_crowds(load(records))
        self.assertEqual([(row["target"], row["crowd"], row["by"]) for row in rows], [(SHIV, 3, "Killing Spree"), (MEND, 0, None)])
        with mock.patch.object(lk, "CROWD", 3):
            self.assertEqual(lk.defile_crowd_text(rows), "Defiles landing with 3 or more members within 7 yd of the target:"
                                                         " 1 of 2, moved by its own Killing Spree 1")

    def test_when_the_target_starts_its_run(self):
        records = two_pull({**cast(49000, ARCANE, 42833), "ct": 2500}, cast(50000, LICH_KING, 72762, ARCANE),
                           walk(51600, ARCANE, "icc lich king defile"), cast(80000, LICH_KING, 72762, SHIV),
                           walk(80100, SHIV, "icc lich king defile"), cast(110000, LICH_KING, 72762, MEND))
        rows = lk.defile_starts(load(records))
        self.assertEqual(rows, [(True, 1600), (False, 100)])
        self.assertEqual(lk.defile_start_text([rows]), "Defile targets start their run: 1 caught casting a median 1600 ms"
                                                       " after it, 1600 at most, the other 1 after 100 ms")


class Vile(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_vile, load(pull())), (
            "VILE\n"
            "  Vile Spirits cast 2 time(s), lk.side flipped 2 time(s)\n"
            "  lk.vile per bot: duties by rule\n"
            "    Arcane  trap 1\n"
            "    Bulwark  soak 2\n"
            "  Vile Spirit bursts taken: Shiv 1\n"
            "  Vile Spirits, 1 wave(s) in 1 pull(s): soaked by tank 1; 1 burst(s), 0 on 3 or more at once, 0 killed"
            " (0.0 a pull, 0.00 a wave); the free tank dead in 0, his tank in 0 of 0 Soul Reaper(s) it kept him for\n"
            "  Vile Spirits waves with 18 in 25 of the raid alive: 0 of 1 without a soaker 18 s in though two tanks live;"
            " 1 soaked: 0 burst(s) after the next cast hit 0.00 of the raid each and killed 0; a quarter of it still"
            " crossing as the spirits wake in 0 of 0\n"
            "  their 0 burst(s) before the next cast: - on a tank; 0 taunt(s) on a Vile Spirit; the free tank killed by a"
            " burst in 0 of 1\n"))


class Frostmourne(unittest.TestCase):
    def test_heroic(self):
        self.assertEqual(printed(lk.show_frostmourne, load(pull())), (
            "FROSTMOURNE\n"
            "  heroic Harvest Souls in lk.phase: 6:20.000 for 1:00.000\n"
            "  lk.bombdodge per bot: bomb rules\n"
            "    Bulwark  dodge 1, safe 3, stuck 1\n"
            "  lk.stack fm, the bots that followed a leader: Arcane, Mend, Shiv\n"
            "  Spirit Bomb hits: Arkos human 1\n"
            "  Wicked Spirit bursts taken: Mend 1\n"))

    def test_normal(self):
        self.assertEqual(printed(lk.show_frostmourne, load(pull(diff=1))), (
            "FROSTMOURNE\n"
            "    6:20.000  Shiv: open\n"
            "    7:35.000  Mend: open\n"
            "  Harvest Souls with 18 in 25 of the raid alive: 0 of 0 dead in the drain, 0 of the 0 whose healers"
            " walked 10 yd or more in its first 5 s; back out of his sword 0 of 0 (nobody entered);"
            " Harvested Soul on him after -; a tank dead within 20 s of 0 of 0 lost ones; cast in there -\n"
            "  lk.harvest per bot: duties by rule\n"
            "    Mend  dispel 1, heal 2\n"
            "    Shiv  kick 1, warden 2\n"))


class Targets(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_targets, load(pull())), (
            "TARGETS\n"
            "  lk.target per bot: spans of each resolver rule\n"
            "    Arcane  boss 6, none 1, outro 1, sphere 3, spirit 1, valkyr 1, wicked 1\n"
            "    Bastion  add 1, boss 1\n"
            "    Bulwark  boss 2, outro 1, spirit 1\n"
            "    Mend  none 1\n"
            "    Shiv  boss 4, frenzy 1, none 1, outro 1, spirit 2, valkyr 1\n"))


class Cheats(unittest.TestCase):
    def test_own_keys(self):
        self.assertEqual(printed(lk.show_cheats, load(pull())), (
            "CHEATS\n"
            "  lk.heroicbuff  4 use(s) from 0:01.000\n"
            "    by  Bulwark 4\n"
            "    on  Arkos human\n"
            "  lk.empoweredblood  2 use(s) from 2:10.000\n"
            "    by  Bulwark 2\n"
            "    on  Arkos human\n"
            "  lk.valkyrstun  2 use(s) from 2:30.500\n"
            "    by  Mend 2\n"
            "    on  Val'kyr Shadowguard\n"
            "  1 use(s) under other encounters' keys: icecrown_citadel.py --cheats\n"))


class Banner(unittest.TestCase):
    def test_a_heroic_pull_spares_harvest_and_the_unused_keys(self):
        self.assertIn("reached one, winter1, two, winter2, three, frostmourne, outro; all its lk.* probes present\n",
                      banner(pull()))

    def test_a_normal_pull_spares_the_heroic_keys(self):
        self.assertIn("reached one, winter1, two, winter2, three, outro; all its lk.* probes present\n",
                      banner(pull(diff=1)))

    def test_a_missing_probe_is_named(self):
        records = [rec for rec in pull() if rec.get("k") != "lk.vile"]
        self.assertIn("; probes absent from this trace: lk.vile\n", banner(records))

    def test_a_pull_that_never_left_phase_one_spares_the_later_keys(self):
        self.assertIn("reached one; all its lk.* probes present\n", banner(phase_one_only()))

    def test_a_raid_wide_key_belongs_to_every_phase(self):
        declared = {**DECLARED, "icc.state": (probes.LATCH, "ICCScripts.h:1")}
        self.assertIn("reached one; probes absent from this trace: icc.state\n", banner(phase_one_only(), declared))

    def test_no_phase_calls_nothing_absent(self):
        records = [rec for rec in pull() if rec.get("k") != "lk.phase"]
        self.assertIn("lk.phase never written, so no probe is called absent\n", banner(records))


def unit_row(when: int, unit: int, x: float, y: float, z: float = 840.86, health: float = 100.0, victim: int = 0,
             casting: int = 0) -> dict:
    return {"t": when, "e": "snap", "u": [[unit, x, y, z, 0.0, health, 0.0, victim, 0, 0, casting, 0, 1, 0.0]]}


PALADIN, WARLOCK = 2, 9
GUIDE_CLASSES = {MEND: PALADIN, ARCANE: WARLOCK}


def heal(when: int, source: int, target: int, amount: int) -> dict:
    return {"t": when, "e": "heal", "s": source, "d": target, "sp": 48782, "a": amount, "oh": 0}


def guide_pull(diff: int = 3) -> list[dict]:
    east = spot(270, 33)
    west = spot(90, 30)
    dps_buckets = [rec for rec in pull(diff) if not (rec.get("k") == "lk.valkyr" and rec.get("g") == BASTION)]
    dps_buckets[0] = {**dps_buckets[0], "roster": [{**member, "c": GUIDE_CLASSES.get(member["g"], member["c"])}
                                                   for member in dps_buckets[0]["roster"]]}
    return dps_buckets + [
        note(100, MEND, "lk.healer", "3"),
        heal(50000, MEND, SHIV, 8000),
        heal(50500, MEND, BULWARK, 2000),
        aura(500, BULWARK, 47883, removed=1),
        unit_row(10000, GHOUL, 495.0, -2120.0),
        unit_row(20000, GHOUL, 495.0, -2120.0),
        unit_row(151000, VALKYR_A, CENTRE[0] + 6.0, CENTRE[1]),
        note(151000, ARCANE, "lk.valkyr", tag("edge", VALKYR_A)),
        cast(152000, ARCANE, 48020),
        cast(170000, LICH_KING, 72762, ARCANE),
        unit_row(171000, ARCANE, *west),
        unit_row(171000, SHIV, west[0] + 12.0, west[1]),
        aura(45000, SHIV, 73914),
        cast(45500, SHIV, 55004),
        aura(47000, SHIV, 73914, removed=1),
        cast(61000, SHIV, 55004),
        cast(170500, ARCANE, 55004),
        note(7600, MEND, "lk.cover", "0"),
        note(152000, MEND, "lk.external", "0"),
        {"t": 1, "e": "spell", "sp": 853, "n": "Hammer of Justice"},
        {"t": 1, "e": "spell", "sp": 31821, "n": "Aura Mastery"},
        {"t": 1, "e": "spell", "sp": 64205, "n": "Divine Sacrifice"},
        {"t": 1, "e": "spell", "sp": 32182, "n": "Heroism"},
        cast(3000, MEND, 32182),
        cast(30000, SHAMBLING, 72148),
        cast(30100, SHIV, 853, SHAMBLING),
        unit_row(30000, SHAMBLING, 500.0, -2120.0, casting=72148),
        unit_row(30300, SHAMBLING, 500.0, -2120.0),
        unit_row(45000, SHAMBLING, 500.0, -2120.0),
        cast(5000, LICH_KING, 73781),
        cast(7200, MEND, 31821),
        cast(200000, LICH_KING, 73781),
        unit_row(149000, BULWARK, 500.0, -2125.0),
        unit_row(149000, BASTION, 502.0, -2125.0),
        aura(150000, BULWARK, 73799),
        aura(150500, BULWARK, 33206),
        unit_row(151000, LICH_KING, *CENTRE, victim=BASTION),
        unit_row(179000, BULWARK, 500.0, -2125.0),
        unit_row(179000, BASTION, 502.0, -2125.0),
        aura(180000, BASTION, 73799),
        unit_row(181000, LICH_KING, *CENTRE, victim=BASTION),
        unit_row(199000, SHIV, 503.0, -2200.0, z=700.0),
        blow(200000, SHIV, VALKYR_A),
        unit_row(250000, LICH_KING, *CENTRE, health=50.0),
        unit_row(290000, LICH_KING, *CENTRE, health=41.0),
        unit_row(370000, LICH_KING, *east, health=38.0),
        unit_row(450000, LICH_KING, *east, health=30.0),
        cast(440500, BASTION, 64205),
    ]


class EnrageRows(unittest.TestCase):
    def row(self, quiet: int, stun: int | None = None, casting: int | None = None) -> dict:
        records = [rec for rec in guide_pull() if not (rec.get("e") == "snap" and rec["t"] == 30300)
                   and not (rec.get("e") == "cast" and rec["t"] == 30100)]
        records.append(unit_row(quiet, SHAMBLING, 500.0, -2120.0))
        if stun is not None:
            records.append(cast(stun, SHIV, 853, SHAMBLING))
        if casting is not None:
            records.append(unit_row(casting, SHAMBLING, 500.0, -2120.0, casting=72148))
        return next(row for row in lk.enrage_rows(load(records)) if row["t"] == 30000)

    def test_a_cast_gone_late_in_its_cast_time_reads_stopped(self):
        self.assertEqual(self.row(30950)["outcome"], "stopped")

    def test_a_cast_gone_only_after_its_cast_time_does_not(self):
        self.assertNotEqual(self.row(31020)["outcome"], "stopped")

    def test_a_stun_late_in_the_cast_reads_stopped(self):
        row = self.row(31020, stun=30950)
        self.assertEqual((row["outcome"], row["stun"]), ("stopped", True))

    def test_a_stun_after_the_cast_does_not(self):
        self.assertNotEqual(self.row(31020, stun=31050)["outcome"], "stopped")

    def test_a_stun_the_cast_runs_on_past_does_not(self):
        row = self.row(31020, stun=30400, casting=30700)
        self.assertEqual((row["outcome"] == "stopped", row["stun"]), (False, True))


class Guide(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_guide, load(guide_pull())), (
            "GUIDE\n"
            "  one line per guide tactic: what the pull did [the threshold] PASS, FAIL, or - where it never got there\n"
            "    enrage        3 Enrages: stopped 1 (1 with a stun cast in it), tranquilized 1 (median 0.5 s), stunned 0,"
            " gone 0, open 1  [open 0]  FAIL\n"
            "    reaper swap   swapped on 1 of 2 Soul Reapers within 3 s  [every one]  FAIL\n"
            "    reaper deaths a tank dead within 10 s of 0 of 2 Soul Reapers with the raid up; externals"
            " Pain Suppression 1  [0]  PASS\n"
            "    infest cover  1 of 2 Infests with a raid cooldown (Aura Mastery 1); 1 lk.cover note(s)  [half]  PASS\n"
            "    return cover  1 of 1 returns with a raid cooldown  [every one]  PASS\n"
            "    lust          phase one at 0:03.000; phase three none, not due before 10:03.000"
            "  [at the pull or in a wave, and once more when due]  PASS\n"
            "    tanks         first holder Bulwark (warrior), free tank Bastion (warrior)"
            "  [no paladin holder beside another tank]  PASS\n"
            "    healer split  raid healers 80% on the rest  [50% each]  PASS\n"
            "    soulstones    stones on 1 member(s), 0 off the tanks and healers  [tanks and healers only]  PASS\n"
            "    ghouls        1 of 1 Drudge Ghouls gone before the end  [half]  PASS\n"
            "    add tank      no Shockwave cast  [0]  -\n"
            "    holder adds   0 Shambling turn(s) from the free tank onto the holder in phase one  [0]  PASS\n"
            "    winter adds   0 Shambling(s) alive into the first winter, 0 on anyone but a tank there, 0 alive into"
            " phase two  [on a tank, none into phase two]  PASS\n"
            "    valkyr drops  1 died off the platform in phase two (Shiv)  [0]  FAIL\n"
            "    valkyr drag   him a median 6.0 yd from the Val'kyr called, else the nearest, in phase two"
            "  [10 yd or less]  PASS\n"
            "    edge casters  1 of 1 Val'kyr waves with a Circle Teleport or Disengage back  [every wave]  PASS\n"
            "    push          41% at 4:50.000, phase two over 10.0 s later; 0 of the 0 still carried then or after dead"
            "  [0]  PASS\n"
            "    edge walk     him 33.0 yd from C at 40% (6:10.000)  [25 yd or more]  PASS\n"
            "    defile others 0 others hit as 1 Defile(s) land  [1 a Defile or fewer]  PASS\n"
            "    sacrifice     1 of 1 Vile Spirits waves with a Divine Sacrifice  [one or more]  PASS\n"
            "    side          him a median 33.0 yd from C in phase three  [28 yd or more]  PASS\n"
            "    nitro         3 Nitro Boosts: winter 1, plague 1, Defile 1, other 0  [other 0]  PASS\n"
            "    308 plague    no phase one Necrotic Plague  [each onto an add, onto nobody if landing over 35 yd"
            " off the pile]  -\n"
            "    323 dps       0% of 2 phase one DPS casts on him  [90% on him]  FAIL\n"
            "    227 p2 shield no phase two Infest hit  [a third]  -\n"
            "    228 redirects no hunter or rogue  [every winter]  -\n"
            "    231 inferno   0 Inferno(s) by 0 warlock(s), 0 in waves 1-3 of 1 wave(s)"
            "  [one or more, each warlock once, waves 1-3]  FAIL\n"
            "    232 spurs     0 died to Remorseless Winter in the second winter  [0]  PASS\n"
            "    233a frenzy   no Frenzy on a tank  [every one]  -\n"
            "    233b burst    no Ice Burst hit  [0]  -\n"
            "    233c shriek   no phase two Soul Shriek  [0]  -\n"
            "    233d harvest  no heroic Harvest Souls  [a third]  -\n"
            "    233e fm cover no heroic Harvest Souls  [every one]  -\n"
            "    347 reach     no melee DPS within 8 yd of him  [median 3 s or less]  FAIL\n"
            "    348 front     no phase one melee DPS sample within 10 yd of him  [10% or less]  -\n"
            "    349 channels  0 channelled area cast(s) in phase one  [0]  PASS\n"
            "    351 winter    no first Remorseless Winter cast  [90% past 45 yd]  -\n"
            "    373 plague    no phase one Necrotic Plague  [lost 25% or less]  -\n"
            "    386 two dead  dead after 15 s, plague on it 0%  [the first two dead by the first winter]  PASS\n"
            "    386 places    no place of theirs in the trace  [75% each]  -\n"
            "    386 steps     no step and no trap at a group's place  [every one, 0 for no trap]  -\n"
            "    386 traps     1 trap(s) crossed, 1 hit(s) on members (melee 1)  [0 hits]  FAIL\n"
            "    386 end       no lk.winterdeg, no first Remorseless Winter or nobody in the camp  [90% there]  -\n"
            "    386 ghouls    0% of 2 phase one ghoul samples on their holder; 0 of 1 ghouls reached it"
            "  [75% on their holder]  FAIL\n"
            "    386 front     no Shambling on the free tank  [0 hits, 5% of samples or less]  -\n"
            "    390 holder    no walk of his holder in phase one  [0 deaths, its back 20% or less]  -\n"
            "    390 taken     no Shambling with the free tank alive  [every one, 0 killed]  -\n"
            "    405 deaths    1 died under the floor (two 1: Shiv); 0 more within 10 s of a Val'kyr's grip"
            "  [0 but the carried]  FAIL\n"
            "    405 dips      1 dip(s) under the floor: two 1 (no walk 1)  [0 but the carried]  FAIL\n"
            "    405 gap       no second Remorseless Winter cast  [0 walks, 0 sunk]  -\n"
            "    405 valkyr    no ranged DPS bucketed on a Val'kyr  [10% or less]  -\n"
            "    409 drops     nobody dropped past the edge with time left to die  [every one, 0 acted, 0 back up]"
            "  -\n"
            "    409 floor     nobody dropped over floor  [0]  -\n"
            "    409 his dips  0 dip(s) of his under the floor, 0 with a dropped member as his victim"
            "  [0 on a dropped member]  PASS\n"
            "    412 redirects no hunter  [60%]  -\n"
            "    413 holder    0 death(s) of his tank in phase one  [0]  PASS\n"
            "    413 free tank 0 death(s) of the free tank in phase one  [0]  PASS\n"
            "    413 ahead     no hit of 25k on his tank  [75%]  -\n"
            "    413 wake      no tank died in phase one  [under 5]  -\n"
            "    413 mana      no healing paladin alive at the winter  [25%]  -\n"
            "    413 saves     no save on a tank in phase one  [0]  -\n"
            "    413 winter    the winter reached  [reached]  PASS\n"
            "    413 raid      0 death(s) off the tanks in phase one  [4 or fewer]  PASS\n"
            "    414 tanks     his tank 0, the free tank 0 dead in phase two with the raid up  [0]  PASS\n"
            "    414 ahead     no hit of his of 25k in phase two  [60%]  -\n"
            "    414 leftover  no Shambling alive in phase two  [0 killed]  -\n"
            "    416 focus     nobody on a Val'kyr with a passenger  [80%]  -\n"
            "    416 freed     nobody carried  [one, every one on normal]  -\n"
            "    416 edge      nobody carried  [5 or fewer]  -\n"
            "    423 stuns     no Shockwave into the raid on a move  [every one]  -\n"
            "    423 cooldowns no cooldown held for a first wave that came  [75%]  -\n"))

    def test_a_pull_that_never_got_there_reads_dashes(self):
        out = printed(lk.show_guide, load(phase_one_only()))
        self.assertIn("    reaper swap   no Soul Reaper with a second tank alive  [every one]  -\n", out)
        self.assertIn("    side          phase three not reached  [28 yd or more]  -\n", out)
        self.assertIn("    edge walk     never at 40%  [25 yd or more]  -\n", out)
        self.assertIn("    sacrifice     no Vile Spirits in phase three  [one or more]  -\n", out)

    def test_a_soul_reaper_whose_window_reaches_a_phase_step_is_left_out_of_the_swap(self):
        records = guide_pull() + [aura(298000, BULWARK, 73799)]
        self.assertIn("    reaper swap   swapped on 1 of 2 Soul Reapers within 3 s  [every one]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_a_soul_reaper_with_the_other_tank_off_duty_is_left_out_of_the_swap(self):
        records = guide_pull() + [note(175000, BULWARK, "lk.tank", "0")]
        self.assertIn("    reaper swap   swapped on 1 of 1 Soul Reapers within 3 s  [every one]  PASS\n",
                      printed(lk.show_guide, load(records)))

    def test_tank_healers_off_the_tanks_fail(self):
        records = [rec for rec in guide_pull() if rec.get("k") != "lk.healer"] + [note(100, MEND, "lk.healer", "1")]
        self.assertIn("    healer split  tank healers 20% on tanks  [50% each]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_a_stone_off_the_tanks_and_healers_fails(self):
        records = guide_pull() + [aura(600, SHIV, 47883, removed=1)]
        self.assertIn("    soulstones    stones on 2 member(s), 1 off the tanks and healers (Shiv)"
                      "  [tanks and healers only]  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_stone_in_a_death_counts(self):
        records = guide_pull() + [{"t": 100000, "e": "death", "g": ARCANE, "killer": LICH_KING,
                                   "auras": [[47883, 1, 1000, ARCANE]]}]
        self.assertIn("    soulstones    stones on 2 member(s), 1 off the tanks and healers (Arcane)"
                      "  [tanks and healers only]  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_ghoul_alive_at_the_end_fails(self):
        records = guide_pull() + [unit_row(499500, GHOUL, 495.0, -2120.0)]
        self.assertIn("    ghouls        0 of 1 Drudge Ghouls gone before the end  [half]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_a_shockwave_death_past_the_victim_fails_the_add_tank(self):
        self.assertIn("    add tank      1 died of 3 Shockwave hits past the victim over 2 casts  [0]  FAIL\n",
                      printed(lk.show_guide, load(shockwave_pull())))

    def test_a_shambling_turning_onto_the_holder_fails(self):
        records = guide_pull() + [unit_row(31000, SHAMBLING, 500.0, -2120.0, victim=BASTION),
                                  unit_row(32000, SHAMBLING, 500.0, -2120.0, victim=BULWARK)]
        self.assertIn("    holder adds   1 Shambling turn(s) from the free tank onto the holder in phase one  [0]"
                      "  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_shambling_turning_onto_the_holder_as_the_free_tank_dies_passes(self):
        records = guide_pull() + [unit_row(31000, SHAMBLING, 500.0, -2120.0, victim=BASTION),
                                  {"t": 31800, "e": "death", "g": BASTION, "killer": SHAMBLING},
                                  unit_row(32000, SHAMBLING, 500.0, -2120.0, victim=BULWARK)]
        self.assertIn("    holder adds   0 Shambling turn(s) from the free tank onto the holder in phase one  [0]"
                      "  PASS\n", printed(lk.show_guide, load(records)))

    def test_a_turn_before_the_free_tank_dies_still_fails(self):
        records = guide_pull() + [unit_row(31000, SHAMBLING, 500.0, -2120.0, victim=BASTION),
                                  unit_row(32000, SHAMBLING, 500.0, -2120.0, victim=BULWARK),
                                  {"t": 32500, "e": "death", "g": BASTION, "killer": SHAMBLING}]
        self.assertIn("    holder adds   1 Shambling turn(s) from the free tank onto the holder in phase one  [0]"
                      "  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_shambling_turning_onto_the_free_tank_passes(self):
        records = guide_pull() + [unit_row(31000, SHAMBLING, 500.0, -2120.0, victim=BULWARK),
                                  unit_row(32000, SHAMBLING, 500.0, -2120.0, victim=BASTION)]
        self.assertIn("    holder adds   0 Shambling turn(s) from the free tank onto the holder in phase one  [0]"
                      "  PASS\n", printed(lk.show_guide, load(records)))

    def test_a_shambling_on_the_free_tank_through_the_first_winter_passes(self):
        records = guide_pull() + [unit_row(62000, SHAMBLING, 500.0, -2120.0, health=40.0, victim=BASTION)]
        self.assertTrue(guide_line(records, "winter adds").startswith(
            "    winter adds   1 Shambling(s) alive into the first winter, 0 on anyone but a tank there, 0 alive"
            " into phase two"))
        self.assertTrue(guide_line(records, "winter adds").endswith("PASS"))

    def test_a_shambling_on_a_non_tank_in_the_winter_fails(self):
        records = guide_pull() + [unit_row(62000, SHAMBLING, 500.0, -2120.0, health=40.0, victim=ARCANE)]
        self.assertIn(", 1 on anyone but a tank there,", guide_line(records, "winter adds"))
        self.assertTrue(guide_line(records, "winter adds").endswith("FAIL"))

    def test_a_shambling_alive_into_phase_two_fails(self):
        records = guide_pull() + [unit_row(62000, SHAMBLING, 500.0, -2120.0, victim=BASTION),
                                  unit_row(130000, SHAMBLING, 500.0, -2120.0, victim=BASTION)]
        self.assertIn(", 1 alive into phase two", guide_line(records, "winter adds"))
        self.assertTrue(guide_line(records, "winter adds").endswith("FAIL"))

    def test_a_shambling_first_seen_in_the_winter_counts(self):
        late = CREATURE | 982
        records = guide_pull() + [{"t": 1, "e": "unit", "g": late, "en": 37698, "n": "Shambling Horror"},
                                  unit_row(65000, late, 500.0, -2120.0)]
        self.assertIn("1 Shambling(s) alive into the first winter", guide_line(records, "winter adds"))

    def test_a_dead_shambling_is_not_alive_into_the_winter(self):
        records = guide_pull() + [unit_row(62000, SHAMBLING, 500.0, -2120.0, health=0.0)]
        self.assertIn("    winter adds   0 Shambling(s) alive into the first winter,", guide_line(records, "winter adds"))

    def test_him_away_from_the_valkyrs_fails_the_drag(self):
        far = (CENTRE[0] + 20.0, CENTRE[1])
        records = guide_pull() + [unit_row(when, unit, *where) for when in (152000, 153000)
                                  for unit, where in ((LICH_KING, CENTRE), (VALKYR_A, far))]
        self.assertIn("    valkyr drag   him a median 20.0 yd from the Val'kyr called, else the nearest, in phase two"
                      "  [10 yd or less]  FAIL\n", printed(lk.show_guide, load(records)))

    def test_the_drag_is_judged_on_the_valkyr_called(self):
        near, far = (CENTRE[0] + 4.0, CENTRE[1]), (CENTRE[0] + 20.0, CENTRE[1])
        records = guide_pull() + [note(151500, 0, "lk.focus", str(VALKYR_B)), note(154000, 0, "lk.focus", "0")]
        records += [frame(when, ((LICH_KING, CENTRE, 0, 50.0), (VALKYR_A, near, 0, 100.0), (VALKYR_B, far, 0, 100.0)))
                    for when in (152000, 153000)]
        self.assertIn("him a median 20.0 yd from the Val'kyr called", guide_line(records, "valkyr drag"))

    def test_a_wave_with_no_return_fails_the_edge_casters(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 48020)]
        self.assertIn("    edge casters  0 of 1 Val'kyr waves with a Circle Teleport or Disengage back  [every wave]"
                      "  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_wave_the_wipe_cut_off_is_not_judged(self):
        records = guide_pull() + [unit_row(498500, VALKYR_B, CENTRE[0] + 6.0, CENTRE[1])]
        self.assertIn("    edge casters  1 of 1 Val'kyr waves with a Circle Teleport or Disengage back"
                      " (1 cut off by the wipe, without a walk out or with no warlock or hunter left)  [every wave]  PASS\n",
                      printed(lk.show_guide, load(records)))

    def test_a_wave_with_its_casters_dead_is_not_judged(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 48020)]
        records.append(unit_row(150000, ARCANE, *spot(90, 30), health=0.0))
        self.assertIn("    edge casters  no Val'kyr wave to judge (1 cut off by the wipe, without a walk out or with"
                      " no warlock or hunter left)  [every wave]  -\n", printed(lk.show_guide, load(records)))

    def test_a_return_from_a_drop_is_not_the_edge_casters(self):
        when, guid = next((rec["t"], rec["s"]) for rec in guide_pull() if rec["e"] == "cast" and rec.get("sp") == 48020)
        records = guide_pull() + [note(when - 200, guid, "lk.drop", "fall")]
        self.assertIn("  0 of 1 Val'kyr waves with", guide_line(records, "edge casters"))

    def test_a_wave_nobody_walked_out_for_is_not_judged(self):
        records = [rec for rec in guide_pull() if not str(rec.get("txt", "")).startswith("edge ")]
        self.assertTrue(guide_line(records, "edge casters").endswith("  -"))

    def test_no_warlock_or_hunter_reads_a_dash(self):
        records = guide_pull()
        records[0] = {**records[0], "roster": [{**member, "c": 1} for member in records[0]["roster"]]}
        self.assertIn("    edge casters  no warlock or hunter  [every wave]  -\n", printed(lk.show_guide, load(records)))

    def test_forty_percent_at_c_fails_the_edge_walk(self):
        records = guide_pull() + [unit_row(299000, LICH_KING, *CENTRE, health=40.0)]
        self.assertIn("    edge walk     him 0.0 yd from C at 40% (4:59.000)  [25 yd or more]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_no_divine_sacrifice_fails(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 64205)]
        self.assertIn("    sacrifice     0 of 1 Vile Spirits waves with a Divine Sacrifice  [one or more]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_a_stray_nitro_fails(self):
        records = guide_pull() + [cast(140000, ARCANE, 55004)]
        self.assertIn("    nitro         4 Nitro Boosts: winter 1, plague 1, Defile 1, other 1  [other 0]  FAIL\n",
                      printed(lk.show_guide, load(records)))

    def test_a_paladin_holder_beside_another_tank_fails(self):
        records = guide_pull()
        records[0] = {**records[0], "roster": [{**member, "c": 2 if member["g"] == BULWARK else 6}
                                               for member in records[0]["roster"]]}
        self.assertIn("    tanks         first holder Bulwark (paladin), free tank Bastion (death knight)"
                      "  [no paladin holder beside another tank]  FAIL\n", printed(lk.show_guide, load(records)))

    def test_a_passenger_dead_past_the_push_fails(self):
        records = guide_pull() + carried(VALKYR_B, MEND, 288000, 296000) + [
            frame(288000, ((VALKYR_B, spot(0, 40), 0, 90.0),)), frame(295000, ((VALKYR_B, spot(0, 64), 0, 60.0),))]
        self.assertIn("; 0 of the 1 still carried then or after dead  [0]  PASS\n", printed(lk.show_guide, load(records)))
        self.assertIn("; 1 of the 1 still carried then or after dead  [0]  FAIL\n",
                      printed(lk.show_guide, load(records + [blow(297000, MEND, VALKYR_B)])))

    def test_a_due_phase_three_lust_fails(self):
        records = [rec for rec in guide_pull() if not (rec.get("e") == "cast" and rec.get("sp") == 32182)]
        out = printed(lk.show_guide, load(records))
        self.assertIn("    lust          phase one none; phase three none, due from 6:05.000"
                      "  [at the pull or in a wave, and once more when due]  FAIL\n", out)

    def test_not_in_summary(self):
        self.assertNotIn("guide", lk.SUMMARY)


def guide_line(records: list[dict], name: str) -> str:
    return next(line for line in printed(lk.show_guide, load(records)).splitlines()
                if line.startswith(f"    {name} "))


def with_class(records: list[dict], guid: int, klass: int) -> list[dict]:
    records[0] = {**records[0], "roster": [{**member, "c": klass if member["g"] == guid else member["c"]}
                                           for member in records[0]["roster"]]}
    return records


def plague_pull() -> list[dict]:
    return guide_pull() + [
        cast(10000, LICH_KING, 73912, MEND),
        aura(13000, MEND, 73912, removed=1),
        cast(13000, MEND, 73785),
        frame(13000, ((MEND, (495.0, -2125.0), 0, 100.0), (SHAMBLING, (497.0, -2125.0), BASTION, 100.0))),
        cast(20000, LICH_KING, 73912, SHIV),
        aura(24000, SHIV, 73912, removed=1),
        cast(24000, SHIV, 73785),
        frame(24000, ((SHIV, (480.0, -2110.0), 0, 100.0), (GHOUL, (483.0, -2110.0), BASTION, 100.0))),
        cast(30000, LICH_KING, 73912, ARCANE),
        frame(30000, ((ARCANE, (540.0, -2090.0), 0, 100.0), (SHAMBLING, (497.0, -2125.0), BASTION, 100.0))),
        aura(36000, ARCANE, 73912, removed=1),
        cast(36000, ARCANE, 73785),
        frame(36000, ((ARCANE, (520.0, -2100.0), 0, 100.0), (MEND, (505.0, -2125.0), 0, 100.0))),
    ]


def moved(records: list[dict], when: int, rows: tuple) -> list[dict]:
    return [rec for rec in records if not (rec.get("e") == "snap" and rec["t"] == when)] + [frame(when, rows)]


def tricks(when: int, rogue: int, recipient: int) -> dict:
    return {"t": when, "e": "aura", "d": recipient, "s": rogue, "sp": 57933, "r": 0}


def spirits_on(first: int, second: int) -> list[dict]:
    return [unit_row(65000, RAGING, *spot(0, 55), victim=first), unit_row(305000, RAGING, *spot(0, 55), victim=second)]


def sphere_row(when: int, victim: int) -> dict:
    return unit_row(when, SPHERE, *spot(0, 40), victim=victim)


class GuideDecisions(unittest.TestCase):
    def test_every_plague_onto_the_pile_and_a_far_one_onto_nobody_pass(self):
        self.assertEqual(guide_line(plague_pull(), "308 plague"),
                         "    308 plague    3 plagues: 2 onto an add, 0 onto a member, 1 far (1 onto nobody)"
                         "  [each onto an add, onto nobody if landing over 35 yd off the pile]  PASS")

    def test_a_plague_landing_far_from_the_pile_and_ending_on_nobody_passes(self):
        far = (MEND, (535.0, -2125.0), 0, 100.0)
        pile = (SHAMBLING, (497.0, -2125.0), BASTION, 100.0)
        records = moved(moved(plague_pull(), 13000, (far, pile)), 10000, (far, pile))
        self.assertIn("1 onto an add, 0 onto a member, 2 far (2 onto nobody)", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("PASS"))

    def test_a_far_plague_carried_onto_the_pile_fails(self):
        records = moved(plague_pull(), 10000, ((MEND, (535.0, -2125.0), 0, 100.0),
                                               (SHAMBLING, (497.0, -2125.0), BASTION, 100.0)))
        self.assertIn("2 onto an add, 0 onto a member, 2 far (1 onto nobody)", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("FAIL"))

    def test_a_plague_within_a_run_of_the_pile_is_not_far(self):
        records = moved(plague_pull(), 10000, ((MEND, (525.0, -2125.0), 0, 100.0),
                                               (SHAMBLING, (497.0, -2125.0), BASTION, 100.0)))
        self.assertIn("1 far (1 onto nobody)", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("PASS"))

    def test_an_add_off_the_free_tank_is_not_the_pile_while_it_holds_one(self):
        records = moved(plague_pull(), 10000, ((MEND, (535.0, -2125.0), 0, 100.0),
                                               (SHAMBLING, (497.0, -2125.0), BASTION, 100.0),
                                               (GHOUL, (525.0, -2125.0), 0, 100.0)))
        self.assertIn("2 far (1 onto nobody)", guide_line(records, "308 plague"))

    def test_with_no_add_on_the_free_tank_any_add_is_the_pile(self):
        records = moved(plague_pull(), 10000, ((MEND, (535.0, -2125.0), 0, 100.0),
                                               (SHAMBLING, (497.0, -2125.0), 0, 100.0),
                                               (GHOUL, (525.0, -2125.0), 0, 100.0)))
        self.assertIn("1 far (1 onto nobody)", guide_line(records, "308 plague"))

    def test_a_far_plague_jumping_onto_a_member_fails(self):
        records = plague_pull() + [frame(36000, ((BULWARK, (524.0, -2100.0), 0, 100.0),)), aura(36001, BULWARK, 73785)]
        self.assertIn("2 onto an add, 1 onto a member, 1 far (0 onto nobody)", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("FAIL"))

    def test_a_member_sampled_in_reach_that_never_caught_it_passes(self):
        records = plague_pull() + [frame(36000, ((BULWARK, (524.0, -2100.0), 0, 100.0),))]
        self.assertIn("1 far (1 onto nobody)", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("PASS"))

    def test_a_dead_member_in_reach_does_not_catch_it(self):
        records = plague_pull() + [frame(36000, ((BULWARK, (524.0, -2100.0), 0, 0.0),))]
        self.assertTrue(guide_line(records, "308 plague").endswith("PASS"))

    def test_a_far_carrier_never_sampled_at_the_end_is_not_clean(self):
        records = moved(plague_pull(), 36000, ((MEND, (505.0, -2125.0), 0, 100.0),))
        self.assertIn("1 far (0 onto nobody)", guide_line(records, "308 plague"))

    def test_a_plague_kept_off_the_adds_fails(self):
        records = moved(plague_pull(), 24000, ((SHIV, (480.0, -2110.0), 0, 100.0),
                                               (GHOUL, (465.0, -2110.0), BASTION, 100.0)))
        self.assertIn("3 plagues: 1 onto an add, 0 onto a member", guide_line(records, "308 plague"))
        self.assertTrue(guide_line(records, "308 plague").endswith("FAIL"))

    def test_the_jump_reaches_a_shambling_by_its_own_combat_reach(self):
        near = moved(plague_pull(), 13000, ((MEND, (495.0, -2125.0), 0, 100.0),
                                            (SHAMBLING, (509.0, -2125.0), BASTION, 100.0)))
        self.assertIn("3 plagues: 2 onto an add", guide_line(near, "308 plague"))
        past = moved(plague_pull(), 13000, ((MEND, (495.0, -2125.0), 0, 100.0),
                                            (SHAMBLING, (510.0, -2125.0), BASTION, 100.0)))
        self.assertIn("3 plagues: 1 onto an add", guide_line(past, "308 plague"))

    def test_a_plague_on_the_add_tank_onto_its_add_passes(self):
        records = plague_pull() + [
            cast(40000, LICH_KING, 73912, BASTION),
            aura(40300, BASTION, 73912, removed=1),
            frame(40300, ((BASTION, (470.0, -2125.0), 0, 100.0), (GHOUL, (472.0, -2125.0), BASTION, 100.0))),
        ]
        line = guide_line(records, "308 plague")
        self.assertIn("4 plagues: 3 onto an add", line)
        self.assertTrue(line.endswith("PASS"))

    def test_a_plague_on_the_add_tank_kept_off_its_adds_fails(self):
        records = plague_pull() + [
            cast(40000, LICH_KING, 73912, BASTION),
            aura(40300, BASTION, 73912, removed=1),
            frame(40300, ((BASTION, (470.0, -2125.0), 0, 100.0), (GHOUL, (440.0, -2125.0), BASTION, 100.0))),
        ]
        line = guide_line(records, "308 plague")
        self.assertIn("4 plagues: 2 onto an add", line)
        self.assertTrue(line.endswith("FAIL"))

    def test_the_plague_section_lists_each_miss(self):
        records = plague_pull() + [frame(36000, ((BULWARK, (524.0, -2100.0), 0, 100.0),)), aura(36001, BULWARK, 73785)]
        out = printed(lk.show_plague, load(records))
        self.assertIn("  308 misses: each phase one plague not ending where 308 wants: its kind, end, and where it"
                      " landed\n"
                      "    0:30.000  Arcane (ranged) far, wants onto nobody; ended 0:36.000, Bulwark (tank) 4.0 yd off\n",
                      out)

    def test_the_plague_section_lists_no_miss_when_every_plague_lands_right(self):
        self.assertNotIn("308 misses", printed(lk.show_plague, load(plague_pull())))

    def test_a_plague_onto_a_member_beside_an_add_fails(self):
        records = moved(plague_pull(), 13000, ((MEND, (495.0, -2125.0), 0, 100.0),
                                               (SHAMBLING, (499.0, -2125.0), BASTION, 100.0),
                                               (ARCANE, (496.0, -2125.0), 0, 100.0))) + [aura(13000, ARCANE, 73785)]
        self.assertIn("3 plagues: 1 onto an add, 1 onto a member", guide_line(records, "308 plague"))

    def test_dps_on_him_passes(self):
        records = guide_pull() + [cast(10000 + step * 100, ARCANE, 686, LICH_KING) for step in range(18)]
        self.assertEqual(guide_line(records, "323 dps"),
                         "    323 dps       90% of 20 phase one DPS casts on him  [90% on him]  PASS")

    def test_triggered_casts_on_an_add_do_not_count(self):
        records = guide_pull() + [cast(10000 + step * 100, ARCANE, 686, LICH_KING) for step in range(18)] + [
            {**cast(12000 + step * 100, ARCANE, 52212, GHOUL), "tr": 1} for step in range(10)]
        self.assertEqual(guide_line(records, "323 dps"),
                         "    323 dps       90% of 20 phase one DPS casts on him  [90% on him]  PASS")

    def test_casts_on_a_shambling_fail_the_dps_line(self):
        records = guide_pull() + [cast(10000 + step * 100, ARCANE, 686, SHAMBLING) for step in range(4)] + [
            cast(10000 + step * 100, ARCANE, 686, LICH_KING) for step in range(18)]
        self.assertEqual(guide_line(records, "323 dps"),
                         "    323 dps       75% of 24 phase one DPS casts on him  [90% on him]  FAIL")

    def test_a_phase_two_infest_with_a_third_shielded_passes(self):
        records = guide_pull() + [
            {"t": 140000, "e": "cast", "s": LICH_KING, "sp": 73781, "tgt": LICH_KING, "ct": 2000},
            *shield(141000, MEND, BULWARK),
            aura(142050, BULWARK, 73781),
            aura(142050, MEND, 73781),
            aura(142050, ARCANE, 73781),
        ]
        self.assertEqual(guide_line(records, "227 p2 shield"),
                         "    227 p2 shield 1 of 3 phase two Infest hits shielded  [a third]  PASS")

    def test_a_phase_two_infest_with_no_shield_fails(self):
        records = guide_pull() + [
            {"t": 140000, "e": "cast", "s": LICH_KING, "sp": 73781, "tgt": LICH_KING, "ct": 2000},
            aura(142050, BULWARK, 73781),
            aura(142050, MEND, 73781),
        ]
        self.assertEqual(guide_line(records, "227 p2 shield"),
                         "    227 p2 shield 0 of 2 phase two Infest hits shielded  [a third]  FAIL")

    def test_tricks_onto_a_tank_in_every_winter_passes(self):
        records = with_class(guide_pull(), SHIV, 4) + spirits_on(BULWARK, BASTION) + [
            tricks(65000, SHIV, BULWARK), tricks(305000, SHIV, BASTION)]
        self.assertEqual(guide_line(records, "228 redirects"),
                         "    228 redirects 2 onto a spirit's tank, in 2 of 2 winter(s)  [every winter]  PASS")

    def test_a_winter_without_a_redirect_fails(self):
        records = with_class(guide_pull(), SHIV, 4) + spirits_on(BULWARK, ARCANE) + [
            tricks(65000, SHIV, BULWARK), tricks(305000, SHIV, ARCANE)]
        self.assertEqual(guide_line(records, "228 redirects"),
                         "    228 redirects 1 onto a spirit's tank, in 1 of 2 winter(s)  [every winter]  FAIL")

    def test_a_redirect_onto_a_tank_no_spirit_attacks_fails(self):
        records = with_class(guide_pull(), SHIV, 4) + spirits_on(BULWARK, BULWARK) + [
            tricks(65000, SHIV, BULWARK), tricks(305000, SHIV, BASTION)]
        self.assertEqual(guide_line(records, "228 redirects"),
                         "    228 redirects 1 onto a spirit's tank, in 1 of 2 winter(s)  [every winter]  FAIL")

    def test_a_winter_spirit_shot_under_a_hunters_misdirection_passes(self):
        records = with_class(guide_pull(), SHIV, 3) + spirits_on(BULWARK, BASTION) + [
            cast(65500, SHIV, 34477, BULWARK), note(65600, SHIV, "lk.target", tag("redirect", RAGING)),
            proc(67000, SHIV, 35079, SHIV), note(70200, SHIV, "lk.target", "spiritbrake")]
        self.assertEqual(guide_line(records, "412 redirects"),
                         "    412 redirects 1 of 1 winter spirits shot under a hunter's Misdirection, a median 2.0 s"
                         " after it appeared; 0 Shambling(s)  [60%]  PASS")

    def test_a_misdirection_spent_on_another_target_does_not_count(self):
        records = with_class(guide_pull(), SHIV, 3) + spirits_on(BULWARK, BASTION) + [
            cast(65500, SHIV, 34477, BULWARK), note(65600, SHIV, "lk.target", tag("spirit", RAGING)),
            proc(67000, SHIV, 35079, SHIV)]
        self.assertEqual(guide_line(records, "412 redirects"),
                         "    412 redirects 0 of 1 winter spirits shot under a hunter's Misdirection; 0 Shambling(s)"
                         "  [60%]  FAIL")

    def test_ghouls_on_the_free_tank(self):
        records = guide_pull() + [unit_row(31000, GHOUL, 495.0, -2120.0, victim=SHIV),
                                  unit_row(33000, GHOUL, 495.0, -2120.0, victim=BASTION),
                                  unit_row(34000, GHOUL, 495.0, -2120.0, victim=BASTION),
                                  note(32000, BASTION, "lk.pickup", tag("shield", GHOUL)),
                                  note(32500, BASTION, "lk.pickup", "none")]
        self.assertEqual(guide_line(records, "386 ghouls"),
                         "    386 ghouls    40% of 5 phase one ghoul samples on their holder;"
                         " 1 of 1 ghouls reached it, a median 23.0 s from spawn  [75% on their holder]  FAIL")
        shown = printed(lk.show_ghouls, load(records))
        self.assertIn("  ghoul samples by victim: free 40%, none 40%, melee 20%\n", shown)
        self.assertIn("  ghouls reaching their holder: 1 of 1, seconds from spawn: 23.0\n", shown)
        self.assertIn("    Bastion  shield 1  on Drudge Ghoul\n", shown)

    def test_ghouls_belong_to_the_damage_dealer_holding_them(self):
        records = short_pull(note(50, SHIV, "lk.tank", "3"),
                             unit_row(11000, GHOUL, 495.0, -2120.0, victim=BASTION),
                             unit_row(12000, GHOUL, 495.0, -2120.0, victim=SHIV),
                             unit_row(13000, GHOUL, 495.0, -2120.0, victim=SHIV),
                             unit_row(14000, GHOUL, 495.0, -2120.0, victim=SHIV),
                             note(15000, SHIV, "lk.tank", "0"),
                             unit_row(16000, GHOUL, 495.0, -2120.0, victim=BASTION))
        self.assertEqual(guide_line(records, "386 ghouls"),
                         "    386 ghouls    80% of 5 phase one ghoul samples on their holder; 1 of 1 ghouls reached it,"
                         " a median 1.0 s from spawn  [75% on their holder]  PASS")

    def test_plague_carries_by_end(self):
        self.assertEqual(guide_line(plague_pull(), "373 plague"),
                         "    373 plague    3 plague carries by end: ghoul 1, Shambling 1, member 0, lost 1, open 0"
                         "  [lost 25% or less]  FAIL")
        self.assertIn("  phase one plague carries by end: ghoul 1, Shambling 1, member 0, lost 1, open 0\n",
                      printed(lk.show_plague, load(plague_pull())))

    def test_one_inferno_in_the_first_wave_passes(self):
        records = guide_pull() + [cast(152500, ARCANE, 1122, VALKYR_A)]
        self.assertEqual(guide_line(records, "231 inferno"),
                         "    231 inferno   1 Inferno(s) by 1 warlock(s), 1 in waves 1-3 of 1 wave(s)"
                         "  [one or more, each warlock once, waves 1-3]  PASS")

    def test_a_warlock_casting_twice_fails(self):
        records = guide_pull() + [cast(152500, ARCANE, 1122, VALKYR_A), cast(160000, ARCANE, 1122, VALKYR_A)]
        self.assertEqual(guide_line(records, "231 inferno"),
                         "    231 inferno   2 Inferno(s) by 1 warlock(s), 2 in waves 1-3 of 1 wave(s)"
                         "  [one or more, each warlock once, waves 1-3]  FAIL")

    def test_a_second_winter_death_to_the_winter_fails(self):
        records = guide_pull() + [{"t": 1, "e": "spell", "sp": 73791, "n": "Remorseless Winter"},
                                  {"t": 320000, "e": "death", "g": ARCANE, "killer": LICH_KING,
                                   "rewind": [[319000, LICH_KING, 73791, 9000]]}]
        self.assertEqual(guide_line(records, "232 spurs"),
                         "    232 spurs     1 died to Remorseless Winter in the second winter  [0]  FAIL")

    def test_a_frenzy_on_a_tank_answered_by_a_button_passes(self):
        records = guide_pull() + [unit_row(51000, SHAMBLING, 500.0, -2120.0, victim=BASTION), cast(53000, BASTION, 871)]
        self.assertEqual(guide_line(records, "233a frenzy"),
                         "    233a frenzy   1 of 1 Frenzies on a tank answered by a tank button  [every one]  PASS")

    def test_a_frenzy_on_a_tank_with_no_button_fails(self):
        records = guide_pull() + [unit_row(51000, SHAMBLING, 500.0, -2120.0, victim=BASTION)]
        self.assertEqual(guide_line(records, "233a frenzy"),
                         "    233a frenzy   0 of 1 Frenzies on a tank answered by a tank button  [every one]  FAIL")

    def test_normal_has_no_frenzy_line(self):
        self.assertEqual(guide_line(guide_pull(diff=1), "233a frenzy"),
                         "    233a frenzy   heroic only  [every one]  -")

    def test_an_ice_burst_on_its_target_passes(self):
        records = guide_pull() + [sphere_row(69000, ARCANE), dmg(70000, ARCANE, 73773, SPHERE)]
        self.assertEqual(guide_line(records, "233b burst"),
                         "    233b burst    0 Ice Burst hit(s) past the target over 1 burst(s)  [0]  PASS")

    def test_an_ice_burst_past_its_target_fails(self):
        records = guide_pull() + [sphere_row(69000, ARCANE), dmg(70000, ARCANE, 73773, SPHERE),
                                  dmg(70000, MEND, 73773, SPHERE)]
        self.assertEqual(guide_line(records, "233b burst"),
                         "    233b burst    1 Ice Burst hit(s) past the target over 1 burst(s)  [0]  FAIL")

    def test_phase_two_shriek_hits_past_the_victim_fail(self):
        self.assertEqual(guide_line(shriek_pull(), "233c shriek"),
                         "    233c shriek   2 hit past the victim over 2 phase two Soul Shriek(s)  [0]  FAIL")

    def test_a_harvest_with_a_third_shielded_and_a_landing_cooldown_passes(self):
        records = guide_pull() + [cast(400000, LICH_KING, 73654, ARCANE), aura(399000, BULWARK, 48066),
                                  aura(399000, MEND, 48066), cast(406000, MEND, 31821)]
        self.assertEqual(guide_line(records, "233d harvest"),
                         "    233d harvest  2 of 6 living members shielded at 1 Harvest Souls  [a third]  PASS")
        self.assertEqual(guide_line(records, "233e fm cover"),
                         "    233e fm cover 1 of 1 Harvest Souls landings with a raid cooldown  [every one]  PASS")

    def test_a_harvest_with_no_shield_and_no_cooldown_fails(self):
        records = guide_pull() + [cast(400000, LICH_KING, 73654, ARCANE)]
        self.assertEqual(guide_line(records, "233d harvest"),
                         "    233d harvest  0 of 6 living members shielded at 1 Harvest Souls  [a third]  FAIL")
        self.assertEqual(guide_line(records, "233e fm cover"),
                         "    233e fm cover 0 of 1 Harvest Souls landings with a raid cooldown  [every one]  FAIL")

    def test_normal_has_no_harvest_lines(self):
        records = guide_pull(diff=1) + [cast(400000, LICH_KING, 73654, ARCANE)]
        self.assertEqual(guide_line(records, "233d harvest"), "    233d harvest  heroic only  [a third]  -")


def short_pull(*records: dict) -> list[dict]:
    return [*opening(3), note(100, BULWARK, "lk.phase", "one"), note(50, BULWARK, "lk.tank", "1"),
            note(50, BASTION, "lk.tank", "2"), *records, {"t": 90000, "e": "end", "out": "wipe"}]


def at_rows(when: int, *rows: tuple) -> dict:
    """A snapshot of `(guid, x, y, facing, victim)` rows."""
    return {"t": when, "e": "snap", "u": [[guid, x, y, 840.86, facing, 100.0, 0.0, victim, 0, 0, 0, 0, 1, 0.0]
                                          for guid, x, y, facing, victim in rows]}


class GuideOpening(unittest.TestCase):
    def test_melee_reach_times_from_his_first_victim(self):
        records = short_pull(at_rows(1000, (LICH_KING, 480.0, -2124.66, 0.0, BULWARK), (SHIV, 480.0, -2110.0, 0.0, 0)),
                             at_rows(3000, (SHIV, 484.0, -2124.66, 0.0, 0)))
        self.assertEqual(guide_line(records, "347 reach"),
                         "    347 reach     1 of 2 melee DPS within 8 yd of him a median 2.0 s after he took a victim,"
                         " the last 2.0 s  [median 3 s or less]  PASS")

    def test_a_slow_reach_fails(self):
        records = short_pull(at_rows(1000, (LICH_KING, 480.0, -2124.66, 0.0, BULWARK), (SHIV, 480.0, -2110.0, 0.0, 0)),
                             at_rows(7000, (SHIV, 484.0, -2124.66, 0.0, 0)))
        self.assertTrue(guide_line(records, "347 reach").endswith("FAIL"))

    def test_melee_in_front_of_him_or_a_shambling_cone(self):
        him = (LICH_KING, 480.0, -2124.66, 0.0, BULWARK)
        behind = short_pull(at_rows(1000, him, (SHIV, 475.0, -2124.66, 0.0, 0), (ARKOS, 476.0, -2124.66, 0.0, 0)))
        self.assertEqual(guide_line(behind, "348 front"),
                         "    348 front     0% of 2 phase one melee DPS samples within 10 yd of him in front of him"
                         " or in a Shambling's cone  [10% or less]  PASS")
        front = short_pull(at_rows(1000, him, (SHIV, 485.0, -2124.66, 0.0, 0), (ARKOS, 476.0, -2124.66, 0.0, 0),
                                   (SHAMBLING, 470.0, -2124.66, 0.0, BASTION)))
        self.assertTrue(guide_line(front, "348 front").startswith("    348 front     100% of 2 "))

    def test_channels_count_in_phase_one_only(self):
        records = short_pull({"t": 1, "e": "spell", "sp": 42940, "n": "Blizzard"}, cast(5000, ARCANE, 42940),
                             note(60000, BULWARK, "lk.phase", "winter1"), cast(61000, ARCANE, 42940))
        self.assertEqual(guide_line(records, "349 channels"),
                         "    349 channels  1 channelled area cast(s) in phase one (Blizzard 1)  [0]  FAIL")

    def test_a_member_in_a_held_shamblings_front(self):
        records = short_pull(at_rows(1000, (SHAMBLING, 470.0, -2120.0, 0.0, BASTION), (ARCANE, 480.0, -2120.0, 0.0, 0),
                                     (BASTION, 460.0, -2120.0, 0.0, 0)))
        self.assertEqual(guide_line(records, "386 front"),
                         "    386 front     a member in a held Shambling's front in 1 of 1 samples (100%); 0 hit(s) past"
                         " the free tank over 0 Shockwave cast(s) at it  [0 hits, 5% of samples or less]  FAIL")

    def test_members_past_45_yd_after_the_first_winter_cast(self):
        out, near = spot(0.0, 50.0), spot(0.0, 30.0)
        records = short_pull(cast(70000, LICH_KING, 74270),
                             at_rows(75000, (BULWARK, out[0], out[1], 0.0, 0), (MEND, near[0], near[1], 0.0, 0)))
        self.assertEqual(guide_line(records, "351 winter"),
                         "    351 winter    1 of 2 living members past 45 yd from C 5.5 s after the first Remorseless"
                         " Winter cast  [90% past 45 yd]  FAIL")


TRAP_B = CREATURE | 984
OUTER, MIDDLE, INNER = ((139, 33), (106, 32)), ((175, 38), (150, 27)), (147, 16)


def place(when: int, line: str, stop: tuple[int, int]) -> dict:
    x, y = spot(*stop)
    return note(when, 0, f"lk.{line}", f"{x:.2f},{y:.2f},840.86")


def ring_pull(*records: dict) -> list[dict]:
    """The opening places, a trap on him at 19.5 s and his and the camp's step for it at 20 s."""
    return short_pull(
        {"t": 1, "e": "unit", "g": TRAP_B, "en": 39137, "n": "Shadow Trap"},
        place(50, "outer", OUTER[0]), place(50, "middle", MIDDLE[0]), place(50, "inner", INNER),
        frame(1000, ((LICH_KING, spot(*OUTER[0]), BULWARK, 100.0),)),
        frame(17000, ((LICH_KING, spot(*OUTER[0]), BULWARK, 95.0), (MEND, spot(*MIDDLE[0]), 0, 100.0),
                      (ARCANE, spot(*MIDDLE[0]), 0, 100.0), (SHAMBLING, spot(*INNER), BASTION, 100.0))),
        frame(19500, ((TRAP, spot(*OUTER[0]), 0, 100.0),)),
        note(20000, 0, "lk.stepfor", str(TRAP)), note(20000, 0, "lk.outerstep", "1"),
        note(20000, 0, "lk.middlestep", "1"),
        place(20000, "outer", OUTER[1]), place(20000, "middle", MIDDLE[1]), *records)


def floor_pull(*records: dict) -> list[dict]:
    return [*opening(3), note(100, BULWARK, "lk.phase", "one"), note(125000, BULWARK, "lk.phase", "two"),
            note(300000, BULWARK, "lk.phase", "winter2"), *records, {"t": 400000, "e": "end", "out": "wipe"}]


def heights(when: int, *rows: tuple[int, float]) -> dict:
    """A snapshot of `(guid, z)` rows 43 yd from C."""
    return {"t": when, "e": "snap", "u": [[guid, *spot(0, 43), z, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 1, 0.0]
                                          for guid, z in rows]}


GONE = cast(301000, LICH_KING, 74275)


class GuideFloor(unittest.TestCase):
    def test_a_death_under_the_floor_fails_and_a_carried_one_is_set_aside(self):
        records = floor_pull(heights(150000, (SHIV, 832.0), (ARCANE, 846.0), (MEND, 840.86)),
                             heights(155000, (ARCANE, 760.0)),
                             blow(151000, SHIV, LICH_KING), blow(151000, MEND, LICH_KING),
                             blow(156000, ARCANE, VALKYR_A))
        self.assertEqual(guide_line(records, "405 deaths"),
                         "    405 deaths    1 died under the floor (two 1: Shiv); 1 more within 10 s of a Val'kyr's"
                         " grip  [0 but the carried]  FAIL")

    def test_carried_deaths_alone_pass(self):
        records = floor_pull(heights(150000, (ARCANE, 846.0)), heights(155000, (ARCANE, 760.0)),
                             blow(156000, ARCANE, VALKYR_A))
        self.assertTrue(guide_line(records, "405 deaths").endswith("PASS"))

    def test_a_member_thrown_up_in_the_winter_was_not_carried(self):
        records = floor_pull(heights(310000, (SHIV, 846.0)), heights(312000, (SHIV, 832.0)),
                             blow(313000, SHIV, LICH_KING))
        self.assertIn("1 died under the floor (winter2 1: Shiv); 0 more", guide_line(records, "405 deaths"))
        self.assertIn("winter2 1 (no walk 1)", guide_line(records, "405 dips"))

    def test_a_valkyr_still_up_as_the_second_winter_starts_carried_its_member(self):
        records = floor_pull(GONE, heights(301000, (SHIV, 846.0)), heights(302000, (SHIV, 832.0)))
        self.assertIn("winter2 1 (carried 1)", guide_line(records, "405 dips"))
        self.assertTrue(guide_line(records, "405 dips").endswith("PASS"))

    def test_dips_count_by_phase_and_by_the_last_walk_or_leap(self):
        records = floor_pull({"t": 1, "e": "spell", "sp": 11578, "n": "Charge"},
                             heights(150000, (SHIV, 840.86), (ARCANE, 846.0), (BASTION, 840.86)),
                             walk(150500, SHIV, "reach melee"), walk(150500, BASTION, "icc lich king stack"),
                             cast(150700, BASTION, 11578, LICH_KING),
                             heights(151000, (SHIV, 838.0), (ARCANE, 830.0), (BASTION, 838.0)),
                             heights(151500, (SHIV, 836.0)), heights(152000, (SHIV, 840.86)),
                             heights(152500, (SHIV, 838.0)), GONE,
                             heights(303000, (MEND, 840.86)), walk(303600, MEND, "icc lich king stand"),
                             heights(304000, (MEND, 836.0)))
        self.assertEqual(guide_line(records, "405 dips"),
                         "    405 dips      5 dip(s) under the floor: two 4 (Charge 1, carried 1, reach melee 2);"
                         " gap 1 (icc lich king stand 1)  [0 but the carried]  FAIL")

    def test_frostmourne_has_its_own_floor(self):
        inside = (495.0, -2520.0)
        records = floor_pull(unit_row(310000, SHIV, *inside, z=1050.99), unit_row(311000, ARCANE, *inside, z=1050.99),
                             walk(311500, SHIV, "reach melee"), unit_row(312000, SHIV, *inside, z=1040.0),
                             blow(313000, SHIV, LICH_KING), blow(313000, ARCANE, LICH_KING))
        self.assertIn("1 dip(s) under the floor: frostmourne 1 (reach melee 1)", guide_line(records, "405 dips"))
        self.assertIn("1 died under the floor (frostmourne 1: Shiv)", guide_line(records, "405 deaths"))

    def test_carried_dips_alone_pass(self):
        records = floor_pull(heights(150000, (ARCANE, 846.0)), heights(151000, (ARCANE, 830.0)))
        self.assertTrue(guide_line(records, "405 dips").endswith("PASS"))

    def test_walks_in_the_gap_fail(self):
        records = floor_pull(GONE, heights(303000, (SHIV, 840.86), (ARCANE, 840.86), (MEND, 840.86), (BASTION, 830.0)),
                             walk(303000, MEND, "icc lich king stand"),
                             walk(303600, SHIV, "icc lich king stand"), walk(304000, ARCANE, "reach spell"),
                             heights(305000, (SHIV, 836.0), (ARCANE, 840.86), (MEND, 840.86)))
        self.assertEqual(guide_line(records, "405 gap"),
                         "    405 gap       2 of 3 members got a walk while the floor was gone (icc lich king stand 1,"
                         " reach spell 1), 1 of them sank; 0 sank without one  [0 walks, 0 sunk]  FAIL")

    def test_a_walk_just_past_the_gap_counts_only_for_a_member_that_sank(self):
        records = floor_pull(GONE, heights(303000, (SHIV, 840.86), (ARCANE, 840.86)),
                             walk(305100, SHIV, "icc lich king stand"), walk(305100, ARCANE, "icc lich king stand"),
                             heights(305500, (SHIV, 836.0), (ARCANE, 840.86)))
        self.assertIn("1 of 2 members got a walk while the floor was gone (icc lich king stand 1), 1 of them sank",
                      guide_line(records, "405 gap"))

    def test_a_walk_as_the_floor_comes_back_counts_only_for_a_member_that_sank(self):
        end = GONE["t"] + 4000
        records = floor_pull(GONE, heights(303000, (SHIV, 840.86)), walk(end - 40, SHIV, "icc lich king stand"),
                             heights(305500, (SHIV, 840.86)))
        self.assertTrue(guide_line(records, "405 gap").endswith("PASS"))

    def test_a_member_sunk_without_a_walk_in_the_gap_fails(self):
        records = floor_pull(GONE, heights(303000, (SHIV, 840.86)), heights(304000, (SHIV, 836.0)))
        self.assertIn("0 of 1 members got a walk while the floor was gone, 0 of them sank; 1 sank without one",
                      guide_line(records, "405 gap"))
        self.assertTrue(guide_line(records, "405 gap").endswith("FAIL"))

    def test_a_gap_everyone_waits_out_passes(self):
        records = floor_pull(GONE, heights(303000, (SHIV, 840.86)), heights(304000, (SHIV, 840.86)),
                             walk(305100, SHIV, "icc lich king stand"))
        self.assertTrue(guide_line(records, "405 gap").endswith("PASS"))

    def test_ranged_out_of_range_of_their_valkyr_fail_and_melee_do_not_count(self):
        records = floor_pull(note(150000, ARCANE, "lk.valkyr", tag("ledge", VALKYR_A)),
                             note(150000, SHIV, "lk.valkyr", tag("dps", VALKYR_A)),
                             note(152000, ARCANE, "lk.valkyr", "none"),
                             frame(150500, ((ARCANE, spot(0, 20), 0, 100.0), (SHIV, spot(180, 20), 0, 100.0),
                                            (VALKYR_A, spot(0, 40), 0, 100.0))),
                             frame(151000, ((ARCANE, spot(0, 5), 0, 100.0), (VALKYR_A, spot(0, 46), 0, 100.0))),
                             frame(151500, ((ARCANE, spot(0, 20), 0, 100.0), (VALKYR_A, spot(0, 50), 0, 100.0))),
                             frame(153000, ((ARCANE, spot(180, 20), 0, 100.0), (VALKYR_A, spot(0, 50), 0, 100.0))))
        self.assertEqual(guide_line(records, "405 valkyr"),
                         "    405 valkyr    ranged out of range of their Val'kyr 33% of the time, 50% with her past 41 yd"
                         "  [10% or less]  FAIL")

    def test_phase_one_alone_reads_dashes(self):
        records = short_pull(heights(20000, (SHIV, 830.0)))
        self.assertTrue(guide_line(records, "405 deaths").endswith("-"))
        self.assertTrue(guide_line(records, "405 dips").endswith("-"))


def aloft(when: int, *rows: tuple[int, float], health: float = 100.0, victim: int = 0, out: float = 64.0) -> dict:
    """A snapshot of `(guid, z)` rows `out` yd from C, where a Val'kyr drops her carry."""
    return {"t": when, "e": "snap", "u": [[guid, *spot(0, out), z, 0.0, health, 0.0, victim, 0, 0, 0, 0, 1, 0.0]
                                          for guid, z in rows]}


def fallen(when: int, guid: int) -> dict:
    return {"t": when, "e": "death", "g": guid, "killer": LICH_KING, "cause": "script"}


def carry(guid: int, out: float = 64.0) -> list[dict]:
    """A Val'kyr holds the member from 2:20 and lets go just before 2:30."""
    return [note(140000, guid, "lk.drop", "carried"), aloft(140000, (VALKYR_A, 845.9), (guid, 845.9), out=out),
            aloft(149800, (VALKYR_A, 845.9), (guid, 845.9), out=out)]


FALLEN = [*carry(ARCANE), note(150000, ARCANE, "lk.drop", "fall"),
          aloft(150300, (VALKYR_A, 845.9), (ARCANE, 844.5)), aloft(154000, (ARCANE, 705.0)), fallen(156000, ARCANE),
          aloft(156300, (ARCANE, 640.0), health=0.0)]


SWORD = (495.7, -2523.8)


def taken(guid: int, *rows: tuple[int, tuple[float, float], float]) -> list[dict]:
    """Harvest Soul on the member at 1:15, then its `(when, place, health)` snapshots."""
    return [aura(75000, guid, 68980), *(frame(when, ((guid, place, 0, health),)) for when, place, health in rows)]


def sword_pull(*records: dict) -> list[dict]:
    pull = late_pull(*records)
    return [{**pull[0], "diff": 1}, *pull[1:-1], {**pull[-1], "t": 200000}]


class HarvestSoul(unittest.TestCase):
    def rows(self, *records: dict) -> list[tuple]:
        return [(row["end"], row["lost"], row["tank"]) for row in lk.harvest_rows(load(sword_pull(*records)))]

    def test_dead_in_the_drain_and_his_tank_after_it(self):
        self.assertEqual(self.rows(*taken(SHIV, (77000, CENTRE, 40.0)), blow(80000, SHIV, LICH_KING, 68980),
                                   blow(99000, BULWARK, LICH_KING)), [("drain", 80000, True)])
        self.assertEqual(self.rows(*taken(SHIV, (77000, CENTRE, 40.0)), blow(80000, SHIV, LICH_KING, 68980),
                                   blow(101000, BULWARK, LICH_KING)), [("drain", 80000, False)])

    def test_a_soul_lost_in_his_sword_feeds_him(self):
        lost = [*taken(MEND, (84000, SWORD, 100.0), (140000, SWORD, 60.0)), blow(141000, MEND, LICH_KING)]
        rows = lk.harvest_rows(load(sword_pull(*lost, cast(141100, MEND, 74318, LICH_KING))))
        self.assertEqual([(row["end"], row["fed"]) for row in rows], [("inside", True)])
        self.assertEqual([row["fed"] for row in lk.harvest_rows(load(sword_pull(*lost)))], [False])
        with mock.patch.object(lk, "HARVEST_UP", (0, 25)):
            self.assertIn("Harvested Soul on him after heal ", lk.harvest_text([{**rows[0], "up": True}]))

    def test_a_spirit_of_redemption_died_in_the_drain(self):
        self.assertEqual(self.rows(*taken(MEND, (77000, CENTRE, 40.0), (84000, SWORD, 100.0)), aura(80000, MEND, 27827),
                                   blow(95000, MEND, LICH_KING)), [("drain", 80000, False)])

    def test_the_yards_its_healers_walk(self):
        records = sword_pull(*taken(SHIV, (77000, CENTRE, 40.0)), note(75000, MEND, "lk.drainheal", "1"),
                             note(81000, MEND, "lk.drainheal", "0"),
                             *(frame(when, ((MEND, (500.0 + yards, -2120.0), 0, 100.0),))
                               for when, yards in ((75000, 0.0), (77000, 8.0), (79000, 20.0), (82000, 60.0))))
        self.assertEqual([row["walked"] for row in lk.harvest_rows(load(records))], [20.0])
        died = [*records[:-1], blow(78000, SHIV, LICH_KING, 68980), records[-1]]
        self.assertEqual([row["walked"] for row in lk.harvest_rows(load(died))], [8.0])

    def test_the_stops_cast_in_his_sword(self):
        pull = sword_pull(cast(70000, ARCANE, 19577), *taken(ARCANE, (84000, SWORD, 100.0), (100000, SWORD, 60.0)),
                          cast(90000, ARCANE, 1122), cast(95000, ARCANE, 116), cast(96000, SHIV, 33786),
                          frame(102000, ((ARCANE, CENTRE, 0, 90.0),)))
        row, = lk.harvest_rows(load(pull))
        self.assertEqual(dict(row["stops"]), {"Inferno": 1})
        self.assertTrue(lk.harvest_text([row]).endswith("; cast in there Inferno 1"))

    def test_vile_spirits_stunned_by_intimidation(self):
        self.assertEqual(lk.vile_intimidations(load(late_pull(
            cast(80000, SHIV, 24394, VILE), cast(84000, SHIV, 24394, RAGING), cast(85000, SHIV, 19577, VILE)))), 1)

    def test_dead_in_his_sword_or_back(self):
        inside = taken(ARCANE, (84000, SWORD, 100.0), (100000, SWORD, 60.0))
        self.assertEqual(self.rows(*inside, blow(101000, ARCANE, LICH_KING)), [("inside", 101000, False)])
        self.assertEqual(self.rows(*inside, frame(102000, ((ARCANE, CENTRE, 0, 90.0),))), [("back", None, False)])
        self.assertEqual(self.rows(*inside, frame(102000, ((ARCANE, CENTRE, 0, 90.0),)), blow(110000, ARCANE, LICH_KING)),
                         [("back", None, False)])
        self.assertEqual(self.rows(*inside), [(None, None, False)])

    def test_the_line_counts_the_ended_with_the_raid_up(self):
        row = {"t": 0, "g": MEND, "role": "heal", "class": "priest", "up": True, "end": "back", "lost": None, "tank": False,
               "fed": False, "walked": 1.0, "stops": collections.Counter()}
        rows = [row, {**row, "end": "inside", "tank": True, "fed": True}, {**row, "role": "melee", "class": "druid", "walked": 12.0},
                {**row, "end": "drain", "walked": 25.0},
                {**row, "up": False}, {**row, "end": None}]
        self.assertEqual(lk.harvest_text(rows),
                         "Harvest Souls with 18 in 25 of the raid alive: 1 of 4 dead in the drain, 1 of the 2 whose"
                         " healers walked 10 yd or more in its first 5 s; back out of his sword 2 of 3"
                         " (heal priest 1 of 2, melee druid 1 of 1); Harvested Soul on him after heal"
                         " priest 1; a tank dead within 20 s of 1 of 2 lost ones; cast in there -")

    def test_the_victims_class(self):
        pull = sword_pull(*taken(SHIV, (77000, CENTRE, 40.0)), blow(80000, SHIV, LICH_KING, 68980))
        pull[0] = {**pull[0], "roster": [{**member, "c": 11} for member in pull[0]["roster"]]}
        self.assertEqual([harvest["class"] for harvest in lk.harvest_rows(load(pull))], ["druid"])
        pull[0] = {**pull[0], "roster": [{**member, "c": 3, "s": 2} for member in pull[0]["roster"]]}
        self.assertEqual([harvest["class"] for harvest in lk.harvest_rows(load(pull))], ["survival hunter"])

    def test_the_aims_carry_it_on_normal(self):
        told = sword_pull(*taken(SHIV, (77000, CENTRE, 40.0)), blow(80000, SHIV, LICH_KING, 68980))
        self.assertTrue(any(line.startswith("Harvest Souls with 18 in 25 of the raid alive: 1 of 1 dead")
                            for line in lk.aims_text([lk.aims_row(load(told))])))
        told[0] = {**told[0], "diff": 3}
        self.assertFalse(any(line.startswith("Harvest Souls") for line in lk.aims_text([lk.aims_row(load(told))])))


class Outro(unittest.TestCase):
    def test_his_outro_is_a_kill_and_its_deaths_do_not_count(self):
        trace = load(floor_pull(blow(340000, MEND, LICH_KING), note(350000, BULWARK, "lk.phase", "outro"),
                                fallen(353000, SHIV), fallen(353000, BULWARK)))
        self.assertEqual(lk.pull_outcome(trace), ("kill", "wipe"))
        self.assertEqual(lk.death_mechanics(trace), {(SHIV, 353000): None, (BULWARK, 353000): None})
        self.assertIn("outcome kill: his outro was reached, which overrules the end record's wipe; 2 of the deaths are"
                      " the outro's", printed(lk.show_banner, trace))

    def test_a_pull_short_of_it_keeps_its_end_record(self):
        trace = load(floor_pull(blow(340000, MEND, LICH_KING)))
        self.assertEqual((lk.pull_outcome(trace), lk.death_mechanics(trace)), (("wipe", None), {}))


class GuideDrops(unittest.TestCase):
    def test_a_drop_past_the_edge_that_kills_passes(self):
        records = floor_pull(*FALLEN)
        self.assertEqual(guide_line(records, "409 drops"),
                         "    409 drops     1 of 1 dropped past the edge dead, a median 6.0 s later; 0 acted in the air,"
                         " 0 back up after  [every one, 0 acted, 0 back up]  PASS")
        self.assertTrue(guide_line(records, "405 deaths").endswith("PASS"))
        self.assertTrue(guide_line(records, "405 dips").endswith("PASS"))

    def test_one_that_walks_back_fails(self):
        records = floor_pull(*carry(SHIV), note(150000, SHIV, "lk.drop", "fall"), walk(152000, SHIV, "reach melee"))
        self.assertEqual(guide_line(records, "409 drops"),
                         "    409 drops     0 of 1 dropped past the edge dead (alive Shiv); 1 acted in the air,"
                         " 0 back up after  [every one, 0 acted, 0 back up]  FAIL")

    def test_a_cast_in_the_air_fails_and_a_proc_does_not(self):
        self.assertTrue(guide_line(floor_pull(*FALLEN, {**cast(152000, ARCANE, 48020), "tr": 1}), "409 drops")
                        .endswith("PASS"))
        line = guide_line(floor_pull(*FALLEN, cast(152000, ARCANE, 48020)), "409 drops")
        self.assertIn("1 acted in the air", line)
        self.assertTrue(line.endswith("FAIL"))

    def test_a_body_brought_back_fails(self):
        line = guide_line(floor_pull(*FALLEN, heights(170000, (ARCANE, 840.86))), "409 drops")
        self.assertIn("1 back up after (Arcane)", line)
        self.assertTrue(line.endswith("FAIL"))

    def test_terenas_raising_everyone_in_the_outro_passes(self):
        line = guide_line(floor_pull(*FALLEN, note(350000, BULWARK, "lk.phase", "outro"),
                                     heights(380000, (ARCANE, 840.86))), "409 drops")
        self.assertIn("0 back up after", line)
        self.assertTrue(line.endswith("PASS"))

    def test_a_drop_the_note_missed_fails_and_a_real_players_does_not_count(self):
        quiet = [rec for rec in carry(SHIV) if rec["e"] == "snap"] + [aloft(150300, (VALKYR_A, 845.9), (SHIV, 840.0))]
        self.assertIn("0 of 1 dropped past the edge dead (alive Shiv)", guide_line(floor_pull(*quiet), "409 drops"))
        human = [rec for rec in carry(ARKOS) if rec["e"] == "snap"] + [aloft(150300, (VALKYR_A, 845.9), (ARKOS, 840.0))]
        self.assertTrue(guide_line(floor_pull(*human), "409 drops").endswith("-"))

    def test_a_drop_as_the_pull_ends_is_left_out(self):
        records = floor_pull(*carry(ARCANE), note(150000, ARCANE, "lk.drop", "fall"))
        records[-1] = {"t": 153000, "e": "end", "out": "wipe"}
        self.assertTrue(guide_line(records, "409 drops").endswith("-"))

    def test_a_spirit_of_redemption_is_not_back_up(self):
        records = floor_pull(*FALLEN, aura(156100, ARCANE, 27827), heights(158000, (ARCANE, 480.0)))
        self.assertTrue(guide_line(records, "409 drops").endswith("PASS"))

    def test_a_drop_over_floor_has_to_live_on_it(self):
        over = [*carry(MEND, 45.0), note(150000, MEND, "lk.drop", "floor")]
        hit = floor_pull(*over, heights(152000, (MEND, 840.86)), blow(153000, MEND, LICH_KING))
        self.assertEqual(guide_line(hit, "409 floor"),
                         "    409 floor     0 of 1 dropped over floor died under it  [0]  PASS")
        sunk = floor_pull(*over, heights(152000, (MEND, 760.0)), fallen(155000, MEND))
        self.assertEqual(guide_line(sunk, "409 floor"),
                         "    409 floor     1 of 1 dropped over floor died under it (Mend)  [0]  FAIL")

    def test_his_dips_count_only_after_a_dropped_victim(self):
        def dips(victim: int) -> str:
            return guide_line(floor_pull(*FALLEN, unit_row(149000, LICH_KING, *CENTRE, victim=victim),
                                         unit_row(151000, LICH_KING, *CENTRE, z=830.0, victim=BULWARK),
                                         unit_row(152000, LICH_KING, *CENTRE, victim=BULWARK)), "409 his dips")
        self.assertEqual(dips(ARCANE),
                         "    409 his dips  1 dip(s) of his under the floor, down to 830, 1 with a dropped member as his"
                         " victim  [0 on a dropped member]  FAIL")
        self.assertTrue(dips(BULWARK).endswith("PASS"))

    def test_the_drop_is_the_deaths_mechanic_whatever_struck_last(self):
        struck = [rec for rec in FALLEN if rec["e"] != "death"] + [blow(151000, ARCANE, RAGING)]
        for records, when in ((FALLEN, 156000), (struck, 151000)):
            self.assertEqual(lk.death_mechanics(load(floor_pull(*records))),
                             {(ARCANE, when): "dropped past the edge by a Val'kyr"})
        self.assertEqual(lk.death_mechanics(load(floor_pull(*FALLEN[:-3], fallen(170000, ARCANE)))), {})

    def test_infest_and_shriek_leave_it_out(self):
        hits = [cast(147000, LICH_KING, 73781), aura(149000, ARCANE, 73781), aura(156000, ARCANE, 73781, removed=1),
                frame(148000, ((RAGING, spot(4, 22), BASTION, 80.0),)), *shriek(149500, (BASTION, ARCANE))]
        fell = [rec if rec["e"] != "death" else blow(150500, ARCANE, RAGING) for rec in FALLEN]
        for records, died in ((fell, 0), ([rec for rec in fell if rec.get("txt") != "fall"], 1)):
            trace = load(sorted(floor_pull(*records, *hits), key=lambda rec: rec.get("t", 0)))
            self.assertEqual([row["died"] for row in lk.shriek_rows(trace)], [died])
            self.assertEqual(sum(lk.spirit_death_causes(trace).values()), died)
        for records, died in ((FALLEN, 0), ([rec for rec in FALLEN if rec.get("txt") != "fall"], 1)):
            trace = load(sorted(floor_pull(*records, *hits), key=lambda rec: rec.get("t", 0)))
            self.assertEqual([row["died"] for row in lk.infest_rows(trace)], [died])

    def test_one_back_by_its_own_spell_is_neither_a_miss_nor_the_drops_death(self):
        back = [*carry(ARCANE), note(150000, ARCANE, "lk.drop", "fall"), note(150000, ARCANE, "lk.back", "cast blink"),
                cast(150700, ARCANE, 1953), note(150900, ARCANE, "lk.back", "blink")]
        records = floor_pull(*back, fallen(158000, ARCANE))
        self.assertTrue(guide_line(records, "409 drops").endswith("-"))
        self.assertEqual(lk.death_mechanics(load(records)), {})
        self.assertIn("  no floor  back by blink, dead 8.0 s later\n",
                      printed(lk.show_valkyrs, load(records)))
        short = floor_pull(*back[:-1], note(150900, ARCANE, "lk.back", "failed short"), fallen(156000, ARCANE))
        self.assertEqual(len(lk.death_mechanics(load(short))), 1)
        self.assertIn("dead 6.0 s later, failed short\n", printed(lk.show_valkyrs, load(short)))

    def test_the_valkyr_section_lists_each_one_let_go(self):
        out = printed(lk.show_valkyrs, load(floor_pull(*FALLEN, *carry(MEND, 45.0)[1:],
                                                       aloft(150200, (VALKYR_A, 845.9), (MEND, 844.0), out=43.0))))
        self.assertIn("  lk.drop, each living member a Val'kyr let go: yards from C, whether it had floor under it,"
                      " its death\n", out)
        self.assertIn("     2:30.000  Arcane  64 yd  no floor  dead 6.0 s later\n", out)
        self.assertIn("     2:30.200  Mend  43 yd  not judged  alive\n", out)


def walking(when: int, back: bool = False, healer: int = 0) -> dict:
    """The holder on the move 5 yd east of him, facing him unless `back`, and Mend moving or not."""
    him, seat = spot(*OUTER[1]), spot(*MIDDLE[1])
    facing = 0.0 if back else math.pi
    return {"t": when, "e": "snap", "u": [
        [LICH_KING, *him, 840.86, 0.0, 95.0, 0.0, BULWARK, 0, 0, 0, 0, 1, 0.0],
        [BULWARK, him[0] + 5.0, him[1], 840.86, facing, 100.0, 0.0, LICH_KING, 1, 0, 0, 0, 1, 0.0],
        [MEND, *seat, 840.86, 0.0, 100.0, 100.0, 0, healer, 0, 0, 0, 1, 0.0]]}


class Round(unittest.TestCase):
    def test_a_step_for_a_trap_passes(self):
        self.assertEqual(guide_line(ring_pull(), "386 steps"),
                         "    386 steps     2 of 2 groups with a trap at their place stepped within 3 s; steps: him 1,"
                         " ranged and healers 1, held Shamblings 0; 0 for no trap  [every one, 0 for no trap]  PASS")

    def test_a_step_with_no_trap_named_fails(self):
        records = ring_pull(note(40000, 0, "lk.stepfor", "0"), note(40000, 0, "lk.innerstep", "1"))
        line = guide_line(records, "386 steps")
        self.assertIn("held Shamblings 1; 1 for no trap", line)
        self.assertTrue(line.endswith("FAIL"))
        self.assertIn("    held Shamblings  0:40.000 95% none\n", printed(lk.show_round, load(records)))

    def test_only_the_group_a_trap_fouls_owes_a_step(self):
        landed = frame(35000, ((TRAP_B, spot(150, 20), 0, 100.0),))
        records = ring_pull(landed)
        self.assertIn("2 of 4 groups with a trap at their place stepped", guide_line(records, "386 steps"))
        self.assertTrue(guide_line(records, "386 steps").endswith("FAIL"))
        self.assertIn("no step within 3 s: ranged and healers 0:35.000 7 yd off, held Shamblings 0:35.000 4 yd off\n",
                      printed(lk.show_round, load(records)))
        stepped = ring_pull(landed, note(35200, 0, "lk.stepfor", str(TRAP_B)), note(35200, 0, "lk.middlestep", "2"),
                            note(35200, 0, "lk.innerstep", "1"))
        self.assertTrue(guide_line(stepped, "386 steps").endswith("PASS"))

    def test_a_trap_away_from_every_place_wants_no_step(self):
        records = ring_pull(frame(35000, ((TRAP_B, spot(330, 20), 0, 100.0),)))
        self.assertTrue(guide_line(records, "386 steps").endswith("PASS"))

    def test_groups_against_their_places_with_the_walk_left_out(self):
        records = ring_pull(
            frame(22000, ((LICH_KING, spot(*OUTER[0]), BULWARK, 94.0), (SHAMBLING, spot(*INNER), BASTION, 90.0))),
            frame(30000, ((LICH_KING, spot(*OUTER[1]), BULWARK, 93.0), (MEND, spot(150, 36), 0, 100.0),
                          (ARCANE, spot(150, 36), 0, 100.0), (SHAMBLING, spot(*INNER), BASTION, 80.0))))
        self.assertEqual(guide_line(records, "386 places"),
                         "    386 places    him 100% of 2, ranged and healers 50% of 2, held Shamblings 100% of 3 samples"
                         " within 5 yd of their place, the Shamblings 10  [75% each]  FAIL")
        shown = printed(lk.show_round, load(records))
        self.assertIn("    him  0:20.000 95%\n", shown)
        self.assertIn("    held Shamblings  none\n", shown)
        self.assertIn("    ranged and healers  4.5, 50% of 2\n", shown)

    def test_the_first_winter_wants_the_camp_on_its_side_as_it_lands(self):
        def ended(mend: tuple, arcane: tuple) -> str:
            return guide_line(ring_pull(
                note(60000, BULWARK, "lk.winterdeg", "90"), note(70000, BULWARK, "lk.phase", "winter1"),
                cast(73000, LICH_KING, 68981),
                frame(75400, ((MEND, spot(*mend), 0, 100.0), (ARCANE, spot(*arcane), 0, 100.0))),
                frame(75600, ((MEND, spot(*mend), 0, 100.0), (ARCANE, spot(*arcane), 0, 100.0)))), "386 end")
        self.assertEqual(ended((90, 54), (115, 54)),
                         "    386 end       side 90, 16 off his last place; 2 of 2 ranged and healers on it as"
                         " Remorseless Winter lands  [90% there]  PASS")
        self.assertIn("1 of 2 ranged and healers", ended((90, 40), (115, 54)))
        self.assertTrue(ended((90, 54), (150, 54)).endswith("FAIL"))
        self.assertIn("no lk.winterdeg", guide_line(ring_pull(note(70000, BULWARK, "lk.phase", "winter1")), "386 end"))

    def test_who_sets_off_for_the_first_winter_ahead_of_it(self):
        records = ring_pull(
            note(50000, BULWARK, "lk.winterdeg", "90"), note(56000, BASTION, "lk.stand", "gap way"),
            note(61000, BASTION, "lk.stand", "gap"), note(66000, ARCANE, "lk.stand", "winter guard 3"),
            note(68000, MEND, "lk.stand", "winter group 3"), note(69000, SHIV, "lk.stand", "winter group 1"),
            note(70000, BULWARK, "lk.phase", "winter1"))
        self.assertIn("  the first winter's side 90; set off ahead of it: group 1 1.0 s, group 3 4.0 s,"
                      " the free tank 14.0 s round the raid\n", printed(lk.show_round, load(records)))
        self.assertIn("  ring steps a pull: him 1.0, ranged and healers 1.0, held Shamblings 0.0\n",
                      printed(lk.show_aims, load(records)))
        landed = load(records + [cast(73000, LICH_KING, 68981), *(
            frame(when, ((MEND, spot(90, 54), 0, 100.0), (ARCANE, spot(115, 54), 0, 100.0))) for when in (75400, 75600))])
        self.assertIn("the camp in 1, a median 4.0 s, the free tank in 1, 14.0 s; 2 of 2 ranged and healers on its side as"
                      " it lands; sides 90 deg 1\n", printed(lk.show_aims, landed))
        self.assertIn(("out", 56000, 70000 + lk.MOVE_MS["out"]), lk.raid_moves(load(records)))

    def test_a_group_on_its_way_out_is_not_off_its_place(self):
        gone = ring_pull(note(50000, BULWARK, "lk.winterdeg", "90"), note(50000, ARCANE, "lk.stand", "winter group 1"),
                         frame(55000, ((MEND, spot(90, 54), 0, 100.0), (LICH_KING, spot(*OUTER[1]), BULWARK, 73.0))),
                         note(70000, BULWARK, "lk.phase", "winter1"))
        gaps = lk.ring_gaps(load(gone))
        self.assertEqual([when for when, _ in gaps["middle"]], [17000])
        self.assertEqual([when for when, _ in gaps["outer"]], [17000, 55000])

    def test_the_holder_backing_up_with_the_healers_standing_passes(self):
        records = ring_pull(*(walking(when) for when in (21000, 22000, 23000)))
        self.assertEqual(guide_line(records, "390 holder"),
                         "    390 holder    0 holder death(s) within 4 s of a step; its back to him in 0% of 3 walking"
                         " samples; healers walking in 0% of its steps' samples  [0 deaths, its back 20% or less]  PASS")
        self.assertIn("  his holder's phase one deaths: none\n", printed(lk.show_round, load(records)))

    def test_the_holder_running_with_its_back_to_him_fails(self):
        records = ring_pull(walking(21000), walking(22000, back=True, healer=1), walking(23000))
        line = guide_line(records, "390 holder")
        self.assertIn("its back to him in 33% of 3 walking samples; healers walking in 33% of its steps' samples", line)
        self.assertTrue(line.endswith("FAIL"))

    def test_the_holder_dying_soon_after_a_step_fails(self):
        for when, near in ((23500, 1), (26000, 0)):
            records = ring_pull(walking(21000), blow(when, BULWARK, LICH_KING))
            line = guide_line(records, "390 holder")
            self.assertIn(f"    390 holder    {near} holder death(s) within 4 s of a step", line)
            self.assertTrue(line.endswith("FAIL" if near else "PASS"))
            self.assertIn(f"  his holder's phase one deaths: 0:{when / 1000:06.3f} {when / 1000 - 20:.1f} s after a step\n",
                          printed(lk.show_round, load(records)))

    def test_a_walk_off_a_step_does_not_count_its_healers(self):
        self.assertIn("its back to him in 0% of 1 walking samples  [", guide_line(
            ring_pull(walking(40000, healer=1)), "390 holder"))

    def test_each_shambling_on_the_free_tank_soon_after_it_forms(self):
        def waves(taken: int) -> list[dict]:
            return short_pull(frame(21000, ((SHAMBLING, (500.0, -2120.0), BASTION, 100.0),)),
                              frame(75000, ((SHAMBLING_B, (500.0, -2120.0), 0, 100.0),)),
                              frame(80000, ((SHAMBLING_B, (500.0, -2120.0), ARCANE, 100.0),)),
                              frame(taken, ((SHAMBLING_B, (500.0, -2120.0), BASTION, 100.0),)))
        self.assertEqual(guide_line(waves(82000), "390 taken"),
                         "    390 taken     2 of 2 Shamblings on the free tank within 3 s, a median 1.0 s after forming;"
                         " 0 other member(s) killed by one before that  [every one, 0 killed]  PASS")
        self.assertIn("1 of 2 Shamblings on the free tank within 3 s", guide_line(waves(84000), "390 taken"))
        self.assertTrue(guide_line(waves(84000), "390 taken").endswith("FAIL"))

    def test_a_member_killed_by_a_new_shambling_fails(self):
        def killed(when: int) -> str:
            return guide_line(short_pull(
                frame(20000, ((SHAMBLING, (500.0, -2120.0), ARCANE, 100.0),)),
                {**blow(when, ARCANE, SHAMBLING), "blow": [SHAMBLING, 30000]},
                frame(22000, ((SHAMBLING, (500.0, -2120.0), BASTION, 100.0),))), "390 taken")
        self.assertIn("; 1 other member(s) killed by one before that", killed(21000))
        self.assertTrue(killed(21000).endswith("FAIL"))
        self.assertTrue(killed(23000).endswith("PASS"))


def life_pull() -> list[dict]:
    """A plague Mend hands to the Shambling at 23 s, ticking it three times before it dies at 36 s."""
    beside = spot(147, 16)
    return short_pull(
        frame(16000, ((SHAMBLING, beside, 0, 100.0),)),
        cast(20000, LICH_KING, 73912, MEND),
        note(22500, MEND, "lk.plague", tag("delivered", SHAMBLING)),
        frame(23000, ((SHAMBLING, beside, BASTION, 99.0), (MEND, spot(150, 20), 0, 100.0))),
        cast(23000, MEND, 73785),
        frame(26000, ((SHAMBLING, beside, BASTION, 97.0),)),
        frame(31000, ((SHAMBLING, beside, BASTION, 93.0),)),
        frame(36000, ((SHAMBLING, beside, BASTION, 87.0),)),
        cast(36000, SHAMBLING, 73785))


class Life(unittest.TestCase):
    def test_section(self):
        self.assertEqual(printed(lk.show_life, load(life_pull())), (
            "LIFE\n"
            "  each Shambling until the first winter or the end at 1:30.000\n"
            "    wave 1 from 0:16.000: 1 of 1 dead by the winter after 20 s; plague on it 50% of its life, first tick 10 s"
            " in, 3 ticks of 2.1 stacks; 1% lost to anything else; off it the plague was on before the first 20%,"
            " member 15%\n"
            "  the plague's way\n"
            "    a fresh plague went to: Shambling 1\n"
            "    off a Shambling went to: nobody 1\n"
            "    dispelled a median 0.5 s after the carrier read delivered, 0 of 1 later than 1 s\n"))

    def test_a_jump_goes_to_the_add_that_passes_it_on(self):
        records = life_pull() + [frame(36000, ((GHOUL, spot(147, 14), 0, 100.0), (SHAMBLING_B, spot(147, 18), 0, 100.0))),
                                 cast(41000, SHAMBLING_B, 73785)]
        self.assertEqual([hold["next"] for hold in lk.plague_holds(load(records))], [SHAMBLING, SHAMBLING_B, None])

    def test_two_dead_by_the_winter(self):
        self.assertTrue(guide_line(life_pull(), "386 two dead").endswith("PASS"))
        alive = life_pull() + [frame(89500, ((SHAMBLING, spot(147, 16), BASTION, 40.0),))]
        self.assertIn("40% left, plague on it", guide_line(alive, "386 two dead"))
        self.assertTrue(guide_line(alive, "386 two dead").endswith("FAIL"))

    def test_the_window_reads_every_pull_a_report_lists(self):
        with tempfile.TemporaryDirectory() as folder:
            root = pathlib.Path(folder)
            for index in (1, 2):
                (root / f"631_{index}_the-lich-king_1789800000.ndjson").write_text(
                    "".join(json.dumps(rec) + "\n" for rec in life_pull()), encoding="utf-8")
            report = root / "report.md"
            report.write_text("".join(f"| {index} | icch{index} (A) | run | wipe | 631_{index}_the-lich-king_1789800000.ndjson |\n"
                                      for index in (1, 2, 3)), encoding="utf-8")
            with mock.patch.object(lk, "ProcessPoolExecutor", ThreadPoolExecutor):
                out = printed(lk.show_window, ["--window", str(report), "--traces", str(root)])
        self.assertIn("report: 2 of 3 pulls read\n", out)
        self.assertIn("    386 two dead  0 of 2  A 0/2\n", out)
        self.assertIn("    wave 1: 2 of 2 dead by the winter after 20 s; plague on it 50% of its life", out)
        self.assertIn("    a fresh plague went to: Shambling 2\n", out)
        self.assertIn("  --aims over the pulls\n    trap steps: no walk\n", out)


def trap_walk(when: int, guid: int, goal: tuple[float, float]) -> dict:
    return {**walk(when, guid, "icc lich king shadow trap"), "x": goal[0], "y": goal[1]}


def turned(start: tuple[float, float], goal: tuple[float, float], degrees: float) -> tuple[float, float]:
    """A spot 8 yd from `start`, `degrees` off the way to `goal`."""
    angle = math.atan2(goal[1] - start[1], goal[0] - start[0]) + math.radians(degrees)
    return start[0] + 8 * math.cos(angle), start[1] + 8 * math.sin(angle)


def winter_pull(*records: dict) -> list[dict]:
    """Phase one to 60 s, then a first winter to the pull's end at 90 s."""
    return short_pull(note(60000, BULWARK, "lk.phase", "winter1"), *records)


class Aims(unittest.TestCase):
    def line(self, records: list[dict], head: str) -> str:
        return next(line for line in lk.aims_text([lk.aims_row(load(records))]) if line.startswith(head))

    def test_a_walk_to_the_next_place_is_judged_by_its_first_trap_walk(self):
        start, goal = spot(*MIDDLE[0]), spot(*MIDDLE[1])
        for degrees, away in ((10, 0), (120, 1)):
            told = lk.step_walks(load(ring_pull(trap_walk(20300, ARCANE, turned(start, goal, degrees)))))
            self.assertEqual(dict(told["ranged"]), {"walks": 1, "began": 1, "away": away})
        self.assertEqual(dict(lk.step_walks(load(ring_pull(trap_walk(24000, ARCANE, goal))))["ranged"]), {"walks": 1})

    def test_a_dealer_sent_at_him_and_standing_by_a_shard_without_a_cast_is_frozen(self):
        beside = (lk.ICE_SHARDS[3][0] + 2.0, lk.ICE_SHARDS[3][1])
        stood = [frame(when, ((SHIV, beside, LICH_KING, 100.0),)) for when in range(20000, 32000, 1000)]
        sent = note(15000, SHIV, "lk.target", tag("boss", LICH_KING))
        self.assertEqual(lk.shard_freezes(load(short_pull(sent, *stood))), [(SHIV, 20000, 31000)])
        self.assertEqual(lk.shard_freezes(load(short_pull(sent, *stood, cast(25500, SHIV, 871, LICH_KING)))), [])
        held = note(15000, SHIV, "lk.target", "infeststop")
        self.assertEqual(lk.shard_freezes(load(short_pull(held, *stood))), [])
        off = [frame(when, ((SHIV, (beside[0] + 9, beside[1]), LICH_KING, 100.0),)) for when in range(20000, 32000, 1000)]
        self.assertEqual(lk.shard_freezes(load(short_pull(sent, *off))), [])

    def test_infest_deaths_split_by_how_near_the_winter_it_landed(self):
        def dies(when: int, guid: int) -> list[dict]:
            return [cast(when, LICH_KING, 73781), aura(when + 2000, guid, 73781), blow(when + 8000, guid, LICH_KING)]

        records = winter_pull(*dies(20000, SHIV), *dies(55000, ARCANE), note(56000, 0, "lk.infeststop", "1"),
                              note(59000, 0, "lk.infeststop", "0"))
        self.assertEqual(self.line(records, "phase one Infest"),
                         "phase one Infest: 2 deaths in 2 casts, 1 in the 1 within 6 s of 70%; stopped for it 3.0 s a"
                         " pull, at most 3.0")

    def test_shamblings_up_and_pulled_off_a_tank_by_a_ranged_bot(self):
        beside = spot(147, 16)
        rows = [frame(when, tuple((unit, beside, victim, 100.0) for unit, victim in units) + ((BASTION, beside, 0, 100.0),))
                for when, units in ((20000, ((SHAMBLING, BASTION),)),
                                    (21000, ((SHAMBLING, BASTION), (SHAMBLING_B, BASTION))),
                                    (22000, ((SHAMBLING, ARCANE), (SHAMBLING_B, BASTION), (SHAMBLING_C, BASTION))),
                                    (23000, ((SHAMBLING, BASTION),)))]
        records = winter_pull(*rows, note(21000, 0, "lk.help", str(SHAMBLING)), note(23000, 0, "lk.help", "0"))
        self.assertEqual(self.line(records, "Shamblings"),
                         "Shamblings: two or more up 2 s a pull, three 1; ranged called onto one 2 s, pulled off a tank"
                         " by one 1")

    def test_his_70_after_the_fourth_shambling(self):
        beside = spot(147, 16)
        four = [frame(16000 + 1000 * index, ((CREATURE | 500 + index, beside, BASTION, 100.0),)) for index in range(4)]
        units = [{"t": 1, "e": "unit", "g": CREATURE | 500 + index, "en": 37698, "n": "Shambling Horror"} for index in range(4)]
        self.assertEqual(self.line(winter_pull(*units, *four), "70%"),
                         "70%: median 1:00.000, after the fourth Shambling in 1 of 1")
        self.assertTrue(self.line(winter_pull(*units, *four[:3]), "70%").endswith("in 0 of 1"))

    def test_first_winter_ranged_and_the_leftover(self):
        by_tank = spot(267, 58)
        rows = [frame(when, ((ARCANE, spot(247, 51), 0, 100.0), (SHAMBLING, by_tank, BASTION, health)))
                for when, health in ((60000, 80.0), (76000, 50.0), (77000, 40.0), (78000, 30.0), (89500, 20.0))]
        records = winter_pull(*rows, note(61000, ARCANE, "lk.target", tag("leftover", SHAMBLING)),
                              note(77500, ARCANE, "lk.target", "winter"))
        self.assertEqual(self.line(records, "first winter:"),
                         "first winter: ranged with no target 50% (leftover 50%); 0 of 1 leftover Shambling(s) dead in"
                         " it, the others at 20%")
        self.assertIn("1 of 1 leftover Shambling(s) dead in it, the others at -", self.line(
            winter_pull(*rows[:3]), "first winter:"))

    def test_first_winter_pets_and_ice_burst(self):
        pet = 2 << 32 | 41
        records = winter_pull({"t": 1, "e": "unit", "g": pet, "en": 417, "n": "Haaghun", "own": ARCANE},
                              frame(61000, ((pet, spot(247, 10), LICH_KING, 100.0),)),
                              frame(70000, ((pet, spot(247, 10), LICH_KING, 100.0),)),
                              frame(71000, ((pet, spot(247, 30), SPHERE, 100.0),)),
                              frame(72000, ((pet, spot(265, 57), RAGING, 100.0),)),
                              frame(73000, ((pet, spot(247, 51), 0, 100.0),)), blow(74000, MEND, SPHERE))
        self.assertEqual(self.line(records, "first winter pets"),
                         "first winter pets: 50% of their time in the storm, 25% on him, 25% on a sphere")
        self.assertEqual(self.line(records, "Ice Burst"), "Ice Burst deaths 1")

    def test_section(self):
        out = printed(lk.show_aims, load(short_pull()))
        self.assertIn("  trap steps: no walk\n", out)
        self.assertNotIn("first winter", out)


def struck(when: int, tank: int, size: int = 40000, source: int = LICH_KING) -> dict:
    return {"t": when, "e": "dmg", "s": source, "d": tank, "sp": 0, "a": size, "hp": 90.0}


def heal_cast(when: int, target: int, takes: int = 1000, spell: int = 48782) -> dict:
    return {**cast(when, MEND, spell, target), "ct": takes}


class Ahead(unittest.TestCase):
    def test_a_hit_with_a_heal_under_way(self):
        for heal, healed in ((heal_cast(19500, BULWARK), True), (heal_cast(18900, BULWARK), False),
                             (heal_cast(19500, BASTION), False), (cast(19500, MEND, 48825, BULWARK), False)):
            blows = lk.tank_blows(load(short_pull(heal, struck(20000, BULWARK))))
            self.assertEqual([(row["duty"], row["healed"]) for row in blows], [("holder", healed)])

    def test_a_beacon_on_the_tank_counts_a_heal_on_the_other(self):
        light = {**aura(10000, BULWARK, 53563), "s": MEND}
        records = short_pull(light, heal_cast(19500, BASTION), struck(20000, BULWARK))
        self.assertTrue(lk.tank_blows(load(records))[0]["healed"])
        ended = short_pull(light, {**aura(15000, BULWARK, 53563, 1), "s": MEND}, heal_cast(19500, BASTION),
                           struck(20000, BULWARK))
        self.assertFalse(lk.tank_blows(load(ended))[0]["healed"])

    def test_a_cast_let_go_or_followed_by_another_stops_counting(self):
        gone = note(19800, MEND, "lk.ahead", tag("let go", BULWARK))
        self.assertFalse(lk.tank_blows(load(short_pull(heal_cast(19500, BULWARK), gone,
                                                       struck(20000, BULWARK))))[0]["healed"])
        other = heal_cast(19800, SHIV)
        self.assertFalse(lk.tank_blows(load(short_pull(heal_cast(19500, BULWARK), other,
                                                       struck(20000, BULWARK))))[0]["healed"])

    def test_hits_too_small_too_early_or_on_nobody_with_a_tank_duty_are_left_out(self):
        records = short_pull(struck(20000, BULWARK, 20000), struck(3000, BULWARK), struck(21000, SHIV),
                             note(60000, BULWARK, "lk.phase", "winter1"), struck(61000, BULWARK))
        self.assertEqual(lk.tank_blows(load(records)), [])

    def ahead_pull(self) -> list[dict]:
        def told(when: int, key: str, value: str, guid: int = MEND) -> dict:
            return note(when, guid, key, value)

        return with_class(short_pull(
            told(19500, "lk.ahead", f"cast {BULWARK} by {counter(LICH_KING)} size 41000 left 22"),
            heal_cast(19500, BULWARK), struck(20000, BULWARK), told(20500, "lk.ahead", f"through {BULWARK}"),
            told(22500, "lk.ahead", f"cast {BULWARK} by {counter(LICH_KING)} size 41000 left 30"),
            heal_cast(22500, BULWARK), told(23300, "lk.ahead", f"let go {BULWARK}"), struck(25000, BULWARK),
            struck(26000, BASTION, source=SHAMBLING),
            told(24000, "lk.spike", f"{BULWARK} with 48825 in 900 short 5000"),
            told(24100, "lk.save", f"death 871 by {BULWARK}", BULWARK),
            {"t": 1, "e": "spell", "sp": 48825, "n": "Holy Shock"},
            aura(24200, BULWARK, 871), aura(26000, BULWARK, 33206), aura(30000, BULWARK, 871, 1),
            aura(34000, BULWARK, 33206, 1),
            {"t": 26500, "e": "snap", "u": [[MEND, 480.0, -2110.0, 840.86, 0.0, 100.0, 21.0, 0, 0, 0, 0, 0, 1, 0.0]]},
            blow(27000, BULWARK, LICH_KING), blow(28000, SHIV, SHAMBLING),
            note(60000, BULWARK, "lk.phase", "winter1")), MEND, 2)

    def test_section(self):
        self.assertEqual(printed(lk.show_ahead, load(self.ahead_pull())), (
            "AHEAD\n"
            "  heals ahead: 2 cast, 2.0 a minute; 1 through, 1 let go, 0 broken; the hit would have left a median 30%\n"
            "  a cast heal under way at 50% of his 2 hits of 25k or more on his tank, 0% of 1 on the free tank\n"
            "  spike answers: Holy Shock 1; the tank a median 5k short\n"
            "  saves: death 1; 1 of 2 on top of another\n"
            "  phase one deaths: his tank 1 in 1 of 1 pull(s), the free tank 0 in 0, others 1 (1 in pulls that reached"
            " the winter); 0 Shockwave(s) killing 5 or more within 6 s of one, 0 dead\n"
            "  the winter reached in 1 of 1; paladin mana at phase one's end 21% on average, 21% at the lowest\n"
            + "".join(f"  {line}\n" for line in lk.spent_text([lk.spent_row(load(self.ahead_pull()))])) +
            "  casts ahead by healer: Mend 2\n"
            "    0:27.000  Bulwark, holder: no heal under way; 1 spike answer(s) in 3 s, saves Shield Wall -2.8 s,"
            " spell 33206 -1.0 s; a Shockwave then killed 0\n"))

    def test_the_discipline_priests_shields_and_part(self):
        records = with_class(self.ahead_pull(), MEND, 5)
        for member in records[0]["roster"]:
            if member["g"] == MEND:
                member["s"] = 0
        up = [{"t": when, "e": "snap", "u": [[MEND, 480.0, -2110.0, 840.86, 0.0, 100.0, 21.0, 0, 0, 0, 0, 0, 1, 0.0]]}
              for when in range(28000, 34001, 1000)]
        shields = [cast(when, MEND, 48066, BULWARK) for when in (29000, 30000, 61000)]
        row = lk.spent_row(load(sorted([*records, *up, *shields], key=lambda rec: rec.get("t", -1))))
        self.assertEqual((row["shields"], row["theirs"]), (2, (2, 2)))
        self.assertEqual(row["alive"], 7500)
        self.assertIn("16.0 Power Word: Shield a minute alive", lk.spent_text([row])[-1])

    def test_each_figure_has_its_guide_line(self):
        told = {name: guide_line(self.ahead_pull(), name) for name in
                ("413 holder", "413 free tank", "413 ahead", "413 wake", "413 mana", "413 saves", "413 winter", "413 raid")}
        self.assertEqual({name: line.rsplit("  ", 1)[1] for name, line in told.items()},
                         {"413 holder": "FAIL", "413 free tank": "PASS", "413 ahead": "FAIL", "413 wake": "PASS",
                          "413 mana": "FAIL", "413 saves": "FAIL", "413 winter": "PASS", "413 raid": "PASS"})
        self.assertIn("50% of his 2 hits", told["413 ahead"])

    def test_a_shockwave_right_after_a_tanks_death_fails(self):
        extra = [7810 + index for index in range(5)]
        records = short_pull(blow(20000, BASTION, SHAMBLING), {**cast(22000, SHAMBLING, 73796, BULWARK), "ct": 1250},
                             *({"t": 23300, "e": "dmg", "s": SHAMBLING, "d": guid, "sp": 73796, "a": 60000} for guid in extra),
                             *(blow(23400, guid, SHAMBLING, 73796) for guid in extra))
        records[0]["roster"] += [{"g": guid, "n": f"Extra{guid}", "r": "melee", "c": "rogue", "h": 0} for guid in extra]
        self.assertIn("killed 5  [under 5]  FAIL", guide_line(records, "413 wake"))
        late = [{**rec, "t": rec["t"] + 6000} if rec.get("t", 0) >= 22000 and rec["e"] != "end" else rec for rec in records]
        self.assertTrue(guide_line(late, "413 wake").endswith("PASS"))

    def test_a_pull_without_a_mark_reads_dashes(self):
        line = guide_line(short_pull(), "413 ahead")
        self.assertTrue(line.endswith("-"))
        self.assertTrue(guide_line(short_pull(), "413 winter").endswith("FAIL"))


def two_pull(*records: dict) -> list[dict]:
    """Phase one to 30 s, then phase two to the pull's end at 90 s."""
    return short_pull(note(30000, BULWARK, "lk.phase", "two"), *records)


class PhaseTwo(unittest.TestCase):
    def lines(self, *records: dict) -> list[str]:
        return lk.two_text([lk.two_row(load(two_pull(*records)))])

    def test_a_heal_under_way_at_his_hits_and_his_soul_reaper(self):
        reaper = {**struck(45000, BULWARK), "sp": 73799}
        out = self.lines(heal_cast(39500, BULWARK), struck(40000, BULWARK), struck(42000, BULWARK),
                         heal_cast(44500, BULWARK), reaper, struck(46000, BASTION, source=RAGING),
                         struck(20000, BULWARK))
        self.assertEqual(out[1], "a cast heal under way at 50% of his 2 hits of 25k or more on his tank, 100% of 1 Soul"
                                 " Reapers, 0% of 1 on the free tank")

    def test_each_phase_counts_its_own_heals_ahead_and_saves(self):
        records = two_pull(*(rec for when in (20000, 40000) for rec in (
            note(when, MEND, "lk.ahead", f"cast {BULWARK} by {counter(LICH_KING)} size 41000 left 22"),
            note(when + 500, BULWARK, "lk.save", f"death 871 by {BULWARK}"),
            note(when + 600, MEND, "lk.spike", f"{BULWARK} with 48825 in 900 short 5000"))))
        trace = load(records)
        for told in (lk.ahead_text([lk.ahead_row(trace)]), lk.two_text([lk.two_row(trace)])):
            self.assertTrue(told[0].startswith("heals ahead: 1 cast"))
            self.assertTrue(told[2].endswith("a median 5k short"))
            self.assertTrue(told[3].startswith("saves: death 1;"))
        self.assertIn("  phase two, heals ahead: 1 cast", printed(lk.show_ahead, trace))

    def test_a_tank_death_counts_while_the_raid_is_up_and_names_the_soul_reaper(self):
        died = [aura(50000, BASTION, 73799), blow(58000, BULWARK, LICH_KING)]
        self.assertTrue(self.lines(*died)[4].startswith(
            "tank deaths with the raid up: his 1 in 1 of 1 pull(s), 1 within 10 s of a Soul Reaper, the free one 0 in 0;"))
        self.assertTrue(guide_line(two_pull(*died), "414 tanks").endswith("FAIL"))
        self.assertIn("a tank dead within 10 s of 1 of 1 Soul Reapers", guide_line(two_pull(*died), "reaper deaths"))
        late = [blow(40000 + index, guid, LICH_KING) for index, guid in enumerate((MEND, SHIV, ARCANE))] + died
        self.assertTrue(guide_line(two_pull(*late), "414 tanks").endswith("PASS"))
        self.assertTrue(guide_line(two_pull(*late), "reaper deaths").endswith("PASS"))

    def test_a_leftover_shambling_and_who_it_killed(self):
        beside = spot(0, 20)
        rows = [frame(when, ((SHAMBLING, beside, victim, 40.0),))
                for when, victim in ((31000, SHIV), (36000, BASTION), (37000, BASTION), (38000, SHIV), (39000, BASTION))]
        self.assertEqual(self.lines(*rows, blow(38500, SHIV, SHAMBLING))[5],
                         "leftover Shamblings: 1 in 1 pull(s), on the free tank 75% of the time, 1 killed by one")
        self.assertTrue(guide_line(two_pull(*rows), "414 leftover").endswith("PASS"))
        self.assertTrue(guide_line(two_pull(*rows, blow(38500, SHIV, SHAMBLING)), "414 leftover").endswith("FAIL"))


class PhaseThree(unittest.TestCase):
    def test_his_hits_by_whether_a_healer_stood_and_who_was_caught(self):
        def told(when: int) -> dict:
            return note(when, MEND, "lk.ahead", f"cast {BULWARK} by {counter(LICH_KING)} size 41000 left 22")

        x, y = lk.LK_CENTRE
        still = [frame(when, ((BULWARK, (x, y), 0, 100.0), (MEND, (x + 5, y), 0, 100.0))) for when in (73000, 74000)]
        away = [frame(when, ((BULWARK, (x, y), 0, 100.0), (MEND, (x + when / 1000 - 65, y), 0, 100.0)))
                for when in (77000, 78000)]
        records = late_pull(note(1000, MEND, "lk.healsahead", "1"), told(40000), *still, told(73400),
                            heal_cast(73500, BULWARK), struck(74100, BULWARK), *away, struck(78100, BULWARK),
                            blow(77000, MEND, PUDDLE, lk.DEFILE[0]), blow(79000, BULWARK, LICH_KING))
        row = lk.three_row(load(records))
        self.assertEqual((row["blows"], row["deaths"], row["caught"]), ([(True, True), (False, False)], 1, 1))
        lines = lk.three_text([row])
        self.assertIn("heals ahead: 1 cast", lines[0])
        self.assertTrue(lines[0].endswith("; 1 healer(s) killed by a Defile or a Spirit Burst within 4 s of casting one"))
        self.assertEqual(lines[1], "a cast heal under way at 50% of his 2 hits of 25k or more on his tank, 100% of the 1"
                                   " with a healer ahead standing in reach, 0% of the others; his tank dead with the raid up"
                                   " 1 time(s) in 1 of 1 pull(s), 0 of them after his Berserk")
        self.assertIsNone(lk.three_row(load(two_pull())))

    def test_his_pace_and_what_the_ranged_aim_at_with_the_raid_up(self):
        def at(when: int, health: float, victim: int) -> dict:
            return frame(when, ((LICH_KING, CENTRE, BULWARK, health), (ARCANE, CENTRE, victim, 100.0)))

        trace = load(late_pull(at(69000, 40.0, VILE), at(71000, 39.0, LICH_KING), at(72000, 38.0, VILE),
                               {"t": 73000, "e": "snap", "u": [[LICH_KING], [ARCANE]]}, at(74000, 37.0, LICH_KING),
                               frame(75000, tuple((guid, CENTRE, 0, 0.0) for guid in (BASTION, MEND, SHIV))),
                               at(76000, 30.0, LICH_KING)))
        trace.maxhp[LICH_KING] = 30000000
        row = lk.three_row(trace)
        self.assertEqual((round(row["pace"]["lost"]), row["pace"]["ms"]), (600000, 3000))
        self.assertEqual(row["pace"]["aims"], {"him": 2, "vile": 2})
        self.assertEqual(lk.three_text([row])[-1], "with 18 in 25 of the raid alive he takes 200k damage a second; the"
                                                   " living ranged aim at him 50% of the time, at a Vile Spirit 50%")


def carried(valkyr: int, guid: int, start: int, stop: int) -> list[dict]:
    return [cast(start, guid, 68985, valkyr), aura(start, guid, 68985), aura(stop, guid, 68985, 1)]


def aimed(when: int, *rows: tuple) -> dict:
    """A snapshot of `(guid, target, moving)` members."""
    return {"t": when, "e": "snap", "u": [[guid, *CENTRE, 840.86, 0.0, 100.0, 0.0, target, moving, 0, 0, 0, 1, 0.0]
                                          for guid, target, moving in rows]}


def wave_pull() -> list[dict]:
    """The first Val'kyr lets Mend go at half her health over the floor, the second carries Shiv over the edge."""
    return two_pull(
        frame(40000, ((VALKYR_A, CENTRE, 0, 100.0), (VALKYR_B, CENTRE, 0, 100.0))),
        *carried(VALKYR_A, MEND, 42000, 50000), *carried(VALKYR_B, SHIV, 43000, 62000),
        aimed(45000, (ARCANE, VALKYR_A, 1), (ARKOS, VALKYR_A, 0), (SHIV, VALKYR_B, 0)),
        aimed(46000, (ARCANE, VALKYR_A, 0), (ARKOS, VALKYR_B, 0)),
        aimed(47000, (ARCANE, VALKYR_A, 0), (ARKOS, LICH_KING, 0)),
        frame(49500, ((VALKYR_A, spot(0, 40), 0, 45.0), (VALKYR_B, spot(120, 20), 0, 90.0))),
        frame(61500, ((VALKYR_B, spot(120, 58), 0, 80.0),)), note(62000, SHIV, "lk.drop", "fall"),
        blow(64000, SHIV, VALKYR_B), cast(48000, ARCANE, 12042), cast(70000, ARCANE, 12472))


def returns_pull(*records: dict) -> list[dict]:
    """A warlock left alone and Shiv called in one wave, both dropped past the edge, Shiv dead."""
    return with_class(two_pull(
        frame(40000, ((VALKYR_A, CENTRE, 0, 100.0), (VALKYR_B, CENTRE, 0, 100.0))),
        *carried(VALKYR_A, ARCANE, 42000, 54000), *carried(VALKYR_B, SHIV, 42000, 54000),
        frame(53500, ((VALKYR_A, spot(0, 64), 0, 100.0), (VALKYR_B, spot(120, 64), 0, 80.0))),
        note(54100, ARCANE, "lk.drop", "fall"), note(54100, SHIV, "lk.drop", "fall"), blow(57000, SHIV, VALKYR_B),
        *records), ARCANE, WARLOCK)


class Returns(unittest.TestCase):
    def told(self, *records: dict) -> list[str]:
        return lk.returns_text([lk.returns_row(load(returns_pull(*records)))])

    def test_one_left_alone_is_back_by_its_spell(self):
        told = self.told(note(42200, ARCANE, "lk.alone", "teleport"), note(54100, ARCANE, "lk.back", "cast teleport"),
                         note(54300, ARCANE, "lk.back", "teleport"))
        self.assertEqual(told[:3], [
            "warlocks carried: 1, 1 left alone, 0 called; 0 freed before, 1 dropped past the edge, 1 back on the floor"
            " (100%), 0 dead",
            "deaths by a drop in waves 1 to 6: 1.0 a pull; no pull reaches wave 6",
            "called passengers freed a wave: beside one left alone 0.00 of 1.00 in 1, else -"])

    def test_a_failed_way_back_names_its_reason(self):
        told = self.told(note(42200, ARCANE, "lk.alone", "teleport"), note(50000, ARCANE, "lk.alone", "called cooldown"),
                         note(54100, ARCANE, "lk.back", "failed not ready"), blow(57500, ARCANE, VALKYR_A))
        self.assertEqual(told[0], "warlocks carried: 1, 0 left alone, 1 called (cooldown 1); 0 freed before, 1 dropped past"
                                  " the edge, 0 back on the floor (0%), 1 dead (not ready 1)")
        self.assertIn("else 0.00 of 2.00 in 1", told[2])

    def test_a_pull_before_the_notes(self):
        told = self.told(blow(57500, ARCANE, VALKYR_A))
        self.assertTrue(told[0].endswith("0 back on the floor (0%), 1 dead (no way back tried 1)"))
        self.assertTrue(told[1].startswith("deaths by a drop in waves 1 to 6: 2.0 a pull"))

    def test_a_back_note_of_the_next_carry_is_not_this_ones(self):
        records = returns_pull(note(54100, ARCANE, "lk.back", "failed too late"), note(60000, ARCANE, "lk.back", "none"),
                               note(66000, ARCANE, "lk.back", "teleport"))
        self.assertEqual(lk.way_back(load(records), ARCANE, 54100), "failed too late")

    def test_the_hunters_shots_count_with_nobody_carried(self):
        steady = {"t": 1, "e": "spell", "sp": 49052, "n": "Steady Shot"}
        stand = [frame(when, ((LICH_KING, CENTRE, BULWARK, 50.0),
                              (ARCANE, spot(0, 12 if when < 70000 else 6), LICH_KING if when < 79000 else VALKYR_A, 100.0)))
                 for when in range(60000, 82000, 1000)]
        records = returns_pull(steady, *stand, *(cast(when, ARCANE, 49052) for when in (45000, 65100, 69100, 75100, 80100)))
        told = lk.returns_text([lk.returns_row(load(with_class(records, ARCANE, 3)))])
        self.assertEqual(told[3], "hunters on him with nobody carried: 9.5 Steady Shots a minute (6.7 under 10 yd, 12.0"
                                  " from there on), a median 12.0 yd from him, 47% under 10")

    def test_the_guide_asks_only_for_the_called(self):
        alone = [note(42200, ARCANE, "lk.alone", "teleport")]
        self.assertIn("0 of the first wave's 1 freed, 1 left alone", guide_line(returns_pull(*alone), "416 freed"))
        back = [*alone, note(54300, ARCANE, "lk.back", "teleport")]
        self.assertIn("1 dropped past the edge, 2 carried", guide_line(returns_pull(*back), "416 edge"))


class Carries(unittest.TestCase):
    def test_the_figures(self):
        self.assertEqual(lk.carry_text([lk.carry_row(load(wave_pull()))]), [
            "Val'kyrs, first wave: 1 of 2 freed; by pull 1 in 1; 1 passengers lived",
            "Val'kyrs freed: 1 of 2, 1 within 50 yd of the middle, 1 of 2 in the first wave; no Hammer of Justice within"
            " 9 s on 2 of 2 in the first wave, 2 of 2 in the first three; stood still a median 0.0 s (0.0 on average) in"
            " the first wave, - later",
            "Val'kyrs, every wave: 1.0 a pull dropped past the edge (melee 1), 1 of 2 passengers lived; a median 19.0 s carried,"
            " she at a median 80% as she lets go",
            "damage dealers while one is carried: 83% on a Val'kyr, 80% of them on the same one, 17% on him; walking"
            " melee 0%, ranged 33%; damage cooldowns 1.0 a pull then, 1.0 else in phase two",
            "Val'kyrs freed a wave by living damage dealers: 14 or more -, 10 to 13 -, under 10 -; the unfreed carried a"
            " median 19.0 s"])

    def test_full_waves_split_by_the_dealers_alive(self):
        carries = [{"wave": 1, "dealers": 15, "freed": freed, "t": 0, "stop": 20000} for freed in (True, True, False)]
        late = [{**carry, "wave": 2, "dealers": 8, "freed": False} for carry in carries]
        self.assertEqual(lk.dealers_text([{"carries": carries + late}, {"carries": carries[:2]}]),
                         "Val'kyrs freed a wave by living damage dealers: 14 or more 2.00 in 1, 10 to 13 -, under 10 0.00"
                         " in 1; the unfreed carried a median 20.0 s")

    def test_the_guide_lines(self):
        self.assertTrue(guide_line(wave_pull(), "416 freed").endswith("PASS"))
        self.assertTrue(guide_line(wave_pull(), "416 focus").endswith("PASS"))
        self.assertTrue(guide_line(wave_pull(), "416 edge").endswith("PASS"))
        normal = wave_pull()
        normal[0] = {**normal[0], "diff": 1}
        self.assertTrue(guide_line(normal, "416 freed").endswith("FAIL"))

    def test_a_valkyr_twenty_seconds_later_is_the_next_wave(self):
        later = wave_pull() + [frame(65000, ((VALKYR_C, CENTRE, 0, 100.0),)), *carried(VALKYR_C, ARCANE, 67000, 89000),
                               {"t": 1, "e": "unit", "g": VALKYR_C, "en": 36609, "n": "Val'kyr Shadowguard"}]
        self.assertEqual([row["wave"] for row in lk.carry_rows(load(later))], [1, 1, 2])

    def test_freed_by_her_lowest_health_round_the_let_go(self):
        def row(*late: tuple[int, float], diff: int = 3) -> dict:
            told = two_pull(frame(40000, ((VALKYR_A, CENTRE, 0, 100.0),)), *carried(VALKYR_A, MEND, 42000, 50000),
                            *(frame(when, ((VALKYR_A, spot(0, 55), 0, health),)) for when, health in late))
            told[0] = {**told[0], "diff": diff}
            return lk.carry_rows(load(told))[0]

        self.assertTrue(row((49800, 52.0), (50300, 50.5))["freed"])
        self.assertFalse(row((49800, 52.0), (50300, 50.6))["freed"])
        self.assertFalse(row((49800, 52.0), (51600, 40.0))["freed"])
        self.assertFalse(row((49800, 45.0))["near"])
        self.assertFalse(row((49800, 45.0), diff=1)["freed"])
        self.assertTrue(row((49800, 20.0), (50300, 15.0), diff=1)["freed"])

    def test_a_hammer_and_the_time_she_stood(self):
        def row(*records: dict) -> dict:
            return lk.carry_rows(load(two_pull(frame(40000, ((VALKYR_A, CENTRE, 0, 100.0),)),
                                               *carried(VALKYR_A, MEND, 42000, 52000), *records)))[0]

        still = [frame(when, ((VALKYR_A, spot(0, yards), 0, 90.0),))
                 for when, yards in ((42200, 0), (43200, 0), (43400, 0), (43600, 0), (43800, 0), (45000, 8), (45200, 8),
                                     (46000, 14))]
        held = row(*still, cast(43000, BULWARK, 10308, VALKYR_A))
        self.assertEqual((held["hammer"], held["stood"]), (True, 600))
        self.assertFalse(row(cast(51100, BULWARK, 10308, VALKYR_A))["hammer"])
        self.assertFalse(row(cast(43000, BULWARK, 10308, VALKYR_B))["hammer"])

    def test_ranged_aiming_at_the_new_wave(self):
        def told(target: int) -> list[tuple[int, int]]:
            return lk.early_aims(load(two_pull(frame(40000, ((VALKYR_A, CENTRE, 0, 100.0),)),
                                               aimed(41600, (ARCANE, target, 0), (SHIV, VALKYR_A, 0)))))

        self.assertEqual((told(VALKYR_A), told(VALKYR_B), told(LICH_KING)), ([(1, 1)], [(0, 1)], [(0, 1)]))

    def test_fresh_adds_lost_and_the_deaths_before_the_first_wave(self):
        def told(*records: dict) -> str:
            row = lk.wave_ready_row(load(two_pull(*carried(VALKYR_A, MEND, 42000, 50000), *records)))
            return lk.wave_ready_text([row])[0]

        def on(*victims: tuple[int, int]) -> list[dict]:
            return [frame(when, ((SHAMBLING, CENTRE, victim, 100.0),)) for when, victim in victims]

        lost = on((15000, 0), (20000, BASTION), (24000, SHIV))
        self.assertEqual(told(*lost, blow(25000, SHIV, SHAMBLING), blow(43000, ARCANE, LICH_KING)),
                         "before the first Val'kyr wave: 1 death(s) in 1 of 1 pull(s) that reached it; fresh adds lost by"
                         " their tank within 16 s: 1 of 1 Shamblings, 0 of 0 Raging Spirits")
        for kept in (on((15000, 0), (20000, BASTION), (24000, BULWARK)), on((15000, BASTION), (31500, SHIV))):
            self.assertIn("0 of 1 Shamblings", told(*kept))
        self.assertIn("0 of 0 Shamblings", told(*on((34000, BASTION), (36000, SHIV))))
        self.assertEqual(lk.wave_ready_row(load(short_pull()))["dead"], None)

    def test_no_passenger(self):
        self.assertEqual(lk.carry_text([lk.carry_row(load(two_pull()))]), ["Val'kyrs: nobody carried"])
        self.assertIsNone(lk.carry_row(load(short_pull())))

    def test_the_aims_carry_both(self):
        told = lk.aims_text([lk.aims_row(load(wave_pull())), lk.aims_row(load(short_pull()))])
        self.assertTrue(any(line.startswith("phase two, tank deaths") for line in told))
        self.assertTrue(any(line.startswith("Val'kyrs, first wave: 1 of 2") for line in told))


class Waves(unittest.TestCase):
    LUST = {"t": 1, "e": "spell", "sp": 32182, "n": "Heroism"}

    def row(self, *records: dict) -> dict:
        seen = frame(41000, ((VALKYR_A, CENTRE, 0, 100.0),))
        return lk.wave_row(load(two_pull(seen, *carried(VALKYR_A, MEND, 42000, 50000), *records)))

    def test_a_carrier_shot_at_past_saving(self):
        shots = [frame(when, ((VALKYR_A, spot(0, yards), 0, health),))
                 for when, yards, health in ((42000, 0, 100.0), (46000, 45, 90.0), (47000, 52, 80.0), (48000, 55, 70.0),
                                             (51000, 60, 40.0))]
        records = two_pull(*carried(VALKYR_A, MEND, 42000, 50000), *shots)
        records.insert(1, {"t": 1, "e": "mhp", "g": VALKYR_A, "mhp": 4000000})
        trace = load(records)
        trace.maxhp[VALKYR_A] = 4000000
        self.assertEqual(round(lk.wave_row(trace)["past"]), 400000)

    def test_infests_split_by_a_carry_and_leave_out_a_small_raid(self):
        cover = {"t": 1, "e": "spell", "sp": 31821, "n": "Aura Mastery"}
        records = (cover, cast(41000, LICH_KING, 73781), cast(43000, BULWARK, 31821), cast(60000, LICH_KING, 73781))
        self.assertEqual(self.row(*records)["infests"], [])
        with mock.patch.object(lk, "COVER_ALIVE", 3):
            row = self.row(*records)
        self.assertEqual(row["infests"], [[True, True, 0], [False, False, 0]])
        self.assertIn("in a carry 100% of 1 covered, 0 died; in the calm 0% of 1 covered, 0 died", lk.wave_text([row])[1])

    def test_the_wave_bloodlust_went_off_in(self):
        self.assertEqual(self.row()["lust"], None)
        self.assertEqual(self.row(self.LUST, cast(43000, MEND, 32182))["lust"], ("two", 1))
        self.assertIn("first Bloodlust: none 1, phase two wave 1 1;",
                      lk.wave_text([self.row(self.LUST, cast(43000, MEND, 32182)), self.row()])[2])

    def test_leftover_adds_on_the_free_tank_in_a_carry(self):
        on = frame(43000, ((RAGING, spot(240, 8), BASTION, 60.0),))
        shrieks = [{**cast(when, RAGING, 73800), "ct": 500} for when in (43500, 60000)]
        row = self.row(note(41000, BASTION, "lk.stack", "p2 camp leftover"), on, frame(43500, ((BASTION, spot(240, 8), 0, 100.0),)),
                       *shrieks, dmg(44000, SHIV, 73800, RAGING), dmg(60500, SHIV, 73800, RAGING), blow(44100, SHIV, RAGING),
                       blow(44200, BASTION, RAGING))
        self.assertEqual((row["camp"], row["opens"], row["free"]), (500, [1, 1, 1], 1))
        self.assertEqual(self.row(note(41000, BASTION, "lk.stack", "p2 drag leftover"), on, *shrieks,
                                  dmg(44000, SHIV, 73800, RAGING))["opens"], [0, 0, 0])
        self.assertEqual(self.row(on, blow(60000, BASTION, RAGING))["free"], 0)

    def test_the_two_bloodlusts_of_a_pull(self):
        opened = [cast(3000, SHIV, 32182), note(200, 0, "lk.lustplace", "1"), note(45000, 0, "lk.lustplace", "2")]
        self.assertIn("at the pull 0:03.000; second none, due from 0:45.000", guide_line(two_pull(self.LUST, *opened), "lust"))
        self.assertTrue(guide_line(two_pull(self.LUST, *opened), "lust").endswith("FAIL"))
        self.assertTrue(guide_line(two_pull(self.LUST, *opened[:2]), "lust").endswith("PASS"))
        with mock.patch.object(lk, "PULL_LUST_MS", 20000):
            told = guide_line(two_pull(self.LUST, *opened, cast(50000, SHIV, 32182)), "lust")
        self.assertIn("second 0:50.000, due from 0:45.000", told)
        self.assertTrue(told.endswith("PASS"))

    def test_a_kept_bloodlust_passes_in_a_wave(self):
        kept = note(200, 0, "lk.lustplace", "4")
        told = two_pull(*carried(VALKYR_A, MEND, 42000, 50000), frame(41000, ((VALKYR_A, CENTRE, 0, 100.0),)), kept, self.LUST)
        self.assertIn("kept, not cast in 1 wave(s)", guide_line(told, "lust"))
        self.assertTrue(guide_line(told, "lust").endswith("-"))
        told.insert(-1, cast(43000, SHIV, 32182))
        with mock.patch.object(lk, "PULL_LUST_MS", 20000):
            self.assertIn("kept, wave 1 at 0:43.000; second none, not due", guide_line(told, "lust"))
            self.assertTrue(guide_line(told, "lust").endswith("PASS"))
        self.assertTrue(guide_line([*told, note(1000, 0, "lk.lustplace", "6")], "lust").startswith(
            guide_line(told, "lust").split("kept")[0] + "at the pull none"))


def grabs(*starts: tuple[int, int, tuple[float, float], tuple[float, float], float]) -> list[dict]:
    """Carries of 8 s from 42 s as `(valkyr, member, grabbed at, let go at, her health then)`."""
    held = [rec for valkyr, member, *_ in starts for rec in carried(valkyr, member, 42000, 50000)]
    return [*held, frame(41900, [(valkyr, place, 0, 100.0) for valkyr, _, place, _, _ in starts]),
            frame(41950, [(member, place, 0, 100.0) for _, member, place, _, _ in starts]),
            frame(49900, [(valkyr, place, 0, health) for valkyr, _, _, place, health in starts]),
            {"t": 1, "e": "unit", "g": VALKYR_C, "en": 36609, "n": "Val'kyr Shadowguard"}]


class Still(unittest.TestCase):
    def test_three_grabbed_in_one_place_fly_on_one_line(self):
        camp, south = spot(250, 10), spot(264, 40)
        trace = load(two_pull(*grabs((VALKYR_A, MEND, camp, south, 45.0), (VALKYR_B, SHIV, camp, south, 90.0),
                                     (VALKYR_C, ARCANE, camp, spot(249, 12), 90.0))))
        self.assertEqual(lk.full_waves(trace), [{"lines": 1, "freed": 1, "apart": 0.0}])
        self.assertIn("Val'kyr waves with 3 carried: 100% of 1 on one line, 1.00 freed a wave, the grabbed a median"
                      " 0.0 yd apart", lk.still_text([lk.still_row(trace)]))

    def test_two_drop_spots_are_two_lines(self):
        south = spot(241, 30)
        trace = load(two_pull(*grabs((VALKYR_A, MEND, CENTRE, south, 90.0), (VALKYR_B, SHIV, CENTRE, south, 90.0),
                                     (VALKYR_C, ARCANE, spot(125, 6), spot(125, 30), 90.0))))
        wave = lk.full_waves(trace)[0]
        self.assertEqual((wave["lines"], wave["freed"], round(wave["apart"])), (2, 0, 6))

    def test_a_wave_of_two_is_no_full_one(self):
        self.assertEqual(lk.full_waves(load(wave_pull())), [])

    def test_his_damage_the_infests_and_the_siphoners(self):
        def above(when: int, his: float) -> dict:
            row = frame(when, ((LICH_KING, CENTRE, 0, his),
                               *((CREATURE | 990 + index, CENTRE, 0, 40.0) for index in range(7))))
            for unit in row["u"][1:]:
                unit[3] = 857.0
            return row

        units = [{"t": 1, "e": "unit", "g": CREATURE | 990 + index, "en": 36609, "n": "Val'kyr Shadowguard"}
                 for index in range(7)]
        records = two_pull(*units, *(above(when, his) for when, his
                                     in ((40000, 60.0), (41000, 59.0), (42000, 59.5), (43000, 58.5))),
                           cast(38500, LICH_KING, 73781), aura(41000, MEND, 73781), blow(45000, MEND, LICH_KING, 73781),
                           aura(45000, MEND, 73781, 1), blow(50000, BULWARK, LICH_KING))
        records.insert(1, {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King", "mhp": 60000000})
        row = lk.still_row(load(records))
        self.assertEqual((row["damage"], row["ms"], row["tanks"], row["infests"]), (1200000.0, 60000, 1, [(1, True)]))
        self.assertGreater(row["crowded"], 0)
        told = lk.still_text([row, row])
        self.assertTrue(told[0].startswith("phase two: 20k damage a second on him; 1.00 tank deaths a minute; Infest"
                                           " deaths 1.00 a minute, "))
        self.assertEqual(told[1], "phase two Infest deaths by number: 1: 2 in 2")

    def test_between_waves_his_damage_by_siphoners_and_life_siphon(self):
        def sky(when: int, his: float, low: bool = False) -> dict:
            row = frame(when, ((LICH_KING, CENTRE, 0, his), (ARCANE, CENTRE, VALKYR_A, 100.0),
                               (SHIV, CENTRE, LICH_KING, 100.0),
                               *((CREATURE | 990 + index, CENTRE, 0, 40.0) for index in range(13)),
                               *([(VALKYR_A, CENTRE, 0, 90.0)] if low else [])))
            for unit in row["u"][3:16]:
                unit[3] = 857.0
            return row

        units = [{"t": 1, "e": "unit", "g": guid, "en": 36609, "n": "Val'kyr Shadowguard"}
                 for guid in (VALKYR_A, *(CREATURE | 990 + index for index in range(13)))]
        records = two_pull(*units, *(sky(when, his) for when, his in ((40000, 60.0), (41000, 59.5), (42000, 59.0))),
                           sky(43000, 50.0, low=True), blow(45000, MEND, VALKYR_A, 73784))
        records.insert(1, {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King", "mhp": 60000000})
        row = lk.siphoner_row(load(records))
        self.assertEqual(row, {"bands": {0: [0, 0.0], 7: [0, 0.0], 13: [2000, 600000.0]}, "aims": [3, 0], "kills": 1,
                               "early": 0})
        self.assertEqual(lk.siphoner_text([row]),
                         "phase two between waves, damage a second on him by siphoners up: up to 6 - (0.0 min), 7 to 12 -"
                         " (0.0 min), 13 or more 300k (0.0 min); ranged aim at a siphoner 0%; Life Siphon kills 1, 0 with"
                         " 12 or more alive")

    def test_area_spells_in_the_calm_and_the_last_waves(self):
        siphoner = CREATURE | 990

        def scene(when: int, his: float, *rows: tuple) -> dict:
            row = frame(when, ((LICH_KING, CENTRE, 0, his), (siphoner, CENTRE, 0, 40.0), (siphoner + 1, CENTRE, 0, 40.0),
                               *rows))
            for unit in row["u"][1:3]:
                unit[3] = 852.0
            return row

        both = ((VALKYR_A, CENTRE, 0, 100.0), (VALKYR_B, CENTRE, 0, 100.0))
        records = two_pull(
            {"t": 1, "e": "spell", "sp": 42938, "n": "Blizzard"},
            {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King"},
            *({"t": 1, "e": "unit", "g": siphoner + index, "en": 36609, "n": "Val'kyr Shadowguard"} for index in range(2)),
            scene(35000, 50.0), scene(41500, 43.0, *both), scene(55000, 42.0, (GHOUL, CENTRE, 0, 50.0)),
            *carried(VALKYR_A, MEND, 42000, 50000), *carried(VALKYR_B, SHIV, 42000, 50000), blow(50500, SHIV, VALKYR_B),
            cast(35500, ARCANE, 42938), cast(36000, MEND, 42938), {**cast(36500, ARCANE, 42938), "tr": 1},
            cast(39500, ARCANE, 42938), cast(55500, ARCANE, 42938), note(80000, BULWARK, "lk.phase", "winter2"))
        row = lk.area_row(load(records))
        self.assertEqual((row["ms"], row["won"]), (50000, True))
        self.assertEqual([cast_[1:] for cast_ in row["casts"]], [(True, 2, 0), (False, 2, 0), (True, 2, 1)])
        self.assertEqual(row["waves"], [{"pct": 43.0, "ignored": True, "ms": 38000, "dead": 1}])
        told = lk.area_text([row])
        self.assertEqual(told[0], "phase two's length: a median 50 s, 50 on average, in the 1 of 1 pull(s) the second winter"
                                  " ends it in")
        self.assertIn("coming or carried: 2.0 a pull (warrior 2.0)", told[1])
        self.assertIn("100% with two or more siphoners within 16 yd of him, 1 with a leftover add alive; else 1.0 a pull",
                      told[1])
        self.assertTrue(told[2].endswith("ignored at 41% or less 0; ignored above it 1, a median 38 s to the winter, 1 dead"
                                         " (1.00 each); fought 0"))
        fought = lk.area_row(load([*records, note(42500, 0, "lk.focus", str(VALKYR_A))]))
        self.assertFalse(fought["waves"][0]["ignored"])
        self.assertIsNone(lk.area_row(load(short_pull())))

    def test_a_soul_reaper_that_kills_is_told_from_his_cast(self):
        records = two_pull({"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King"},
                           cast(45000, LICH_KING, 73799, BULWARK), blow(45020, BULWARK, LICH_KING, 73799),
                           cast(76000, LICH_KING, 73799, BASTION), aura(76010, BASTION, 73799))
        trace = load(records)
        self.assertEqual(lk.strike_text(lk.strike_rows(trace)),
                         "Soul Reaper strikes on a tank: phase two 2, 1 killed by it, 1 with the raid up; phase three 0, 0"
                         " killed by it, 0 with the raid up")
        self.assertIn("a tank dead within 10 s of 1 of 2 Soul Reapers", guide_line(records, "reaper deaths"))

    def test_the_aims_carry_it(self):
        told = lk.aims_text([lk.aims_row(load(two_pull())), lk.aims_row(load(short_pull()))])
        self.assertTrue(any(line.startswith("phase two: 0k damage a second on him") for line in told))


class PhaseThreeMoments(unittest.TestCase):
    def test_the_buttons_at_strikes_and_landings(self):
        viles = {VILE + index: lk.VILE_SPIRIT for index in range(4)}
        records = late_pull(
            frame(70500, ((BULWARK, CENTRE, 0, 90.0), (BASTION, CENTRE, 0, 90.0))),
            note(70900, BULWARK, "lk.save", "strike 871 by 7801"), aura(71000, BULWARK, 871),
            cast(72000, LICH_KING, 73799, BULWARK), aura(72010, BULWARK, 73799), aura(74000, BULWARK, 871, 1),
            aura(76000, BASTION, 6940),
            dmg(76500, SHIV, 73808, VILE), dmg(77000, BASTION, 73808, VILE + 1),
            *(dmg(78000, guid, 73808, VILE + 2) for guid in (BASTION, MEND)), blow(78050, MEND, VILE, 73808),
            dmg(85000, BASTION, 73808, VILE + 3), frame(85500, ((BULWARK, CENTRE, 0, 30.0),)),
            cast(86000, LICH_KING, 73799, BULWARK), blow(86020, BULWARK, LICH_KING, 73799))
        trace = load(records)
        trace.entries.update(viles)
        row = lk.moment_row(trace)
        self.assertEqual(row["strikes"], [{"died": False, "health": 90.0, "strong": True},
                                          {"died": True, "health": 30.0, "strong": False}])
        self.assertEqual(row["landings"], [{"t": 76500, "full": True, "strong": True, "only": [False, True, False],
                                            "dead": 1, "free": False}])
        self.assertEqual(row["booked"], {"strike": 1})
        told = lk.moment_text([row])
        self.assertEqual(told[0],
                         "phase three buttons: a strong one on the tank at 1 of 2 Soul Reaper strike(s) and at 1 of 1"
                         " landing(s) that hit the free tank; the strike killed 0 of 1 with one and 1 of 1 without, from"
                         " 50% health up 0 of 1 and 0 of 0; booked strike 1")
        self.assertIn("33% of 3 burst(s) hit tanks only, 1.00 killed each", told[1])

    def test_a_landing_that_misses_the_free_tank_is_not_judged(self):
        records = late_pull(*(dmg(76000 + index * 100, SHIV, 73808, VILE + index) for index in range(3)))
        trace = load(records)
        trace.entries.update({VILE + index: lk.VILE_SPIRIT for index in range(3)})
        landing, = lk.moment_row(trace)["landings"]
        self.assertIsNone(landing["strong"])
        self.assertIn("at 0 of 0 landing(s)", lk.moment_text([{**lk.moment_row(trace)}])[0])

    def test_shrieks_and_spirits_in_the_crossing(self):
        def led(when: int, victim: int) -> dict:
            return frame(when, ((RAGING, CENTRE, victim, 100.0), (victim, CENTRE, 0, 100.0)))

        records = late_pull({"t": 1, "e": "spell", "sp": 73800, "n": "Soul Shriek"}, note(70000, BULWARK, "lk.side", "2"),
                            led(71000, BASTION), cast(71000, LICH_KING, 70498), note(73000, BULWARK, "lk.side", "1"),
                            *shriek(75000, (BASTION, SHIV, ARCANE)), blow(75900, SHIV, RAGING, 73800), led(84500, MEND))
        crossed = lk.moment_row(load(records))["crossed"]
        self.assertEqual(crossed, [{"hit": 2, "died": 1, "led": 1, "lost": 1}])
        stayed = [rec for rec in records if rec.get("k") != "lk.side"]
        self.assertEqual(lk.moment_row(load(stayed))["crossed"], [])

    def test_the_aims_carry_them(self):
        told = lk.aims_text([lk.aims_row(load(late_pull(cast(71000, LICH_KING, 70498))))])
        for head in ("phase three buttons: ", "landings of Vile Spirits, 0", "crossings at a Vile Spirits cast, 0"):
            self.assertTrue(any(line.startswith(head) for line in told), head)


def shockwave_cast(when: int) -> dict:
    return {**cast(when, SHAMBLING, 73794), "ct": 1250}


def fronted(when: int, beside: int, casting: int = 0) -> dict:
    """A snapshot of a Shambling facing the free tank, with one member 5 yd past it."""
    return {"t": when, "e": "snap", "u": [
        [SHAMBLING, 500.0, -2120.0, 840.86, 0.0, 100.0, 0.0, BASTION, 0, 0, casting, 0, 1, 0.0],
        [BASTION, 503.0, -2120.0, 840.86, 0.0, 100.0, 0.0, SHAMBLING, 0, 0, 0, 0, 1, 0.0],
        [beside, 508.0, -2120.0, 840.86, 0.0, 100.0, 0.0, 0, 0, 0, 0, 0, 1, 0.0]]}


def entrance_pull(*records: dict) -> list[dict]:
    """A first winter from 60 s, the Quake's phase two at 90 s, the pull's end at 130 s, a snapshot every second."""
    base = [rec for rec in winter_pull() if rec["e"] != "end"]
    beat = [frame(when, ((BASTION, spot(180, 38), 0, 100.0),)) for when in range(60000, 130000, 1000)]
    return base + [note(90000, BULWARK, "lk.phase", "two"), *beat, *records, {"t": 130000, "e": "end", "out": "wipe"}]


class Entrance(unittest.TestCase):
    HITS = (dmg(84000, SHIV, 73800, RAGING), dmg(84000, BASTION, 73800, RAGING), dmg(95000, MEND, 73800, RAGING),
            dmg(96000, MEND, 73775, SPHERE), dmg(96000, SHIV, 73775, SPHERE))

    def row(self, *records: dict) -> dict:
        return lk.entrance_row(load(entrance_pull(*records)))

    def test_it_counts_what_the_walk_into_phase_two_took(self):
        outside = (dmg(82000, SHIV, 73800, RAGING), dmg(111000, SHIV, 73775, VILE), blow(82500, ARKOS, RAGING))
        self.assertEqual(self.row(*self.HITS, *outside, blow(100000, SHIV, RAGING)),
                         {"deaths": 1, "shrieks": 2, "bursts": 1, "tank": False, "frozen": False})

    def test_a_death_of_the_free_tank_shows(self):
        self.assertTrue(self.row(blow(100000, BASTION, RAGING))["tank"])
        self.assertFalse(self.row(blow(100000, BULWARK, LICH_KING))["tank"])

    def test_a_pull_with_a_gap_in_the_stretch_is_left_out_of_the_sums(self):
        gone = [rec for rec in entrance_pull(*self.HITS) if not (rec["e"] == "snap" and 95000 < rec["t"] < 100000)]
        self.assertTrue(lk.entrance_row(load(gone))["frozen"])
        told = lk.aims_text([lk.aims_row(load(gone)), lk.aims_row(load(entrance_pull(*self.HITS)))])
        self.assertIn("into phase two, 1 pull(s), 1 more with a freeze left out: a pull 0.0 deaths, 2.0 Soul Shriek hits on"
                      " non-tanks, 1.00 Ice Bursts (in 1); the free tank died in 0", told)

    def test_a_pull_without_phase_two_has_none(self):
        self.assertIsNone(lk.entrance_row(load(winter_pull())))


class FirstSwings(unittest.TestCase):
    SEEN = snap(64000, RAGING, 0)

    def rows(self, *records: dict) -> list[dict]:
        return lk.first_swings(load(entrance_pull(self.SEEN, *records)))

    def test_a_first_swing_that_kills_a_raider(self):
        rows = self.rows(dmg(67500, ARCANE, 0, RAGING), dmg(69000, SHIV, 0, RAGING), blow(67600, ARCANE, RAGING))
        self.assertEqual(rows, [{"t": 67500, "raider": True, "died": True, "early": False, "frozen": False}])

    def test_an_early_taunt_holds_or_is_lost(self):
        for victim, lost in ((BASTION, False), (ARCANE, True)):
            row, = self.rows(cast(66300, BASTION, 355, RAGING), dmg(67500, victim, 0, RAGING))
            self.assertEqual((row["early"], row["raider"], row["died"]), (True, lost, False))
        row, = self.rows(cast(67300, BASTION, 355, RAGING), dmg(67500, BASTION, 0, RAGING))
        self.assertFalse(row["early"])

    def test_the_line_sums_them(self):
        told = lk.aims_text([lk.aims_row(load(entrance_pull(
            self.SEEN, cast(66300, BASTION, 355, RAGING), dmg(67500, ARCANE, 0, RAGING))))])
        self.assertIn("Raging Spirits' first swing: at a raider 1 of 1, 0 killed; taunted inside the root 1, 1 of them"
                      " lost", told)


class Unhealed(unittest.TestCase):
    def test_no_healer_in_reach_and_how_far_off_its_place(self):
        place = spot(230, 60)
        records = [note(100, BULWARK, "lk.inner", f"{place[0]:.2f},{place[1]:.2f}")]
        for when in range(20000, 26000, 1000):
            healer = spot(230, 60 - (30 if when < 23000 else 50))
            records.append(frame(when, ((LICH_KING, CENTRE, BULWARK, 100.0), (BASTION, spot(230, 64), 0, 100.0),
                                        (MEND, healer, 0, 100.0))))
        row = lk.unhealed_row(load(short_pull(*records)))
        self.assertEqual((row["alone"], [round(gap) for gap in row["off"]], row["shockwave"]), (2000, [4] * 5, 0))


class LeftoverTank(unittest.TestCase):
    def test_the_way_out_with_nobody_in_reach_and_its_death(self):
        def out(when: int, camp: float) -> dict:
            return frame(when, ((BASTION, spot(90, 40), 0, 100.0), (SHAMBLING, spot(90, 37), BASTION, 80.0),
                                (MEND, spot(90, 40 - camp), 0, 100.0), (ARCANE, spot(90, 37 - camp), 0, 100.0)))
        records = short_pull(note(50, BASTION, "lk.tank", "2"), cast(20000, ARCANE, 19801, SHAMBLING),
                             note(50000, BASTION, "lk.stand", "gap way"), out(50000, 30), out(51000, 38), out(52000, 45),
                             out(53000, 45), out(54000, 30), blow(54500, BASTION, SHAMBLING),
                             note(56000, BULWARK, "lk.phase", "winter1"), cast(57000, LICH_KING, 68981))
        row = lk.leftover_tank_row(load(records))
        self.assertEqual((row["dead"], row["unhealed"], row["uncalmed"]), (True, 2000, 3000))
        self.assertFalse(lk.leftover_tank_row(load([rec for rec in records if rec["e"] != "death"]))["dead"])

    def test_a_first_winter_plague_on_a_tank_beside_its_shambling(self):
        def stay(gap: float, until: int) -> list[int]:
            return lk.leftover_tank_row(load(short_pull(
                note(60000, BULWARK, "lk.phase", "winter1"),
                *(frame(when, ((BASTION, spot(90, 61), 0, 100.0), (SHAMBLING, spot(90, 61 - gap), BASTION, 40.0)))
                  for when in (62000, 63000)),
                aura(62500, BASTION, 73787), aura(until, BASTION, 73787, 1))))["plagues"]
        self.assertEqual(stay(4, 66700), [4200])
        self.assertEqual(stay(4, 62700), [200])
        self.assertEqual(stay(12, 66700), [])

    def test_the_line_sums_them(self):
        rows = [{"dead": True, "unhealed": 2000, "uncalmed": 5000, "plagues": [4200, 200], "opens": [2, 24, 3]},
                {"dead": False, "unhealed": 0, "uncalmed": 0, "plagues": [], "opens": [1, 0, 0]}]
        self.assertEqual(lk.leftover_tank_text(rows),
                         "the free tank dead before phase two in 1 of 2 pull(s); on its way out no healer within 40 yd 1.0 s"
                         " a pull, no hunter within 35 yd of its Shamblings 2.5 s; first winter plagues on a tank beside its"
                         " Shambling 2, 1 for 2 s or more; Soul Shrieks and Shockwaves on a tank in phase two's first 60 s:"
                         " 3 cast(s), 24 hit past it, 3 died")


class MoveShockwaves(unittest.TestCase):
    STUN = ({"t": 1, "e": "spell", "sp": 853, "n": "Hammer of Justice"}, cast(62600, BASTION, 853, SHAMBLING))

    def rows(self, *records: dict) -> list[dict]:
        return lk.move_shockwaves(load(winter_pull(*records)))

    def test_one_into_the_raid_on_the_way_out_and_one_on_the_way_in(self):
        hit = (fronted(62000, SHIV), shockwave_cast(62000), dmg(63250, SHIV, 73794, SHAMBLING),
               {"t": 63400, "e": "death", "g": SHIV, "killer": SHAMBLING})
        way_in = (cast(80000, LICH_KING, lk.QUAKE), fronted(82000, ARCANE), shockwave_cast(82000),
                  dmg(83250, ARCANE, 73794, SHAMBLING))
        self.assertEqual(self.rows(*hit, *way_in), [
            {"t": 62000, "way": "out", "stopped": False, "died": 1, "raid": True, "kept": False, "own": True},
            {"t": 82000, "way": "in", "stopped": False, "died": 0, "raid": True, "kept": False, "own": True}])
        self.assertTrue(guide_line(winter_pull(*hit), "423 stuns").endswith("FAIL"))

    def test_a_stunned_one_counts_as_stopped_with_who_stood_in_front(self):
        kept = note(61000, 0, "lk.stunkeep", str(BASTION))
        rows = self.rows(kept, *self.STUN, shockwave_cast(62000), fronted(62500, SHIV, 73794), fronted(63200, SHIV),
                         fronted(64000, SHIV))
        self.assertEqual(rows, [{"t": 62000, "way": "out", "stopped": True, "died": 0, "raid": True, "kept": True, "own": True}])
        self.assertEqual(lk.move_text(rows),
                         "Shockwaves into the raid on a move: 1 (out 1, in 0, step 0), stopped 1, a stun kept at 1,"
                         " 0 dead; 0 more on a move caught nobody, stopped 0; the free tank's own on the way out 0"
                         " into the raid, 0 dead")

    def test_a_stunned_one_with_nobody_in_front_was_not_into_the_raid(self):
        rows = self.rows(*self.STUN, shockwave_cast(62000), snap(62500, SHAMBLING, BASTION),
                         snap(64000, SHAMBLING, BASTION))
        self.assertEqual([(row["stopped"], row["raid"]) for row in rows], [(True, False)])

    def test_only_casts_on_a_move_count(self):
        self.assertEqual(self.rows(shockwave_cast(30000), shockwave_cast(75000)), [])
        stepped = ring_pull(shockwave_cast(26000), shockwave_cast(29000))
        self.assertEqual([(row["t"], row["way"]) for row in lk.move_shockwaves(load(stepped))], [(26000, "step")])


class Fury(unittest.TestCase):
    FURY = 47847

    def row(self, *records: dict) -> dict:
        return lk.fury_row(load(winter_pull(note(50000, BASTION, "lk.stand", "gap way"), cast(57000, LICH_KING, 68981),
                                            *records)))

    def test_one_cast_unasked_leaves_none_for_the_way_out(self):
        self.assertEqual(self.row(cast(35000, ARCANE, self.FURY)), {"duty": 0, "spare": 1, "ready": False})

    def test_a_called_one_long_before_is_ready_again(self):
        rows = self.row(note(24000, ARCANE, "lk.stun", tag("enrage", SHAMBLING)), cast(24050, ARCANE, self.FURY),
                        note(24300, ARCANE, "lk.stun", "none"))
        self.assertEqual(rows, {"duty": 1, "spare": 0, "ready": True})
        self.assertEqual(lk.fury_text([rows, {"duty": 0, "spare": 3, "ready": None}]),
                         "Shadowfury in phase one: 1 called, 3 not; ready as the free tank leaves for the first winter in"
                         " 1 of 1 pull(s)")

    def test_a_dead_caster_has_none(self):
        self.assertFalse(self.row(cast(20000, ARCANE, self.FURY), blow(45000, ARCANE, SHAMBLING))["ready"])


class InfestCovers(unittest.TestCase):
    REJUVENATION, WILD_GROWTH, INFEST = 48441, 53251, 73781

    def row(self, *records: dict) -> dict:
        return lk.prep_row(self.load(*records))

    def load(self, *records: dict):
        names = [{"t": 1, "e": "spell", "sp": spell, "n": name} for spell, name in (
            (self.REJUVENATION, "Rejuvenation"), (self.WILD_GROWTH, "Wild Growth"))]
        return load(two_pull(
            *names, mana(11000, MEND, 80.0), cast(18000, MEND, self.REJUVENATION, ARCANE),
            aura(18000, ARCANE, self.REJUVENATION), mana(19000, MEND, 70.0),
            {**dmg(20000, SHIV, self.INFEST), "ab": 5000}, dmg(20010, ARCANE, self.INFEST), dmg(20020, ARKOS, self.INFEST),
            dmg(20030, BULWARK, self.INFEST), cast(21000, MEND, self.WILD_GROWTH),
            aura(22010, ARCANE, self.INFEST, removed=1), aura(23000, ARKOS, self.INFEST, removed=1),
            blow(23000, ARKOS, LICH_KING, self.INFEST), blow(25000, BASTION, LICH_KING), *records))

    def test_each_member_is_told_by_its_cover_and_tanks_are_left_out(self):
        infest, = self.row()["infests"]
        self.assertEqual(infest["hits"], [["shield", False, None], ["heal", False, 2000], ["neither", True, None]])
        self.assertEqual((infest["casts"], infest["after"], infest["mana"]),
                         ({"Rejuvenation": 1}, {"Wild Growth": True}, [("warrior", 80.0, 70.0)]))

    def test_a_heal_over_time_run_out_covers_nobody(self):
        infest, = self.row(aura(19500, ARCANE, self.REJUVENATION, removed=1))["infests"]
        self.assertEqual([hit[0] for hit in infest["hits"]], ["shield", "neither", "neither"])

    def test_a_long_infest_is_one_hit_until_the_next_lands(self):
        casts = [{**cast(when, LICH_KING, self.INFEST), "ct": 2000} for when in (18000, 40000)]
        ticks = [dmg(when, SHIV, self.INFEST) for when in range(21000, 42500, 1000)]
        self.assertEqual([len(infest["hits"]) for infest in self.row(*casts, *ticks)["infests"]], [3, 1])
        self.assertEqual([len(infest["hits"]) for infest in self.row(*ticks)["infests"]], [3, 1, 1])

    def test_raiders_healed_up_before_it(self):
        low = frame(19500, ((SHIV, spot(0, 5), 0, 40.0), (ARCANE, spot(0, 5), 0, 90.0), (ARKOS, spot(0, 5), 0, 50.0)))
        trace = self.load(low, note(14000, MEND, "lk.lift", str(ARKOS)), note(16000, MEND, "lk.lift", "0"))
        with mock.patch.object(lk, "COVER_ALIVE", 3):
            seen = lk.lift_row(trace, lk.prep_row(trace)["infests"])
        self.assertEqual(seen, {"weak": [(False, False), (True, True)], "named": 1})
        told = lk.lift_text([seen], [{"infests": [[True, False, 2]]}])
        self.assertIn("1 raider(s) given a healer; 2 still under 60% at the hit", told)
        self.assertIn("1 of them died, 1 had a healer; phase two's Infests killed 2", told)

    def test_a_fall_with_it_on_is_no_death_of_infests(self):
        infest, = self.row(note(20500, ARKOS, "lk.drop", "fall"))["infests"]
        self.assertEqual(infest["hits"][2][:2], ["neither", False])

    def test_the_lines(self):
        with mock.patch.object(lk, "COVER_ALIVE", 5):
            covers, full, casts, power = lk.prep_text([self.row()])
        self.assertEqual(covers, "Infest covers, every Infest, 1 landing(s), members an Infest, no tanks: a shield 1.0,"
                                 " 0 of 1 died (0.00%), up a median -; a heal over time only 1.0, 0 of 1 died (0.00%), up a"
                                 " median 2.0 s; neither 1.0, 1 of 1 died (100.00%), up a median -")
        self.assertIn("5 or more alive, 1 landing(s)", full)
        self.assertIn("before an Infest: Rejuvenation 1.0, Renew 0.0,", casts)
        self.assertIn("within 2 s after it: Wild Growth 100%, Circle of Healing -, Chain Heal -; tank deaths by 6:15.000 1",
                      casts)
        self.assertEqual(power, "healer mana: phase two's end 70% in 1; by class at phase two's end warrior 70%;"
                                " over the 8 s before an Infest warrior 80.0 to 70.0%")
        self.assertEqual(lk.prep_text([]), ["Infest covers: no Infest"])


class Bombs(unittest.TestCase):
    def test_two_blasts_kill_and_the_line_sums_the_trips(self):
        inside = [
            note(60000, SHIV, "lk.phase", "frostmourne"),
            frame(61000, ((SHIV, spot(0, 0), 0, 100.0), (ARCANE, spot(0, 0), 0, 100.0))),
            dmg(70000, SHIV, 73805, BOMB), dmg(71500, SHIV, 73805, BOMB), blow(71600, SHIV, BOMB, 73805),
            dmg(70000, ARCANE, 73805, BOMB), blow(76000, ARCANE, WICKED, 73808),
            note(80000, MEND, "lk.phase", "three")]
        trips = lk.bomb_rows(load(short_pull(*inside)))
        self.assertEqual([{key: trip[key] for key in ("alive", "died", "bombs", "spirits", "pairs")} for trip in trips],
                         [{"alive": 2, "died": 2, "bombs": 1, "spirits": 1, "pairs": 1}])
        trips[0].update(walked=1, stood=3)
        self.assertEqual(lk.bomb_text(trips),
                         "heroic trips into his sword: 1, 2 in, 2 died, 1 to Spirit Bombs (1.0 a trip), 1 to Wicked Spirits;"
                         " two blasts within 2 s on 50% of them; walking 25% of the time")

    def test_normal_has_no_trips(self):
        self.assertEqual(lk.bomb_rows(load(pull(diff=1))), [])


class Trips(unittest.TestCase):
    START, BACK, DEEP = 30000, 78500, 1049.95
    NAMES = ({"t": 1, "e": "spell", "sp": 48477, "n": "Rebirth"}, {"t": 1, "e": "spell", "sp": 64843, "n": "Divine Hymn"})

    def sword(self, when: int, *rows: tuple) -> dict:
        """A snapshot of `(guid, yards from the room's middle, health, z)` rows."""
        return {"t": when, "e": "snap", "u": [[guid, lk.FM_CENTRE[0] + yards, lk.FM_CENTRE[1], z, 0.0, health, 0.0, 0, 0, 0,
                                               0, 0, 1, 0.0] for guid, yards, health, z in rows]}

    def trips(self, *records: dict) -> list[dict]:
        both = ((SHIV, 0, 100.0, self.DEEP), (ARCANE, 5, 80.0, self.DEEP))
        return lk.trip_rows(load(short_pull(
            *self.NAMES, cast(self.START, LICH_KING, 74297),
            frame(self.START - 500, ((SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            self.sword(37000, *both), self.sword(40000, *both), *records)))

    def test_one_dead_at_the_return_and_a_blast_on_both(self):
        trip, = self.trips(dmg(45000, SHIV, 73805, BOMB), dmg(45100, ARCANE, 73805, BOMB),
                           cast(40500, MEND, 64843), self.sword(46000, (SHIV, 0, 0.0, self.DEEP), (ARCANE, 30, 50.0, 1048.0)),
                           cast(78600, SHIV, 74320), self.sword(80000, (ARCANE, 0, 50.0, self.DEEP)))
        self.assertEqual({key: trip[key] for key in ("alive", "health", "lost", "fed", "blasts", "raised", "heals", "sunk", "out")},
                         {"alive": 2, "health": 80.0, "lost": 1, "fed": 1, "blasts": 1, "raised": 0, "heals": [True, False],
                          "sunk": 1, "out": 1})

    def test_somebody_raised_inside_is_not_lost(self):
        trip, = self.trips(self.sword(46000, (SHIV, 0, 0.0, self.DEEP), (ARCANE, 0, 50.0, self.DEEP)),
                           self.sword(50000, (SHIV, 0, 30.0, self.DEEP), (ARCANE, 0, 50.0, self.DEEP)))
        self.assertEqual((trip["lost"], trip["raised"], trip["again"]), (0, 1, 0))

    def test_the_lines_count_full_trips_apart(self):
        trip, = self.trips()
        with mock.patch.object(lk, "TRIP_FULL", 2):
            full, every = lk.trip_text([trip, {**trip, "alive": 1, "lost": 1}])
        self.assertTrue(full.startswith("trips into his sword with 2 or more: 1 of 1 with nobody dead at the return"))
        self.assertTrue(every.startswith("in his sword, 2 trip(s): a Rebirth ready in 0, 0 raised"))

    def test_normal_has_none(self):
        self.assertEqual(lk.trip_rows(load(pull(diff=1))), [])

    def test_what_the_one_pile_took_and_the_leftovers_after_a_clean_return(self):
        spirit = {"t": 1, "e": "unit", "g": RAGING, "en": 36701, "n": "Raging Spirit", "mhp": 4000000}
        records = short_pull(
            spirit, note(5000, BULWARK, "lk.phase", "winter2"), frame(6000, ((RAGING, spot(11, 57), 0, 100.0),)),
            cast(10000, LICH_KING, 72262), frame(16000, ((RAGING, spot(11, 57), 0, 40.0),)),
            note(20000, BULWARK, "lk.phase", "three"), cast(self.START, LICH_KING, 74297),
            frame(self.START - 500, ((SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            self.sword(37000, (SHIV, 0, 100.0, self.DEEP), (ARCANE, 5, 80.0, self.DEEP)),
            frame(self.BACK, ((RAGING, spot(11, 32), 0, 40.0),)), frame(82500, ((RAGING, spot(11, 32), 0, 0.0),)))
        with mock.patch.object(lk, "TRIP_FULL", 2):
            row = lk.pile_row(load(records))
            self.assertEqual(row, {"into": 2400000.0, "left": [([40.0], 4000)]})
            self.assertTrue(lk.pile_text([row]).startswith("second winter's one pile: a median 2.4M into Raging Spirits"))
        self.assertEqual(lk.pile_row(load(records)), {"into": None, "left": []})

    def test_the_second_winters_first_seconds(self):
        him = {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King", "mhp": 1000000}
        row = lk.storm_row(load(short_pull(
            him, frame(8000, ((LICH_KING, CENTRE, 0, 41.0), (SHIV, spot(0, 8), 0, 90.0))),
            frame(12000, ((LICH_KING, CENTRE, 0, 40.0), (SHIV, spot(0, 8), 0, 90.0))),
            note(12000, BULWARK, "lk.phase", "winter2"), dmg(16000, SHIV, 73793, LICH_KING),
            blow(16500, SHIV, LICH_KING, 73793), blow(19000, ARCANE, LICH_KING, 72754))))
        self.assertEqual((row["dead"], row["storm"], row["late"], row["ms"]), (2, 1, 0, 4000))
        with mock.patch.object(lk, "STORM_LATE_TICKS", 1):
            self.assertEqual(lk.storm_row(load(short_pull(
                him, note(12000, BULWARK, "lk.phase", "winter2"), dmg(16000, SHIV, 73793, LICH_KING))))["late"], 1)
        self.assertGreater(row["rate"], 0)
        self.assertTrue(lk.storm_text([row]).startswith("second winter's first 8 s, 1 pull(s): 2 dead, 1 in the storm"))
        self.assertIsNone(lk.storm_row(load(short_pull())))

    def test_the_walks_between_two_trips(self):
        records = short_pull(
            cast(self.START, LICH_KING, 74297), note(self.START - 9000, BULWARK, "lk.phase", "three"),
            note(self.START - 8000, BULWARK, "lk.side", "1"),
            frame(self.START - 500, ((SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            self.sword(37000, (SHIV, 0, 100.0, self.DEEP), (ARCANE, 5, 80.0, self.DEEP)),
            note(self.BACK + 500, BULWARK, "lk.side", "2"),
            {"t": self.BACK + 1000, "e": "snap", "u": [[SHIV, *spot(0, 5), 840.9, 0.0, 90.0, 0.0, 0, 1, 0, 0, 1, 0.0]]},
            frame(self.BACK + 1500, ((SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            blow(self.BACK + 3000, SHIV, VILE, 73808))
        with mock.patch.object(lk, "TRIP_FULL", 2):
            row, = lk.stretch_rows(load(records))
        self.assertEqual({key: row[key] for key in ("first", "sides", "bursts")}, {"first": True, "sides": 1, "bursts": 1})
        self.assertEqual(sum(count for name, count in row["aims"].items() if name.endswith("walk")), 1)
        self.assertIn("1 killed by a Spirit Burst, 1.0 each", lk.stretch_text([row]))
        self.assertEqual(lk.stretch_rows(load(records)), [])

    def crossing(self, *records: dict) -> list:
        where = {"early": spot(270, 5), "over": spot(270, 12)}
        return short_pull(
            cast(self.START, LICH_KING, 74297), note(self.START - 9000, BULWARK, "lk.phase", "three"),
            note(self.START - 8000, BULWARK, "lk.side", "2"), note(self.START - 8000, BULWARK, "lk.tank", "1"),
            frame(self.START - 500, ((MEND, spot(90, 20), 0, 90.0), (BULWARK, spot(90, 30), 0, 90.0))),
            self.sword(37000, (MEND, 0, 100.0, self.DEEP), (BULWARK, 5, 80.0, self.DEEP)),
            note(self.BACK + 500, BULWARK, "lk.side", "1"),
            frame(self.BACK + 1000, ((MEND, spot(90, 20), 0, 90.0), (BULWARK, spot(90, 30), 0, 90.0))),
            frame(self.BACK + 4000, ((MEND, where["early"], 0, 90.0),)),
            frame(self.BACK + 7000, ((MEND, where["over"], 0, 90.0),)), *records)

    def test_the_healers_way_over_at_a_return(self):
        with mock.patch.object(lk, "RETURN_RAID", 2):
            self.assertEqual(lk.return_rows(load(self.crossing())), [(7.0, False)])
            died = blow(self.BACK + 9000, BULWARK, LICH_KING)
            row, = lk.return_rows(load(self.crossing(died)))
            self.assertEqual(row, (7.0, True))
            raged = {"t": self.BACK + 5000, "e": "cast", "s": LICH_KING, "sp": 47008, "tgt": LICH_KING}
            self.assertEqual(lk.return_rows(load(self.crossing(raged))), [])
        self.assertEqual(lk.return_rows(load(self.crossing())), [])
        told = lk.return_text([row, (4.5, False)])
        self.assertIn("a median 7.0 s after it, later than 6 s in 1; his tank dead within 13 s in 1, 1 of them", told)

    def test_the_two_bloodlusts_and_what_he_loses_after_a_return(self):
        him = {"t": 1, "e": "unit", "g": LICH_KING, "en": 36597, "n": "The Lich King", "mhp": 1000000}
        names = [{"t": 1, "e": "spell", "sp": spell, "n": name} for spell, name in ((32182, "Heroism"), (12472, "Icy Veins"))]
        records = short_pull(
            him, *names, cast(3000, SHIV, 32182), cast(3500, ARCANE, 32182), note(20000, BULWARK, "lk.phase", "winter2"),
            frame(20000, ((SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            cast(self.START, LICH_KING, 74297), self.sword(37000, (SHIV, 0, 100.0, self.DEEP), (ARCANE, 5, 80.0, self.DEEP)),
            frame(self.BACK + 200, ((LICH_KING, CENTRE, 0, 30.0), (SHIV, spot(0, 5), 0, 90.0), (ARCANE, spot(0, 5), 0, 70.0))),
            cast(80000, SHIV, 32182), cast(81000, ARCANE, 12472), frame(85000, ((LICH_KING, CENTRE, 0, 27.5),)),
            cast(86000, LICH_KING, 74297))
        with mock.patch.object(lk, "LUST_RAID", 2), mock.patch.object(lk, "PULL_LUST_MS", 20000):
            row = lk.lust_row(load(records))
            self.assertEqual(row, {"casts": [3000, 80000], "windows": [(True, 2.5, 1500, 1)], "second": None, "forty": True})
            when, lost, forty = lk.lust_text([row])
        self.assertIn("at the pull in 1 of 1; a later one in 1, a median 1:20.000, 2 s after the return with 1.0 long", when)
        self.assertIn("first with one 2.5% in 1, first without one - in 0", lost)
        self.assertIn("alive in 1 of 1", forty)

    def test_the_first_wave_without_a_circle(self):
        rides = [{"wave": 1, "cls": "warlock", "call": "called circle"}, {"wave": 1, "cls": "warlock", "call": "teleport"},
                 {"wave": 2, "cls": "warlock", "call": "called circle"}, {"wave": 1, "cls": "mage", "call": "called circle"}]
        self.assertTrue(lk.circle_text([{"rides": rides}]).startswith(
            "warlocks grabbed in wave one: 2, 1 called for want of a circle"))


class Apart(unittest.TestCase):
    INFEST = 73781

    def snaps(self) -> list[dict]:
        def at(when: int, target: int, moving: int, dealt: int, yards: float) -> dict:
            rows = ((ARCANE, spot(180, yards), target, moving, dealt), (MEND, CENTRE, 0, 0, 0), (SHIV, CENTRE, LICH_KING, 1, 900000))
            return {"t": when, "e": "snap", "u": [[guid, *where, 840.86, 0.0, 100.0, 0.0, aim, walks, 0, 0, dealt, 1, 0.0]
                                                  for guid, where, aim, walks, dealt in rows]}
        return [at(40000, LICH_KING, 0, 0, 30), at(40500, VALKYR_A, 1, 10000, 30), at(41000, LICH_KING, 0, 16000, 45),
                at(41500, SPHERE, 0, 20000, 45), at(42000, LICH_KING, 0, 21000, 45)]

    def row(self, *records: dict) -> dict:
        base = two_pull(*self.snaps(), *records)
        for member in base[0]["roster"]:
            member["c"] = "mage" if member["g"] == ARCANE else "shaman"
        with mock.patch.object(lk, "COVER_ALIVE", 3):
            return lk.apart_row(load(sorted(base, key=lambda rec: rec.get("t", -1))))

    def test_what_they_walk_and_deal(self):
        row = self.row(note(40000, ARCANE, "lk.stack", "p2 apart 1"), note(41000, ARCANE, "lk.stack", "p2 circle"))
        self.assertEqual([row[key] for key in ("ms", "alive", "foot", "walk", "seat")], [2000, 2000, 2000, 500, 1000])
        self.assertEqual([row[key] for key in ("him", "valkyr", "else")], [14000, 6000, 1000])
        told = lk.apart_text([row])
        self.assertIn("walk 25% of their time on foot, 0 s a pull together of 2; 50% of it on a place apart", told[1])
        self.assertIn("deals 10.5k a second alive: 7.0k on him, 3.0k on the Val'kyrs, 0.5k on the rest; together 10k", told[2])

    def test_a_carried_one_does_not_walk(self):
        self.assertEqual([self.row(*carried(VALKYR_A, ARCANE, 40400, 41400), frame(40400, ((VALKYR_A, CENTRE, 0, 100.0),)))[key]
                          for key in ("foot", "walk")], [500, 0])

    def test_infest_deaths_and_healers_in_reach_by_group(self):
        dead = [rec for guid in (ARCANE, SHIV) for rec in (
            aura(42000, guid, self.INFEST), {"t": 45000, "e": "death", "g": guid, "killer": LICH_KING})]
        row = self.row(cast(40000, LICH_KING, self.INFEST), *dead)
        self.assertEqual((row["dead"], row["hits"], row["healers"], row["few"]), ([1, 1], [1, 2], [0, 1], [1, 2]))
        self.assertIn("killed 1 hunters, mages and warlocks and 1 others in 1 pull(s)", lk.apart_text([row])[0])

    def test_no_phase_two(self):
        self.assertIsNone(lk.apart_row(load(short_pull())))
        self.assertIn("deals - a second alive", lk.apart_text([])[2])


class WaveHold(unittest.TestCase):
    def pull(self, *records: dict) -> list[dict]:
        held = [{"t": when, "e": "veto", "g": guid, "m": lk.WAVE_HOLD, "a": name} for when, guid, name in (
            (12000, SHIV, "cold blood"), (15000, SHIV, "cold blood"), (12000, ARCANE, "icy veins"),
            (12000, ARKOS, "use trinket"), (33000, ARCANE, "arcane power"))]
        names = [{"t": 1, "e": "spell", "sp": spell, "n": name} for spell, name in (
            (14177, "Cold Blood"), (12042, "Arcane Power"), (12472, "Icy Veins"), (51533, "Feral Spirit"))]
        first = [note(100, BULWARK, "lk.phase", "one"), note(10000, BULWARK, "lk.phase", "winter1")]
        return [*wave_pull(), *names, *first, *held, *records]

    def test_held_ones_and_those_cast_on_the_first_wave(self):
        records = self.pull(cast(44000, SHIV, 14177), note(44500, ARKOS, "lk.burst", "use trinket"),
                            cast(14000, ARCANE, 51533))
        self.assertEqual(lk.cooldown_text([lk.cooldown_row(load(records))]),
                         "first winter cooldowns: 3 held for the first wave (cold blood 1, icy veins 1, use trinket 1),"
                         " 2 of the 3 whose wave came cast on it; 1 of 2-3 minutes cast in it (feral spirit 1)")
        self.assertTrue(guide_line(records, "423 cooldowns").endswith("[75%]  FAIL"))
        self.assertTrue(guide_line(records + [cast(43000, ARCANE, 12472)], "423 cooldowns").endswith("[75%]  PASS"))

    def test_no_wave_judges_nothing(self):
        held = {"t": 65000, "e": "veto", "g": SHIV, "m": lk.WAVE_HOLD, "a": "cold blood"}
        row = lk.cooldown_row(load(winter_pull(held)))
        self.assertEqual((sum(row["held"].values()), row["kept"], row["wave"]), (1, 0, 0))
        self.assertIsNone(lk.cooldown_row(load(short_pull())))

    def test_the_aims_carry_both_lines(self):
        told = lk.aims_text([lk.aims_row(load(self.pull())), lk.aims_row(load(short_pull()))])
        self.assertTrue(any(line.startswith("Shockwaves into the raid on a move: 0") for line in told))
        self.assertTrue(any(line.startswith("first winter cooldowns: 3 held") for line in told))


class EveryView(unittest.TestCase):
    def test_every_section_reads_empty_on_another_raid(self):
        trace = Trace(FULL_V14)
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            lk.show_banner(trace)
            for _, _, section in lk.SECTIONS:
                section(trace)
        self.assertIn("not an Icecrown Citadel trace", out.getvalue())
        self.assertEqual(out.getvalue().count("not a Lich King pull"), len(lk.SECTIONS))

    def test_the_command_line_opens(self):
        with mock.patch.object(sys, "argv", ["the_lich_king.py", "--help"]), \
                contextlib.redirect_stdout(io.StringIO()) as out, self.assertRaises(SystemExit) as left:
            lk.main()
        self.assertEqual(left.exception.code, 0)
        self.assertIn("--aims", out.getvalue())


if __name__ == "__main__":
    unittest.main()
