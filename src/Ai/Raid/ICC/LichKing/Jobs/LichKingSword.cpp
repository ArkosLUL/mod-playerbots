/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingSword.h"
#include "Group.h"
#include "GroupReference.h"
#include "LichKingFall.h"
#include "LichKingFrostmourne.h"
#include "LichKingHealers.h"
#include "LichKingInfest.h"
#include "LichKingWalks.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <cstring>
#include <unordered_set>
#include <utility>
#include <vector>

namespace IccLichKing
{
namespace
{
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint32 SWORD_STAY_MS = 42250;
constexpr uint32 RAISE_LAST_MS = 6000;
constexpr uint32 RAISE_SPARE_MS = 250;
constexpr float RAISE_RANGE = 30.0f;
constexpr float RISEN_PCT = 70.0f;
constexpr uint32 RISEN_MS = 10000;
constexpr uint32 BERSERK_MS = 900000;
constexpr uint32 TRIP_EVERY_MS = 107000;
constexpr uint32 WINTER_TRIP_MS = 76500;
constexpr uint32 QUAKE_TRIP_MS = 14000;
constexpr float WALK_HEAL_PCT = 95.0f;
constexpr uint32 CHANNEL_STAND_MS = 500;
constexpr char const* SHIELD = "power word: shield";

struct WalkHeal
{
    uint8 cls;
    char const* spell;
    bool stays;
};

constexpr WalkHeal WALK_HEALS[] = {
    {CLASS_PRIEST, "circle of healing", false}, {CLASS_PRIEST, "prayer of mending", true},
    {CLASS_PRIEST, SHIELD, true},               {CLASS_PRIEST, "renew", true},
    {CLASS_DRUID, "wild growth", true},         {CLASS_DRUID, "swiftmend", false},
    {CLASS_DRUID, "rejuvenation", true},        {CLASS_DRUID, "lifebloom", true},
    {CLASS_PALADIN, "holy shock", false},       {CLASS_PALADIN, "flash of light", false},
    {CLASS_SHAMAN, "riptide", true},
};

bool KnowsReadyRebirth(Player* druid)
{
    PlayerbotAI* ai = druid->getClass() == CLASS_DRUID && IsLkDutyBot(druid) ? GET_PLAYERBOT_AI(druid) : nullptr;
    uint32 const spellId = ai ? SpellIdOf(ai, "rebirth") : 0;
    return spellId && druid->HasSpell(spellId) && !druid->GetSpellHistory()->HasCooldown(spellId);
}

bool CanRaise(Player* druid)
{
    if (!druid->IsAlive() || druid->GetVehicle() || !InFrostmourne(druid) ||
        druid->HasUnitState(UNIT_STATE_STUNNED) || !KnowsReadyRebirth(druid))
        return false;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(SpellIdOf(GET_PLAYERBOT_AI(druid), "rebirth"));
    return info && CanPayFor(druid, info);
}

bool IsRaisable(Player* bot, Player* dead)
{
    return dead && !dead->IsAlive() && dead->getDeathState() == DeathState::Corpse && IccSameInstance(bot, dead) &&
           !dead->isResurrectRequested() &&
           (dead->HasPlayerFlag(PLAYER_FLAGS_GHOST) || !dead->GetUInt32Value(PLAYER_SELF_RES_SPELL));
}

bool InRaiseReach(Player* druid, Player* dead)
{
    return druid->GetExactDist2d(dead) <= RAISE_RANGE && druid->IsWithinLOSInMap(dead);
}

// the shared pick puts a player master before the dead tanks and healers
bool HidesTankOrHealer(PlayerbotAI* botAI, Player* pick)
{
    Player* bot = botAI->GetBot();
    Group* group = pick == botAI->GetMaster() ? bot->GetGroup() : nullptr;
    for (GroupReference* ref = group ? group->GetFirstMember() : nullptr; ref; ref = ref->next())
        if (Player* member = ref->GetSource();
            (IsLkTankPlayer(member) || IsLkHealer(member)) && IsRaisable(bot, member) && !IsLkFallBody(bot, member))
            return true;

    return false;
}

std::vector<Player*> DeadInside(LkState const& st, Player* bot)
{
    std::vector<Player*> dead;
    if (Group* group = bot->GetGroup())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            if (Player* member = ref->GetSource();
                member && !member->IsAlive() && st.wentIn.count(member->GetGUID()) &&
                IccSameInstance(bot, member) && InFrostmourne(member))
                dead.push_back(member);

    std::sort(dead.begin(), dead.end(),
              [](Player* a, Player* b)
              {
                  auto const rank = [](Player* player) { return IsLkHealer(player) ? 0 : IsLkTankPlayer(player) ? 1 : 2; };
                  return std::make_pair(rank(a), a->GetGUID()) < std::make_pair(rank(b), b->GetGUID());
              });
    return dead;
}

uint8 TripsAhead(LkState const& st)
{
    uint32 next = 0;
    if (st.harvestMs)
        next = st.harvestMs + TRIP_EVERY_MS;
    else if (st.quakeSecond)
        next = st.quakeMs + QUAKE_TRIP_MS;
    else if (st.phase == IccLichKingPhaseId::Winter2)
        next = st.winterMs + WINTER_TRIP_MS;
    else
        return 1;

    int32 const left = static_cast<int32>(st.pullMs + BERSERK_MS - next);
    return left < 0 ? 0 : static_cast<uint8>(1 + left / static_cast<int32>(TRIP_EVERY_MS));
}

void NoteRisen(LkState& st, std::vector<Player*> const& members, std::vector<Player*> const& dead, uint32 now)
{
    if (!st.fmInside)
    {
        st.wentIn.clear();
        st.swordDead.clear();
        st.risen.clear();
        return;
    }

    for (Player* member : members)
    {
        ObjectGuid const guid = member->GetGUID();
        if (InFrostmourne(member))
        {
            st.wentIn.insert(guid);
            if (st.swordDead.erase(guid))
                st.risen[guid] = now;
        }

        auto const itr = st.risen.find(guid);
        if (itr != st.risen.end() &&
            (member->GetHealthPct() >= RISEN_PCT || getMSTimeDiff(itr->second, now) > RISEN_MS))
            st.risen.erase(itr);
    }

    for (Player* body : dead)
    {
        st.swordDead.insert(body->GetGUID());
        st.risen.erase(body->GetGUID());
    }
}

Player* RisenInReach(LkState const& st, Player* bot)
{
    Player* lowest = nullptr;
    for (auto const& entry : st.risen)
        if (Player* member = PlayerOf(bot, entry.first); member && InFrostmourne(member) && InHealReach(bot, member) &&
                                                         (!lowest || member->GetHealthPct() < lowest->GetHealthPct()))
            lowest = member;

    return lowest;
}

std::vector<Player*> HurtInReach(LkState const& st, Player* bot, bool inside)
{
    std::vector<Player*> hurt;
    for (Player* member : LkMembersOnMap(bot))
        if (InFrostmourne(member) == inside && !IsTakenAway(member) && member->GetHealthPct() < WALK_HEAL_PCT &&
            InHealReach(bot, member))
            hurt.push_back(member);

    std::sort(hurt.begin(), hurt.end(),
              [&st](Player* a, Player* b)
              {
                  auto const rank = [&st](Player* player)
                  { return std::make_pair(!st.risen.count(player->GetGUID()), player->GetHealthPct()); };
                  return rank(a) < rank(b);
              });
    return hurt;
}

bool Holds(Player* member, Player* healer, WalkHeal const& heal, uint32 spellId)
{
    if (!heal.stays)
        return false;

    return std::strcmp(heal.spell, SHIELD) == 0 ? member->HasAura(SPELL_WEAKENED_SOUL)
                                                : member->HasAura(spellId, healer->GetGUID());
}
}

void AssignRaises(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    if (!st.heroic)
        return;

    st.rebirths = static_cast<uint8>(std::count_if(members.begin(), members.end(), &KnowsReadyRebirth));
    std::vector<Player*> bodies = st.fmInside ? DeadInside(st, bot) : std::vector<Player*>();
    NoteRisen(st, members, bodies, now);

    bool const open = st.fmInside && getMSTimeDiff(st.fmLandMs, now) + RAISE_LAST_MS < SWORD_STAY_MS;
    bodies.erase(std::remove_if(bodies.begin(), bodies.end(),
                                [&](Player* dead) { return !open || !IsRaisable(bot, dead); }),
                 bodies.end());

    std::vector<ObjectGuid> over;
    std::unordered_set<ObjectGuid> taken;
    for (auto const& [druid, dead] : st.raise)
    {
        Player* raiser = PlayerOf(bot, druid);
        auto const body = std::find_if(bodies.begin(), bodies.end(),
                                       [guid = dead](Player* player) { return player->GetGUID() == guid; });
        if (raiser && body != bodies.end() && CanRaise(raiser) && InRaiseReach(raiser, *body))
            taken.insert(dead);
        else
            over.push_back(druid);
    }

    for (ObjectGuid const& druid : over)
        st.raise.erase(druid);

    std::vector<Player*> druids;
    for (Player* member : members)
        if (!bodies.empty() && !st.raise.count(member->GetGUID()) && CanRaise(member))
            druids.push_back(member);

    std::sort(druids.begin(), druids.end(),
              [](Player* a, Player* b)
              {
                  auto const rank = [](Player* player) { return IsLkTankPlayer(player) ? 0 : IsLkHealer(player) ? 2 : 1; };
                  return std::make_pair(rank(a), a->GetGUID()) < std::make_pair(rank(b), b->GetGUID());
              });
    for (Player* dead : bodies)
    {
        if (taken.count(dead->GetGUID()))
            continue;

        auto const druid = std::find_if(druids.begin(), druids.end(),
                                        [dead](Player* member) { return InRaiseReach(member, dead); });
        if (druid == druids.end())
            continue;

        st.raise[(*druid)->GetGUID()] = dead->GetGUID();
        if ((*druid)->GetCurrentSpell(CURRENT_GENERIC_SPELL))
            GET_PLAYERBOT_AI(*druid)->RequestSpellInterrupt();

        druids.erase(druid);
    }
}

bool StandsToChannel(LateState const& st, PlayerbotAI* botAI, uint32 now)
{
    Player* bot = botAI->GetBot();
    Spell const* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    if (!channel)
        return false;

    uint32 const spellId = channel->m_spellInfo->Id;
    return (spellId == RaidCoverSpellId(botAI, RaidCover::DivineHymn) ||
            spellId == RaidCoverSpellId(botAI, RaidCover::Tranquility)) &&
           CanStandInSword(st, bot, CHANNEL_STAND_MS, now);
}

Player* GetLkRaise(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    LateState const* late = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !late)
        return nullptr;

