/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FaerlinaEmbrace.h"

#include "Creature.h"
#include "FaerlinaState.h"
#include "Map.h"
#include "MotionMaster.h"
#include "NaxxSupport.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

#include <algorithm>
#include <tuple>

namespace NaxxFaerlina
{
namespace
{
constexpr uint32 SPELL_MIND_CONTROL = 605;
constexpr uint32 SPELL_WIDOWS_EMBRACE = 54097;

constexpr uint32 SACRIFICE_CLOCK_MS = 45000;
constexpr uint32 CONTROL_CLOCK_MS = 48000;
constexpr uint32 PRIEST_LEAD_MS = 3000;
constexpr uint32 SAME_EMBRACE_MS = 2000;

constexpr Point PRIEST_PLACE = {3344.0f, -3634.0f};
constexpr float CONTROL_YARDS = 19.0f;
constexpr float DEATH_EMBRACE_YARDS = 14.0f;
constexpr float CHARM_EMBRACE_YARDS = 16.0f;

bool EmbraceWanted(FaerlinaEncounterState const& state, Player* bot, uint32 leadMs)
{
    FightView const& view = ViewOf(bot);
    if (!view.boss || view.embracedForMs)
        return false;

    uint32 const clockMs = CharmsWorshippers(bot) ? CONTROL_CLOCK_MS : SACRIFICE_CLOCK_MS;
    uint32 const sinceMs = getMSTimeDiff(state.embraces.Get() ? state.embraceMs : state.fightStartMs, getMSTime());
    return view.frenzied || (!WaitsForFrenzy(bot) && sinceMs + leadMs >= clockMs);
}

bool CastsControl(Player* priest)
{
    for (CurrentSpellTypes const slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
        if (Spell const* cast = priest->GetCurrentSpell(slot); cast && cast->GetSpellInfo()->Id == SPELL_MIND_CONTROL)
            return true;

    return false;
}

bool CanControl(Player* member)
{
    if (!IsDutyBot(member) || member->getClass() != CLASS_PRIEST || !member->HasSpell(SPELL_MIND_CONTROL) ||
        member->HasUnitFlag(UNIT_FLAG_SILENCED))
        return false;

    SpellInfo const* control = sSpellMgr->AssertSpellInfo(SPELL_MIND_CONTROL);
    return static_cast<int32>(member->GetPower(POWER_MANA)) >= control->CalcPowerCost(member, control->GetSchoolMask());
}

Player* NextPriest(FaerlinaEncounterState const& state, Player* bot)
{
    return Lowest(LivingRaiders(bot),
                  [&](Player* member) { return CanControl(member) && !state.failedPriests.count(member->GetGUID()); },
                  [](Player* member) { return std::make_tuple(PlayerbotAI::IsHeal(member), member->GetGUID()); });
}

void UpdatePriest(FaerlinaEncounterState& state, Player* bot)
{
    Player* priest = ObjectAccessor::GetPlayer(*bot, state.priest);
    bool const controls = priest && IsWorshipper(priest->GetCharm());
    bool const wanted = CharmsWorshippers(bot) && !ViewOf(bot).playerControls && !ViewOf(bot).worshippers.empty() &&
                        EmbraceWanted(state, bot, PRIEST_LEAD_MS);
    if (!wanted && !controls)
    {
        state.priest = ObjectGuid::Empty;
        state.priestCasting = false;
        state.failedPriests.clear();
        return;
    }

    bool const casting = priest && CastsControl(priest);
    bool const lost = state.priestCasting && !casting && !controls;
    state.priestCasting = casting;
    if (priest && priest->IsAlive() && !lost && (controls || casting || CanControl(priest)))
        return;

    if (priest)
        state.failedPriests.insert(priest->GetGUID());
    priest = NextPriest(state, bot);
    if (!priest)
    {
        state.failedPriests.clear();
        priest = NextPriest(state, bot);
    }
    state.priest = priest ? priest->GetGUID() : ObjectGuid::Empty;
}

void UpdateSacrifice(FaerlinaEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    auto const embraces = [&](Creature* worshipper)
    { return worshipper->GetExactDist2d(view.boss) <= DEATH_EMBRACE_YARDS; };
    auto const chosen = [&](Creature* worshipper)
    { return embraces(worshipper) && worshipper->GetGUID() == state.sacrifice.Get(); };

    Creature* sacrifice = nullptr;
    if (!CharmsWorshippers(bot) && state.embraceDue)
    {
        auto const& all = view.worshippers;
        auto const kept = std::find_if(all.begin(), all.end(), chosen);
        auto const lowest = std::find_if(all.begin(), all.end(), embraces);
        sacrifice = kept != all.end() ? *kept : lowest != all.end() ? *lowest : nullptr;
    }
    state.sacrifice = sacrifice ? sacrifice->GetGUID() : ObjectGuid::Empty;
}

Player* FrenziedTank(Player* bot)
{
    Player* tank = ViewOf(bot).frenzied ? HeldBy(ViewOf(bot).boss) : nullptr;
    return tank && PlayerbotAI::IsTank(tank) ? tank : nullptr;
}
}

Creature* SacrificeOf(Player* bot)
{
    for (Creature* worshipper : ViewOf(bot).worshippers)
        if (worshipper->GetGUID() == FaerlinaStateOf(bot).sacrifice.Get())
            return worshipper;

    return nullptr;
}

bool IsControlPriest(Player* bot) { return Fighting(bot) && FaerlinaStateOf(bot).priest.Get() == bot->GetGUID(); }

bool ControlsWorshipper(Player* bot) { return Fighting(bot) && IsWorshipper(bot->GetCharm()); }

std::optional<Stand> ControlStand(Player* bot)
{
    if (!IsControlPriest(bot) || ControlsWorshipper(bot) || CastsControl(bot))
        return std::nullopt;

    Creature* nearest = Lowest(ViewOf(bot).worshippers, [](Creature*) { return true; },
                               [](Creature* worshipper) { return Distance(PRIEST_PLACE, At(worshipper)); });
    float const yards = CONTROL_YARDS - STAND_TOLERANCE;
    bool const tooFar = nearest && Distance(PRIEST_PLACE, At(nearest)) > yards;
    Point const at = tooFar ? Ahead(At(nearest), Bearing(At(nearest), PRIEST_PLACE), yards) : PRIEST_PLACE;
    return Stand{at, STAND_TOLERANCE, true, FLOOR_Z};
}

Unit* ControlTarget(Player* bot)
{
    if (!IsControlPriest(bot) || ControlsWorshipper(bot) || CastsControl(bot) || bot->isMoving() ||
        !EmbraceWanted(FaerlinaStateOf(bot), bot, 0))
        return nullptr;

    return NearestTo(bot, ViewOf(bot).worshippers, [bot](Creature* worshipper)
                     { return bot->GetExactDist2d(worshipper) <= CONTROL_YARDS && bot->IsWithinLOSInMap(worshipper); });
}

bool GiveEmbrace(Player* bot)
{
    Unit* worshipper = bot->GetCharm();
    Creature* boss = ViewOf(bot).boss;
    if (!IsWorshipper(worshipper) || !boss)
        return false;

    if (worshipper->GetExactDist2d(boss) <= CHARM_EMBRACE_YARDS)
        return worshipper->CastSpell(worshipper, SPELL_WIDOWS_EMBRACE, true) == SPELL_CAST_OK;

    if (!worshipper->isMoving())
        worshipper->GetMotionMaster()->MovePoint(0, boss->GetPositionX(), boss->GetPositionY(), boss->GetPositionZ());
    return true;
}

uint32 TankButton(Player* bot, char const* note)
{
    return FrenziedTank(bot) == bot && !TankCovered(bot) ? NextTankDefensive(AiOf(bot), bot, note, true) : 0;
}

uint32 TankSaveDue(Player* bot)
{
    Player* tank = FrenziedTank(bot);
    return tank && !TankCovered(tank) && !ReadyTankDefensiveSpell(tank, true, 0, 0) ? TankSaveBy(bot, tank) : 0;
}

bool SaveTank(Player* bot)
{
    uint32 const save = TankSaveDue(bot);
    return save && AiOf(bot)->CastSpell(save, FrenziedTank(bot));
}

void UpdateEmbrace(FaerlinaEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    uint32 const now = getMSTime();
    uint32 const forMs = view.embracedForMs.value_or(0);
    if (view.embracedForMs &&
        (!state.embraces.Get() || getMSTimeDiff(state.embraceMs, now) > forMs + SAME_EMBRACE_MS))
    {
        state.embraceMs = now - forMs;
        state.embraces = state.embraces.Get() + 1;
    }

    state.embraceDue = EmbraceWanted(state, bot, 0);
    UpdatePriest(state, bot);
    UpdateSacrifice(state, bot);

    Player* tank = FrenziedTank(bot);
    if (tank && !IsDutyBot(tank))
        CallHumanTankDefensive(bot, tank, ReadyTankDefensiveSpell(tank, true, 0, 0), 0, "Frenzy", "faerlina.humancall");
}
}
