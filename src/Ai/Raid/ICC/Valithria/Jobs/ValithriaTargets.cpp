/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaTargets.h"

#include <algorithm>
#include <unordered_map>

#include "AiObjectContext.h"
#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"
#include "ValithriaKite.h"
#include "ValithriaState.h"
#include "ValithriaTanks.h"

namespace IccValithria
{
namespace
{
constexpr float ADD_RANGE = 50.0f;
constexpr float SPLASH_GUARD = 10.0f;

struct TargetMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, Unit*> picks;
};

using IcecrownHelpers::IsHeroic;

int8 TierOf(uint32 entry, bool heroic)
{
    switch (entry)
    {
        case NPC_BLAZING_SKELETON:
            return 0;
        case NPC_SUPPRESSER:
            return 1;
        case NPC_BLISTERING_ZOMBIE:
            return heroic ? 2 : 5;
        case NPC_ROT_WORM:
            return 3;
        case NPC_RISEN_ARCHMAGE:
            return 4;
        case NPC_GLUTTONOUS_ABOMINATION:
            return 5;
        default:
            return -1;
    }
}

char const* TierName(uint32 entry)
{
    switch (entry)
    {
        case NPC_BLAZING_SKELETON:
            return "skeleton";
        case NPC_RISEN_ARCHMAGE:
            return "archmage";
        case NPC_ROT_WORM:
            return "worm";
        case NPC_SUPPRESSER:
            return "suppresser";
        case NPC_BLISTERING_ZOMBIE:
            return "zombie";
        default:
            return "abomination";
    }
}

bool IsVdAdd(Unit* unit) { return unit && TierOf(unit->GetEntry(), false) >= 0; }

Unit* ResolveTarget(PlayerbotAI* botAI, VdState const& st, Creature* valithria)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if ((!tank && !IsRaidDpsBot(bot)) || Dreaming(bot) || Kiting(st, bot))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsVdAdd))
    {
        NoteDerived(bot, "vd.target", "skull");
        return skull;
    }

    if (tank)
    {
        Creature* abomination = OwnedAbomination(st, bot);
        if (abomination && abomination->IsInCombat())
        {
            NoteDerived(bot, "vd.target", "owned");
            return abomination;
        }
    }

    bool const melee = !PlayerbotAI::IsRanged(bot);
    bool const heroic = IsHeroic(bot);
    auto const usable = [&](Creature* add)
    {
        uint32 const entry = add->GetEntry();
        if (valithria->GetExactDist2d(add) > ADD_RANGE || !bot->IsValidAttackTarget(add))
            return false;
        if (entry == NPC_BLISTERING_ZOMBIE)
            return !melee && add->GetHealth() > 1;
        if (entry == NPC_GLUTTONOUS_ABOMINATION)
            return !tank && add->GetVictim() && IsTankPlayer(add->GetVictim()->ToPlayer());
        return true;
    };

    Creature* best = nullptr;
    int8 bestTier = 0;
    for (Creature* add : Resolve(bot, st.adds))
    {
        if (!usable(add))
            continue;

        int8 const tier = TierOf(add->GetEntry(), heroic);
        if (!best || tier < bestTier ||
            (tier == bestTier && valithria->GetExactDist2d(add) < valithria->GetExactDist2d(best)))
        {
            best = add;
            bestTier = tier;
        }
    }

    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Creature* held = current ? current->ToCreature() : nullptr;
    if (best && held && held != best && held->IsAlive() && IsVdAdd(held) &&
        TierOf(held->GetEntry(), heroic) == bestTier &&
        std::find(st.adds.begin(), st.adds.end(), held->GetGUID()) != st.adds.end() && usable(held))
        best = held;

    NoteDerived(bot, "vd.target", best ? TierName(best->GetEntry()) : "none");
    return best;
}
}

Unit* GetVdTarget(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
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

    Unit* pick = ResolveTarget(botAI, *st, valithria);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

bool IsVdSplashHeld(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || IsTankPlayer(bot))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    for (Creature* zombie : Resolve(bot, st->zombies))
    {
        if (zombie->GetVictim() == bot || zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            continue;

        if (zombie->GetExactDist2d(bot) < SPLASH_GUARD || (target && zombie->GetExactDist2d(target) < SPLASH_GUARD))
            return true;
    }

    return false;
}
}
