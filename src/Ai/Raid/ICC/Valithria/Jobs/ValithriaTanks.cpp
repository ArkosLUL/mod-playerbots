/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaTanks.h"

#include <cmath>
#include <cstring>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaHazards.h"
#include "ValithriaKite.h"
#include "ValithriaSides.h"
#include "ValithriaTargets.h"

using namespace EncounterHelpers;

namespace IccValithria
{
namespace
{
constexpr float TAUNT_RANGE = 30.0f;
constexpr uint32 HUMAN_CALL_CHECK_MS = 500;
constexpr float TANK_IDLE_SLACK = 6.0f;
constexpr float TANK_HOLD_SLACK = 2.0f;
constexpr float INBOUND_RANGE = 50.0f;
constexpr float ENGAGED_RANGE = 8.0f;
constexpr float PILLAR_SLACK = 1.0f;
constexpr float PILLAR_PICKUP = 8.0f;
constexpr float PILLAR_REGRAB = 12.0f;
constexpr float PILLAR_MAX_OFF = 35.0f * static_cast<float>(M_PI) / 180.0f;
constexpr uint32 WORM_LONG_MS = 10000;

float TankDefensivePct(Player* tank)
{
    return tank->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_GUT_SPRAY, tank)) ? VD_TANK_SPRAYED_PCT
                                                                                      : VD_TANK_DEFENSIVE_PCT;
}

bool AbominationHits(VdState const& st, Player* bot, Player* member)
{
    for (Creature* abomination : Resolve(bot, st.abominations))
        if (abomination->GetVictim() == member)
            return true;

    return false;
}

bool LeadsOut(Creature* abomination, Position const& pillar, int8 side)
{
    float const aside = std::fabs(pillar.GetPositionX() - abomination->GetPositionX());
    float const out = (pillar.GetPositionY() - abomination->GetPositionY()) * static_cast<float>(side);
    return std::atan2(aside, out) <= PILLAR_MAX_OFF;
}

bool AwaitsAbomination(PlayerbotAI* botAI, Creature* valithria, Position const& stand, Creature* abomination)
{
    if (valithria->GetExactDist2d(abomination) > INBOUND_RANGE)
        return true;

    return stand.GetExactDist2d(abomination) <= TAUNT_RANGE - TANK_HOLD_SLACK && ClassTauntReady(botAI) &&
           botAI->GetBot()->IsWithinLOSInMap(abomination);
}
}

Creature* OwnedAbomination(VdState const& st, Player* bot)
{
    auto const itr = st.tank.find(bot->GetGUID());
    Creature* abomination = itr != st.tank.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    return abomination && abomination->IsAlive() ? abomination : nullptr;
}

bool HoldsAbomination(VdState const& st, Player* bot)
{
    Creature* abomination = OwnedAbomination(st, bot);
    return abomination && abomination->GetVictim() == bot;
}

void AssignAbominations(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    std::vector<ObjectGuid> lapsed;
    for (auto const& [holder, guid] : st.tank)
    {
        Creature* abomination = bot->GetMap()->GetCreature(guid);
        Player* member = ObjectAccessor::GetPlayer(*bot, holder);
        if (!abomination || !abomination->IsAlive() || !member || !member->IsAlive() ||
            !IccSameInstance(bot, member))
            lapsed.push_back(holder);
    }
    for (ObjectGuid const& holder : lapsed)
        st.tank.erase(holder);

    for (Creature* abomination : Resolve(bot, st.abominations))
    {
        bool owned = false;
        for (auto const& [holder, guid] : st.tank)
            owned = owned || guid == abomination->GetGUID();
        if (owned)
            continue;

        int8 const side = AddSideOf(st, abomination->GetGUID());
        auto const key = [&](Player* member)
        {
            int8 const memberSide = SideOf(st, member->GetGUID());
            return std::make_tuple(side && memberSide && memberSide != side, member->GetExactDist2d(abomination),
                                   member->GetGUID());
        };

        Player* best = nullptr;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || !IsTankPlayer(member) || Dreaming(member) || st.tank.count(member->GetGUID()))
                continue;

            if (!best || key(member) < key(best))
                best = member;
        }

        if (best)
            st.tank[best->GetGUID()] = abomination->GetGUID();
    }
}

void WatchAbominations(VdState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, AbominationWatch> kept;
    for (Creature* abomination : Resolve(bot, st.abominations))
    {
        auto const seen = st.watch.find(abomination->GetGUID());
        AbominationWatch watch = seen != st.watch.end() ? seen->second : AbominationWatch{now, false};
        uint32 const sprayId = sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_GUT_SPRAY, abomination);
        for (Player* member : members)
        {
            Aura const* spray = member->GetAura(sprayId, abomination->GetGUID());
            if (!spray)
                continue;

            uint32 const hitMs = now - static_cast<uint32>(spray->GetMaxDuration() - spray->GetDuration());
            if (static_cast<int32>(hitMs - watch.sprayMs) > 0)
                watch.sprayMs = hitMs;
        }

        Player* victim = abomination->GetVictim() ? abomination->GetVictim()->ToPlayer() : nullptr;
        watch.engaged = victim && IsTankPlayer(victim) &&
                        (watch.engaged || victim->GetExactDist2d(abomination) <= ENGAGED_RANGE);
        kept.emplace(abomination->GetGUID(), watch);
    }

    st.watch.swap(kept);
}

