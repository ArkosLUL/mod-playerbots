/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingControl.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "DBCStructure.h"
#include "ICCSharedHelpers.h"
#include "LichKingClock.h"
#include "LichKingStands.h"
#include "LichKingWalks.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr int32 STUN_NEXT_MS = 500;
constexpr uint32 STUN_STALE_MS = 1500;
constexpr uint32 STUN_RETRY_MS = 2000;
constexpr size_t CAST_STUNNERS = 2;
constexpr uint32 WAY_IN_MS = 14000;
constexpr uint32 WAY_OUT_MS = 12000;
constexpr uint32 WAY_ROUND_MS = 8000;
constexpr uint32 WAY_OUT_NEAR_MS = 34000;
constexpr uint32 CROSSING_MS = 5000;
constexpr uint32 CROSSING_STEP_MS = 1000;
constexpr uint32 SPELL_GNAW = 47481;
constexpr uint32 SPELL_INTIMIDATION = 19577;
constexpr uint32 SPELL_INTIMIDATION_STUN = 24394;
constexpr float MELEE_SPELL_RANGE = 5.0f;
constexpr uint32 SHOT_FLIGHT_MS = 1500;
constexpr uint32 SPELL_INFERNO_STUN = 22703;
constexpr uint32 ITEM_INFERNAL_STONE = 5565;
constexpr float INFERNO_LEAD_MAX = 5.0f;
constexpr uint32 WINTER_BREAK_MS = 2500;
constexpr float WINTER_BREAK_R = 45.0f;

Position InfernoSpot(Unit* target)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_LK_INFERNO);
    float const castSec = info ? static_cast<float>(info->CalcCastTime()) / 1000.0f : 0.0f;
    float const lead = target->isMoving() ? std::min(target->GetSpeed(MOVE_RUN) * castSec, INFERNO_LEAD_MAX) : 0.0f;
    float const facing = target->GetOrientation();
    return Position(target->GetPositionX() + lead * std::cos(facing), target->GetPositionY() + lead * std::sin(facing),
                    IccLichKingInFrostmourne(target) ? FM_FLOOR_Z : FLOOR_Z);
}

enum class StunNeed : uint8
{
    None,
    Cast,
    Chain
};

struct ControlSpell
{
    uint8 cls;
    char const* name;
    bool frontal;
};

constexpr ControlSpell HAMMER = {CLASS_PALADIN, "hammer of justice", false};

constexpr ControlSpell SINGLE_STUNS[] = {
    HAMMER,
    {CLASS_WARRIOR, "concussion blow", false},
    {CLASS_DRUID, "bash", false},
    {CLASS_ROGUE, "kidney shot", false},
};

constexpr ControlSpell AREA_STUNS[] = {
    {CLASS_WARRIOR, "shockwave", true},   {CLASS_PALADIN, "holy wrath", false},
    {CLASS_WARLOCK, "shadowfury", false}, {0, "war stomp", false},
};

constexpr ControlSpell SLOW_SPELLS[] = {
    {CLASS_DEATH_KNIGHT, "chains of ice", false}, {CLASS_MAGE, "slow", false},
    {CLASS_HUNTER, "concussive shot", false},     {CLASS_SHAMAN, "frost shock", false},
    {CLASS_WARLOCK, "curse of exhaustion", false}, {CLASS_WARRIOR, "hamstring", false},
    {CLASS_HUNTER, "wing clip", false},           {CLASS_MAGE, "frostbolt", false},
    {CLASS_WARRIOR, "piercing howl", false},
};

bool InReach(Player* member, Unit* target, SpellInfo const* info, bool frontal)
{
    float const maxRange = member->GetSpellMaxRangeForTarget(target, info);
    if (maxRange <= 0.1f)
    {
        float const radius = info->Effects[EFFECT_0].CalcRadius(member);
        return radius > 0.0f && member->IsWithinDist(target, radius) &&
               (!frontal || member->HasInArc(static_cast<float>(M_PI) / 2.0f, target));
    }

    float const minRange = member->GetSpellMinRangeForTarget(target, info);
    bool const inReach = maxRange <= MELEE_SPELL_RANGE ? member->IsWithinMeleeRange(target)
                                                       : member->IsWithinCombatRange(target, maxRange);
    if (!inReach)
        return false;

    if (info->RangeEntry && (info->RangeEntry->Flags & SPELL_RANGE_RANGED))
        return !member->IsWithinRange(target, minRange + member->GetMeleeRange(target));

    return !(minRange > 0.0f && member->IsWithinCombatRange(target, minRange));
}

