"""Tests for the fight-model static sheet.

    python -m unittest discover -s tools/botobs/tests

A synthetic boss script, DBC files packed with the core's own format strings and a world-DB cache of
TSV files pin the timers, the health check, the spell chain, the per-difficulty remap, the core
correction flag and the creature rows of `gamedata`.
"""
from __future__ import annotations

import pathlib
import re
import struct
import sys
import tempfile
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BOTOBS))

from gamedata import corescript, dbc, gamedata, sheet, worlddb  # noqa: E402

BLAST, BLAST_25, BLAST_10H = 9100001, 9100011, 9100021
CHILD, LINKED, ADD_SPELL, ADD_AURA, ENRAGE = 9100002, 9100003, 9100004, 9100005, 9100009
FIRE_BOMB = 66320
BOSS, BOSS_25, ADD = 9100100, 9100110, 9100101
CONE_104 = 104

HEADER = """enum Creatures
{
    NPC_TEST_BOSS = 9100100,
    NPC_TEST_ADD  = 9100101,
};
"""

SCRIPT = """#include "test_instance.h"

enum Spells
{
    SPELL_BLAST     = 9100001,
    SPELL_FIRE_BOMB = 66320,
    SPELL_ENRAGE    = 9100009,
};

enum Events
{
    EVENT_BLAST   = 1,
    EVENT_BERSERK = 2,
    EVENT_PLAGUE  = 3,
};

struct boss_test : public BossAI
{
    boss_test(Creature* creature) : BossAI(creature, 0) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BLAST, 30s, 35s);
        events.ScheduleEvent(EVENT_BERSERK, 10min);
        if (IsHeroic())
            events.ScheduleEvent(EVENT_PLAGUE, 20s);
        me->SummonCreature(NPC_TEST_ADD, 0.0f, 0.0f, 0.0f);
    }

    void DamageTaken(Unit*, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        if (me->HealthBelowPctDamaged(35, damage))
            DoCastSelf(SPELL_ENRAGE);
        if (!_frenzied && IsHeroic() && me->HealthBelowPctDamaged(20, damage))
            me->ModifyAuraState(AURA_STATE_UNKNOWN22, true);
    }

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_BLAST:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, SPELL_BLAST);
                    events.ScheduleEvent(EVENT_BLAST, 35s, 40s);
                    break;
                case EVENT_BERSERK:
                    DoCastSelf(SPELL_FIRE_BOMB);
                    break;
                case EVENT_PLAGUE:
                    if (Is25ManRaid())
                    {
                        DoCastSelf(SPELL_BLAST);
                    }
                    else
                    {
                        DoCastSelf(SPELL_ENRAGE);
                    }
                    events.ScheduleEvent(EVENT_PLAGUE, 90s);
                    break;
            }
        }
    }
};

struct npc_test_add : public ScriptedAI
{
    npc_test_add(Creature* creature) : ScriptedAI(creature) { }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(EVENT_BLAST, 5s);
    }
};
"""


def write_dbc(path: pathlib.Path, fmt: str, rows: list[list]) -> None:
    record = struct.Struct("<" + "".join("f" if kind == "f" else "I" if kind == "s" else "i" for kind in fmt))
    strings = bytearray(b"\0")
    body = bytearray()
    for values in rows:
        packed = []
        for kind, value in zip(fmt, values):
            if kind == "s":
                packed.append(len(strings) if value else 0)
                if value:
                    strings += value.encode("utf-8") + b"\0"
            else:
                packed.append(value)
        body += record.pack(*packed)
    header = struct.pack("<4s4i", b"WDBC", len(rows), len(fmt), 4 * len(fmt), len(strings))
    path.write_bytes(header + bytes(body) + bytes(strings))


def blank(fmt: str) -> list:
    return [0.0 if kind == "f" else "" if kind == "s" else 0 for kind in fmt]


def spell(fmt: str, spell_id: int, name: str, **columns) -> list:
    row = blank(fmt)
    row[0] = spell_id
    row[dbc.SPELL_COLUMNS[dbc.SPELL_NAME]] = name
    row[dbc.SPELL_COLUMNS["CastingTimeIndex"]] = 1
    for column, value in columns.items():
        row[dbc.SPELL_COLUMNS[column]] = value
    return row


