/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaTanks.h"

#include <cstring>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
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
constexpr float TANK_STAND_SLACK = 6.0f;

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
        spot = SideStand(valithria, side);
        if (bot->GetExactDist2d(spot) > TANK_STAND_SLACK && !SpotInHazard(*st, bot, spot))
            why = HoldsAbomination(*st, bot) ? "hold" : !GetVdTarget(botAI) ? "idle" : "none";
    }

    NoteDerived(bot, "vd.stand", why);
    return std::strcmp(why, "none") != 0;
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