bool StunLands(Unit* target, SpellInfo const* info)
{
    return !target->IsImmunedToSpell(info) &&
           target->GetDiminishing(GetDiminishingReturnsGroupForSpell(info, false)) < DIMINISHING_LEVEL_IMMUNE;
}

uint32 ReadyControl(PlayerbotAI* ai, Player* member, Unit* target, ControlSpell const& entry, bool stun, bool now,
                    bool instant)
{
    if (entry.cls && entry.cls != member->getClass())
        return 0;

    uint32 const spellId = SpellIdOf(ai, entry.name);
    SpellInfo const* info = KnownReady(member, spellId);
    if (!info || (instant && info->Speed > 0.0f) || (stun && !StunLands(target, info)) ||
        (!stun && target->IsImmunedToSpell(info)) ||
        (info->NeedsComboPoints() && !member->GetComboPoints(target)) ||
        !InReach(member, target, info, entry.frontal) || !member->IsWithinLOSInMap(target) ||
        (now && !ai->CanCastSpell(spellId, target)))
        return 0;

    return spellId;
}

template <size_t N>
uint32 ReadyAmong(ControlSpell const (&spells)[N], PlayerbotAI* ai, Player* member, Unit* target, bool stun, bool now,
                  bool instant)
{
    for (ControlSpell const& entry : spells)
        if (uint32 const spellId = ReadyControl(ai, member, target, entry, stun, now, instant))
            return spellId;

    return 0;
}

uint32 ReadyIntimidation(PlayerbotAI* ai, Player* member, Unit* target, bool now)
{
    Pet* pet = member->GetPet();
    SpellInfo const* info = KnownReady(member, SPELL_INTIMIDATION);
    SpellInfo const* stun = sSpellMgr->GetSpellInfo(SPELL_INTIMIDATION_STUN);
    if (!pet || !pet->IsAlive() || !info || !stun || !pet->IsWithinMeleeRange(target) || !StunLands(target, stun) ||
        (now && !ai->CanCastSpell(SPELL_INTIMIDATION, pet)))
        return 0;

    return SPELL_INTIMIDATION;
}

uint32 ReadyGnaw(Player* member, Unit* target)
{
    Guardian* ghoul = member->GetGuardianPet();
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_GNAW);
    if (!ghoul || !ghoul->IsAlive() || !info || !ghoul->HasSpell(SPELL_GNAW) || ghoul->GetSpellHistory()->HasCooldown(SPELL_GNAW) ||
        ghoul->HasUnitState(UNIT_STATE_CASTING) || !ghoul->IsWithinMeleeRange(target) || !StunLands(target, info))
        return 0;

    return SPELL_GNAW;
}

uint32 ReadyPetStun(PlayerbotAI* ai, Player* member, Unit* target, bool now, bool chain)
{
    if (chain && member->getClass() == CLASS_HUNTER)
        return ReadyIntimidation(ai, member, target, now);

    return member->getClass() == CLASS_DEATH_KNIGHT ? ReadyGnaw(member, target) : 0;
}

uint32 ReadyStun(Player* member, Unit* target, bool now, bool chain)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    if (uint32 const spellId = ReadyAmong(SINGLE_STUNS, ai, member, target, true, now, !chain))
        return spellId;

    if (uint32 const spellId = ReadyAmong(AREA_STUNS, ai, member, target, true, now, !chain))
        return spellId;

    return ReadyPetStun(ai, member, target, now, chain);
}

uint32 GcdLeftMs(Player* member, uint32 spellId)
{
    SpellInfo const* info = spellId == SPELL_GNAW ? nullptr : sSpellMgr->GetSpellInfo(spellId);
    return info ? member->GetSpellHistory()->GetRemainingGlobalCooldown(info) : 0;
}

