/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingRedirects.h"

#include <algorithm>
#include <iterator>
#include <tuple>
#include <unordered_set>

#include "Creature.h"
#include "LichKingSight.h"
#include "LichKingSpirits.h"
#include "LichKingStands.h"
#include "LichKingTargets.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidRedirectThreat.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 SPELL_MISDIRECTION = 34477;
constexpr int32 PROC_TAIL_MS = 1000;
constexpr uint32 REDIRECT_AGAIN_MS = 15000;
constexpr float SHOT_NEAR_SLACK = 1.0f;

bool WindowOpen(Player* hunter)
{
    if (hunter->HasAura(SPELL_MISDIRECTION))
        return true;

    Aura const* proc = hunter->GetAura(SPELL_MISDIRECTION_PROC);
    return proc && proc->GetDuration() > PROC_TAIL_MS;
}

bool Ready(Player* hunter)
{
    return hunter->HasSpell(SPELL_MISDIRECTION) && !hunter->GetSpellHistory()->HasCooldown(SPELL_MISDIRECTION);
}

bool InShot(Player* hunter, ObjectGuid const& guid)
{
    Unit* unit = FoeOf(hunter, guid);
    return unit && InReach(hunter, unit) &&
           hunter->GetExactDist2d(unit) > hunter->GetMeleeRange(unit) + SHOT_NEAR_SLACK &&
           InSight(hunter, hunter->GetPosition(), unit->GetPosition());
}

std::vector<RedirectDuty> DueRedirects(LkState const& st, Player* bot)
{
    std::vector<RedirectDuty> due;
    ObjectGuid const shamblingTank = ShamblingTank(st);
    if (shamblingTank)
        for (AddInfo const& add : st.adds)
            if (add.entry == NPC_LK_SHAMBLING_HORROR && add.emerged && add.inCombat &&
                !HumanTankHolds(bot, add.victim) && (add.victim != shamblingTank || !add.settled))
                due.push_back({add.guid, shamblingTank});

    for (SpiritInfo const& spirit : st.spirits)
    {
        auto const itr = st.spiritTank.find(spirit.guid);
        if (itr != st.spiritTank.end() && spirit.inCombat && !spirit.passive &&
            !HumanTankHolds(bot, spirit.victim) && (spirit.victim != itr->second || !spirit.settled))
            due.push_back({spirit.guid, itr->second});
    }

    return due;
}

ObjectGuid OwedTank(LkState const& st, Unit* unit)
{
    if (unit->GetEntry() == NPC_LK_SHAMBLING_HORROR)
        return ShamblingTank(st);

    auto const itr = st.spiritTank.find(unit->GetGUID());
    return itr != st.spiritTank.end() ? itr->second : ObjectGuid::Empty;
}
}

void AssignRedirects(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (!IsWinter(st.phase))
    {
        st.redirects.clear();
        st.redirected.clear();
        return;
    }

    std::vector<RedirectDuty> const due = DueRedirects(st, bot);
    std::unordered_set<ObjectGuid> taken;
    for (auto itr = st.redirects.begin(); itr != st.redirects.end();)
    {
        Player* hunter = PlayerOf(bot, itr->first);
        ObjectGuid const unit = itr->second.unit;
        bool const able = hunter && !UnableToAct(hunter);
        bool const open = able && WindowOpen(hunter);
        if (open)
            st.redirected.try_emplace(unit, now);

        bool const keep =
            open || (able && Ready(hunter) && InShot(hunter, unit) &&
                     std::any_of(due.begin(), due.end(), [&](RedirectDuty const& duty) { return duty.unit == unit; }));
        if (keep)
            taken.insert(unit);

        itr = keep ? std::next(itr) : st.redirects.erase(itr);
    }

    for (auto itr = st.redirected.begin(); itr != st.redirected.end();)
        itr = getMSTimeDiff(itr->second, now) < REDIRECT_AGAIN_MS ? std::next(itr) : st.redirected.erase(itr);

    for (RedirectDuty const& duty : due)
    {
        Player* tank = PlayerOf(bot, duty.tank);
        if (!tank || UnableToAct(tank) || taken.count(duty.unit) || st.redirected.count(duty.unit))
            continue;

        Player* best = nullptr;
        auto const rank = [&](Player* hunter)
        { return std::make_tuple(IsSphereGuard(st, hunter), hunter->GetExactDist2d(tank)); };
        for (Player* member : members)
            if (member->getClass() == CLASS_HUNTER && IsLkDutyBot(member) && !UnableToAct(member) &&
                !st.redirects.count(member->GetGUID()) && Ready(member) && InShot(member, duty.unit) &&
                (!best || rank(member) < rank(best)))
                best = member;

        if (best)
            st.redirects[best->GetGUID()] = duty;
    }
}

ObjectGuid OpenRedirectOn(LkState const& st, Player* bot)
{
    auto const itr = st.redirects.find(bot->GetGUID());
    return itr != st.redirects.end() && WindowOpen(bot) ? itr->second.unit : ObjectGuid::Empty;
}

Unit* RedirectPick(LkState const& st, Player* bot)
{
    ObjectGuid const unit = OpenRedirectOn(st, bot);
    return unit ? FoeOf(bot, unit) : nullptr;
}

Player* GetLkSpiritRedirectTank(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    uint8 const cls = bot->getClass();
    if (!st || !IsWinter(st->phase) || (cls != CLASS_HUNTER && cls != CLASS_ROGUE) || !IsLkDutyBot(bot) ||
        UnableToAct(bot))
        return nullptr;

    if (cls == CLASS_HUNTER)
    {
        auto const itr = st->redirects.find(bot->GetGUID());
        return itr != st->redirects.end() ? PlayerOf(bot, itr->second.tank) : nullptr;
    }

    Unit* pick = GetLkTarget(botAI);
    Unit* victim = pick ? pick->GetVictim() : nullptr;
    if (!victim || victim->GetGUID() != OwedTank(*st, pick) || !bot->IsWithinDistInMap(victim, TRICKS_RANGE))
        return nullptr;

    return victim->ToPlayer();
}

bool IsLkSpiritRedirectDue(PlayerbotAI* botAI)
{
    Player* tank = GetLkSpiritRedirectTank(botAI);
    char const* spell = botAI->GetBot()->getClass() == CLASS_ROGUE ? "tricks of the trade" : "misdirection";
    return tank && botAI->CanCastSpell(spell, tank);
}
}
