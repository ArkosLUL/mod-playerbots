/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceCarriers.h"

#include <algorithm>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"

namespace IccRotface
{
namespace
{
bool StrayInWay(Player* bot, RfState const& st, Creature* boss, Position const& spot)
{
    if (!Infected(bot, boss))
        return false;

    std::vector<Creature*> const strays = StrayLittleOozes(bot, st);
    return std::any_of(strays.begin(), strays.end(),
                       [&](Creature* ooze)
                       {
                           return EncounterHelpers::SegmentCrossesCircle(bot->GetPosition(), spot,
                                                                         {ooze->GetPosition(), RF_STRAY_CLEAR});
                       });
}
}

bool CarrierWalks(Player* bot, RfState const& st)
{
    return IsCarrierBot(bot, st) && (!IsKiterBot(bot, st) || !DutyOoze(bot, st));
}

bool GetRfCarrierWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !CarrierWalks(bot, *st))
        return false;

    std::vector<Creature*> const bigs = MergeableOozes(bot, *st);
    ObjectGuid const kiter = st->kiter;
    Creature* target = nullptr;
    for (Creature* ooze : bigs)
        if (!kiter.IsEmpty() && ooze->GetVictim() && ooze->GetVictim()->GetGUID() == kiter)
            target = ooze;

    if (!target)
        target = Nearest(bot->GetPosition(), bigs);

    if (!target)
    {
        std::vector<Creature*> others;
        for (Creature* ooze : Resolve(bot, st->littleOozes))
            if (LittleOozeVictim(ooze) != bot)
                others.push_back(ooze);

        target = Nearest(bot->GetPosition(), others);
    }

    if (target)
    {
        spot = target->GetPosition();
        return bot->GetExactDist2d(spot) > RF_MERGE_TOUCH - 2.0f && !StrayInWay(bot, *st, boss, spot);
    }

    spot = OozeSpot(*st);
    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    bool const covered = std::any_of(hazards.begin(), hazards.end(), [&spot](Hazard const& hazard)
                                     { return hazard.at.GetExactDist2d(spot) < hazard.radius + DODGE_TRIGGER; });
    return !covered && bot->GetExactDist2d(spot) > RF_STAND_UNPARK;
}

bool IsRfCarrierHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && CarrierWalks(bot, *st);
}
}
