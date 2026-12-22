/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingControl.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "DBCStructure.h"
#include "ICCSharedHelpers.h"
#include "LichKingRound.h"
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
constexpr uint32 SPELL_GNAW = 47481;
constexpr uint32 SPELL_INTIMIDATION = 19577;
constexpr uint32 SPELL_INTIMIDATION_STUN = 24394;
constexpr float MELEE_SPELL_RANGE = 5.0f;
constexpr uint32 SHOT_FLIGHT_MS = 1500;
constexpr uint32 SPELL_INFERNO_STUN = 22703;
constexpr uint32 ITEM_INFERNAL_STONE = 5565;
constexpr float INFERNO_LEAD_MAX = 5.0f;
constexpr uint8 DISTRACT_FROM = 2;
constexpr uint32 EMERGE_MS = 5000;
constexpr uint32 DISTRACT_LEAD_MS = 1500;
constexpr uint32 DISTRACT_LATE_MS = 1000;
constexpr uint32 DISTRACT_HOLD_MS = 3000;
constexpr float DISTRACT_CLOSE = 10.0f;
constexpr float DISTRACT_SIDE_DEG = 60.0f;
constexpr float DISTRACT_REACH = 30.0f;

Position InfernoSpot(Unit* target)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_LK_INFERNO);
    float const castSec = info ? static_cast<float>(info->CalcCastTime()) / 1000.0f : 0.0f;
    float const lead = target->isMoving() ? std::min(target->GetSpeed(MOVE_RUN) * castSec, INFERNO_LEAD_MAX) : 0.0f;
    float const facing = target->GetOrientation();
    return Position(target->GetPositionX() + lead * std::cos(facing), target->GetPositionY() + lead * std::sin(facing),
                    FLOOR_Z);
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

