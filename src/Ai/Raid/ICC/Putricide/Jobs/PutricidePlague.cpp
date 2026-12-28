/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricidePlague.h"

#include <algorithm>
#include <iterator>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Item.h"
#include "ItemTemplate.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideDodge.h"
#include "PutricideStands.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccPutricide
{
namespace
{
constexpr uint32 PASS_TICK = 8;
constexpr uint32 RECEIVER_ELECT_TICK = 6;
constexpr float PASS_HEALTH_PCT = 50.0f;
constexpr uint32 SEARCHER_TICKS = 2;
constexpr int32 PASS_MIN_LEFT_MS = 3000;
constexpr float PASS_TOUCH = 1.5f;
constexpr float RECEIVER_WAIT = 12.0f;
constexpr float SOULSTONE_REACH = 28.0f;
constexpr uint32 SOULSTONE_ITEMS[] = {5232, 16892, 16893, 16895, 16896, 22116, 36895};
constexpr uint32 SOULSTONE_AURAS[] = {20707, 20762, 20763, 20764, 20765, 27239, 47883};

uint32 PlagueTick(Player* carrier)
{
    Aura const* aura = carrier->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_UNBOUND_PLAGUE, carrier));
    AuraEffect const* effect = aura ? aura->GetEffect(EFFECT_0) : nullptr;
    return effect ? effect->GetTickNumber() : 0;
}

bool ReceiverEligible(Player* member, PpState const& st, Unit* victim)
{
    ObjectGuid const guid = member->GetGUID();
    return IsDutyBot(member) && member != victim && !st.sick.count(guid) &&
           std::find(st.carriers.begin(), st.carriers.end(), guid) == st.carriers.end() &&
           !RiddenAbomination(member) && !IsVictimOf(st.clouds, guid) && !IsVictimOf(st.oozes, guid);
}

uint8 ReceiverRank(Player* member)
{
    if (IsTankPlayer(member))
        return 2;

    return PlayerbotAI::IsHeal(member) || PlayerbotAI::IsRanged(member) ? 0 : 1;
}

bool IsAnchoredCarrier(PpState const& st, Player* carrier)
{
    return IsTankHolder(carrier, st) || IsVictimOf(st.oozes, carrier->GetGUID()) || RiddenAbomination(carrier);
}

std::vector<Player*> OthersNear(Player* bot, float radius)
{
    std::vector<Player*> out;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->GetExactDist2d(bot) < radius)
            out.push_back(member);

    return out;
}

Player* FindIn(std::vector<Player*> const& members, ObjectGuid guid)
{
    auto const itr = std::find_if(members.begin(), members.end(),
                                  [guid](Player* member) { return member->GetGUID() == guid; });
    return itr != members.end() ? *itr : nullptr;
}

bool HasSoulstone(Unit* unit)
{
    return std::any_of(std::begin(SOULSTONE_AURAS), std::end(SOULSTONE_AURAS),
                       [unit](uint32 spellId) { return unit->HasAura(spellId); });
}

bool StoneWay(PpState const& st, Player* carrier)
{
    ObjectGuid const guid = carrier->GetGUID();
    return sPlayerbotAIConfig.IccPutricideSoulstone && !IsTankPlayer(carrier) && !st.mutated.count(guid) &&
           !IsAnchoredCarrier(st, carrier) && guid != st.driver.Get() && guid != st.waiter.Get();
}

bool Stoned(PpState const& st, Player* carrier) { return StoneWay(st, carrier) && HasSoulstone(carrier); }

bool StoneReady(Player* warlock)
{
    for (uint32 itemId : SOULSTONE_ITEMS)
    {
        Item* stone = warlock->GetItemByEntry(itemId);
        int32 const spellId = stone ? stone->GetTemplate()->Spells[0].SpellId : 0;
        if (spellId > 0 && !warlock->GetSpellHistory()->HasCooldown(static_cast<uint32>(spellId), itemId))
            return true;
    }

    return false;
}

bool StonerFits(Player* member, Player* carrier)
{
    return member->IsAlive() && member->getClass() == CLASS_WARLOCK && IsDutyBot(member) &&
           !RiddenAbomination(member) && member->GetExactDist2d(carrier) <= SOULSTONE_REACH &&
           member->IsWithinLOSInMap(carrier) && StoneReady(member);
}
}

void UpdateStoners(PpState& st, std::vector<Player*> const& members)
{
    for (auto itr = st.stoner.begin(); itr != st.stoner.end();)
    {
        bool const carrier = std::find(st.carriers.begin(), st.carriers.end(), itr->first) != st.carriers.end();
        itr = carrier ? std::next(itr) : st.stoner.erase(itr);
    }

    for (ObjectGuid const& guid : st.carriers)
    {
        Player* carrier = FindIn(members, guid);
        if (!carrier || !StoneWay(st, carrier) || HasSoulstone(carrier))
        {
            st.stoner.erase(guid);
            continue;
        }

        auto const held = st.stoner.find(guid);
        Player* kept = held != st.stoner.end() ? FindIn(members, held->second) : nullptr;
        if (kept && StonerFits(kept, carrier))
            continue;

        Player* pick = nullptr;
        for (Player* member : members)
            if (StonerFits(member, carrier) &&
                (!pick || member->GetExactDist2d(carrier) < pick->GetExactDist2d(carrier)))
                pick = member;

        if (pick)
            st.stoner[guid] = pick->GetGUID();
        else
            st.stoner.erase(guid);
    }
}

Player* GetPpSoulstoneTarget(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive())
        return nullptr;

    for (auto const& [carrierGuid, stonerGuid] : st->stoner)
        if (stonerGuid == bot->GetGUID())
            if (Player* carrier = MemberOf(bot, carrierGuid))
                if (!HasSoulstone(carrier))
                    return carrier;

    return nullptr;
}

