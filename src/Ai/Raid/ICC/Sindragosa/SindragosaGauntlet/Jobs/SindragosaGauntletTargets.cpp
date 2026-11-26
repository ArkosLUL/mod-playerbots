/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaGauntletTargets.h"

#include <tuple>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "SindragosaGauntletState.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSindragosa
{
namespace
{
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 GAUNTLET_ORDER[GAUNTLET_TIERS] = {NPC_SG_GAUNTLET_SORCERESS, NPC_SG_GAUNTLET_WEBWEAVER,
                                                   NPC_SG_GAUNTLET_CHAMPION, NPC_SG_GAUNTLET_WARRIOR,
                                                   NPC_SG_GAUNTLET_BROODLING};
constexpr char const* GAUNTLET_NAMES[GAUNTLET_TIERS] = {"sorceress", "webweaver", "champion", "warrior",
                                                        "broodling"};
constexpr uint8 GAUNTLET_RESCUE_TIERS[] = {2, 3};

bool IsGauntletAdd(Unit* unit) { return GauntletTier(unit) >= 0; }

bool Engaged(Player* bot, Creature* add)
{
    return add && add->IsAlive() && add->IsInCombat() && InGroup(bot, add->GetVictim()) &&
           bot->IsValidAttackTarget(add);
}

Creature* RescueFor(GauntletState const& st, Player* bot, bool forTaunt)
{
    std::vector<Player*> members;
    for (Player* member : MembersOnMap(bot))
    {
        PlayerbotAI* memberAI = IsDutyBot(member) && IsTankPlayer(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (memberAI && (!forTaunt || ClassTauntReady(memberAI)))
            members.push_back(member);
    }

    Creature* pick = nullptr;
    float pickDistance = 0.0f;
    for (uint8 tier : GAUNTLET_RESCUE_TIERS)
        for (ObjectGuid const& guid : st.adds[tier])
        {
            Creature* add = bot->GetMap()->GetCreature(guid);
            if (!Engaged(bot, add) || (forTaunt && add->HasAuraType(SPELL_AURA_MOD_TAUNT)))
                continue;

            Player* hit = add->GetVictim()->ToPlayer();
            if (!hit || IsTankPlayer(hit))
                continue;

            Player* elected = nullptr;
            std::tuple<float, ObjectGuid> electedKey;
            for (Player* member : members)
            {
                auto const key = std::make_tuple(member->GetExactDist2d(add), member->GetGUID());
                if (!elected || key < electedKey)
                {
                    elected = member;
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

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsGauntletAdd))
    {
        NoteDerived(bot, "sg.gauntlet.target", "skull");
        return skull;
    }

    if (tank && IsDutyBot(bot))
        if (Creature* rescue = RescueFor(st, bot, false))
        {
            NoteDerived(bot, "sg.gauntlet.target", "rescue");
            return rescue;
        }

    for (uint8 tier = 0; tier < GAUNTLET_TIERS; ++tier)
    {
        Creature* pick = nullptr;
        float pickDistance = 0.0f;
        for (ObjectGuid const& guid : st.adds[tier])
        {
            Creature* add = bot->GetMap()->GetCreature(guid);
            if (!Engaged(bot, add))
                continue;

            float const distance = bot->GetExactDist2d(add);
            if (!pick || distance < pickDistance || (distance == pickDistance && add->GetGUID() < pick->GetGUID()))
            {
                pick = add;
                pickDistance = distance;
            }
        }

        if (pick)
        {
            NoteDerived(bot, "sg.gauntlet.target", GAUNTLET_NAMES[tier]);
            return pick;
        }
    }

    NoteDerived(bot, "sg.gauntlet.target", "none");
    return nullptr;
}
}

int GauntletTier(Unit* unit)
{
    uint32 const entry = unit ? unit->GetEntry() : 0;
    for (int tier = 0; tier < GAUNTLET_TIERS; ++tier)
        if (GAUNTLET_ORDER[tier] == entry)
            return tier;

    return -1;
}

Unit* GetSgGauntletTarget(PlayerbotAI* botAI)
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

Unit* GetSgGauntletTauntTarget(PlayerbotAI* botAI)
{
    GauntletState const* st = LiveGauntlet(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return nullptr;

    Creature* add = RescueFor(*st, bot, true);
    bool const ready = add && ClassTauntReady(botAI) && bot->GetExactDist(add) <= TAUNT_RANGE &&
                       bot->IsWithinLOSInMap(add);
    NoteDerived(bot, "sg.gauntlet.taunt", ready ? GAUNTLET_NAMES[GauntletTier(add)] : "none");
    return ready ? add : nullptr;
}
}