    auto const itr = st->raise.find(bot->GetGUID());
    if (itr == st->raise.end() || !CanRaise(bot))
        return nullptr;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(SpellIdOf(botAI, "rebirth"));
    Player* dead = ObjectAccessor::GetPlayer(*bot, itr->second);
    if (!IsRaisable(bot, dead) || !InRaiseReach(bot, dead) || bot->GetSpellHistory()->HasGlobalCooldown(info) ||
        !CanStandInSword(*late, bot, info->CalcCastTime(bot) + RAISE_SPARE_MS, getMSTime()))
        return nullptr;

    return dead;
}

bool IsLkRebirthHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    if (!st || !st->heroic || botAI->GetBot()->getClass() != CLASS_DRUID)
        return false;

    if (st->fmInside)
        return true;

    // Frostmourne: he still reads as that phase for a second after the return
    if (st->phase != IccLichKingPhaseId::Two && st->phase != IccLichKingPhaseId::Winter2 &&
        st->phase != IccLichKingPhaseId::Three && st->phase != IccLichKingPhaseId::Frostmourne)
        return false;

    Unit* dead = botAI->GetAiObjectContext()->GetValue<Unit*>("party member to battle resurrect")->Get();
    Player* member = dead ? dead->ToPlayer() : nullptr;
    return member && !IsLkTankPlayer(member) && !IsLkHealer(member) && st->rebirths.Get() <= TripsAhead(*st) &&
           !HidesTankOrHealer(botAI, member);
}

