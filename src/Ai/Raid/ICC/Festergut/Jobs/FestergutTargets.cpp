/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutTargets.h"

#include "Creature.h"
#include "FestergutState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
struct TargetMemo
{
    ObjectGuid bot;
    uint32 ms = 0;
    Unit* pick = nullptr;
};

bool IsFgUnit(Unit* unit) { return unit && unit->GetEntry() == NPC_FG_FESTERGUT; }

Unit* ResolveTarget(PlayerbotAI* botAI, FgState const& state, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (state.brake.count(bot->GetGUID()))
    {
        NoteDerived(bot, "fg.target", "brake");
        return nullptr;
    }

    Unit* pick = GetRaidHumanSkull(botAI, &IsFgUnit);
    NoteDerived(bot, "fg.target", pick ? "skull" : "boss");
    return pick ? pick : boss;
}
}

Unit* GetFgTarget(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    if (!boss)
        return nullptr;

    thread_local TargetMemo memo;
    ObjectGuid const guid = botAI->GetBot()->GetGUID();
    uint32 const now = getMSTime();
    if (memo.bot != guid || memo.ms != now)
    {
        memo.bot = guid;
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, *state, boss);
    }

    return memo.pick;
}

bool IsFgPetHeld(PlayerbotAI* botAI)
{
    FgState const* state = LiveState(botAI);
    return state && !state->petsFree.Get() && IsDutyBot(botAI->GetBot());
}
}