void UpdateReceivers(PpState& st, Creature* boss, std::vector<Player*> const& members)
{
    for (auto itr = st.receiver.begin(); itr != st.receiver.end();)
    {
        bool const carrier = std::find(st.carriers.begin(), st.carriers.end(), itr->first) != st.carriers.end();
        itr = carrier ? std::next(itr) : st.receiver.erase(itr);
    }

    Unit* victim = boss->GetVictim();
    for (ObjectGuid const& guid : st.carriers)
    {
        Player* carrier = nullptr;
        for (Player* member : members)
            if (member->GetGUID() == guid)
                carrier = member;

        if (!carrier || !IsDutyBot(carrier) || PlagueTick(carrier) < RECEIVER_ELECT_TICK || Stoned(st, carrier))
        {
            st.receiver.erase(guid);
            continue;
        }

        auto const held = st.receiver.find(guid);
        if (held != st.receiver.end())
        {
            bool valid = false;
            for (Player* member : members)
                if (member->GetGUID() == held->second && ReceiverEligible(member, st, victim))
                    valid = true;

            if (valid)
                continue;
        }

        Player* pick = nullptr;
        for (Player* member : members)
        {
            if (member == carrier || !ReceiverEligible(member, st, victim))
                continue;

            auto const rank = [carrier](Player* player)
            { return std::make_tuple(ReceiverRank(player), player->GetExactDist2d(carrier), player->GetGUID()); };
            if (!pick || rank(member) < rank(pick))
                pick = member;
        }

        if (pick)
            st.receiver[guid] = pick->GetGUID();
        else
            st.receiver.erase(guid);
    }
}

bool PassDue(Player* carrier)
{
    Aura const* plague = carrier->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_UNBOUND_PLAGUE, carrier));
    AuraEffect const* searcher = carrier->GetAuraEffect(SPELL_PP_UNBOUND_SEARCHER, EFFECT_0);
    bool const due = PlagueTick(carrier) >= PASS_TICK || carrier->GetHealthPct() < PASS_HEALTH_PCT;
    return due && plague && plague->GetDuration() >= PASS_MIN_LEFT_MS && searcher &&
           searcher->GetTickNumber() >= SEARCHER_TICKS;
}

Player* ReceiveFrom(PpState const& st, Player* bot)
{
    for (auto const& [carrierGuid, receiverGuid] : st.receiver)
        if (receiverGuid == bot->GetGUID())
            if (Player* carrier = MemberOf(bot, carrierGuid))
            {
                bool const kites = KiteCloud(st, carrier) && !IsVictimOf(st.oozes, carrierGuid) &&
                                   !RiddenAbomination(carrier);
                if (!kites && PassDue(carrier))
                    return carrier;
            }

    return nullptr;
}

bool IsPpPlagueCarrier(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    return st && IsDutyBot(bot) && IsCarrier(*st, bot) && !RiddenAbomination(bot) && !KiteCloud(*st, bot) &&
           !IsTankHolder(bot, *st);
}

bool IsPpPlagueReceiving(PlayerbotAI* botAI)
{
    PpState const* st = LiveState(botAI);
    return st && ReceiveFrom(*st, botAI->GetBot());
}

bool GetPpPlagueWalk(PlayerbotAI* botAI, Position& spot, char const*& branch)
{
    Creature* boss = nullptr;
    PpState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    if (!IsPpPlagueCarrier(botAI))
    {
        Player* carrier = ReceiveFrom(*st, bot);
        if (!carrier)
            return false;

        float const distance = carrier->GetExactDist2d(bot);
        bool const waits = distance <= RECEIVER_WAIT && !bot->isMoving() && !IsAnchoredCarrier(*st, carrier);
        if (distance <= PASS_TOUCH || waits)
            return false;

        branch = "receive";
        spot = carrier->GetPosition();
        return true;
    }

    if (IsAnchoredCarrier(*st, bot))
        return false;

    bool const stoned = Stoned(*st, bot);
    if (stoned)
        branch = "stoned";

    auto const held = st->receiver.find(bot->GetGUID());
    Player* receiver = held != st->receiver.end() ? MemberOf(bot, held->second) : nullptr;
    if (receiver && !stoned && PassDue(bot))
    {
        float const distance = receiver->GetExactDist2d(bot);
        if (distance <= PASS_TOUCH)
            return false;

        branch = "pass";
        spot = receiver->GetPosition();
        return true;
    }

    std::vector<Player*> const neighbours = OthersNear(bot, PP_CARRIER_CLEAR);
    if (neighbours.empty())
        return false;

    std::vector<HazardCircle> circles;
    for (Player* member : MembersOnMap(bot))
        if (member != bot)
            circles.emplace_back(member->GetPosition(), PP_CARRIER_CLEAR + DODGE_MARGIN);

    std::vector<Hazard> hazards;
    FloorHazards(*st, getMSTime(), hazards);
    for (Hazard const& hazard : hazards)
        circles.emplace_back(hazard.at, hazard.radius + DODGE_TIGHT);

    Position anchor = boss->GetPosition();
    if (Stand const* stand = HeldStand(botAI))
        anchor = stand->spot;

    auto const accept = [](float x, float y) { return OnPpFloor(Position(x, y, ICC_PP_CENTER.GetPositionZ())); };
    spot = FindNearestPositionClearOfHazards(bot, circles, DODGE_SWEEP_RADIUS, 2.0f, PI_F / 8.0f, &anchor, accept);
    if (spot == Position())
        return false;

    branch = stoned ? "stoned" : "clear";
    return true;
}
}