Player* GetLkSwordHeal(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->heroic || !IsLkDutyBot(bot) || !IsLkHealer(bot) || !bot->IsAlive() || bot->GetVehicle() ||
        bot->HasUnitState(UNIT_STATE_STUNNED) || bot->IsNonMeleeSpellCast(false, false, true))
        return nullptr;

    bool const inside = InFrostmourne(bot);
    if (!inside && (UnableToAct(bot) || !IsLkHarvestDue(*st, getMSTime(), HARVEST_TOP_UP_MS)))
        return nullptr;

    if (!bot->isMoving())
        return inside && !IsLkLateWalkDue(botAI) ? RisenInReach(*st, bot) : nullptr;

    std::vector<Player*> const hurt = HurtInReach(*st, bot, inside);
    if (hurt.empty())
        return nullptr;

    for (WalkHeal const& heal : WALK_HEALS)
    {
        uint32 const id = heal.cls == bot->getClass() ? SpellIdOf(botAI, heal.spell) : 0;
        SpellInfo const* info = id ? KnownReady(bot, id) : nullptr;
        if (!info || bot->GetSpellHistory()->HasGlobalCooldown(info) || info->CalcCastTime(bot))
            continue;

        auto const target = std::find_if(hurt.begin(), hurt.end(),
                                         [&](Player* member) { return !Holds(member, bot, heal, id); });
        if (target == hurt.end() || !botAI->CanCastSpell(id, *target))
            continue;

        spellId = id;
        return *target;
    }

    return nullptr;
}

bool IsLkSwordChannelHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->heroic && st->fmInside && InFrostmourne(botAI->GetBot());
}
}
