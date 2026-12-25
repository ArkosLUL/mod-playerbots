/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaControl.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "AiObjectContext.h"
#include "Creature.h"
#include "DBCStores.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "ObjectDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaHazards.h"
#include "ValithriaKite.h"
#include "ValithriaSides.h"

namespace IccValithria
{
namespace
{
constexpr float MELEE_INTERRUPT_RANGE = 5.0f;
constexpr float FREEDOM_RANGE = 30.0f;

constexpr uint32 SNARE_LEAD_MS = 1000;
constexpr uint32 SNARE_FLIGHT_MS = 1000;
constexpr uint32 SNARE_RETRY_MS = 1500;
constexpr float SNARE_SPEED_SHARE = 0.9f;

constexpr uint32 DISTRACT_FLIGHT_MS = 1500;
constexpr int32 DISTRACT_CHAIN_MS = 1500;

constexpr char const* KICKS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};
constexpr char const* BURST_KICKS[] = {"counterspell", "wind shear"};

struct Freedom
{
    char const* spell;
    char const* label;
};
constexpr Freedom FREEDOMS[] = {{"hand of freedom", "hand"}, {"cleanse", "dispel"}, {"dispel magic", "dispel"}};

struct Snare
{
    char const* spell;
    float range;
    bool onZombie;
};
constexpr Snare SNARES[] = {{"chains of ice", 20.0f, true},
                            {"concussive shot", 30.0f, true},
                            {"frost shock", 20.0f, true},
                            {"avenger's shield", 30.0f, false}};
constexpr float SNARE_MAX_RANGE = 30.0f;

constexpr float NOVA_RING = 28.0f;
constexpr float NOVA_RING_MAX = 40.0f;
constexpr float NOVA_RING_STEP = 3.0f;
constexpr float NOVA_REACH = 9.0f;
constexpr float NOVA_PACK = 20.0f;
constexpr float NOVA_PARK = 2.0f;

constexpr char const* FROST_TRAP = "frost trap";
constexpr float TRAP_RING = 28.0f;
constexpr float TRAP_RING_NEAR = 25.0f;
constexpr float TRAP_SLICK = 10.0f;
constexpr float TRAP_PARK = 1.5f;

constexpr float KITE_TRAP_NEAR = 8.0f;
constexpr float KITE_TRAP_FAR = 16.0f;
constexpr float DISENGAGE_LEAP = 15.5f;
constexpr float DISENGAGE_EARLY = 3.0f;

using IcecrownHelpers::CanPayFor;

bool RunesReady(Player* member, SpellInfo const* info)
{
    SpellRuneCostEntry const* cost =
        info->PowerType == POWER_RUNE ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    if (!cost || cost->NoRuneCost())
        return true;

    int32 need[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        need[type] = static_cast<int32>(cost->RuneCost[type]);

    int32 death = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        if (member->GetRuneCooldown(i))
            continue;

        RuneType const rune = member->GetCurrentRune(i);
        if (rune == RUNE_DEATH)
            ++death;
        else if (rune < RUNE_DEATH && need[rune] > 0)
            --need[rune];
    }

    int32 shortBy = 0;
    for (int32 left : need)
        shortBy += std::max(left, 0);

    return shortBy <= death;
}

char const* ReadySnare(Player* member, Creature* unit)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->GetExactDist(unit) > SNARE_MAX_RANGE || !member->IsWithinLOSInMap(unit))
        return nullptr;

    bool const zombie = unit->GetEntry() == NPC_BLISTERING_ZOMBIE;
    for (Snare const& snare : SNARES)
    {
        if ((zombie && !snare.onZombie) || member->GetExactDist(unit) > snare.range)
            continue;

        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", snare.spell)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && CanPayFor(member, info) && RunesReady(member, info) && memberAI->CanCastSpell(spellId, unit))
            return snare.spell;
    }

    return nullptr;
}

bool SlowHolds(Creature* unit)
{
    Unit* victim = unit->GetVictim();
    if (unit->GetEntry() == NPC_BLISTERING_ZOMBIE && victim &&
        unit->GetSpeed(MOVE_RUN) >= SNARE_SPEED_SHARE * victim->GetSpeed(MOVE_RUN))
        return false;

    for (AuraEffect const* slow : unit->GetAuraEffectsByType(SPELL_AURA_MOD_DECREASE_SPEED))
    {
        int32 const left = slow->GetBase()->GetDuration();
        if (left < 0 || left > static_cast<int32>(SNARE_LEAD_MS))
            return true;
    }

    return false;
}

