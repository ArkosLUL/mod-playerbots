/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceState.h"

#include <cmath>
#include <string>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RotfaceStateWrite.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr uint32 STATE_STALE_MS = 1000;
}

RaidInstanceState<RfState> rfStates;

RfState const* LiveState(PlayerbotAI* botAI, Creature** boss)
{
    Creature* rotface = GetRfBoss(botAI);
    if (boss)
        *boss = rotface;

    RfState const* st = rotface ? rfStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

void CommitRfKiteLeg(PlayerbotAI* botAI, int8 dir, bool wade)
{
    RfState* st = GetRfBoss(botAI) ? rfStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    if (st)
    {
        st->kiteDir = dir < 0 ? -1 : 1;
        st->kiteWading = wade;
    }
}

void SetPlace(RfState& st, Player* member, Position const& at, char const* why)
{
    st.places[member->GetGUID()] = at;
    if (RaidObs::Active())
        NoteDerived(member, "rf.place",
                    std::string(why) + " " + std::to_string(static_cast<int32>(std::lround(BearingDeg(at)))) + " " +
                        std::to_string(static_cast<int32>(std::lround(at.GetExactDist2d(ICC_RF_CENTER)))));
}

void CommitRfDodgePlace(PlayerbotAI* botAI, Position const& at)
{
    Player* bot = botAI->GetBot();
    RfState* st = GetRfBoss(botAI) ? rfStates.Find(bot->GetInstanceId()) : nullptr;
    if (st && st->places.count(bot->GetGUID()))
        SetPlace(*st, bot, at, "dodge");
}
}