bool Casting(Player* member)
{
    Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return (spell && spell->getState() == SPELL_STATE_PREPARING) || member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
}

void BreakCast(Player* member)
{
    if (Casting(member))
        if (PlayerbotAI* ai = GET_PLAYERBOT_AI(member))
            ai->RequestSpellInterrupt();
}

int32 StunRemainingMs(Unit* unit)
{
    int32 longest = 0;
    for (auto const& entry : unit->GetAppliedAuras())
    {
        Aura const* aura = entry.second->GetBase();
        if (aura->GetSpellInfo()->GetAllEffectsMechanicMask() & (1ull << MECHANIC_STUN))
            longest = std::max(longest, aura->GetDuration());
    }

    return longest;
}

uint32 TranquilizeKnown(Player* hunter, Unit* add)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(hunter);
    if (!ai || hunter->getClass() != CLASS_HUNTER)
        return 0;

    uint32 const spellId = SpellIdOf(ai, "tranquilizing shot");
    SpellInfo const* info = KnownReady(hunter, spellId);
    if (!info || !InReach(hunter, add, info, false) || !hunter->IsWithinLOSInMap(add))
        return 0;

    return spellId;
}

uint32 TranquilizeFor(Player* hunter, Unit* add)
{
    uint32 const spellId = TranquilizeKnown(hunter, add);
    PlayerbotAI* ai = spellId ? GET_PLAYERBOT_AI(hunter) : nullptr;
    return ai && ai->CanCastSpell(spellId, add) ? spellId : 0;
}

bool JustShot(Player* hunter)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(hunter);
    uint32 const spellId = ai ? SpellIdOf(ai, "tranquilizing shot") : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && info->RecoveryTime &&
           hunter->GetSpellHistory()->GetRemainingCooldown(info) + SHOT_FLIGHT_MS > info->RecoveryTime;
}

bool WantsTranquilize(AddInfo const& add) { return add.inCombat && (add.enraged || add.enraging); }

bool Tranquilized(LkState const& st, ObjectGuid const& guid)
{
    for (auto const& entry : st.tranq)
        if (entry.second == guid)
            return true;

    return false;
}

Position SpotAhead(LkState const& st, Player* member, uint32 ms)
{
    Position spot = member->GetPosition();
    float const run = member->GetSpeed(MOVE_RUN) * static_cast<float>(ms) / 1000.0f;
    LkBotState const* bs = BotOf(st, member);
    if (bs && bs->walk != WalkKind::None && !bs->walkParked)
        return Toward(spot, bs->walkSpot, std::min(run, spot.GetExactDist2d(bs->walkSpot)));

    if (member->isMoving())
        spot.RelocatePolarOffset(0.0f, run);

    return spot;
}

bool ShockwaveCatches(LkState const& st, Player* bot, AddInfo const& add, std::vector<Player*> const& members,
                      uint32 ms)
{
    Unit* victim = add.victim ? ObjectAccessor::GetUnit(*bot, add.victim) : nullptr;
    if (!victim)
        return false;

    Position const from = victim->GetPosition();
    Position const to = victim->IsPlayer() ? SpotAhead(st, victim->ToPlayer(), ms) : from;
    return std::any_of(members.begin(), members.end(), [&](Player* member)
                       {
                           if (member == victim)
                               return false;

                           Position const spot = SpotAhead(st, member, ms);
                           return InShockwave(add.pos, from, spot) || InShockwave(add.pos, to, spot);
                       });
}

bool RaidCrosses(LkState const& st, Player* bot, AddInfo const& add, std::vector<Player*> const& members)
{
    for (uint32 ms = 0; ms <= CROSSING_MS; ms += CROSSING_STEP_MS)
        if (ShockwaveCatches(st, bot, add, members, ms))
            return true;

    return false;
}

bool IsStunner(LkState const& st, Player* member)
{
    return IsLkDutyBot(member) && !UnableToAct(member) && member->GetGUID() != st.holder;
}