def damage(fmt: str, spell_id: int, name: str, base: int, die: int, radius: int, target_b: int = 15,
           **columns) -> list:
    return spell(fmt, spell_id, name, Effect_1=2, EffectBasePoints_1=base, EffectDieSides_1=die,
                 EffectRadiusIndex_1=radius, ImplicitTargetA_1=22, ImplicitTargetB_1=target_b, **columns)


def write_table(cache: pathlib.Path, table: str, header: list[str], rows: list[list]) -> None:
    lines = ["\t".join(header)] + ["\t".join("NULL" if value is None else str(value) for value in row) for row in rows]
    (worlddb.db_dir(cache) / f"{table}.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")


CREATURE_COLUMNS = ["entry", "difficulty_entry_1", "difficulty_entry_2", "difficulty_entry_3", "name", "maxlevel",
                    "unit_class", "exp", "HealthModifier", "speed_walk", "speed_run", "BaseAttackTime",
                    "DamageModifier", "rank", "unit_flags", "CreatureImmunitiesId", "ScriptName"]


def build_fixture(root: pathlib.Path) -> None:
    worlddb.db_dir(root).mkdir(parents=True)
    dbcs = worlddb.dbc_dir(root)
    dbcs.mkdir(parents=True)
    fmt = dbc.dbc_format("Spell")
    trigger = {"Effect_2": 64, "EffectTriggerSpell_2": CHILD}
    write_dbc(dbcs / "Spell.dbc", fmt, [
        damage(fmt, BLAST, "Blast", 999, 101, 13, CONE_104, EffectMiscValue_1=175, DurationIndex=1, **trigger),
        damage(fmt, BLAST_25, "Blast", 1999, 1, 14, CONE_104, EffectMiscValue_1=225, DurationIndex=2, **trigger),
        damage(fmt, BLAST_10H, "Blast", 2999, 0, 13, CONE_104, EffectMiscValue_1=175, DurationIndex=1, **trigger),
        spell(fmt, CHILD, "Blast Child", Effect_1=28, EffectMiscValue_1=ADD),
        spell(fmt, LINKED, "Linked From DBC"),
        damage(fmt, ADD_SPELL, "Add Bolt", 499, 0, 0),
        spell(fmt, ADD_AURA, "Add Aura", Effect_1=6, EffectAura_1=4),
        spell(fmt, ENRAGE, "Enrage", DispelType=9),
        damage(fmt, FIRE_BOMB, "Fire Bomb", 99, 0, 14),
    ])
    write_dbc(dbcs / "SpellRadius.dbc", "nfff", [[13, 10.0, 0.0, 10.0], [14, 12.0, 0.0, 12.0]])
    range_fmt = dbc.dbc_format("SpellRange")
    range_row = blank(range_fmt)
    range_row[:5] = [1, 0.0, 0.0, 100.0, 100.0]
    write_dbc(dbcs / "SpellRange.dbc", range_fmt, [range_row])
    write_dbc(dbcs / "SpellCastTimes.dbc", "nixx", [[1, 0, 0, 0]])
    write_dbc(dbcs / "SpellDuration.dbc", "niii", [[1, 10000, 0, 10000], [2, 20000, 0, 20000]])
    write_dbc(dbcs / "SpellDifficulty.dbc", "niiii", [])

    override = [str(value) for value in spell(fmt, LINKED, "Linked Override")]
    write_table(root, "spell_dbc", [f"c{i}" for i in range(len(fmt))], [override])
    write_table(root, "spelldifficulty_dbc", ["ID", "DifficultySpellID_1", "DifficultySpellID_2",
                                              "DifficultySpellID_3", "DifficultySpellID_4"],
                [[900, BLAST, BLAST_25, BLAST_10H, 0]])
    write_table(root, "spell_linked_spell", ["spell_trigger", "spell_effect", "type", "comment"],
                [[CHILD, LINKED, 1, "test"]])
    write_table(root, "spell_proc", ["SpellId", "SpellTypeMask", "ProcFlags", "Chance", "Cooldown"], [])
    write_table(root, "spell_script_names", ["spell_id", "ScriptName"], [[CHILD, "spell_test_child"]])
    write_table(root, "smart_scripts", ["entryorguid", "source_type", "id", "link", "event_type", "event_param1",
                                        "event_param2", "event_param3", "event_param4", "action_type",
                                        "action_param1", "comment"],
                [[ADD, 0, 0, 0, 0, 2000, 3000, 6000, 8000, 11, ADD_SPELL, "Test Add - cast Add Bolt"]])
    write_table(root, "creature_template", CREATURE_COLUMNS, [
        [BOSS, BOSS_25, 0, 0, "Test Boss", 83, 1, 2, 100, 1, 1.15, 2000, 35, 3, 0, 1, "boss_test"],
        [BOSS_25, 0, 0, 0, "Test Boss (1)", 83, 1, 2, 400, 1, 1.15, 2000, 70, 3, 0, 1, ""],
        [ADD, 0, 0, 0, "Test Add", 82, 1, 2, 10, 1, 1.28571, 1500, 5, 1, 0x2000000, 0, "npc_test_add"],
    ])
    write_table(root, "creature_classlevelstats", ["level", "class", "basehp0", "basehp1", "basehp2"],
                [[83, 1, 100, 200, 1000], [82, 1, 100, 200, 1000]])
    write_table(root, "creature_template_movement", ["CreatureId", "Ground", "Swim", "Flight", "Rooted", "Chase",
                                                     "Random"], [[ADD, 1, 0, 0, 0, 0, 0]])
    write_table(root, "creature_immunities", ["ID", "MechanicsMask", "SchoolMask", "Effects", "Auras", "ImmuneAoE",
                                              "ImmuneChain"], [[1, 1 << 12, 0, "", "", 0, 0]])
    write_table(root, "creature_template_spell", ["CreatureID", "Index", "Spell"], [])
    write_table(root, "creature_template_addon", ["entry", "auras"], [[ADD, str(ADD_AURA)]])
    write_table(root, "spell_cone", ["ID", "ConeDegrees"], [[BLAST, 90]])
    write_table(root, "spell_custom_attr", ["spell_id", "attributes"], [[ADD_SPELL, 0x8], [BLAST_10H, 0x4]])
    write_table(root, "conditions", ["SourceTypeOrReferenceId", "SourceGroup", "SourceEntry", "SourceId", "ElseGroup",
                                     "ConditionTypeOrReference", "ConditionTarget", "ConditionValue1", "ConditionValue2",
                                     "ConditionValue3", "NegativeCondition", "ErrorType", "ErrorTextId", "ScriptName",
                                     "Comment"],
                [[13, 1, CHILD, 0, 0, 31, 0, 3, ADD, 0, 0, 0, 0, "", "Blast Child - target Test Add"]])