bool Within(std::unordered_map<ObjectGuid, uint32> const& stamps, ObjectGuid const& guid, uint32 now, uint32 keepMs)
{
    auto const itr = stamps.find(guid);
    return itr != stamps.end() && getMSTimeDiff(itr->second, now) < keepMs;
}

bool Snared(VdState const& st, Creature* unit, uint32 now)
{
    return Within(st.snaredMs, unit->GetGUID(), now, SNARE_FLIGHT_MS) || SlowHolds(unit);
}

bool SnareFailed(VdState const& st, Player* member, uint32 now)
{
    return Within(st.snareFailMs, member->GetGUID(), now, SNARE_RETRY_MS);
}

void ForgetOlder(std::unordered_map<ObjectGuid, uint32>& stamps, uint32 now, uint32 keepMs)
{
    for (auto itr = stamps.begin(); itr != stamps.end();)
        itr = getMSTimeDiff(itr->second, now) >= keepMs ? stamps.erase(itr) : std::next(itr);
}

char const* ReadyKick(Player* member, Unit* caster)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING) || member->GetExactDist(caster) > SCAN_RANGE)
        return nullptr;

    for (char const* kick : KICKS)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", kick)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !CanPayFor(member, info) || info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        float const range = member->GetSpellMaxRangeForTarget(caster, info);
        bool const inReach = range <= MELEE_INTERRUPT_RANGE ? member->IsWithinMeleeRange(caster)
                                                            : member->IsWithinCombatRange(caster, range);
        if (inReach && memberAI->CanCastSpell(spellId, caster) && member->IsWithinLOSInMap(caster))
            return kick;
    }

    return nullptr;
}

bool CastingVolley(Creature* archmage)
{
    Spell* spell = archmage->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    return spell && spell->GetSpellInfo() &&
           spell->GetSpellInfo()->Id == sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_FROSTBOLT_VOLLEY, archmage);
}

bool CastingBurst(Creature* zombie)
{
    return !zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) &&
           zombie->FindCurrentSpellBySpellId(sSpellMgr->GetSpellIdForDifficulty(SPELL_ACID_BURST, zombie));
}

char const* ReadyBurstKick(Player* member, Creature* zombie)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_LOST_CONTROL) || !member->IsWithinLOSInMap(zombie))
        return nullptr;

    for (char const* kick : BURST_KICKS)
    {
        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", kick)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
            CanPayFor(member, info) && info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK &&
            member->IsWithinCombatRange(zombie, member->GetSpellMaxRangeForTarget(zombie, info)))
            return kick;
    }

    return nullptr;
}

bool Evocating(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    Spell* channel = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    uint32 const evocation =
        memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "evocation")->Get() : 0;
    return channel && evocation && channel->GetSpellInfo() && channel->GetSpellInfo()->Id == evocation;
}

std::vector<std::pair<Player*, Creature*>> ElectBurstKickers(std::vector<Creature*> const& zombies,
                                                              std::vector<Player*> const& members)
{
    std::vector<std::pair<Player*, std::vector<Creature*>>> kickers;
    for (Player* member : members)
    {
        uint8 const cls = member->getClass();
        if ((cls != CLASS_MAGE && cls != CLASS_SHAMAN) || !IsDutyBot(member) || !member->IsAlive() ||
            Dreaming(member) || Evocating(member))
            continue;

        std::vector<Creature*> reach;
        for (Creature* zombie : zombies)
            if (ReadyBurstKick(member, zombie))
                reach.push_back(zombie);

        if (!reach.empty())
            kickers.emplace_back(member, std::move(reach));
    }

    std::sort(kickers.begin(), kickers.end(),
              [](auto const& a, auto const& b)
              {
                  return std::make_tuple(a.second.size(), a.first->GetGUID()) <
                         std::make_tuple(b.second.size(), b.first->GetGUID());
              });

    std::unordered_map<ObjectGuid, uint32> taken;
    auto const load = [&taken](Creature* zombie)
    {
        auto const itr = taken.find(zombie->GetGUID());
        return itr != taken.end() ? itr->second : 0u;
    };

    std::vector<std::pair<Player*, Creature*>> elected;
    for (auto const& [member, reach] : kickers)
    {
        Creature* pick = nullptr;
        for (Creature* zombie : reach)
            if (!pick || std::make_tuple(load(zombie), member->GetExactDist(zombie), zombie->GetGUID()) <
                             std::make_tuple(load(pick), member->GetExactDist(pick), pick->GetGUID()))
                pick = zombie;

        ++taken[pick->GetGUID()];
        elected.emplace_back(member, pick);
    }

    return elected;
}