bool ShockwaveStunDue(LkState const& st, uint32 now)
{
    return st.phase == IccLichKingPhaseId::One || IsWinter(st.phase) ||
           (st.quakeMs && getMSTimeDiff(st.quakeMs, now) < WAY_IN_MS);
}

bool RaidWalks(LkState const& st, uint32 now)
{
    auto const within = [&](uint32 sinceMs, uint32 spanMs) { return sinceMs && getMSTimeDiff(sinceMs, now) < spanMs; };
    bool const steps = within(st.out.leftMs, WAY_OUT_MS) ||
                       std::any_of(std::begin(st.ring), std::end(st.ring),
                                   [&](RingPlace const& place) { return within(place.stepMs, WAY_ROUND_MS); });
    return (st.phase == IccLichKingPhaseId::One && steps) ||
           (IsWinter(st.phase) && within(st.winterMs, WAY_OUT_MS)) || within(st.quakeMs, WAY_IN_MS);
}

bool WayOutNear(LkState const& st, Creature* boss, uint32 now)
{
    return st.phase == IccLichKingPhaseId::One && !(st.winters & WINTER_FIRST) &&
           SeventyInMs(st, boss->GetHealthPct(), now) <= WAY_OUT_NEAR_MS;
}

StunNeed NeedOf(LkState const& st, Player* bot, AddInfo const& add, std::vector<Player*> const& members, uint32 now)
{
    if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.inCombat)
        return StunNeed::None;

    if (add.enraging ||
        (add.shocking && ShockwaveStunDue(st, now) && ShockwaveCatches(st, bot, add, members, add.castLeftMs)))
        return StunNeed::Cast;

    return add.frenzied || (add.enraged && !Tranquilized(st, add.guid)) ? StunNeed::Chain : StunNeed::None;
}
}

void AssignTranquilize(LkState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> hunters;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->getClass() == CLASS_HUNTER && !UnableToAct(member))
            hunters.push_back(member);

    std::sort(hunters.begin(), hunters.end(), IccGuidLess());
    std::unordered_map<ObjectGuid, ObjectGuid> previous;
    previous.swap(st.tranq);
    if (hunters.empty())
        return;

    std::unordered_set<ObjectGuid> busy;
    std::unordered_set<ObjectGuid> covered;
    for (bool const keep : {true, false})
        for (AddInfo const& add : st.adds)
        {
            Creature* unit = WantsTranquilize(add) && !covered.count(add.guid)
                                 ? ObjectAccessor::GetCreature(*hunters.front(), add.guid)
                                 : nullptr;
            if (!unit)
                continue;

            Player* best = nullptr;
            bool fired = false;
            for (Player* hunter : hunters)
            {
                auto const was = previous.find(hunter->GetGUID());
                if (busy.count(hunter->GetGUID()) || (keep && (was == previous.end() || was->second != add.guid)))
                    continue;

                if (keep && JustShot(hunter))
                {
                    best = hunter;
                    fired = true;
                    break;
                }

                if (TranquilizeKnown(hunter, unit) &&
                    (!best || hunter->GetExactDist(unit) < best->GetExactDist(unit)))
                    best = hunter;
            }

            if (!best)
                continue;

            busy.insert(best->GetGUID());
            covered.insert(add.guid);
            st.tranq[best->GetGUID()] = add.guid;
            if (add.enraged && !fired)
                BreakCast(best);
        }
}

void AssignAddHunters(LkState& st, Creature* boss, std::vector<Player*> const& members)
{
    std::unordered_map<ObjectGuid, ObjectGuid> previous;
    previous.swap(st.addHunter);
    if (st.phase != IccLichKingPhaseId::One || !boss->IsInCombat())
        return;

    std::vector<Player*> hunters;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->getClass() == CLASS_HUNTER && !UnableToAct(member))
            hunters.push_back(member);

    std::sort(hunters.begin(), hunters.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> busy;
    std::unordered_set<ObjectGuid> covered;
    for (bool const keep : {true, false})
        for (AddInfo const& add : st.adds)
        {
            if (add.entry != NPC_LK_SHAMBLING_HORROR || covered.count(add.guid))
                continue;

            Player* best = nullptr;
            for (Player* hunter : hunters)
            {
                auto const was = previous.find(hunter->GetGUID());
                if (busy.count(hunter->GetGUID()) || (keep && (was == previous.end() || was->second != add.guid)))
                    continue;

                if (!best || hunter->GetExactDist2d(add.pos) < best->GetExactDist2d(add.pos))
                    best = hunter;
            }

            if (!best)
                continue;

            busy.insert(best->GetGUID());
            covered.insert(add.guid);
            st.addHunter[best->GetGUID()] = add.guid;
        }
}

