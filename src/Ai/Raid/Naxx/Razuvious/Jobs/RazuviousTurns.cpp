/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousTurns.h"
#include "Creature.h"
#include "MotionMaster.h"
#include "Player.h"
#include "RaidDifficulty.h"
#include "SpellHistory.h"
#include "UnitAI.h"
#include <algorithm>
#include <chrono>
#include <tuple>

namespace NaxxRazuvious
{
namespace
{
using namespace std::chrono_literals;

constexpr uint32 SPELL_MIND_CONTROL = 605;
constexpr uint32 SPELL_FORCE_OBEDIENCE = 55479;
constexpr uint32 SPELL_UNDERSTUDY_TAUNT = 29060;
constexpr uint32 SPELL_BONE_BARRIER = 29061;
constexpr uint32 SPELL_BLOOD_STRIKE = 61696;

constexpr uint32 TURN_MS = 20000;
constexpr uint32 TAUNT_LEAD_MS = 700;
constexpr uint32 RENEW_SPARE_MS = 3000;
constexpr uint32 RENEW_NEEDS_MS = 8000;

constexpr Point PRIESTS_HOLD = {2751.0f, -3099.3f};
constexpr Point CRYSTALS_HOLD = {2776.0f, -3099.4f};
constexpr float DRIFT_YARDS = 10.0f;
constexpr float LEASH_YARDS = 22.0f;

bool GuardStays(FightView const& view)
{
    return view.guard && view.tauntLeftMs > TAUNT_LEAD_MS &&
           std::any_of(view.controls.begin(), view.controls.end(), [&view](Control const& control)
                       { return control.study == view.guard && control.leftMs > TAUNT_LEAD_MS; });
}

bool Press(Creature* study, Unit* target, uint32 spellId, std::chrono::seconds cooldown)
{
    if (study->GetSpellHistory()->HasCooldown(spellId) || study->CastSpell(target, spellId, true) != SPELL_CAST_OK)
        return false;

    study->GetSpellHistory()->AddCooldown(spellId, 0, cooldown);
    return true;
}

bool RenewDue(Player* bot, Control const& own)
{
    FightView const& view = ViewOf(bot);
    bool const othersTurn = view.guard && view.guard != own.study && view.tauntLeftMs >= RENEW_NEEDS_MS;
    return othersTurn && own.leftMs < view.tauntLeftMs + TURN_MS + RENEW_SPARE_MS;
}

void Release(Player* bot, Creature* study)
{
    bot->InterruptNonMeleeSpells(true);
    study->RemoveAurasDueToSpell(SPELL_MIND_CONTROL, bot->GetGUID());
    study->RemoveAurasDueToSpell(SPELL_FORCE_OBEDIENCE, bot->GetGUID());
}

void Walk(Player* bot, Creature* study)
{
    FightView const& view = ViewOf(bot);
    MotionMaster* motion = study->GetMotionMaster();
    MovementGeneratorType const walk = motion->GetMotionSlotType(MOTION_SLOT_ACTIVE);
    if (walk == POINT_MOTION_TYPE)
        return;

    bool const byPriests = IsRaid25Man(bot);
    Point const hold = byPriests ? PRIESTS_HOLD : CRYSTALS_HOLD;
    bool const strays = byPriests && Distance(At(bot), At(study)) > LEASH_YARDS;
    if (strays || (view.guard == study && Distance(hold, At(study)) > DRIFT_YARDS))
    {
        motion->MovePoint(0, hold.x, hold.y, FLOOR_Z);
        return;
    }

    if (walk == NULL_MOTION_TYPE || study->GetVictim() != view.boss)
    {
        motion->Clear();
        motion->MoveChase(view.boss);
        study->GetAI()->AttackStart(view.boss);
    }
}
}

bool Commands(Player* bot) { return Fighting(bot) && ControlsStudies(bot) && ControlOf(bot); }

bool CommandStudy(Player* bot)
{
    Control const* own = ControlOf(bot);
    if (!own)
        return false;

    FightView const& view = ViewOf(bot);
    Creature* study = own->study;
    if (RenewDue(bot, *own))
    {
        Release(bot, study);
        return true;
    }

    bool const asked = RazuviousStateOf(bot).turn.Get() == bot->GetGUID();
    bool const inReach = study->IsWithinMeleeRange(view.boss);
    if (inReach && (asked || view.guard == study))
        Press(study, study, SPELL_BONE_BARRIER, 30s);
    if (inReach && asked)
        Press(study, view.boss, SPELL_UNDERSTUDY_TAUNT, 20s);

    Walk(bot, study);
    if (inReach)
        Press(study, view.boss, SPELL_BLOOD_STRIKE, 4s);
    return true;
}

void UpdateTurn(RazuviousState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (GuardStays(view))
    {
        state.turn = ObjectGuid::Empty;
        return;
    }

    auto const key = [&view](Control const& control)
    { return std::make_tuple(control.study == view.guard, !IsDutyBot(control.holder), control.holder->GetGUID()); };
    Control const* next = nullptr;
    for (Control const& control : view.controls)
        if (!control.study->GetSpellHistory()->HasCooldown(SPELL_UNDERSTUDY_TAUNT) && (!next || key(control) < key(*next)))
            next = &control;

    state.turn = next ? next->holder->GetGUID() : ObjectGuid::Empty;
}
}