void WatchWorms(VdState& st, Player* bot, uint32 now)
{
    std::unordered_map<ObjectGuid, uint32> kept;
    for (Creature* add : Resolve(bot, st.adds))
    {
        Player* victim =
            add->GetEntry() == NPC_ROT_WORM && add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
        if (!victim || !IsTankPlayer(victim))
            continue;

        auto const since = st.wormBites.find(add->GetGUID());
        kept.emplace(add->GetGUID(), since != st.wormBites.end() ? since->second : now);
    }

    st.wormBites.swap(kept);
}

bool WormBitesLong(VdState const& st, ObjectGuid const& worm, uint32 now)
{
    auto const since = st.wormBites.find(worm);
    return since != st.wormBites.end() && getMSTimeDiff(since->second, now) > WORM_LONG_MS;
}

void UpdatePillarTanks(VdState& st, Creature* valithria, std::vector<Player*> const& members)
{
    std::unordered_set<ObjectGuid> kept;
    for (Player* member : members)
    {
        int8 const side = SideOf(st, member->GetGUID());
        Creature* abomination = side && IsDutyBot(member) ? OwnedAbomination(st, member) : nullptr;
        if (!abomination)
            continue;

        bool const holds = abomination->GetVictim() == member;
        float const gap = member->GetExactDist2d(abomination);
        bool const stays = st.atPillar.count(member->GetGUID())
                               ? holds || gap <= PILLAR_REGRAB
                               : holds && gap <= PILLAR_PICKUP &&
                                     LeadsOut(abomination, PillarStand(valithria, side), side);
        if (stays)
            kept.insert(member->GetGUID());
    }

    st.atPillar.swap(kept);
}

void CallHumanTank(VdState& st, Player* sender, std::vector<Player*> const& members, uint32 now)
{
    if (st.humanCallRan && getMSTimeDiff(st.humanCallMs, now) < HUMAN_CALL_CHECK_MS)
        return;

    st.humanCallRan = true;
    st.humanCallMs = now;
    for (Player* member : members)
    {
        if (IsDutyBot(member) || !IsTankPlayer(member) || member->GetHealthPct() >= TankDefensivePct(member) ||
            !AbominationHits(st, sender, member))
            continue;

        if (uint32 const spellId = ReadyTankDefensiveSpell(member, true, 0, 0))
            CallHumanTankDefensive(sender, member, spellId, 0, "you are low", "vd.humancall");
    }
}

Unit* GetVdTankTaunt(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot) || Dreaming(bot) || !ClassTauntReady(botAI))
        return nullptr;

    auto const reachable = [bot](Unit* unit)
    { return bot->GetExactDist(unit) <= TAUNT_RANGE && bot->IsWithinLOSInMap(unit); };

    Creature* abomination = OwnedAbomination(*st, bot);
    if (abomination && abomination->GetVictim() != bot && reachable(abomination))
        return abomination;

    auto const key = [bot](Creature* worm)
    { return std::make_tuple(!IsHealer(worm->GetVictim()->ToPlayer()), bot->GetExactDist(worm)); };
    Creature* best = nullptr;
    for (Creature* add : Resolve(bot, st->adds))
    {
        Player* victim = add->GetVictim() ? add->GetVictim()->ToPlayer() : nullptr;
        if (add->GetEntry() != NPC_ROT_WORM || !victim || IsTankPlayer(victim) || !reachable(add))
            continue;

        if (!best || key(add) < key(best))
            best = add;
    }

    return best;
}

bool GetVdTankStand(PlayerbotAI* botAI, Position& spot)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return false;

    int8 const side = SideOf(*st, bot->GetGUID());
    char const* why = "none";
    if (side && !Dreaming(bot) && !Kiting(*st, bot))
    {
        Creature* abomination = OwnedAbomination(*st, bot);
        char const* stand = "none";
        float slack = TANK_HOLD_SLACK;
        spot = SideStand(valithria, side);
        if (st->atPillar.count(bot->GetGUID()))
        {
            stand = "pillar";
            slack = PILLAR_SLACK;
            spot = PillarStand(valithria, side);
        }
        else if (abomination)
            stand = abomination->GetVictim() == bot                            ? "hold"
                    : AwaitsAbomination(botAI, valithria, spot, abomination) ? "wait"
                                                                               : "none";
        else if (!GetVdTarget(botAI))
        {
            stand = "idle";
            slack = TANK_IDLE_SLACK;
        }

        if (bot->GetExactDist2d(spot) > slack && !SpotInHazard(*st, bot, spot))
            why = stand;
    }

    NoteDerived(bot, "vd.stand", why);
    return std::strcmp(why, "none") != 0;
}

bool IsVdTankAnchored(PlayerbotAI* botAI)
{
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    int8 const side = st && IsDutyBot(bot) && IsTankPlayer(bot) ? SideOf(*st, bot->GetGUID()) : 0;
    if (!side || Dreaming(bot) || Kiting(*st, bot))
        return false;

    if (Creature* abomination = OwnedAbomination(*st, bot))
        return abomination->GetVictim() == bot || st->atPillar.count(bot->GetGUID()) ||
               AwaitsAbomination(botAI, valithria, SideStand(valithria, side), abomination);

    Unit* pick = GetVdTarget(botAI);
    return !pick || botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() != pick;
}

uint32 GetVdTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive() || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    if (bot->GetHealthPct() >= TankDefensivePct(bot) || !HoldsAbomination(*st, bot))
    {
        if (noteKind)
            NoteDerived(bot, noteKind, "idle");

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsVdTankDefensiveHeld(PlayerbotAI* botAI)
{
    return LiveState(botAI) && botAI->GetBot()->GetHealthPct() >= VD_TANK_LAST_RESORT_PCT;
}
}