Spell* LkStunnableCast(Unit* add)
{
    for (uint32 const spellId : {SPELL_LK_SHAMBLING_ENRAGE, SPELL_LK_SHAMBLING_SHOCKWAVE})
        if (Spell* cast = add->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(spellId, add)))
            return cast;

    return nullptr;
}

bool Shockwaving(Unit* shambling)
{
    return shambling->FindCurrentSpellBySpellId(
               sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SHAMBLING_SHOCKWAVE, shambling)) != nullptr;
}

void AssignStunKeeper(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    bool const due = ShockwaveStunDue(st, now);
    Player* keeper = nullptr;
    auto best = std::make_tuple(true, true, 0.0f, ObjectGuid::Empty);
    for (AddInfo const& add : st.adds)
    {
        Creature* unit = due && add.entry == NPC_LK_SHAMBLING_HORROR && add.inCombat
                             ? ObjectAccessor::GetCreature(*bot, add.guid)
                             : nullptr;
        if (!unit || !unit->IsAlive())
            continue;

        for (Player* member : members)
        {
            if (!IsStunner(st, member) || PlayerbotAI::IsRanged(member) ||
                !ReadyAmong(SINGLE_STUNS, GET_PLAYERBOT_AI(member), member, unit, true, false, true))
                continue;

            auto const rank = std::make_tuple(member->GetGUID() != st.stunKeeper.Get(), member->GetGUID() != add.victim,
                                              member->GetExactDist2d(add.pos), member->GetGUID());
            if (keeper && !(rank < best))
                continue;

            keeper = member;
            best = rank;
        }
    }

    st.stunKeeper = keeper ? keeper->GetGUID() : ObjectGuid::Empty;
}

