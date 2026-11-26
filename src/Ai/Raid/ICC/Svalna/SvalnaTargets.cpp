/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaTargets.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccSvalna
{
namespace
{
constexpr uint8 CAPTAIN_ORDER[SS_CAPTAINS] = {0, 3, 2, 1};

bool IsSsUnit(Unit* unit) { return IsRaisedCaptain(unit) || (unit && unit->GetEntry() == NPC_SS_SVALNA); }

Creature* OwnedCaptain(SsState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    Creature* captain = itr != st.tank.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    return IsRaisedCaptain(captain) && IsFighting(captain) ? captain : nullptr;
}

Unit* ResolveTarget(PlayerbotAI* botAI, SsState const& st)
{
    Player* bot = botAI->GetBot();
    bool const tank = IsTankPlayer(bot);
    if (!tank && !IsRaidDpsBot(bot))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsSsUnit))
    {
        NoteDerived(bot, "ss.target", "skull");
        return skull;
    }

    if (tank)
        if (Creature* captain = OwnedCaptain(st, bot))
        {
            NoteDerived(bot, "ss.target", "owned");
            return captain;
        }

    for (uint8 slot : CAPTAIN_ORDER)
    {
        Creature* captain = FightingCaptain(bot, slot);
        if (!captain || captain->HasAura(SPELL_SS_CAPTAIN_DIVINE_SHIELD))
            continue;

        Player* victim = captain->GetVictim() ? captain->GetVictim()->ToPlayer() : nullptr;
        if (tank && victim && victim != bot && IsTankPlayer(victim))
            continue;

        NoteDerived(bot, "ss.target", "captain");
        return captain;
    }

    Creature* svalna = GetSsSvalna(botAI);
    if (IsFighting(svalna) && !Shielded(svalna))
    {
        NoteDerived(bot, "ss.target", "svalna");
        return svalna;
    }

    NoteDerived(bot, "ss.target", "none");
    return nullptr;
}
}

void AssignCaptainTanks(SsState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> lapsed;
    for (auto const& [holder, captainGuid] : st.tank)
    {
        Creature* captain = bot->GetMap()->GetCreature(captainGuid);
        Player* member = ObjectAccessor::GetPlayer(*bot, holder);
        if (!IsRaisedCaptain(captain) || !IsFighting(captain) || !member || !member->IsAlive() ||
            !IccSameInstance(bot, member))
            lapsed.push_back(holder);
    }
    for (ObjectGuid const& holder : lapsed)
        st.tank.erase(holder);

    for (uint8 slot : CAPTAIN_ORDER)
    {
        Creature* captain = FightingCaptain(bot, slot);
        if (!captain)
            continue;

        bool owned = false;
        for (auto const& [holder, captainGuid] : st.tank)
            owned = owned || captainGuid == captain->GetGUID();
        if (owned)
            continue;

        Player* best = nullptr;
        float bestDistance = 0.0f;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || !IsTankPlayer(member) || st.tank.count(member->GetGUID()))
                continue;

            float const distance = member->GetExactDist2d(captain);
            if (!best || distance < bestDistance ||
                (distance == bestDistance && member->GetGUID() < best->GetGUID()))
            {
                best = member;
                bestDistance = distance;
            }
        }

        if (best)
            st.tank[best->GetGUID()] = captain->GetGUID();
    }
}

Unit* GetSsTarget(PlayerbotAI* botAI)
{
    SsState const* st = LiveState(botAI);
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

    Unit* pick = ResolveTarget(botAI, *st);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

Unit* GetSsCaptainToTaunt(PlayerbotAI* botAI)
{
    SsState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* captain = st ? OwnedCaptain(*st, bot) : nullptr;
    if (!captain || captain->GetVictim() == bot || !ClassTauntReady(botAI))
        return nullptr;

    return bot->GetExactDist(captain) <= TAUNT_RANGE && bot->IsWithinLOSInMap(captain) ? captain : nullptr;
}
}