bool Slowed(Player* kiter)
{
    return kiter->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_VD_FROSTBOLT_VOLLEY, kiter));
}

SpellInfo const* DistractInfo(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId =
        memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "distracting shot")->Get() : 0;
    return spellId && member->HasSpell(spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

bool ReadyDistract(Player* member, Creature* zombie)
{
    SpellInfo const* info = DistractInfo(member);
    return info && !member->HasUnitState(UNIT_STATE_LOST_CONTROL) && !member->GetSpellHistory()->HasCooldown(info) &&
           CanPayFor(member, info) &&
           member->IsWithinCombatRange(zombie, member->GetSpellMaxRangeForTarget(zombie, info)) &&
           member->IsWithinLOSInMap(zombie);
}

bool DistractOnGcd(Player* member)
{
    SpellInfo const* info = DistractInfo(member);
    return !info || member->GetSpellHistory()->HasGlobalCooldown(info);
}

int32 TauntLeft(Creature* zombie)
{
    int32 left = 0;
    for (AuraEffect const* taunt : zombie->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT))
        left = std::max(left, taunt->GetBase()->GetDuration());

    return left;
}

bool ReadyOwnSpell(Player* member, char const* spell)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI)
        return false;

    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && member->HasSpell(spellId) && !member->GetSpellHistory()->HasCooldown(spellId) &&
           CanPayFor(member, info);
}

bool NovaReady(Player* member) { return member->getClass() == CLASS_MAGE && ReadyOwnSpell(member, "frost nova"); }

bool FrostTrapReady(Player* member)
{
    return member->getClass() == CLASS_HUNTER && ReadyOwnSpell(member, FROST_TRAP);
}

bool FrostTrapSpent(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId =
        memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", FROST_TRAP)->Get() : 0;
    return spellId && member->GetSpellHistory()->HasCooldown(spellId);
}

bool Inbound(Creature* valithria, Creature* suppresser)
{
    return suppresser->IsAlive() && !suppresser->IsWithinMeleeRange(valithria) &&
           !suppresser->HasAuraType(SPELL_AURA_MOD_ROOT) &&
           valithria->GetExactDist2d(suppresser) > NOVA_RING - NOVA_REACH;
}

uint8 DoorOf(Creature* valithria, Creature* suppresser)
{
    return suppresser->GetPositionX() >= valithria->GetPositionX() ? 0 : 1;
}

std::vector<Creature*> PackLeads(VdState const& st, Creature* valithria, std::vector<Creature*> const& suppressers,
                                 int8 side)
{
    Creature* leads[2] = {nullptr, nullptr};
    for (Creature* suppresser : suppressers)
    {
        if (AddSideOf(st, suppresser->GetGUID()) != side || !Inbound(valithria, suppresser))
            continue;

        Creature*& lead = leads[DoorOf(valithria, suppresser)];
        if (!lead || valithria->GetExactDist2d(suppresser) < valithria->GetExactDist2d(lead))
            lead = suppresser;
    }

    std::vector<Creature*> packs;
    for (Creature* lead : leads)
        if (lead)
            packs.push_back(lead);

    std::sort(packs.begin(), packs.end(), [valithria](Creature* a, Creature* b)
              { return valithria->GetExactDist2d(a) < valithria->GetExactDist2d(b); });
    return packs;
}

bool InPack(VdState const& st, Creature* valithria, Creature* suppresser, TrapDuty const& duty)
{
    return AddSideOf(st, suppresser->GetGUID()) == duty.side && DoorOf(valithria, suppresser) == duty.door;
}