void AssignStuns(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, StunNeed> needs;
    for (AddInfo const& add : st.adds)
        if (StunNeed const need = NeedOf(st, bot, add, members, now); need != StunNeed::None)
            needs[add.guid] = need;

    std::vector<ObjectGuid> dropped;
    for (auto const& [stunner, guid] : st.stun)
    {
        Player* member = PlayerOf(bot, stunner);
        auto const need = needs.find(guid);
        Creature* unit = need != needs.end() ? ObjectAccessor::GetCreature(*bot, guid) : nullptr;
        auto const since = st.stunSince.find(stunner);
        bool const stale = since == st.stunSince.end() || getMSTimeDiff(since->second, now) > STUN_STALE_MS;
        if (!member || !unit || StunRemainingMs(unit) >= STUN_NEXT_MS || stale ||
            !ReadyStun(member, unit, false, need->second == StunNeed::Chain))
        {
            dropped.push_back(stunner);
            if (stale)
                st.stunTried[stunner] = now;
        }
    }

    for (ObjectGuid const& guid : dropped)
    {
        st.stun.erase(guid);
        st.stunSince.erase(guid);
    }

    if (needs.empty())
        return;

    bool const walks = RaidWalks(st, now);
    bool const furyKept = walks || WayOutNear(st, boss, now);
    std::vector<Player*> stunners;
    for (Player* member : members)
        if (IsStunner(st, member))
            stunners.push_back(member);

    struct Pick
    {
        Player* member;
        bool healer;
        bool casting;
        uint32 waitMs;
    };

    for (AddInfo const& add : st.adds)
    {
        auto const need = needs.find(add.guid);
        Creature* unit = need != needs.end() ? ObjectAccessor::GetCreature(*bot, add.guid) : nullptr;
        if (!unit || StunRemainingMs(unit) >= STUN_NEXT_MS)
            continue;

        bool const cast = need->second == StunNeed::Cast;
        bool const shockwave = cast && add.shocking;
        size_t const want = cast ? CAST_STUNNERS : 1;
        size_t have = 0;
        for (auto const& entry : st.stun)
            have += entry.second == add.guid;

        if (have >= want)
            continue;

        std::vector<Pick> picks;
        auto const consider = [&](Player* member)
        {
            auto const tried = st.stunTried.find(member->GetGUID());
            if (st.stun.count(member->GetGUID()) ||
                (tried != st.stunTried.end() && getMSTimeDiff(tried->second, now) < STUN_RETRY_MS))
                return;

            uint32 const spellId = ReadyStun(member, unit, false, !cast);
            uint32 const waitMs = spellId ? GcdLeftMs(member, spellId) : 0;
            if (spellId && (!cast || static_cast<int32>(waitMs) < add.castLeftMs))
                picks.push_back({member, PlayerbotAI::IsHeal(member), Casting(member), waitMs});
        };

        std::vector<Player*> kept;
        for (Player* member : stunners)
        {
            bool const fury = furyKept && member->getClass() == CLASS_WARLOCK;
            if (shockwave || (!fury && !(walks && member->GetGUID() == st.stunKeeper.Get())))
                consider(member);
            else
                kept.push_back(member);
        }

        if (!kept.empty() && picks.empty() && !have && !Tranquilized(st, add.guid) &&
            !RaidCrosses(st, bot, add, members))
            for (Player* member : kept)
                consider(member);

        std::sort(picks.begin(), picks.end(),
                  [](Pick const& a, Pick const& b)
                  {
                      if (a.healer != b.healer)
                          return !a.healer;
                      if (a.casting != b.casting)
                          return !a.casting;
                      if (a.waitMs != b.waitMs)
                          return a.waitMs < b.waitMs;
                      return a.member->GetGUID() < b.member->GetGUID();
                  });

        for (size_t i = 0; i < picks.size() && have < want; ++i, ++have)
        {
            Player* member = picks[i].member;
            st.stun[member->GetGUID()] = add.guid;
            st.stunSince[member->GetGUID()] = now;
            if (cast)
                BreakCast(member);
        }
    }
}

void BreakForWinter(LkState const& st, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    if (st.phase != IccLichKingPhaseId::Winter2 || st.quake || getMSTimeDiff(st.winterMs, now) > WINTER_BREAK_MS ||
        !WinterLandsInMs(boss))
        return;

    for (Player* member : members)
        if (IsLkDutyBot(member) && !IsLkTankPlayer(member) && !UnableToAct(member) && !member->isMoving() &&
            st.winterSlots.count(member->GetGUID()) && member->GetExactDist2d(LK_CENTER) < WINTER_BREAK_R)
            BreakCast(member);
}

bool IsLkEnrageAnswered(LkState const& st, Unit* add)
{
    if (Tranquilized(st, add->GetGUID()) || StunRemainingMs(add) > 0)
        return true;

    for (auto const& entry : st.stun)
        if (entry.second == add->GetGUID())
            return true;

    return false;
}

bool IsLkStunKept(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && st->stunKeeper.Get() == botAI->GetBot()->GetGUID();
}

bool IsLkFuryHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    return st && IsLkDutyBot(botAI->GetBot()) && ShockwaveStunDue(*st, getMSTime()) &&
           std::any_of(st->adds.begin(), st->adds.end(),
                       [](AddInfo const& add) { return add.entry == NPC_LK_SHAMBLING_HORROR && add.inCombat; });
}

uint32 LkReadyStun(Player* member, Unit* target, bool now) { return ReadyStun(member, target, now, true); }

uint32 LkReadySingleStun(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    uint32 const spellId = ReadyAmong(SINGLE_STUNS, ai, member, target, true, true, false);
    return spellId ? spellId : ReadyPetStun(ai, member, target, true, true);
}

uint32 LkReadyAreaStun(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    return ai && member->IsAlive() && target->IsAlive()
               ? ReadyAmong(AREA_STUNS, ai, member, target, true, true, false)
               : 0;
}

