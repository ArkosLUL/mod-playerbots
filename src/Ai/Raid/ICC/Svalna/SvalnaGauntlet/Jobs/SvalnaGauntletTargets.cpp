/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletTargets.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "SvalnaGauntletCommon.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSvalna
{
namespace
{
bool IsMeleeYmirjar(Unit* unit)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_SS_WARLORD:
        case NPC_SS_BATTLE_MAIDEN:
        case NPC_SS_CORRUPTED_YMIRJAR:
            return true;
        default:
            return false;
    }
}

int8 GauntletTier(Unit* unit, bool melee)
{
    switch (unit ? unit->GetEntry() : 0)
    {
        case NPC_SS_DEATHBRINGER:
            return melee ? 1 : 0;
        case NPC_SS_FROSTBINDER:
            return melee ? 0 : 1;
        case NPC_SS_HUNTRESS:
            return 2;
        case NPC_SS_BATTLE_MAIDEN:
            return 3;
        case NPC_SS_WARLORD:
            return 4;
        case NPC_SS_CORRUPTED_YMIRJAR:
        case NPC_SS_WARHAWK:
            return 5;
        default:
            return -1;
    }
}

bool IsGauntletUnit(Unit* unit) { return GauntletTier(unit, false) >= 0; }

char const* GauntletName(Unit* unit)
{
    switch (unit->GetEntry())
    {
        case NPC_SS_DEATHBRINGER:
            return "deathbringer";
        case NPC_SS_FROSTBINDER:
            return "frostbinder";
        case NPC_SS_HUNTRESS:
            return "huntress";
        case NPC_SS_BATTLE_MAIDEN:
            return "battlemaiden";
        case NPC_SS_WARLORD:
            return "warlord";
        case NPC_SS_CORRUPTED_YMIRJAR:
            return "corrupted";
        default:
            return "warhawk";
    }
}

Creature* RescueFor(GauntletState const& st, Player* bot, bool forTaunt)
{
    std::vector<Player*> tanks;
    for (Player* member : MembersOnMap(bot))
    {
        PlayerbotAI* memberAI = IsDutyBot(member) && IsTankPlayer(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (memberAI && (!forTaunt || ClassTauntReady(memberAI)))
            tanks.push_back(member);
    }

    Creature* pick = nullptr;
    float pickDistance = 0.0f;
    for (Creature* add : EngagedAdds(st, bot))
    {
        if (!IsMeleeYmirjar(add) || (forTaunt && add->HasAuraType(SPELL_AURA_MOD_TAUNT)))
            continue;

        Player* hit = add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
        if (!hit || IsTankPlayer(hit))
            continue;

        Player* elected = nullptr;
        std::tuple<float, ObjectGuid> electedKey;
        for (Player* tank : tanks)
        {
            auto const key = std::make_tuple(tank->GetExactDist2d(add), tank->GetGUID());
            if (!elected || key < electedKey)
            {
                elected = tank;
                electedKey = key;
            }
        }

        float const distance = bot->GetExactDist2d(add);
        if (elected == bot && (!pick || distance < pickDistance))
        {
            pick = add;
            pickDistance = distance;
        }
    }

    return pick;
}

Unit* ResolveGauntletTarget(PlayerbotAI* botAI, GauntletState const& st)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsGauntletUnit))
    {
        NoteDerived(bot, "ss.gauntlet.target", "skull");
        return skull;
    }

    std::vector<Creature*> const adds = EngagedAdds(st, bot);
    if (tank)
    {
        if (IsDutyBot(bot))
            if (Creature* rescue = RescueFor(st, bot, false))
            {
                NoteDerived(bot, "ss.gauntlet.target", "rescue");
                return rescue;
            }

        Creature* pick = nullptr;
        std::tuple<bool, float, ObjectGuid> pickKey;
        for (Creature* add : adds)
        {
            Player* victim = add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
            if (!IsMeleeYmirjar(add) || (victim && victim != bot && IsTankPlayer(victim)))
                continue;

            auto const key = std::make_tuple(victim != bot, bot->GetExactDist2d(add), add->GetGUID());
            if (!pick || key < pickKey)
            {
                pick = add;
                pickKey = key;
            }
        }

        NoteDerived(bot, "ss.gauntlet.target", pick ? "held" : "none");
        return pick;
    }

    bool const melee = !PlayerbotAI::IsRanged(bot);
    Creature* best = nullptr;
    std::tuple<int8, float, ObjectGuid> bestKey;
    for (Creature* add : adds)
    {
        auto const key = std::make_tuple(GauntletTier(add, melee), bot->GetExactDist2d(add), add->GetGUID());
        if (!best || key < bestKey)
        {
            best = add;
            bestKey = key;
        }
    }

    Unit* current = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    Creature* held = current ? current->ToCreature() : nullptr;
    if (best && held && held != best && GauntletTier(held, melee) == GauntletTier(best, melee) &&
        std::find(adds.begin(), adds.end(), held) != adds.end())
        best = held;

    NoteDerived(bot, "ss.gauntlet.target", best ? GauntletName(best) : "none");
    return best;
}
}

Unit* GetSsGauntletTarget(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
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

    Unit* pick = ResolveGauntletTarget(botAI, *st);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

Unit* GetSsGauntletTauntTarget(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return nullptr;

    Creature* add = RescueFor(*st, bot, true);
    bool const ready = add && ClassTauntReady(botAI) && bot->GetExactDist(add) <= TAUNT_RANGE &&
                       bot->IsWithinLOSInMap(add);
    NoteDerived(bot, "ss.gauntlet.taunt", ready ? GauntletName(add) : "none");
    return ready ? add : nullptr;
}
}
