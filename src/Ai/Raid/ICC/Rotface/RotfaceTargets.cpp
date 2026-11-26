/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceTargets.h"

#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RotfaceKite.h"
#include "RotfaceState.h"
#include "Timer.h"

namespace IccRotface
{
namespace
{
constexpr float SPLASH_GUARD = 15.0f;

bool IsRfUnit(Unit* unit)
{
    uint32 const entry = unit ? unit->GetEntry() : 0;
    return entry == NPC_RF_ROTFACE || entry == NPC_RF_BIG_OOZE || entry == NPC_RF_LITTLE_OOZE;
}

Unit* ResolveTarget(PlayerbotAI* botAI, RfState& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    Creature* ooze = IsKiterBot(bot, st) ? DutyOoze(bot, st) : nullptr;
    if (ooze)
    {
        NoteDerived(bot, "rf.target", "ooze");
        return ooze;
    }

    if (bot->GetGUID() != st.holder)
        if (Unit* skull = GetRaidHumanSkull(botAI, &IsRfUnit))
        {
            NoteDerived(bot, "rf.target", "skull");
            return skull;
        }

    NoteDerived(bot, "rf.target", "boss");
    return boss;
}
}

Unit* GetRfTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    RfState* st = LiveState(botAI, &boss);
    if (!st)
        return nullptr;

    TargetMemo& memo = st->targets[botAI->GetBot()->GetGUID()];
    uint32 const now = getMSTime();
    if (!memo.set || memo.ms != now)
    {
        memo.set = true;
        memo.ms = now;
        memo.pick = ResolveTarget(botAI, *st, boss);
    }

    return memo.pick;
}

Unit* GetRfPetTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    RfState* st = LiveState(botAI, &boss);
    Unit* pick = st ? GetRfTarget(botAI) : nullptr;
    bool const kited = pick && pick->GetEntry() == NPC_RF_BIG_OOZE && IsKiterBot(botAI->GetBot(), *st);
    return kited ? boss : pick;
}

bool IsRfAreaDamageHeld(PlayerbotAI* botAI)
{
    RfState* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || IsTankPlayer(bot) || IsKiterBot(bot, *st))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    auto const oozeClose = [&](std::vector<ObjectGuid> const& guids)
    {
        for (Creature* ooze : Resolve(bot, guids))
            if (ooze->GetExactDist2d(bot) < SPLASH_GUARD || (target && ooze->GetExactDist2d(target) < SPLASH_GUARD))
                return true;

        return false;
    };

    return oozeClose(st->bigOozes) || oozeClose(st->littleOozes);
}
}
