/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaDrakesTanks.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "SindragosaDrakesCommon.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float BRAKE_CAP = 0.9f;
constexpr float BRAKE_RELEASE = 0.8f;

bool BreathOn(Player* player, Creature* rimefang)
{
    Spell* spell = nullptr;
    if (!Casting(rimefang, SPELL_SG_DRAKE_FROST_BREATH, &spell))
        return false;

    return spell->m_targets.GetUnitTarget() == player || rimefang->GetVictim() == player;
}

bool HoldsDrake(DrakeState const& st, Player* tank)
{
    if (OwnedIndex(st, tank))
        return true;

    for (uint8 index = 0; index < DRAKE_COUNT; ++index)
        if (Creature* drake = FightingDrake(tank, index))
            if (drake->GetVictim() == tank)
                return true;

    return false;
}

std::vector<Player*> RankedBotTanks(std::vector<Player*> const& members)
{
    std::vector<std::pair<uint8, Player*>> ranked;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        uint8 rank = PlayerbotAI::IsMainTank(member) ? 0 : 10;
        for (uint8 index = 0; rank == 10 && index < 4; ++index)
            if (PlayerbotAI::IsAssistTankOfIndex(member, index, true))
                rank = index + 1;

        ranked.emplace_back(rank, member);
    }

    std::sort(ranked.begin(), ranked.end(),
              [](auto const& a, auto const& b)
              { return a.first != b.first ? a.first < b.first : a.second->GetGUID() < b.second->GetGUID(); });

    std::vector<Player*> tanks;
    for (auto const& entry : ranked)
        tanks.push_back(entry.second);

    return tanks;
}

float HolderThreat(DrakeState const& st, Player* bot, Creature* drake, uint8 index)
{
    ThreatManager& threat = drake->GetThreatMgr();
    for (auto const& [guid, held] : st.tank)
        if (held == index + 1 && guid != bot->GetGUID())
            if (Player* owner = ObjectAccessor::GetPlayer(*bot, guid))
                return threat.GetThreat(owner);

    Unit* victim = drake->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (holder && holder != bot && IsTankPlayer(holder))
        return threat.GetThreat(holder);

    float top = 0.0f;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && IsTankPlayer(member))
            top = std::max(top, threat.GetThreat(member));

    return top;
}
}

void AssignTanks(DrakeState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> lapsed;
    for (auto const& [guid, held] : st.tank)
    {
        Player* member = ObjectAccessor::GetPlayer(*bot, guid);
        if (!member || !member->IsAlive() || !IccSameInstance(bot, member) || held < 1 || held > DRAKE_COUNT ||
            !FightingDrake(bot, held - 1))
            lapsed.push_back(guid);
    }

    for (ObjectGuid const& guid : lapsed)
        st.tank.erase(guid);

    std::vector<Player*> const tanks = RankedBotTanks(members);
    for (uint8 index = 0; index < DRAKE_COUNT; ++index)
    {
        Creature* drake = FightingDrake(bot, index);
        if (!drake)
            continue;

        bool owned = false;
        for (auto const& entry : st.tank)
            owned = owned || entry.second == index + 1;

        Unit* victim = drake->GetVictim();
        Player* holder = victim ? victim->ToPlayer() : nullptr;
        if (owned || (holder && !IsDutyBot(holder) && IsTankPlayer(holder)))
            continue;

        for (Player* tank : tanks)
            if (!st.tank.count(tank->GetGUID()))
            {
                st.tank[tank->GetGUID()] = static_cast<uint8>(index + 1);
                break;
            }
    }
}

void UpdateBrake(DrakeState& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    bool hold = false;
    Creature* drake = IsDutyBot(bot) && !PlayerbotAI::IsHeal(bot) && !OwnedIndex(st, bot) ? FocusDrake(botAI) : nullptr;
    int const index = DrakeIndex(drake);
    if (drake && index >= 0 && (IsTankPlayer(bot) || (index == RIMEFANG && RimefangUp(drake))))
    {
        float const top = HolderThreat(st, bot, drake, static_cast<uint8>(index));
        float const own = drake->GetThreatMgr().GetThreat(bot);
        float const share = st.brake.count(bot->GetGUID()) ? BRAKE_RELEASE : BRAKE_CAP;
        hold = top > 0.0f && own > 0.0f && own >= share * top;
    }

    if (hold)
        st.brake.insert(bot->GetGUID());
    else
        st.brake.erase(bot->GetGUID());
}

void CallDrakeHumanTank(DrakeState& st, Player* sender, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    Creature* rimefang = FightingDrake(sender, RIMEFANG);
    for (Player* member : MembersOnMap(sender))
    {
        if (IsDutyBot(member) || !IsTankPlayer(member))
            continue;

        bool held = false;
        for (uint8 index = 0; index < DRAKE_COUNT; ++index)
            if (Creature* drake = FightingDrake(sender, index))
                held = held || drake->GetVictim() == member;

        bool const breath =
            held && BreathOn(member, rimefang) && member->GetHealthPct() < SG_DRAKE_BREATH_DEFENSIVE_PCT;
        bool const low = held && member->GetHealthPct() < SG_DRAKE_TANK_DEFENSIVE_PCT;
        if (!breath && !low)
            continue;

        Spell* spell = rimefang ? rimefang->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        uint32 const hitIn = breath && spell ? static_cast<uint32>(std::max(spell->GetCastTimeRemaining(), 0)) : 0;
        CallHumanTankDefensive(sender, member, ReadyTankDefensiveSpell(member, !breath, 0, 0), hitIn,
                               breath ? "Frost Breath" : "you are low", "sg.drake.humancall");
    }
}

bool IsSgDrakeBraked(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    return st && st->brake.count(botAI->GetBot()->GetGUID());
}

Creature* GetSgDrakeBrakeTarget(PlayerbotAI* botAI) { return IsSgDrakeBraked(botAI) ? FocusDrake(botAI) : nullptr; }

bool IsSgDrakeTauntHeld(PlayerbotAI* botAI)
{
    DrakeState const* st = LiveDrakes(botAI);
    return st && !OwnedIndex(*st, botAI->GetBot());
}

uint32 GetSgDrakeTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    DrakeState const* st = LiveDrakes(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    bool const holds = HoldsDrake(*st, bot);
    bool const breath = holds && BreathOn(bot, FightingDrake(bot, RIMEFANG)) &&
                        bot->GetHealthPct() < SG_DRAKE_BREATH_DEFENSIVE_PCT;
    bool const low = holds && bot->GetHealthPct() < SG_DRAKE_TANK_DEFENSIVE_PCT;
    if (!breath && !low)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, !breath);
}

bool IsSgDrakeTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsSgDrakesLive(botAI) && botAI->GetBot()->GetHealthPct() >= SG_DRAKE_TANK_LAST_RESORT_PCT;
}
}
