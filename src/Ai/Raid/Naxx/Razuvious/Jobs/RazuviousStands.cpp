/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousStands.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RazuviousControl.h"
#include "RazuviousTargets.h"

namespace NaxxRazuvious
{
namespace
{
constexpr Point RAID_PLACE = {2725.0f, -3099.3f};
constexpr Point CRYSTALS_RAID_PLACE = {2762.0f, -3099.4f};
constexpr Point SPARES_PLACE = {2741.0f, -3113.0f};
constexpr float RAID_TOLERANCE = 4.0f;
constexpr float SPARES_TOLERANCE = 3.0f;
constexpr float PLACE_REACH = 33.0f;

char const* DutyOf(Player* bot)
{
    if (Control const* own = ControlOf(bot))
        return own->study == ViewOf(bot).guard ? "guard" : "control";
    if (IsController(bot))
        return "cast control";
    if (PlayerbotAI::IsTank(bot))
        return HoldsSpares(bot) ? "spares" : "tank";
    if (RazuviousStateOf(bot).studyHealers.count(bot->GetGUID()))
        return "study healer";
    if (PlayerbotAI::IsHeal(bot))
        return "healer";

    return HoldsDamage(bot) ? "wait" : "damage";
}
}

std::optional<Stand> Place(Player* bot)
{
    if (!Fighting(bot) || !ControlsStudies(bot) || IsController(bot) || ControlOf(bot))
        return std::nullopt;

    bool const byPriests = IsRaid25Man(bot);
    if (PlayerbotAI::IsTank(bot))
        return byPriests && !HoldsDamage(bot) && HoldsSpares(bot)
                   ? std::optional<Stand>(OnFloor(SPARES_PLACE, SPARES_TOLERANCE))
                   : std::nullopt;

    if (HoldsDamage(bot))
        return OnFloor(RAID_PLACE, RAID_TOLERANCE);

    Point const place = byPriests ? RAID_PLACE : CRYSTALS_RAID_PLACE;
    bool const reaches = StandsOff(bot) && Distance(place, At(ViewOf(bot).boss)) <= PLACE_REACH;
    return reaches ? std::optional<Stand>(OnFloor(place, RAID_TOLERANCE)) : std::nullopt;
}

bool HoldsPlace(Player* bot) { return IsController(bot) || Place(bot).has_value(); }

void NoteDuty(Player* bot)
{
    if (RaidObs::Active())
        NoteDerived(bot, "razuvious.duty", DutyOf(bot));
}
}
