"""Tests for pblint's checks on code that compiles and can never do what it says.

    python -m unittest discover -s tools/botobs/tests

No game data: the spells are listed here and the core is a temp tree.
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
import textwrap
import unittest
from unittest import mock

REPO = pathlib.Path(__file__).resolve().parents[3]
_spec = importlib.util.spec_from_file_location("pblint", REPO / "tools" / "pblint" / "pblint.py")
pblint = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(pblint)

import silent  # noqa: E402
import spelldata  # noqa: E402

Spell = spelldata.Spell


def spell(name: str, **facts) -> Spell:
    return Spell(name, **{"passive": False, "channeled": False, "instant": False, "missile": False, "aura": False,
                          **facts})


SPELLS = spelldata.SpellData({
    63293: spell("P3Wx2 Laser Barrage", instant=True),
    63414: spell("P3Wx2 Laser Barrage", channeled=True, instant=True),
    64623: spell("Frost Bomb", instant=True, missile=True),
    61869: spell("Overload", aura=True),
    63485: spell("Lightning Tendrils"),
    12330: spell("Improved Slam", passive=True),
    12862: spell("Improved Slam", passive=True),
    54197: spell("Cold Weather Flying", passive=True),
    48707: spell("Anti-Magic Shell", aura=True, instant=True),
    70946: spell("Vampiric Bite"),
    47520: spell("Cat Form", aura=True),
}, server_only=frozenset({62388}), class_spells=frozenset({12330, 12862, 54197, 48707, 47520}),
    untrained=frozenset({12330, 12862, 48707, 47520}))


class Tree(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name).resolve()
        self.repo = self.root / "modules" / "mod-playerbots"
        for name, value in (("REPO", self.repo), ("SRC", self.repo / "src"), ("BASE_REV", "HEAD")):
            patch = mock.patch.object(pblint, name, value, create=True)
            patch.start()
            self.addCleanup(patch.stop)

    def write(self, rel: str, text: str) -> None:
        path = self.repo / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(textwrap.dedent(text).lstrip("\n"), encoding="utf-8")

    def check(self, func, text: str, *more, rel: str = "src/Ai/Raid/X/XJobs.cpp") -> list[str]:
        self.write(rel, text)
        sources = pblint.collect([self.repo / "src"])
        return [str(finding) for finding in func(sources, silent.World(sources, SPELLS, self.root), *more)]


class SpellReadTest(Tree):
    def test_reading_an_instant_as_a_cast(self):
        found = self.check(silent.check_instant_cast_read, """
            enum { SPELL_BARRAGE = 63293 };
            bool A(Unit* u) { return u->FindCurrentSpellBySpellId(SPELL_BARRAGE); }
        """)
        self.assertEqual(len(found), 1)
        self.assertIn("XJobs.cpp:2: [instant-cast-read]", found[0])

    def test_a_channel_a_missile_and_an_unknown_id_are_left_alone(self):
        self.assertEqual(self.check(silent.check_instant_cast_read, """
            enum { SPELL_CHANNEL = 63414, SPELL_BOMB = 64623, SPELL_NONE = 99999 };
            bool A(Unit* u) { return u->FindCurrentSpellBySpellId(SPELL_CHANNEL); }
            bool B(Unit* u) { return u->FindCurrentSpellBySpellId(SPELL_BOMB); }
            bool C(Unit* u) { return u->FindCurrentSpellBySpellId(SPELL_NONE); }
        """), [])

    def test_an_aura_the_spell_never_applies(self):
        found = self.check(silent.check_aura_without_effect, """
            enum { SPELL_OVERLOAD = 61869, SPELL_OVERLOAD_2 = 63485 };
            bool A(Unit* u) { return u->HasAura(SPELL_OVERLOAD); }
            bool B(Unit* u) { return u->HasAura(SPELL_OVERLOAD_2); }
        """)
        self.assertEqual(len(found), 1)
        self.assertIn("HasAura(SPELL_OVERLOAD_2) is never true: 63485 Lightning Tendrils", found[0])

    def test_has_spell_on_a_passive_talent_through_a_loop(self):
        found = self.check(silent.check_has_spell_talent, """
            constexpr uint32 SLAM_RANKS[] = {12330, 12862};
            constexpr uint32 SPELL_FLYING = 54197;
            bool A(Player* bot)
            {
                for (uint32 spellId : SLAM_RANKS)
                    if (bot->HasSpell(spellId))
                        return true;
                return bot->HasSpell(SPELL_FLYING);
            }
        """)
        self.assertEqual(len(found), 1)
        self.assertIn("12330 Improved Slam, 12862 Improved Slam", found[0])


class CastTest(Tree):
    def test_a_cast_gate_that_counts_auto_shot(self):
        found = self.check(silent.check_autorepeat_cast_gate, """
            bool A(Player* bot) { return bot->IsNonMeleeSpellCast(true); }
            bool B(Player* healer) { return healer->IsNonMeleeSpellCast(false, true); }
            bool C(Player* bot) { return bot->IsNonMeleeSpellCast(true, false, true); }
            bool D(Creature* boss) { return boss->IsNonMeleeSpellCast(false); }
        """)
        self.assertEqual([line.split(":")[1] for line in found], ["1", "2"])

    def test_a_cast_target_read_through_its_pointer(self):
        text = """
            void A(Spell* spell) { Unit* target = spell->m_targets.GetUnitTarget(); }
            bool B(Spell* spell, Unit* boss) { return spell->m_targets.GetUnitTarget() == boss; }
            void C(Spell* spell) { ObjectGuid guid = spell->m_targets.GetUnitTargetGUID(); }
        """
        found = self.check(silent.check_cast_target_pointer, text)
        self.assertEqual([line.split(":")[1] for line in found], ["1"])

    def test_a_spell_hook_reads_its_own_spell(self):
        self.assertEqual(self.check(silent.check_cast_target_pointer, """
            void OnSpellCast(Spell* spell) { Unit* target = spell->m_targets.GetUnitTarget(); }
        """, rel="src/Ai/Raid/X/XScripts.cpp"), [])

    def test_a_raid_icon_written_by_a_raid_on_definitions(self):
        self.write("src/Ai/Raid/X/XDefinition.cpp", "")
        text = """
            void A(PlayerbotAI* botAI, Unit* add) { SetRtiTarget(botAI, "skull", add); }
            Unit* B(Group* group) { return FindUnit(group->GetTargetIcon(RtiTargetValue::skullIndex)); }
        """
        self.assertEqual(self.check(silent.check_raid_icon, text, rel="src/Ai/Raid/Y/Actions.cpp"), [])
        found = self.check(silent.check_raid_icon, text, rel="src/Ai/Raid/X/Boss/Actions.cpp")
        self.assertEqual([line.split(":")[1] for line in found], ["1"])
        text = """
            void A(PlayerbotAI* botAI) { botAI->GetAiObjectContext()->GetValue<std::string>("rti")->Set("diamond"); }
            void B(PlayerbotAI* botAI) { botAI->GetAiObjectContext()->GetValue<std::string>("rti")->Set("skull"); }
            bool C(PlayerbotAI* botAI) { return AI_VALUE(std::string, "rti") == "diamond"; }
        """
        found = self.check(silent.check_raid_icon, text, rel="src/Ai/Raid/X/Boss/Actions.cpp")
        self.assertEqual([line.split(":")[1] for line in found], ["1"])


class NameTest(Tree):
    def test_two_strategies_of_one_group(self):
        found = self.check(silent.check_sibling_strategies, """
            class CurseFactory : public NamedObjectContext<Strategy>
            {
            public:
                CurseFactory() : NamedObjectContext<Strategy>(false, true)
                {
                    creators["curse of doom"] = &doom;
                    creators["curse of agony"] = &agony;
                }
            };
            class OpenFactory : public NamedObjectContext<Strategy>
            {
            public:
                OpenFactory() { creators["aoe"] = &aoe; creators["cc"] = &cc; }
            };
            void A(Engine* e) { e->addStrategiesNoInit("demo", "curse of doom", "curse of agony", nullptr); }
            void B(Engine* e) { e->addStrategiesNoInit("curse of doom", "aoe", "cc", nullptr); }
        """)
        self.assertEqual(len(found), 1)
        self.assertIn("curse of doom, curse of agony", found[0])

    def test_a_script_registration_without_a_definition(self):
        found = self.check(silent.check_script_registration, """
            void AddSC_Old();
            void AddSC_New();
            void AddSC_New() { new Script(); }
        """)
        self.assertEqual(len(found), 1)
        self.assertIn("AddSC_Old", found[0])

    def test_spell_names(self):
        found = self.check(silent.check_spell_name, """
            void A(PlayerbotAI* ai) { ai->CastSpell("Vampiric Bite", nullptr); ai->CastSpell("cat form", nullptr); }
            BEGIN_MELEE_SPELL_ACTION(CastShell, "anti magic shell")
            struct B : CastSpellAction { B(PlayerbotAI* ai) : CastSpellAction(ai, "my own node name") {} };
            bool C(PlayerbotAI* ai, Unit* u) { return ai->HasAura("vampiric bite", u) || ai->HasAura("no such", u); }
        """)
        self.assertEqual([line.split(":")[1] for line in found], ["1", "2", "4"])
        self.assertIn('is written "anti-magic shell"', found[1])

    def test_a_constant_that_names_another_spell(self):
        found = self.check(silent.check_spell_const, """
            enum
            {
                SPELL_OVERLOAD_1 = 61869,
                SPELL_OVERLOAD_2 = 63485,
                SPELL_NOWHERE = 11111,
                SPELL_SERVER_SIDE = 62388,
                SPELL_ANTIMAGIC = 48707,
                VEHICLE_SPELL_RECOVERY_MS = 1000
            };
        """)
        self.assertEqual([line.split(":")[1] for line in found], ["4", "5"])


class OutsideTest(Tree):
    HEADER = "src/Ai/Raid/Uld/Shared/UldEncounterGate.h"

    def core(self, text: str) -> None:
        path = self.root / "src" / "server" / "scripts" / "Northrend" / "Ulduar" / "ulduar.h"
        path.parent.mkdir(parents=True)
        path.write_text(textwrap.dedent(text), encoding="utf-8")

    def test_a_boss_id_the_core_renumbered(self):
        self.core("""
            enum Ids { BOSS_KOLOGARN = 5, BOSS_AURIAYA, BOSS_HODIR /* moved */, BOSS_THORIM };
        """)
        found = self.check(silent.check_core_ids, """
            enum Gate { ULD_BOSS_AURIAYA = 6, ULD_BOSS_HODIR = 8, ULD_BOSS_OURS = 1 };
        """, rel=self.HEADER)
        self.assertEqual(len(found), 1)
        self.assertIn("ULD_BOSS_HODIR = 8, but BOSS_HODIR is 7 in the core's ulduar.h", found[0])

    def test_without_the_core_nothing_is_said(self):
        self.assertEqual(self.check(silent.check_core_ids, "enum Gate { ULD_BOSS_HODIR = 8 };", rel=self.HEADER), [])

    def test_config_options(self):
        dist = 'Playerbots.A = 1\nPlayerbots.B = 0.50\nPlayerbots.C = "x"\nPlayerbots.D = 3\n'
        found = self.check(silent.check_config, """
            void Load()
            {
                a = sConfigMgr->GetOption<bool>("Playerbots.A", true);
                b = sConfigMgr->GetOption<float>("Playerbots.B", 0.5f);
                c = sConfigMgr->GetOption<std::string>("Playerbots.C", "y");
                d = sConfigMgr->GetOption<int32>("Playerbots.D", DEFAULT_D);
                e = sConfigMgr->GetOption<int32>("Playerbots.E", 1);
                f = sConfigMgr->GetOption<int32>("SomeCoreOption", 1);
            }
        """, dist)
        self.assertEqual([line.split(":")[1] for line in found], ["5", "7"])

    def test_a_bot_text_without_a_row(self):
        found = self.check(silent.check_bot_text, """
            auto a = GetBotTextOrDefault("known_text", "Hi", {});
            auto b = GetBotTextOrDefault("lost_text", "Hi", {});
            auto c = GetBotText("it's here");
        """, "INSERT INTO t VALUES (1, 'known_text', 'Hi'), (2, 'it''s here', 'x');")
        self.assertEqual(len(found), 1)
        self.assertIn("lost_text", found[0])


class GitTree(Tree):
    REL = OLD = ""

    def git(self, *args: str) -> None:
        env = {**os.environ, "GIT_CEILING_DIRECTORIES": str(self.repo.parent)}
        subprocess.run(["git", "-C", str(self.repo), "-c", "user.name=t", "-c", "user.email=t@t", "-c",
                        "core.autocrlf=false", *args], check=True, capture_output=True, env=env)

    def setUp(self):
        super().setUp()
        self.write(self.REL, self.OLD)
        self.git("init", "-q")
        self.git("add", ".")
        self.git("commit", "-q", "-m", "base")

    def lint(self, *args: str) -> tuple[int, str]:
        out = io.StringIO()
        with mock.patch.object(sys, "argv", ["pblint", *args]), contextlib.redirect_stdout(out), \
                mock.patch.object(spelldata, "load", return_value=SPELLS):
            code = pblint.main()
        return code, out.getvalue()


class NewOnlyTest(GitTree):
    REL = "src/Ai/Base/Gate.cpp"
    OLD = "bool A(Player* bot) { return bot->IsNonMeleeSpellCast(true); }\n"
    NEW = "bool B(Player* healer) { return healer->IsNonMeleeSpellCast(false); }\n"

    def test_old_findings_warn_and_new_ones_fail(self):
        code, out = self.lint("--only", "autorepeat-cast-gate", "--warnings")
        self.assertEqual(code, 0)
        self.assertIn("0 error(s), 1 warning(s)", out)
        self.write(self.REL, self.OLD + self.NEW)
        code, out = self.lint("--only", "autorepeat-cast-gate")
        self.assertEqual(code, 1)
        self.assertIn("Gate.cpp:2: [autorepeat-cast-gate] healer->", out)
        self.assertNotIn("Gate.cpp:1:", out)

    def test_a_second_copy_of_an_old_finding_is_new(self):
        self.write(self.REL, self.OLD + self.OLD.replace("A(", "C("))
        code, out = self.lint("--only", "autorepeat-cast-gate")
        self.assertEqual((code, out.count("[autorepeat-cast-gate]")), (1, 1))

    def test_a_moved_file_keeps_its_old_findings(self):
        self.write("src/Ai/Base/Deeper/Gate.cpp", self.OLD)
        (self.repo / self.REL).unlink()
        self.git("add", "-A")
        code, _ = self.lint("--only", "autorepeat-cast-gate")
        self.assertEqual(code, 0)

    def test_only_the_named_files_are_judged(self):
        self.write("src/Ai/Base/Other.cpp", self.NEW)
        code, _ = self.lint("--only", "autorepeat-cast-gate", str(self.repo / self.REL))
        self.assertEqual(code, 0)


class IncludeOrderTest(GitTree):
    REL = "src/Ai/Base/Old.cpp"
    OLD = '#include "Old.h"\n\n#include <vector>\n\n#include "Bag.h"\n#include "Unit.h"\n\nint a;\n'

    def found(self, text: str, rel: str = "src/Ai/Base/Foo.cpp") -> list[str]:
        self.write(rel, text)
        _, out = self.lint("--only", "include-order", str(self.repo / rel))
        return [line.split("[include-order] ")[1] for line in out.splitlines() if "[" in line]

    def test_the_standard_order_passes(self):
        self.assertEqual(self.found("""
            /*
             * License
             */

            #include "Foo.h"
            #include "DBCStores.h"
            #include "DatabaseEnv.h"
            #include "G3D/Vector3.h"
            #include <cmath>
            #include <vector>

            #ifdef _WIN32
            #include <Windows.h>
            #endif

            int a;
            #include "Late.inc"
        """), [])

    def test_a_header_with_its_guard_passes(self):
        self.assertEqual(self.found("""
            #ifndef PLAYERBOTS_FOO_H
            #define PLAYERBOTS_FOO_H

            #include "Define.h"
            #include <vector>

            #endif
        """, "src/Ai/Base/Foo.h"), [])

    def test_each_misplaced_include_is_named(self):
        found = self.found("""
            #include "Bag.h"
            #include "Foo.h"
            #include "Zeta.h"
            #include "Unit.h"
            #include <vector>

            #include "Aura.h"
        """)
        self.assertEqual([line.split(". ")[0] for line in found], [
            '"Foo.h" is the file\'s own header and belongs first',
            '"Unit.h" belongs above "Zeta.h"',
            '"Aura.h" belongs above <vector>',
            '"Aura.h" is cut off from the include above it',
        ])

    def test_a_guarded_include_inside_the_block(self):
        found = self.found("""
            #include "Bag.h"
            #ifdef _WIN32
            #include <Windows.h>
            #endif
            #include "Unit.h"
        """)
        self.assertEqual(len(found), 1)
        self.assertIn('"Unit.h" is cut off', found[0])

    def test_an_order_kept_on_purpose(self):
        self.assertEqual(self.found("""
            #include "Bag.h"
            // clang-format off
            #include "Unit.h"
            #include "Aura.h"
            // clang-format on
            #include <vector>
        """), [])

    def test_an_old_file_takes_a_well_placed_include_and_no_other(self):
        self.write(self.REL, self.OLD.replace('#include "Bag.h"', '#include "Aura.h"\n#include "Bag.h"'))
        code, _ = self.lint("--only", "include-order")
        self.assertEqual(code, 0)
        self.write(self.REL, self.OLD.replace('#include "Unit.h"', '#include "Unit.h"\n#include "Aura.h"'))
        code, out = self.lint("--only", "include-order")
        self.assertEqual((code, out.count("[include-order]")), (1, 1))
        self.assertIn('Old.cpp:7: [include-order] "Aura.h" belongs above "Unit.h"', out)

    def test_another_checkout(self):
        self.write("src/Ai/Base/Foo.cpp", '#include <vector>\n#include "Bag.h"\n')
        with mock.patch.object(pblint, "REPO", self.root), mock.patch.object(pblint, "SRC", self.root / "src"):
            code, out = self.lint("--repo", str(self.repo), "--only", "include-order")
        self.assertEqual(code, 1)
        self.assertIn('src/Ai/Base/Foo.cpp:2: [include-order] "Bag.h" belongs above <vector>', out)


class PrivateMemberTest(GitTree):
    REL = "src/Ai/Base/Old.h"
    OLD = "class Old\n{\n    uint32 count;\n    bool m_done = false;\n};\n"

    def found(self, text: str, rel: str = "src/Ai/Base/Foo.h") -> list[str]:
        self.write(rel, text)
        _, out = self.lint("--only", "private-member", str(self.repo / rel))
        return [line.split("[private-member] private member ")[1].split(". ")[0] for line in out.splitlines()
                if "[" in line]

    def test_well_named_members_pass(self):
        self.assertEqual(self.found("""
            class Foo : public Bar<int, 3>
            {
            public:
                Foo(PlayerbotAI* botAI) : Bar(botAI), _count{0}, _bot(botAI) {}
                uint32 Shown = 0;

            private:
                uint32 _count = 0, _limit{3};
                std::unordered_map<ObjectGuid, std::pair<uint32, bool>> _seen;
                std::function<bool(Unit*, uint32)> _filter = [](Unit*, uint32) { bool alive = true; return alive; };
                PlayerbotAI* _botAI;
                float _spots[MAX_SPOTS][2] = {{1.0f, 2.0f}, {3.0f, 4.0f}};
                uint8 _flags : 3;
                void (*_callback)(uint32);
            };
        """), [])

    def test_each_badly_named_member_is_named(self):
        self.assertEqual(self.found("""
            class PlayerbotFoo final : public Bar
            {
                Unit* target;

            protected:
                uint32 count;

            private:
                std::bitset<NUM_MSG_TYPES> handledOpcodes;
                static inline thread_local ObjectGuid headlessLoggingOut;
                std::map<uint32, std::string> m_names;
                bool sim_tab_ = false;
                bool _PvP{false}, second;
                std::vector<uint32> const spellIds;
                void (*callback)(uint32);
            };
        """), [
            "target of PlayerbotFoo: call it _target",
            "handledOpcodes of PlayerbotFoo: call it _handledOpcodes",
            "headlessLoggingOut of PlayerbotFoo: call it _headlessLoggingOut",
            "m_names of PlayerbotFoo: call it _names",
            "sim_tab_ of PlayerbotFoo: call it _simTab",
            "_PvP of PlayerbotFoo: call it _pvP",
            "second of PlayerbotFoo: call it _second",
            "spellIds of PlayerbotFoo: call it _spellIds",
            "callback of PlayerbotFoo: call it _callback",
        ])

    def test_what_is_no_private_member_is_left_alone(self):
        self.assertEqual(self.found("""
            template <class T>
            struct Shared
            {
                uint32 count;
            };

            enum class Phase : uint8 { One, Two };

            class Foo
            {
                friend class Other;
                class Later;
                using Names = std::vector<std::string>;
                typedef uint32 Id;
                enum Step { FIRST = 1, SECOND };
                struct Entry
                {
                    uint32 spell = 0;
                    bool ready;
                };
                static constexpr float RANGE = 5.0f;
                static const std::vector<uint32> spells;
                static char const* const Name;
                Foo(Foo const&) = delete;
                bool operator<(Foo const& other) const;
                virtual void Update(uint32 diff = 0) = 0;
                uint32 Count() const { uint32 total = 0; return total; }
                Foo(int a) : _a(a), _b{a} { int local; }
                int _a, _b;
            };

            void Free() { uint32 count; }
        """), [])

    def test_a_struct_and_a_nested_class_have_their_own_access(self):
        self.assertEqual(self.found("""
            struct Outer
            {
                class Inner
                {
                    int hidden;
                };
                int shown;

            private:
                Inner inner;
                struct { int x; } point;
            };
        """), ["hidden of Inner: call it _hidden", "inner of Outer: call it _inner", "point of Outer: call it _point"])

    def test_an_old_member_stays_and_a_new_one_fails(self):
        self.write(self.REL, self.OLD.replace("uint32 count;", "uint32 count = 1;\n    uint32 total;"))
        code, out = self.lint("--only", "private-member")
        self.assertEqual((code, out.count("[private-member]")), (1, 1))
        self.assertIn("Old.h:4: [private-member] private member total of Old: call it _total", out)

    def test_two_checks_by_name(self):
        self.write("src/Ai/Base/Foo.h", "#include <vector>\n#include \"Bag.h\"\n" + self.OLD)
        code, out = self.lint("--only", "include-order,private-member")
        self.assertEqual((code, out.count("[include-order]"), out.count("[private-member]")), (1, 1, 2))
        with contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(self.lint("--only", "include-order,no-such")[0], 2)


class StripTest(unittest.TestCase):
    def test_a_comment_mark_inside_a_string_is_text(self):
        self.assertEqual(pblint.strip_comments('Tell("s gray/*/vendor");\nreturn; // done\n/* a\nb */ x = 1;'),
                         ['Tell("s gray/*/vendor");', "return; ", "", " x = 1;"])


if __name__ == "__main__":
    unittest.main()