bool LkAreaStunReaches(Player* member, Unit* target, Unit* other, uint32 spellId)
{
    bool const inferno = spellId == SPELL_LK_INFERNO;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(inferno ? SPELL_INFERNO_STUN : spellId);
    if (!info || other == target)
        return info != nullptr;

    float const radius = info->Effects[EFFECT_0].CalcRadius(member);
    if (!inferno && member->GetSpellMaxRangeForTarget(target, info) <= 0.1f)
        return member->IsWithinDist(other, radius) &&
               (info->Effects[EFFECT_0].TargetA.GetSelectionCategory() != TARGET_SELECT_CATEGORY_CONE ||
                member->HasInArc(static_cast<float>(M_PI) / 2.0f, other));

    Position const centre = inferno ? InfernoSpot(target) : target->GetPosition();
    return other->IsWithinDist3d(&centre, radius);
}

uint32 LkReadyHammer(Player* member, Unit* target, bool now)
{
    PlayerbotAI* ai = member && member->getClass() == HAMMER.cls ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || (target && !target->IsAlive()))
        return 0;

    if (target)
        return ReadyControl(ai, member, target, HAMMER, true, now, false);

    uint32 const spellId = SpellIdOf(ai, HAMMER.name);
    return KnownReady(member, spellId) ? spellId : 0;
}

uint32 LkReadySlow(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    return ReadyAmong(SLOW_SPELLS, ai, member, target, false, true, false);
}

uint32 LkReadyInferno(Player* member, Unit* target)
{
    SpellInfo const* info = member && target && member->getClass() == CLASS_WARLOCK && member->IsAlive() &&
                                    target->IsAlive()
                                ? KnownReady(member, SPELL_LK_INFERNO)
                                : nullptr;
    SpellInfo const* stun = sSpellMgr->GetSpellInfo(SPELL_INFERNO_STUN);
    if (!info || !stun || !member->HasItemCount(ITEM_INFERNAL_STONE, 1) || !StunLands(target, stun))
        return 0;

    Position const spot = InfernoSpot(target);
    if (member->GetExactDist(spot) > member->GetSpellMaxRangeForTarget(target, info) ||
        !member->IsWithinLOS(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ()))
        return 0;

    return SPELL_LK_INFERNO;
}

bool LkCastControl(PlayerbotAI* botAI, Unit* target, uint32 spellId)
{
    Player* bot = botAI->GetBot();
    if (!target || !spellId)
        return false;

    if (spellId == SPELL_LK_INFERNO)
    {
        Position const spot = InfernoSpot(target);
        return botAI->CastSpell(spellId, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ());
    }

    if (spellId == SPELL_GNAW)
    {
        Guardian* ghoul = bot->GetGuardianPet();
        return ghoul && ghoul->CastSpell(target, SPELL_GNAW, false) == SPELL_CAST_OK;
    }

    if (spellId == SPELL_INTIMIDATION)
    {
        Pet* pet = bot->GetPet();
        if (!pet)
            return false;

        CommandPetAttack(botAI, target);
        return botAI->CastSpell(spellId, pet);
    }

    return botAI->CastSpell(spellId, target);
}

Unit* GetLkTranquilizeTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->tranq.find(bot->GetGUID());
    Unit* add = itr != st->tranq.end() ? FoeOf(bot, itr->second) : nullptr;
    return add && add->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SHAMBLING_ENRAGE, add)) &&
                   TranquilizeFor(bot, add)
               ? add
               : nullptr;
}

Unit* GetLkStunTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsLkDutyBot(bot))
        return nullptr;

    auto const itr = st->stun.find(bot->GetGUID());
    Unit* add = itr != st->stun.end() ? FoeOf(bot, itr->second) : nullptr;
    if (!add || StunRemainingMs(add) >= STUN_NEXT_MS)
        return nullptr;

    spellId = ReadyStun(bot, add, true, !LkStunnableCast(add));
    return spellId ? add : nullptr;
}

bool IsLkShockwaveStunDue(PlayerbotAI* botAI)
{
    uint32 spellId = 0;
    Unit* add = GetLkStunTarget(botAI, spellId);
    return add && Shockwaving(add);
}
}