class LayoutTest(unittest.TestCase):
    def test_spell_layout_matches_the_core_format(self):
        self.assertEqual(sum(count for _, count in dbc.SPELL_LAYOUT), len(dbc.dbc_format("Spell")))
        self.assertEqual(dbc.SPELL_COLUMNS[dbc.SPELL_NAME], 136)

    def test_value_range_follows_die_sides(self):
        self.assertEqual(gamedata._value_range(999, 0), "999")
        self.assertEqual(gamedata._value_range(999, 1), "1000")
        self.assertEqual(gamedata._value_range(999, 101), "1000..1100")
        self.assertEqual(gamedata._value_range(-11, -10), "-21..-10")


class StaticSheetTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory()
        root = pathlib.Path(cls.tmp.name)
        build_fixture(root)
        (root / "test_instance.h").write_text(HEADER, encoding="utf-8")
        (root / "boss_test.cpp").write_text(SCRIPT, encoding="utf-8")
        cls.script = corescript.parse(root / "boss_test.cpp")
        cls.data = gamedata.load(root)
        cls.text = sheet.build(cls.script, cls.data, extra_entries=(BOSS,))

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def block(self, spell_id: int) -> str:
        found = re.search(rf"^### (?:\w+ )?{spell_id} .*?(?=^##|\Z)", self.text, re.M | re.S)
        self.assertIsNotNone(found, f"no block for {spell_id}")
        return found.group(0)

    def test_timers_stay_with_their_class(self):
        found = corescript.timers(self.script)
        boss = {row["event"]: row for row in found["boss_test"]}
        self.assertEqual([time for time, _, _ in boss["EVENT_BLAST"]["first"]], ["30s .. 35s"])
        self.assertEqual([time for time, _, _ in boss["EVENT_BLAST"]["repeat"]], ["35s .. 40s"])
        self.assertEqual([time for time, _, _ in boss["EVENT_BERSERK"]["first"]], ["10min"])
        add = {row["event"]: row for row in found["npc_test_add"]}
        self.assertEqual([time for time, _, _ in add["EVENT_BLAST"]["first"]], ["5s"])
        self.assertEqual(add["EVENT_BLAST"]["repeat"], [])

    def test_names_from_the_included_header(self):
        self.assertEqual(corescript.creature_ids(self.script), {ADD: "NPC_TEST_ADD"})

    def test_timer_table_names_casts_and_targets(self):
        self.assertIn("| BLAST | 30s .. 35s (JustEngagedWith) | 35s .. 40s | BLAST 9100001 (Blast) | Random |",
                      self.text)

    def test_health_check(self):
        self.assertIn("## Health checks", self.text)
        self.assertRegex(self.text, r"- boss_test / DamageTaken: HealthBelowPctDamaged 35 \(L\d+\)")
        self.assertRegex(self.text, r"- boss_test / DamageTaken: HealthBelowPctDamaged 20 "
                                    r"\[if \(!_frenzied && IsHeroic\(\) && me->HealthBelowPctDamaged\(20, damage\)\)\]")

    def test_difficulty_guards(self):
        self.assertIn("| PLAGUE | 20s [if (IsHeroic())] (JustEngagedWith) | 90s | "
                      "BLAST 9100001 (Blast) [if (Is25ManRaid())], "
                      "ENRAGE 9100009 (Enrage) [else of if (Is25ManRaid())] |", self.text)

    def test_dispel_type(self):
        self.assertIn("dispel ENRAGE", self.block(ENRAGE))
        self.assertNotIn("dispel", self.block(ADD_SPELL))

    def test_unit_states(self):
        self.assertIn("## Unit states set in the script", self.text)
        self.assertIn("me->ModifyAuraState(AURA_STATE_UNKNOWN22, true);", self.text)

    def test_difficulty_remap(self):
        block = self.block(BLAST)
        self.assertIn(f"Ids: 10N {BLAST}, 25N {BLAST_25}, 10H {BLAST_10H}, 25H {BLAST_25}", block)
        self.assertIn("value 10N 1000..1100 / 25N 2000 / 10H 2999 / 25H 2000", block)
        self.assertIn("cone 90° (spell_cone) in 10N, cone 104° in 25N/25H, "
                      "strip, the caster's plus the target's combat reach each side in 10H", block)
        self.assertIn("r 10 yd in 10N/10H", block)
        self.assertIn("r 12 yd in 25N/25H", block)
        self.assertIn("misc 10N 175 / 25N 225 / 10H 175 / 25H 225", block)
        self.assertIn("duration 10N 10 s / 25N 20 s / 10H 10 s / 25H 20 s", block)

    def test_chain_follows_trigger_link_summon_and_smartai(self):
        self.assertIn(f"From {BLAST} effect 2 trigger.", self.block(CHILD))
        self.assertIn("summons 9100101", self.block(CHILD))
        self.assertIn("script spell_test_child", self.block(CHILD))
        self.assertIn("conditions implicit target effect mask 1, else group 0: OBJECT_ENTRY_GUID 3 9100101 0 "
                      "(Blast Child - target Test Add)", self.block(CHILD))
        self.assertIn("spell_custom_attr SHARE_DAMAGE", self.block(ADD_SPELL))
        self.assertIn(f"From {CHILD} linked on hit.", self.block(LINKED))
        self.assertIn("SmartAI", self.block(ADD_SPELL))
        self.assertIn("creature_template_addon", self.block(ADD_AURA))

    def test_override_and_correction_flags(self):
        linked = self.block(LINKED)
        self.assertIn("Linked Override", linked)
        self.assertIn("spell_dbc row replaces the DBC", linked)
        self.assertIn("core src/server/game/Spells/SpellInfoCorrections.cpp:", self.block(FIRE_BOMB))

    def test_creature_rows(self):
        self.assertIn("| 9100101 | Test Add | 10N | 10,000 | 2.50 | 9.00 | 1.5 s | 5 | NOT_SELECTABLE |", self.text)
        self.assertIn("| 9100100 | Test Boss | 10N | 100,000 | 2.50 | 8.05 |", self.text)
        self.assertIn("| 9100110 | Test Boss | 25N | 400,000 |", self.text)

    def test_missing_cache_names_the_refresh(self):
        with tempfile.TemporaryDirectory() as empty:
            with self.assertRaises(worlddb.MissingCache) as caught:
                gamedata.load(pathlib.Path(empty))
        self.assertIn("refresh", str(caught.exception))


if __name__ == "__main__":
    unittest.main()
