/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthStands.h"
#include "GluthKiter.h"
#include "GluthSlows.h"
#include "GluthTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidObs.h"

namespace NaxxGluth
{
namespace
{
constexpr Point RANGED = {3301.45f, -3139.29f};
constexpr float RANGED_Z = 296.711f;
constexpr Point HEALERS = {3303.09f, -3135.24f};
constexpr float HEALERS_Z = 296.715f;
constexpr float CAMP_TOLERANCE = 3.0f;
}

std::optional<Stand> Place(Player* bot)
{
    if (!Fighting(bot))
        return std::nullopt;
    if (IsKiter(bot))
        return KitePlace(bot);
    if (IsBossTank(bot))
        return TankPlace(bot);
    if (std::optional<Stand> const slow = SlowPlace(bot))
        return slow;
    if (!StandsOff(bot))
        return std::nullopt;

    return PlayerbotAI::IsHeal(bot) ? Stand{HEALERS, CAMP_TOLERANCE, false, HEALERS_Z}
                                    : Stand{RANGED, CAMP_TOLERANCE, false, RANGED_Z};
}

bool HoldsPlace(Player* bot) { return Place(bot).has_value(); }

void NoteJob(Player* bot)
{
    if (!RaidObs::Active())
        return;

    char const* job = IsKiter(bot)                ? "kiter"
                      : HolderTank(bot) == bot    ? "holder"
                      : IsBossTank(bot)           ? "waits"
                      : SlowPlace(bot)            ? "lays slow"
                      : PlayerbotAI::IsHeal(bot)  ? "healer"
                      : StandsOff(bot)            ? "ranged"
                                                  : "melee";
    NoteDerived(bot, "gluth.job", job);
}
}