constexpr ControlSpell STUN_SPELLS[] = {
    {CLASS_PALADIN, "hammer of justice", false}, {CLASS_WARRIOR, "concussion blow", false},
    {CLASS_DRUID, "bash", false},                {CLASS_ROGUE, "kidney shot", false},
    {CLASS_WARRIOR, "shockwave", true},          {CLASS_PALADIN, "holy wrath", false},
    {CLASS_WARLOCK, "shadowfury", false},        {0, "war stomp", false},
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

uint32 ReadyIntimidation(PlayerbotAI* ai, Player* member, Unit* target, bool now)
{
    Pet* pet = member->GetPet();
    SpellInfo const* info = KnownReady(member, SPELL_INTIMIDATION);
    SpellInfo const* stun = sSpellMgr->GetSpellInfo(SPELL_INTIMIDATION_STUN);
    if (!pet || !pet->IsAlive() || !info || !stun || !pet->IsWithinMeleeRange(target) || !StunLands(target, stun) ||
        (now && !ai->CanCastSpell(SPELL_INTIMIDATION, member)))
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

uint32 ReadyStun(Player* member, Unit* target, bool now, bool chain)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    for (ControlSpell const& entry : STUN_SPELLS)
        if (uint32 const spellId = ReadyControl(ai, member, target, entry, true, now, !chain))
            return spellId;

    if (chain && member->getClass() == CLASS_HUNTER)
        return ReadyIntimidation(ai, member, target, now);

    if (member->getClass() == CLASS_DEATH_KNIGHT)
        return ReadyGnaw(member, target);

    return 0;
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

SpellInfo const* DistractInfo(Player* hunter)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(hunter);
    return ai ? KnownReady(hunter, SpellIdOf(ai, "distracting shot")) : nullptr;
}

AddInfo const* DistractedAdd(LkState const& st)
{
    for (AddInfo const& add : st.adds)
        if (add.guid == st.distractAdd)
            return &add;

    return nullptr;
}

bool WantsTranquilize(AddInfo const& add) { return add.inCombat && (add.enraged || add.enraging); }

bool Tranquilized(LkState const& st, ObjectGuid const& guid)
{
    for (auto const& entry : st.tranq)
        if (entry.second == guid)
            return true;

    return false;
}

StunNeed NeedOf(LkState const& st, AddInfo const& add)
{
    if (add.entry != NPC_LK_SHAMBLING_HORROR || !add.inCombat)
        return StunNeed::None;

    if (add.enraging)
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

void AssignDistract(LkState& st, Player* bot, Creature* boss, std::vector<Player*> const& members, uint32 now)
{
    AddInfo const* due = nullptr;
    if (st.phase == IccLichKingPhaseId::One && boss->IsInCombat() && st.freeTank)
        for (AddInfo const& add : st.adds)
            if (add.order >= DISTRACT_FROM && getMSTimeDiff(add.seenMs, now) < EMERGE_MS + DISTRACT_HOLD_MS &&
                (!due || add.order > due->order))
                due = &add;

    if (!due || due->guid != st.distractAdd)
        st.distractor.Clear();

    st.distractAdd = due ? due->guid : ObjectGuid::Empty;
    Player* kept = PlayerOf(bot, st.distractor);
    if (!due || (kept && !UnableToAct(kept)) || getMSTimeDiff(due->seenMs, now) >= EMERGE_MS)
        return;

    st.distractor.Clear();
    Player* best = nullptr;
    for (Player* member : members)
        if (member->getClass() == CLASS_HUNTER && IsLkDutyBot(member) && !UnableToAct(member) && DistractInfo(member) &&
            (!best || member->GetExactDist2d(due->pos) < best->GetExactDist2d(due->pos)))
            best = member;

    if (best)
        st.distractor = best->GetGUID();
}

bool LkDistractHolds(LkState const& st, Player* bot, AddInfo const& add, uint32 now)
{
    Player* hunter = add.guid == st.distractAdd ? PlayerOf(bot, st.distractor) : nullptr;
    uint32 const age = getMSTimeDiff(add.seenMs, now);
    if (!hunter || UnableToAct(hunter) || age >= EMERGE_MS + DISTRACT_HOLD_MS)
        return false;

    if (!add.emerged)
        return true;

    if (add.victim != st.distractor)
        return age < EMERGE_MS + DISTRACT_LATE_MS;

    Position const& pile = PlaceOf(st, RingLine::Inner).at;
    return hunter->GetExactDist2d(add.pos) > DISTRACT_CLOSE &&
           OffDeg(pile, add.pos, AwayFrom(st, pile, -1.0f)) > DISTRACT_SIDE_DEG;
}

bool DistractReach(LkState const& st, Player* bot, Position& stand)
{
    AddInfo const* add = bot->GetGUID() == st.distractor ? DistractedAdd(st) : nullptr;
    if (!add || add->victim == st.distractor || !DistractInfo(bot) ||
        stand.GetExactDist2d(add->pos) <= DISTRACT_REACH)
        return false;

    Position const spot = Toward(add->pos, stand, DISTRACT_REACH - PARK);
    stand = Position(spot.GetPositionX(), spot.GetPositionY(), FLOOR_Z);
    return true;
}

void AssignStuns(LkState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, StunNeed> needs;
    for (AddInfo const& add : st.adds)
        if (StunNeed const need = NeedOf(st, add); need != StunNeed::None)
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

    std::vector<Player*> stunners;
    for (Player* member : members)
        if (IsLkDutyBot(member) && !UnableToAct(member) && member->GetGUID() != st.holder)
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
        size_t const want = cast ? CAST_STUNNERS : 1;
        size_t have = 0;
        for (auto const& entry : st.stun)
            have += entry.second == add.guid;

        if (have >= want)
            continue;

        std::vector<Pick> picks;
        for (Player* member : stunners)
        {
            auto const tried = st.stunTried.find(member->GetGUID());
            if (st.stun.count(member->GetGUID()) ||
                (tried != st.stunTried.end() && getMSTimeDiff(tried->second, now) < STUN_RETRY_MS))
                continue;

            uint32 const spellId = ReadyStun(member, unit, false, !cast);
            uint32 const waitMs = spellId ? GcdLeftMs(member, spellId) : 0;
            if (spellId && (!cast || static_cast<int32>(waitMs) < add.enrageLeftMs))
                picks.push_back({member, PlayerbotAI::IsHeal(member), Casting(member), waitMs});
        }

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

bool IsLkEnrageAnswered(LkState const& st, Unit* add)
{
    if (Tranquilized(st, add->GetGUID()) || StunRemainingMs(add) > 0)
        return true;

    for (auto const& entry : st.stun)
        if (entry.second == add->GetGUID())
            return true;

    return false;
}

uint32 LkReadyStun(Player* member, Unit* target) { return ReadyStun(member, target, true, true); }

uint32 LkReadySlow(Player* member, Unit* target)
{
    PlayerbotAI* ai = member && target ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!ai || !member->IsAlive() || !target->IsAlive())
        return 0;

    for (ControlSpell const& entry : SLOW_SPELLS)
        if (uint32 const spellId = ReadyControl(ai, member, target, entry, false, true, false))
            return spellId;

    return 0;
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
        CommandPetAttack(botAI, target);
        return botAI->CastSpell(spellId, bot);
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

Unit* GetLkDistractTarget(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->GetGUID() != st->distractor || UnableToAct(bot))
        return nullptr;

    AddInfo const* add = DistractedAdd(*st);
    uint32 const age = add ? getMSTimeDiff(add->seenMs, getMSTime()) : 0;
    if (!add || age + DISTRACT_LEAD_MS < EMERGE_MS || age >= EMERGE_MS + DISTRACT_LATE_MS)
        return nullptr;

    SpellInfo const* info = DistractInfo(bot);
    Creature* unit = info ? CreatureOf(bot, add->guid) : nullptr;
    return unit && bot->IsValidAttackTarget(unit) && InReach(bot, unit, info, false) && bot->IsWithinLOSInMap(unit)
               ? unit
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

    uint32 const enrage = sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_SHAMBLING_ENRAGE, add);
    spellId = ReadyStun(bot, add, true, !add->FindCurrentSpellBySpellId(enrage));
    return spellId ? add : nullptr;
}
}