bool TrapSpot(VdState const& st, Player* hunter, Creature* valithria, Creature* lead, Position& spot)
{
    float const angle = valithria->GetAngle(lead);
    for (float ring : {TRAP_RING, TRAP_RING_NEAR})
    {
        Position const candidate(valithria->GetPositionX() + ring * std::cos(angle),
                                 valithria->GetPositionY() + ring * std::sin(angle), valithria->GetPositionZ());
        if (!SpotInHazard(st, hunter, candidate))
        {
            spot = candidate;
            return true;
        }
    }

    return false;
}

bool TrapFree(VdState const& st, Player* member)
{
    return member->IsAlive() && IsDutyBot(member) && !Dreaming(member) && !ChasingZombie(st, member) &&
           FrostTrapReady(member);
}

bool DisengageLands(VdState const& st, Player* bot, Creature* valithria, Creature* zombie)
{
    if (bot->HasUnitState(UNIT_STATE_ROOT) || !ReadyOwnSpell(bot, "disengage"))
        return false;

    float const close = zombie->GetMeleeRange(bot) + LEEWAY_BONUS_RANGE + CLEAR_PAD + DISENGAGE_EARLY;
    if (bot->GetExactDist2d(zombie) > close ||
        zombie->GetSpeed(MOVE_RUN) < SNARE_SPEED_SHARE * bot->GetSpeed(MOVE_RUN))
        return false;

    float const away = zombie->GetAngle(bot);
    Position const landing(bot->GetPositionX() + DISENGAGE_LEAP * std::cos(away),
                           bot->GetPositionY() + DISENGAGE_LEAP * std::sin(away), bot->GetPositionZ());
    return valithria->GetExactDist2d(landing) <= VD_FLOOR_RADIUS && !SpotInHazard(st, bot, landing);
}

bool NovaDue(VdState const& st, Player* mage, Creature* valithria, int8 side)
{
    bool any = false;
    bool all = true;
    bool passing = false;
    for (Creature* suppresser : Resolve(mage, st.suppressers))
    {
        if (AddSideOf(st, suppresser->GetGUID()) != side || !Inbound(valithria, suppresser) ||
            mage->GetExactDist2d(suppresser) > NOVA_PACK)
            continue;

        bool const inReach = mage->GetExactDist2d(suppresser) <= NOVA_REACH;
        any = any || inReach;
        all = all && inReach;
        passing = passing || (inReach && valithria->GetExactDist2d(suppresser) <= valithria->GetExactDist2d(mage));
    }

    return any && (all || passing);
}

bool NovaSpot(VdState const& st, Player* mage, Creature* valithria, Creature* lead, Position& spot)
{
    float const angle = valithria->GetAngle(lead);
    bool found = false;
    for (float ring = NOVA_RING; ring <= NOVA_RING_MAX; ring += NOVA_RING_STEP)
    {
        Position const candidate(valithria->GetPositionX() + ring * std::cos(angle),
                                 valithria->GetPositionY() + ring * std::sin(angle), valithria->GetPositionZ());
        if (SpotInHazard(st, mage, candidate))
            continue;

        bool const parked = mage->GetExactDist2d(candidate) <= NOVA_PARK;
        if (!found || parked)
            spot = candidate;

        if (parked)
            return true;

        found = true;
    }

    return found;
}

char const* NovaLabel(VdNova nova)
{
    switch (nova)
    {
        case VdNova::Cast:
            return "cast";
        case VdNova::Walk:
            return "walk";
        case VdNova::Post:
            return "post";
        default:
            return "none";
    }
}

Freedom const* ReadyFreedom(Player* member, Player* kiter)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->HasUnitState(UNIT_STATE_CASTING) ||
        (member != kiter && (member->GetExactDist(kiter) > FREEDOM_RANGE || !member->IsWithinLOSInMap(kiter))))
        return nullptr;

    for (Freedom const& freedom : FREEDOMS)
        if (memberAI->CanCastSpell(freedom.spell, kiter))
            return &freedom;

    return nullptr;
}
}

