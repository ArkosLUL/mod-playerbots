/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RotfaceCommon.h"

#include <algorithm>
#include <cmath>

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RotfaceState.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccRotface
{
namespace
{
constexpr float LIVE_RANGE = 80.0f;
constexpr uint8 DEFAULT_OOZE_QUADRANT = 2;
}

bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

void NoteDerived(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IccSameInstance(bot, member))
            members.push_back(member);
    }

    return members;
}

Position RingPoint(float radius, float bearingDeg)
{
    float const angle = bearingDeg * PI_F / 180.0f;
    return Position(ICC_RF_CENTER.GetPositionX() + radius * std::cos(angle),
                    ICC_RF_CENTER.GetPositionY() + radius * std::sin(angle), ICC_RF_CENTER.GetPositionZ());
}

float BearingDeg(Position const& pos)
{
    float const angle = std::atan2(pos.GetPositionY() - ICC_RF_CENTER.GetPositionY(),
                                   pos.GetPositionX() - ICC_RF_CENTER.GetPositionX());
    float const deg = angle * 180.0f / PI_F;
    return deg < 0.0f ? deg + 360.0f : deg;
}

Position OozeSpotOf(uint8 quadrant) { return RingPoint(RF_KITE_RADIUS, 45.0f + 90.0f * quadrant); }

uint8 WantedOozeQuadrant(RfState const& st)
{
    return st.lastWetQuadrant >= 0 ? static_cast<uint8>((st.lastWetQuadrant + 2) % 4) : DEFAULT_OOZE_QUADRANT;
}

uint8 OozeQuadrant(RfState const& st)
{
    uint8 const held = st.oozeSpot;
    return held ? held - 1 : WantedOozeQuadrant(st);
}

Position OozeSpot(RfState const& st) { return OozeSpotOf(OozeQuadrant(st)); }

bool WetAt(RfState const& st, Position const& pos, float clearance)
{
    return std::any_of(st.wet.begin(), st.wet.end(),
                       [&](Wet const& wet) { return wet.at.GetExactDist2d(pos) < clearance; });
}

bool StickyAt(RfState const& st, Position const& pos, float clearance)
{
    return std::any_of(st.sticky.begin(), st.sticky.end(),
                       [&](Position const& puddle) { return puddle.GetExactDist2d(pos) < clearance; });
}

std::vector<Creature*> Resolve(Player* bot, std::vector<ObjectGuid> const& guids)
{
    std::vector<Creature*> units;
    for (ObjectGuid const& guid : guids)
    {
        Creature* unit = bot->GetMap()->GetCreature(guid);
        if (unit && unit->IsAlive() && unit->IsVisible())
            units.push_back(unit);
    }

    return units;
}

bool Bursting(Creature* ooze)
{
    return ooze->FindCurrentSpellBySpellId(SPELL_RF_UNSTABLE_OOZE_EXPLOSION) ||
           ooze->HasAura(SPELL_RF_UNSTABLE_OOZE_SUICIDE);
}

uint8 Stacks(Creature* ooze)
{
    Aura const* aura = ooze->GetAura(SPELL_RF_UNSTABLE_OOZE);
    return aura ? aura->GetStackAmount() : 0;
}

std::vector<Creature*> MergeableOozes(Player* bot, RfState const& st)
{
    std::vector<Creature*> oozes = Resolve(bot, st.bigOozes);
    oozes.erase(std::remove_if(oozes.begin(), oozes.end(), &Bursting), oozes.end());
    return oozes;
}

Creature* Nearest(Position const& from, std::vector<Creature*> const& units)
{
    Creature* best = nullptr;
    for (Creature* unit : units)
        if (!best || unit->GetExactDist2d(from) < best->GetExactDist2d(from))
            best = unit;

    return best;
}

Player* LittleOozeVictim(Creature* ooze)
{
    Unit* victim = ooze->GetVictim();
    return victim ? victim->ToPlayer() : nullptr;
}

bool Infected(Player* member, Creature* boss)
{
    return member->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_RF_MUTATED_INFECTION, boss));
}

Creature* RotfaceUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_ROTFACE)) : nullptr;
}

bool IsKiterBot(Player* bot, RfState const& st)
{
    ObjectGuid const kiter = st.kiter;
    return !kiter.IsEmpty() && kiter == bot->GetGUID();
}

bool IsCarrierBot(Player* bot, RfState const& st) { return st.carriers.count(bot->GetGUID()) != 0; }

Player* KiterOf(Player* bot, RfState const& st)
{
    ObjectGuid const guid = st.kiter;
    Player* kiter = guid.IsEmpty() ? nullptr : ObjectAccessor::FindPlayer(guid);
    return kiter && IccSameInstance(bot, kiter) ? kiter : nullptr;
}

bool IsRfLive(PlayerbotAI* botAI) { return GetRfBoss(botAI) != nullptr; }

Creature* GetRfBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetExactDist2d(ICC_RF_CENTER) > LIVE_RANGE)
        return nullptr;

    Creature* boss = RotfaceUnit(bot);
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}
}
