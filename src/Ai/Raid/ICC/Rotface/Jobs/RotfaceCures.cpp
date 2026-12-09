/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceCures.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RotfaceHazards.h"
#include "RotfaceKite.h"
#include "RotfaceShields.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace IccRotface
{
namespace
{
constexpr float CURE_WALK_REACH = 25.0f;
constexpr float CURE_WALK_STEP_DEG = 20.0f;
constexpr int32 CURE_WALK_TRIES = 7;
constexpr uint32 SPELL_RF_CLEANSING_TOTEM = 8170;
constexpr char const* WATER_TOTEM_SWAPS[] = {"mana spring totem", "healing stream totem"};

bool MergeReady(RfState const& st, Player* carrier, Creature* boss)
{
    std::vector<Creature*> const bigs = MergeableOozes(carrier, st);
    if (!bigs.empty())
        return Nearest(carrier->GetPosition(), bigs)->GetExactDist2d(carrier) <= RF_MERGE_TOUCH;

    ObjectGuid partner;
    return LittleMergePartner(st, carrier, boss, partner);
}

using IcecrownHelpers::CanPayFor;

char const* ReadyCure(Player* member, Player* carrier, bool inReach = true)
{
    static char const* const priest[] = {"abolish disease", "cure disease"};
    static char const* const paladin[] = {"cleanse", "purify"};
    static char const* const shaman[] = {"cleanse spirit", "cure toxins"};

    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || !IsDutyBot(member) || !member->IsAlive() || member->HasUnitState(UNIT_STATE_LOST_CONTROL) ||
        member->HasUnitFlag(UNIT_FLAG_SILENCED) ||
        (inReach && (member->GetExactDist(carrier) > RF_DISPEL_RANGE || !member->IsWithinLOSInMap(carrier))))
        return nullptr;

    char const* const* names = nullptr;
    switch (member->getClass())
    {
        case CLASS_PRIEST:
            names = priest;
            break;
        case CLASS_PALADIN:
            names = paladin;
            break;
        case CLASS_SHAMAN:
            names = shaman;
            break;
        default:
            return nullptr;
    }

    for (size_t i = 0; i < 2; ++i)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", names[i])->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) && CanPayFor(member, info) &&
            info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK)
            return names[i];
    }

    return nullptr;
}

bool CanWalkToCure(RfState const& st, Player* member, Player* carrier)
{
    if (member->GetGUID() == st.holder || member->GetGUID() == st.taker.Get() || IsKiterBot(member, st) ||
        IsCarrierBot(member, st))
        return false;

    return std::none_of(st.dispel.Raw().begin(), st.dispel.Raw().end(), [&](auto const& duty)
                        { return duty.second == member->GetGUID() && duty.first != carrier->GetGUID(); });
}

bool DpsKiterTowing(Player* member, RfState const& st)
{
    Creature* ooze = nullptr;
    return IsKiterBot(member, st) && !IsTankPlayer(member) && ModeOf(member, st, ooze) == KiteMode::Run;
}

bool FirstCarrierAway(RfState const& st, Player* carrier, Creature* boss, std::vector<Player*> const& members)
{
    if (!st.littleOozes.empty() || !MergeableOozes(carrier, st).empty() ||
        (IsDutyBot(carrier) && carrier->GetExactDist2d(OozeSpot(st)) > RF_STAND_UNPARK))
        return false;

    ObjectGuid const kiter = st.kiter;
    return std::none_of(members.begin(), members.end(),
                        [&](Player* other)
                        {
                            return other != carrier && other->IsAlive() &&
                                   (Infected(other, boss) || (other->GetGUID() != kiter &&
                                                              other->GetExactDist2d(carrier) < RF_STRAY_CLEAR));
                        });
}

bool StrayNear(RfState const& st, Player* carrier)
{
    if (IsKiterBot(carrier, st))
        return false;

    std::vector<Creature*> const strays = StrayLittleOozes(carrier, st);
    return std::any_of(strays.begin(), strays.end(),
                       [carrier](Creature* ooze) { return ooze->GetExactDist2d(carrier) < RF_STRAY_CLEAR; });
}
}