void AssignSnares(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members)
{
    uint32 const now = getMSTime();
    ForgetOlder(st.snaredMs, now, SNARE_FLIGHT_MS);
    ForgetOlder(st.snareFailMs, now, SNARE_RETRY_MS);

    std::vector<Creature*> units;
    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->GetVictim() && !zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            units.push_back(zombie);
    for (Creature* suppresser : Resolve(bot, st.suppressers))
        if (!suppresser->IsWithinMeleeRange(valithria))
            units.push_back(suppresser);

    std::unordered_map<ObjectGuid, ObjectGuid> kept;
    std::unordered_set<ObjectGuid> busy;
    for (Creature* unit : units)
    {
        if (Snared(st, unit, now))
            continue;

        Player* best = nullptr;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || IsHealer(member) || Dreaming(member) || Kiting(st, member) ||
                busy.count(member->GetGUID()) || st.traps.count(member->GetGUID()) || SnareFailed(st, member, now) ||
                !ReadySnare(member, unit))
                continue;

            if (!best || std::make_tuple(member->GetExactDist(unit), member->GetGUID()) <
                             std::make_tuple(best->GetExactDist(unit), best->GetGUID()))
                best = member;
        }

        if (best)
        {
            kept[unit->GetGUID()] = best->GetGUID();
            busy.insert(best->GetGUID());
        }
    }

    st.snarer.swap(kept);
}

void AssignKicks(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    st.kicks.clear();
    std::vector<Creature*> casters;
    for (Creature* add : Resolve(bot, st.adds))
        if (add->GetEntry() == NPC_RISEN_ARCHMAGE && CastingVolley(add))
            casters.push_back(add);
    std::sort(casters.begin(), casters.end(), IccGuidLess());

    for (Creature* caster : casters)
    {
        Player* best = nullptr;
        std::tuple<float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (!IsDutyBot(member) || Dreaming(member) || Kiting(st, member) || st.kicks.count(member->GetGUID()) ||
                !ReadyKick(member, caster))
                continue;

            auto const key = std::make_tuple(member->GetExactDist(caster), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            st.kicks[best->GetGUID()] = caster->GetGUID();
    }
}

void CoverBursts(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    st.burstCovered.clear();
    std::vector<Creature*> dying;
    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->IsAlive() && BurstThreat(zombie))
            dying.push_back(zombie);

    if (dying.empty())
        return;

    for (auto const& [member, zombie] : ElectBurstKickers(dying, members))
        st.burstCovered.insert(zombie->GetGUID());
}

void AssignBurstKicks(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    st.burstKicks.clear();
    std::vector<Creature*> bursting;
    for (Creature* zombie : Resolve(bot, st.zombies))
        if (zombie->IsAlive() && CastingBurst(zombie))
            bursting.push_back(zombie);

    if (bursting.empty())
        return;

    for (auto const& [member, zombie] : ElectBurstKickers(bursting, members))
    {
        st.burstKicks[member->GetGUID()] = zombie->GetGUID();
        if (PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member))
            memberAI->RequestSpellInterrupt();
    }
}

