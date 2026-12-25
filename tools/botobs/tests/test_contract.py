"""The contract check a boss rewrite is held to: the old class form and the row form of one fight must read the same."""
import pathlib
import sys
import unittest

REPO = pathlib.Path(__file__).resolve().parents[3]
sys.path.insert(0, str(REPO / "tools" / "pblint"))

from contract import Reader, compare  # noqa: E402

DEFINITION = """
void DefineBoss(EncounterBuilder& e)
{
%s
}
EncounterDefinition const& BossDefinition()
{
    static EncounterDefinition const definition(BOSS_ID, BossStateGate, "boss", &DefineBoss);
    return definition;
}
"""

OLD = {
    "Classes.h": """
class DodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "boss dodge";
    DodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name, 500) {}
};
class WalkAction : public MovementAction
{
};
class DodgeAction : public WalkAction
{
public:
    static constexpr char const* Name = "boss avoid fire";
};
class BrakeMultiplier : public Multiplier
{
public:
    BrakeMultiplier(PlayerbotAI* botAI) : Multiplier(botAI, "boss brake") {}
};
""",
    "Definition.cpp": DEFINITION % """
    e.Node<DodgeTrigger, DodgeAction>(ACTION_RAID + 5, EncounterRow::Mover);
    e.LiveMultiplier<BrakeMultiplier>(Family::Spell | Family::Melee);
    e.Block("boss chase hold", Role::Dps | Role::Heal, IsHeld, Family::Reach, {DodgeAction::Name, "reach melee"});
    e.BetweenPulls(&InHall, [](EncounterBuilder& s) { s.Multiplier<BrakeMultiplier>(Family::AnyAction); });
""",
}

NEW = DEFINITION % """
    RaidRowBuilder rows(e);
    rows.Node("boss dodge", When(&For<&Fire, NORTH>, 500), "boss avoid fire", MoveTo(&For<&Fire, NORTH>),
              ACTION_RAID + 5, EncounterRow::Mover);
    e.LiveMultiplier<RaidVeto>(Family::Melee | Family::Spell, "boss brake", &Brakes);
    e.Block("boss chase hold", Role::Heal | Role::Dps, Rule<&For<&Held, NORTH>>, Family::Reach,
            {"reach melee", "boss avoid fire"});
    e.BetweenPulls(&InHall, [](EncounterBuilder& s) { s.Multiplier<RaidVeto>(Family::AnyAction, "boss brake", &Brakes); });
"""


def differences(new: str) -> list[str]:
    return compare(Reader(OLD, []).contract(), Reader({"Definition.cpp": new}, []).contract())[0]


class Contract(unittest.TestCase):
    def test_both_forms_of_one_fight_read_the_same(self):
        self.assertEqual(len(Reader(OLD, []).contract().encounters["boss"]), 4)
        self.assertEqual(differences(NEW), [])

    def test_each_promise_is_compared(self):
        for old, new in (("ACTION_RAID + 5", "ACTION_RAID + 4"), (", 500)", ")"), ("EncounterRow::Mover", "EncounterRow::Plain"),
                         ("MoveTo(", "Do("), ('"boss avoid fire", MoveTo', '"boss avoid", MoveTo'), ("Role::Heal | ", ""),
                         ('"reach melee", ', ""), ("Family::AnyAction", "Family::Spell"), ('"boss brake", &Brakes);\n    e.Block',
                                                                                           '"boss brakes", &Brakes);\n    e.Block')):
            self.assertIn(old, NEW)
            self.assertTrue(differences(NEW.replace(old, new, 1)), old)

    def test_the_order_of_rules_counts(self):
        lines = NEW.split("\n")
        block = next(i for i, line in enumerate(lines) if "e.Block" in line)
        moved = lines[:block] + lines[block + 2:block + 3] + lines[block:block + 2] + lines[block + 3:]
        self.assertTrue(differences("\n".join(moved)))

    def test_definitions_sharing_a_trace_name_stay_apart(self):
        second = NEW.replace("DefineBoss", "DefineAdds").replace("BossDefinition", "AddsDefinition")
        shared = Reader({"Boss.cpp": NEW, "Adds.cpp": second}, []).contract()
        self.assertEqual(sorted(shared.encounters), ["boss, DefineAdds", "boss, DefineBoss"])


if __name__ == "__main__":
    unittest.main()
