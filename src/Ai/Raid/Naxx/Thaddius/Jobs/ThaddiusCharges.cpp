/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusCharges.h"
#include "EncounterHelpers.h"
#include "NaxxHold.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellInfo.h"
#include "ThaddiusStands.h"
#include "ThaddiusState.h"
#include "Timer.h"
#include <algorithm>

namespace NaxxThaddius
{
namespace
{
constexpr uint32 SPELL_POSITIVE_POLARITY = 28059;
constexpr uint32 SPELL_NEGATIVE_POLARITY = 28084;

struct Camp
{
    char const* name;
    Point at;
};

constexpr Camp MINUS = {"minus", {3508.29f, -2920.12f}};
constexpr Camp PLUS = {"plus", {3519.74f, -2931.69f}};
constexpr Camp MINUS_HUNTERS = {"minus far", {3504.47f, -2916.15f}};
constexpr Camp PLUS_HUNTERS = {"plus far", {3524.24f, -2935.92f}};
constexpr Camp FEET = {"feet", {3512.19f, -2928.58f}};
constexpr Camp NO_CHARGE = {"no charge", {3504.68f, -2936.68f}};
constexpr float HIS_FLOOR_Z = 303.0f;
constexpr float CAMP_TOLERANCE = 1.5f;

constexpr uint32 CAST_OVERHANG_MS = 1000;
constexpr uint32 SETTLE_MS = 5000;

bool Positive(Player* member) { return member->HasAura(SPELL_POSITIVE_POLARITY); }

bool Negative(Player* member) { return member->HasAura(SPELL_NEGATIVE_POLARITY); }

Camp const& CampOf(Player* bot)
{
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    if (Positive(bot))
        return hunter ? PLUS_HUNTERS : PLUS;

    if (Negative(bot))
        return hunter ? MINUS_HUNTERS : MINUS;

    bool const atHisFeet = BossTank(bot) == bot || (!StandsOff(bot) && !ThaddiusStateOf(bot).shifts.Get());
    return atHisFeet ? FEET : NO_CHARGE;
}
}

std::optional<Stand> ChargeCamp(Player* bot)
{
    if (!HoldsCamp(bot))
        return std::nullopt;

    bool const crosses = Positive(bot) || Negative(bot);
    return Stand{CampOf(bot).at, CAMP_TOLERANCE, crosses, HIS_FLOOR_Z};
}

bool HoldsCamp(Player* bot) { return ViewOf(bot).phase >= Phase::Crossing && OnHisGround(bot); }

void NoteCamp(Player* bot)
{
    if (RaidObs::Active() && InPhase(bot, Phase::Thaddius))
        NoteDerived(bot, "thaddius.camp", HoldsCamp(bot) ? CampOf(bot).name : "crossing");
}

bool VetoLateCast(Player* bot, Action* action, RaidSplashCache& splash)
{
    std::optional<uint32> const landsInMs = ViewOf(bot).shiftInMs;
    SpellInfo const* spell = landsInMs ? SpellOf(bot, action, splash) : nullptr;
    if (!spell)
        return false;

    int32 const lastsMs = spell->IsChanneled() ? spell->GetMaxDuration() : static_cast<int32>(spell->CalcCastTime(bot));
    return lastsMs > static_cast<int32>(*landsInMs + CAST_OVERHANG_MS);
}

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return Fighting(bot) && !ThaddiusStateOf(bot).burst.Get() && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

void UpdateCharges(ThaddiusEncounterState& state, Player* bot)
{
    FightView const& view = ViewOf(bot);
    uint32 const now = getMSTime();
    if (view.phase >= Phase::Crossing && !state.crossingMs)
        state.crossingMs = now;

    if (state.shifting && !view.shiftInMs && view.phase == Phase::Thaddius)
    {
        state.shiftMs = now;
        state.shifts = state.shifts.Get() + 1;
    }
    state.shifting = view.shiftInMs.has_value();
    state.burst = state.burst.Get() || (state.shifts.Get() && getMSTimeDiff(state.shiftMs, now) >= SETTLE_MS);
}
}