void AssignFreedom(VdState& st, std::vector<Player*> const& members)
{
    st.freers.clear();
    for (Player* kiter : members)
    {
        if (!Chased(st, kiter) || !Slowed(kiter))
            continue;

        if (IsDutyBot(kiter) && ReadyFreedom(kiter, kiter))
        {
            st.freers[kiter->GetGUID()] = kiter->GetGUID();
            continue;
        }

        Player* best = nullptr;
        std::tuple<bool, float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            if (member == kiter || !IsDutyBot(member) || Dreaming(member) || Kiting(st, member) ||
                st.freers.count(member->GetGUID()))
                continue;

            Freedom const* freedom = ReadyFreedom(member, kiter);
            if (!freedom)
                continue;

            auto const key = std::make_tuple(freedom != &FREEDOMS[0], member->GetExactDist(kiter), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            st.freers[best->GetGUID()] = kiter->GetGUID();
    }
}

void AssignDistracts(VdState& st, Player* bot, std::vector<Player*> const& members)
{
    st.distract.clear();
    uint32 const now = getMSTime();
    ForgetOlder(st.distractedMs, now, DISTRACT_FLIGHT_MS);
    std::vector<Creature*> const zombies = Resolve(bot, st.zombies);
    auto const chased = [&zombies](Player* member)
    {
        return std::any_of(zombies.begin(), zombies.end(),
                           [member](Creature* zombie) { return zombie->GetVictim() == member; });
    };

    std::vector<Creature*> loose;
    for (Creature* zombie : zombies)
    {
        Player* victim = zombie->GetVictim() ? zombie->GetVictim()->ToPlayer() : nullptr;
        if (!victim || zombie->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || ZombieDying(zombie) ||
            Within(st.distractedMs, zombie->GetGUID(), now, DISTRACT_FLIGHT_MS))
            continue;

        bool const taunted = zombie->HasAuraType(SPELL_AURA_MOD_TAUNT);
        if (taunted ? TauntLeft(zombie) <= DISTRACT_CHAIN_MS : victim->getClass() != CLASS_HUNTER)
            loose.push_back(zombie);
    }
    std::sort(loose.begin(), loose.end(), IccGuidLess());

    for (Creature* zombie : loose)
    {
        Player* best = nullptr;
        for (Player* member : members)
        {
            if (member->getClass() != CLASS_HUNTER || !IsDutyBot(member) || Dreaming(member) ||
                st.distract.count(member->GetGUID()) || chased(member) || !ReadyDistract(member, zombie))
                continue;

            if (!best || std::make_tuple(DistractOnGcd(member), member->GetExactDist(zombie), member->GetGUID()) <
                             std::make_tuple(DistractOnGcd(best), best->GetExactDist(zombie), best->GetGUID()))
                best = member;
        }

        if (best)
            st.distract[best->GetGUID()] = zombie->GetGUID();
    }
}

void AssignNovas(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members)
{
    st.novas.clear();
    std::vector<Creature*> const suppressers = Resolve(bot, st.suppressers);
    auto const mageOf = [&](int8 side)
    {
        Player* mage = nullptr;
        for (Player* member : members)
            if (member->getClass() == CLASS_MAGE && IsDutyBot(member) && SideOf(st, member->GetGUID()) == side &&
                !Dreaming(member) && !Chased(st, member) && NovaReady(member) && !st.novas.count(member->GetGUID()) &&
                (!mage || member->GetGUID() < mage->GetGUID()))
                mage = member;

        return mage;
    };

    std::vector<std::pair<int8, Creature*>> second;
    for (int8 side : {VD_WEST, VD_EAST})
    {
        std::vector<Creature*> const packs = PackLeads(st, valithria, suppressers, side);
        if (packs.empty())
            continue;

        if (Player* mage = mageOf(side))
            st.novas[mage->GetGUID()] = packs.front()->GetGUID();

        if (packs.size() > 1)
            second.emplace_back(side, packs[1]);
    }

    for (auto const& [side, lead] : second)
    {
        int8 const other = side == VD_WEST ? VD_EAST : VD_WEST;
        bool const idle = std::none_of(suppressers.begin(), suppressers.end(),
                                       [&](Creature* suppresser)
                                       { return AddSideOf(st, suppresser->GetGUID()) == other; });
        if (Player* mage = idle ? mageOf(other) : nullptr)
            st.novas[mage->GetGUID()] = lead->GetGUID();
    }
}

void AssignTraps(VdState& st, Player* bot, Creature* valithria, std::vector<Player*> const& members)
{
    std::vector<Creature*> const suppressers = Resolve(bot, st.suppressers);
    auto const memberOf = [&members](ObjectGuid const& guid) -> Player*
    {
        auto const found =
            std::find_if(members.begin(), members.end(), [&guid](Player* member) { return member->GetGUID() == guid; });
        return found == members.end() ? nullptr : *found;
    };

    for (auto const& [hunter, duty] : st.traps)
    {
        Player* member = memberOf(hunter);
        if (!member || !member->IsAlive() || !FrostTrapSpent(member))
            continue;

        for (Creature* suppresser : suppressers)
            if (InPack(st, valithria, suppresser, duty))
                st.trapped.insert(suppresser->GetGUID());
    }

    std::vector<std::pair<int8, Creature*>> packs;
    std::unordered_set<int8> walkedIn;
    for (int8 side : {VD_WEST, VD_EAST})
        for (Creature* lead : PackLeads(st, valithria, suppressers, side))
        {
            walkedIn.insert(side);
            if (!st.trapped.count(lead->GetGUID()))
                packs.emplace_back(side, lead);
        }

    std::unordered_map<ObjectGuid, TrapDuty> kept;
    std::vector<std::pair<int8, Creature*>> open;
    for (auto const& [side, lead] : packs)
    {
        Player* holder = nullptr;
        for (auto const& [hunter, duty] : st.traps)
        {
            Player* member = memberOf(hunter);
            if (member && !kept.count(hunter) && TrapFree(st, member) && InPack(st, valithria, lead, duty))
                holder = member;
        }

        float const her = valithria->GetExactDist2d(lead);
        if (holder && her > TRAP_RING)
            kept[holder->GetGUID()] = {lead->GetGUID(), side, DoorOf(valithria, lead)};
        else if (!holder && her > TRAP_RING + TRAP_SLICK)
            open.emplace_back(side, lead);
    }

    for (auto const& [side, lead] : open)
    {
        Player* best = nullptr;
        std::tuple<bool, float, ObjectGuid> bestKey;
        for (Player* member : members)
        {
            int8 const own = SideOf(st, member->GetGUID());
            Position spot;
            if (member->getClass() != CLASS_HUNTER || kept.count(member->GetGUID()) ||
                st.distract.count(member->GetGUID()) || (own != side && walkedIn.count(own)) ||
                !TrapFree(st, member) || !TrapSpot(st, member, valithria, lead, spot))
                continue;

            auto const key = std::make_tuple(own != side, member->GetExactDist2d(spot), member->GetGUID());
            if (!best || key < bestKey)
            {
                best = member;
                bestKey = key;
            }
        }

        if (best)
            kept[best->GetGUID()] = {lead->GetGUID(), side, DoorOf(valithria, lead)};
    }

    st.traps.swap(kept);
}

VdNova GetVdNova(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_MAGE || !IsDutyBot(bot))
        return VdNova::None;

    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Creature* lead = nullptr;
    if (st)
    {
        auto const itr = st->novas.find(bot->GetGUID());
        if (itr != st->novas.end())
            lead = bot->GetMap()->GetCreature(itr->second);
    }

    if (!lead || !lead->IsAlive())
    {
        NoteDerived(bot, "vd.nova", "none");
        return VdNova::None;
    }

    VdNova nova = VdNova::Post;
    if (NovaDue(*st, bot, valithria, AddSideOf(*st, lead->GetGUID())))
        nova = VdNova::Cast;
    else if (!NovaSpot(*st, bot, valithria, lead, spot))
    {
        NoteDerived(bot, "vd.nova", "blocked");
        return VdNova::None;
    }
    else if (bot->GetExactDist2d(spot) > NOVA_PARK)
        nova = VdNova::Walk;

    NoteDerived(bot, "vd.nova", NovaLabel(nova));
    return nova;
}

