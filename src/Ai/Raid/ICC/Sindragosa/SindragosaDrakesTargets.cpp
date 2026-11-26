/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaDrakesTargets.h"

#include <string>

#include "Creature.h"
#include "SindragosaDrakesCommon.h"
#include "SindragosaDrakesState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
Creature* OwnedDrake(DrakeState const& st, Player* bot)
{
    uint8 const owned = OwnedIndex(st, bot);
    return owned ? FightingDrake(bot, owned - 1) : nullptr;
}

Unit* ResolveDrakeTarget(PlayerbotAI* botAI, DrakeState const& st)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    bool const braked = st.brake.count(bot->GetGUID()) != 0;
    if (Unit* skull = GetRaidHumanSkull(botAI, &IsDrake))
        if (!braked || skull != FocusDrake(botAI))
        {
            NoteDerived(bot, "sg.drake.target", "skull");
            return skull;
        }

    if (tank)
        if (Creature* owned = OwnedDrake(st, bot))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "sg.drake.target", std::string("owned ") + DRAKE_NAMES[DrakeIndex(owned)]);

            return owned;
        }

    if (braked)
    {
        NoteDerived(bot, "sg.drake.target", "brake");
        return nullptr;
    }

    if (Creature* focus = FocusDrake(botAI))
    {
        NoteDerived(bot, "sg.drake.target", DRAKE_NAMES[DrakeIndex(focus)]);
        return focus;
    }

    NoteDerived(bot, "sg.drake.target", "none");
    return nullptr;
}
}

Unit* GetSgDrakeTarget(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto const cached = memo.picks.find(bot->GetGUID());
    if (cached != memo.picks.end())
        return cached->second;

    Unit* pick = ResolveDrakeTarget(botAI, *st);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}
}