void UpdateDispel(RfState& st, std::vector<Player*> const& members, Creature* boss, uint32 now)
{
    std::unordered_set<ObjectGuid> ready;
    for (Player* member : members)
        if (Infected(member, boss) && !StrayNear(st, member) &&
            ((MergeReady(st, member, boss) && !CureWaitsForShield(st, member, now)) || DpsKiterTowing(member, st) ||
             FirstCarrierAway(st, member, boss, members) || member->GetHealthPct() < RF_DISPEL_EMERGENCY_PCT))
            ready.insert(member->GetGUID());

    for (auto itr = st.dispel.begin(); itr != st.dispel.end();)
        itr = ready.count(itr->first) ? std::next(itr) : st.dispel.erase(itr);

    auto const nearest = [&](Player* carrier, bool inReach)
    {
        Player* best = nullptr;
        for (Player* member : members)
            if (ReadyCure(member, carrier, inReach) && (inReach || CanWalkToCure(st, member, carrier)) &&
                (!best || member->GetExactDist(carrier) < best->GetExactDist(carrier)))
                best = member;

        return best;
    };

    for (Player* carrier : members)
    {
        if (!ready.count(carrier->GetGUID()))
            continue;

        auto const held = st.dispel.find(carrier->GetGUID());
        Player* current = held != st.dispel.end() ? ObjectAccessor::FindPlayer(held->second) : nullptr;
        if (current && (!IccSameInstance(carrier, current) || !ReadyCure(current, carrier, false)))
            current = nullptr;

        if (current && ReadyCure(current, carrier))
            continue;

        Player* best = nearest(carrier, true);
        if (!best && current && CanWalkToCure(st, current, carrier))
            continue;

        if (!best)
            best = nearest(carrier, false);

        if (best)
            st.dispel[carrier->GetGUID()] = best->GetGUID();
        else
            st.dispel.erase(carrier->GetGUID());
    }

    st.cureWalk.clear();
    for (auto const& [carrierGuid, curerGuid] : st.dispel.Raw())
    {
        Player* carrier = ObjectAccessor::FindPlayer(carrierGuid);
        Player* curer = ObjectAccessor::FindPlayer(curerGuid);
        if (carrier && curer && IccSameInstance(carrier, curer) && !ReadyCure(curer, carrier))
            st.cureWalk[curerGuid] = carrierGuid;
    }
}

Player* GetRfDispelTarget(PlayerbotAI* botAI, char const*& spell)
{
    RfState const* st = LiveState(botAI);
    if (!st)
        return nullptr;

    Player* bot = botAI->GetBot();
    for (auto const& [carrierGuid, dispeller] : st->dispel.Raw())
    {
        if (dispeller != bot->GetGUID())
            continue;

        Player* carrier = ObjectAccessor::FindPlayer(carrierGuid);
        if (!carrier || !IccSameInstance(bot, carrier))
            continue;

        spell = ReadyCure(bot, carrier);
        if (spell)
            return carrier;
    }

    return nullptr;
}

bool GetRfCureWalk(PlayerbotAI* botAI, Position& spot)
{
    Creature* boss = nullptr;
    RfState const* st = LiveState(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !bot->IsAlive())
        return false;

    auto const duty = st->cureWalk.find(bot->GetGUID());
    if (duty == st->cureWalk.end())
        return false;

    Player* carrier = ObjectAccessor::FindPlayer(duty->second);
    if (!carrier || !IccSameInstance(bot, carrier) || ReadyCure(bot, carrier) || !ReadyCure(bot, carrier, false))
        return false;

    std::vector<Hazard> const& hazards = HazardsFor(botAI, *st);
    float const base = carrier->GetAngle(bot);
    for (int32 tried = 0; tried < CURE_WALK_TRIES; ++tried)
    {
        float const swing =
            static_cast<float>((tried + 1) / 2) * (tried % 2 ? 1.0f : -1.0f) * CURE_WALK_STEP_DEG * PI_F / 180.0f;
        Position const at(carrier->GetPositionX() + CURE_WALK_REACH * std::cos(base + swing),
                          carrier->GetPositionY() + CURE_WALK_REACH * std::sin(base + swing),
                          ICC_RF_CENTER.GetPositionZ());
        if (at.GetExactDist2d(ICC_RF_CENTER) > RF_ROOM_RADIUS ||
            !ClearOfSpray(*st, boss, at.GetPositionX(), at.GetPositionY(), SPRAY_MARGIN) ||
            std::any_of(hazards.begin(), hazards.end(), [&at](Hazard const& hazard)
                        { return hazard.at.GetExactDist2d(at) < hazard.radius + DODGE_MARGIN; }))
            continue;

        spot = at;
        return true;
    }

    return false;
}

bool IsRfCureWalkHeld(PlayerbotAI* botAI)
{
    RfState const* st = LiveState(botAI);
    return st && st->cureWalk.count(botAI->GetBot()->GetGUID());
}

char const* GetRfTotemSwap(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_SHAMAN || !IsDutyBot(bot) || !IsRfLive(botAI))
        return nullptr;

    ObjectGuid const guid = bot->m_SummonSlot[SUMMON_SLOT_TOTEM_WATER];
    Creature* totem = guid.IsEmpty() ? nullptr : bot->GetMap()->GetCreature(guid);
    if (!totem || totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) != SPELL_RF_CLEANSING_TOTEM)
        return nullptr;

    for (char const* name : WATER_TOTEM_SWAPS)
        if (botAI->CanCastSpell(name, bot))
            return name;

    return nullptr;
}
}