bool IsVdNovaHeld(PlayerbotAI* botAI)
{
    Position spot;
    return GetVdNova(botAI, spot) != VdNova::None;
}

bool IsVdNovaDue(PlayerbotAI* botAI)
{
    Position spot;
    return GetVdNova(botAI, spot) == VdNova::Cast;
}

bool IsVdFrostNovaSaved(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_MAGE && IsDutyBot(bot) && IsVdLive(botAI);
}

bool IsVdNovaOnGcd(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", "frost nova")->Get();
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !bot->GetSpellHistory()->HasCooldown(info) && bot->GetSpellHistory()->HasGlobalCooldown(info);
}

VdTrap GetVdTrap(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_HUNTER || !IsDutyBot(bot))
        return VdTrap::None;

    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Creature* lead = nullptr;
    if (st)
    {
        auto const itr = st->traps.find(bot->GetGUID());
        if (itr != st->traps.end())
            lead = bot->GetMap()->GetCreature(itr->second.lead);
    }

    if (!lead || !lead->IsAlive() || !FrostTrapReady(bot))
    {
        NoteDerived(bot, "vd.trap", "none");
        return VdTrap::None;
    }

    if (!TrapSpot(*st, bot, valithria, lead, spot))
    {
        NoteDerived(bot, "vd.trap", "blocked");
        return VdTrap::None;
    }

    bool const parked = bot->GetExactDist2d(spot) <= TRAP_PARK;
    NoteDerived(bot, "vd.trap", parked ? "cast" : "walk");
    return parked ? VdTrap::Cast : VdTrap::Walk;
}

bool IsVdTrapHeld(PlayerbotAI* botAI)
{
    Position spot;
    return GetVdTrap(botAI, spot) != VdTrap::None;
}

char const* GetVdKiteSlow(PlayerbotAI* botAI, Unit*& zombie)
{
    zombie = nullptr;
    Creature* valithria = nullptr;
    VdState const* st = LiveState(botAI, &valithria);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot) || !Kiting(*st, bot))
        return nullptr;

    uint32 const now = getMSTime();
    Creature* chaser = ChasingZombie(*st, bot);
    char const* spell = nullptr;
    if (chaser && !ZombieDying(chaser) && !Snared(*st, chaser, now) && !SnareFailed(*st, bot, now))
    {
        float const gap = bot->GetExactDist2d(chaser);
        if (bot->getClass() == CLASS_HUNTER && DisengageLands(*st, bot, valithria, chaser))
            spell = "disengage";

        if (!spell)
            spell = ReadySnare(bot, chaser);

        if (!spell && gap >= KITE_TRAP_NEAR && gap <= KITE_TRAP_FAR && FrostTrapReady(bot))
            spell = FROST_TRAP;
    }

    NoteDerived(bot, "vd.kiteslow", spell ? spell : "none");
    if (spell)
        zombie = chaser;

    return spell;
}

Unit* GetVdSnareTarget(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot) || IsHealer(bot))
        return nullptr;

    uint32 const now = getMSTime();
    for (auto const& [unitGuid, snarer] : st->snarer)
    {
        if (snarer != bot->GetGUID() || SnareFailed(*st, bot, now))
            continue;

        Creature* unit = bot->GetMap()->GetCreature(unitGuid);
        if (!unit || !unit->IsAlive() || Snared(*st, unit, now))
            continue;

        spell = ReadySnare(bot, unit);
        if (spell)
        {
            NoteDerived(bot, "vd.snare", spell);
            return unit;
        }
    }

    NoteDerived(bot, "vd.snare", "none");
    return nullptr;
}

Unit* GetVdDistract(PlayerbotAI* botAI)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || bot->getClass() != CLASS_HUNTER || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->distract.find(bot->GetGUID());
    Creature* zombie = itr != st->distract.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    Unit* victim = zombie && zombie->IsAlive() ? zombie->GetVictim() : nullptr;
    bool const taking = victim && victim != bot && ReadyDistract(bot, zombie);
    NoteDerived(bot, "vd.distract", taking ? "zombie" : "none");
    return taking ? zombie : nullptr;
}

bool IsVdDistractOnGcd(PlayerbotAI* botAI) { return DistractOnGcd(botAI->GetBot()); }

Unit* GetVdInterrupt(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->kicks.find(bot->GetGUID());
    Creature* archmage = itr != st->kicks.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    spell = archmage && archmage->IsAlive() && CastingVolley(archmage) ? ReadyKick(bot, archmage) : nullptr;
    NoteDerived(bot, "vd.interrupt", spell ? "volley" : "none");
    return spell ? archmage : nullptr;
}

Unit* GetVdBurstKick(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot) || (bot->getClass() != CLASS_MAGE && bot->getClass() != CLASS_SHAMAN))
        return nullptr;

    auto const itr = st->burstKicks.find(bot->GetGUID());
    Creature* zombie = itr != st->burstKicks.end() ? bot->GetMap()->GetCreature(itr->second) : nullptr;
    if (zombie && zombie->IsAlive() && CastingBurst(zombie))
        spell = ReadyBurstKick(bot, zombie);
    if (spell && !botAI->CanCastSpell(spell, zombie))
        spell = nullptr;

    NoteDerived(bot, "vd.burstkick", spell ? spell : "none");
    return spell ? zombie : nullptr;
}

Unit* GetVdFreedom(PlayerbotAI* botAI, char const*& spell)
{
    VdState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    spell = nullptr;
    if (!st || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->freers.find(bot->GetGUID());
    Player* kiter = itr != st->freers.end() ? ObjectAccessor::GetPlayer(*bot, itr->second) : nullptr;
    Freedom const* freedom = kiter && kiter->IsAlive() && Slowed(kiter) ? ReadyFreedom(bot, kiter) : nullptr;
    NoteDerived(bot, "vd.freedom", freedom ? freedom->label : "none");
    if (!freedom)
        return nullptr;

    spell = freedom->spell;
    return kiter;
}
}
