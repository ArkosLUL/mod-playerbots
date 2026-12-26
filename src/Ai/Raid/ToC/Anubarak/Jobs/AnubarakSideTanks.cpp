/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakSideTanks.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AnubarakBurrowers.h"
#include "AnubarakDodge.h"
#include "AnubarakHands.h"
#include "AnubarakPhases.h"
#include "AnubarakSends.h"
#include "AnubarakSpheres.h"
#include "AnubarakStands.h"
#include "AnubarakTanks.h"
#include "AnubarakThreat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "EncounterHelpers.h"
#include "Map.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"

using namespace EncounterHelpers;
using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_SIDE_SHOUT_RADIUS = 10.0f;

constexpr float ANUBARAK_FRENZY_APART = 14.0f;

struct BurrowerPick
{
    Creature* held = nullptr;
    bool heldTaunted = false;
    Creature* loose = nullptr;
    Position hold;
    uint8 looseNear = 0;
    bool otherNear = false;
    Player* rescue = nullptr;
    float rescueFar = 0.0f;

    explicit operator bool() const { return held || loose; }
};

struct BurrowerCloser
{
    char const* name;
    bool charges;
};

constexpr BurrowerCloser BURROWER_CLOSERS[] = {
    {"feral charge - bear", true}, {"intercept", true}, {"avenger's shield", false}, {"death grip", false}};

bool TauntedBy(Unit* unit, Player* tank)
{
    for (AuraEffect const* effect : unit->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT))
        if (effect->GetCasterGUID() == tank->GetGUID())
            return true;

    return false;
}

enum class SideAoeShape : uint8
{
    Caster,
    Point,
    Disease,
    Bounce,
    CasterChain,
};

struct SideAoeSpell
{
    char const* name;
    SideAoeShape shape;
    float radius;
    uint8 targets;
    bool ground;
};

constexpr SideAoeSpell SIDE_AOE_SPELLS[] = {
    {"death and decay", SideAoeShape::Point, 10.0f, 0, true},
    {"consecration", SideAoeShape::Caster, 8.0f, 0, true},
    {"blood boil", SideAoeShape::Caster, 10.0f, 0, false},
    {"thunder clap", SideAoeShape::Caster, 8.0f, 0, false},
    {"swipe (bear)", SideAoeShape::Caster, 8.0f, 0, false},
    {"holy wrath", SideAoeShape::Caster, 10.0f, 0, false},
    {"hammer of the righteous", SideAoeShape::Bounce, 10.0f, 3, false},
    {"heart strike", SideAoeShape::CasterChain, 10.0f, 2, false},
    {"cleave", SideAoeShape::CasterChain, 10.0f, 2, false},
    {"avenger's shield", SideAoeShape::Bounce, 7.5f, 3, false},
    {"pestilence", SideAoeShape::Disease, 10.0f, 0, false},
};

constexpr float ANUBARAK_SIDE_AOE_GROUND_MARGIN = 3.0f;
constexpr float ANUBARAK_SIDE_AOE_NEAR = 15.0f;
constexpr float ANUBARAK_SIDE_AOE_SHIFTS[] = {0.0f, 2.0f, 4.0f, 6.0f};
constexpr float ANUBARAK_SIDE_AOE_RANGED = 30.0f;
constexpr float ANUBARAK_SIDE_AOE_OTHER_REACH = 10.0f;
constexpr float ANUBARAK_SIDE_AOE_HOLD_REACH = 3.0f;

bool AtSideTankHold(Player* bot, uint8 side)
{
    return Dist2d(bot->GetPosition(), GetAnubarakSideTankHold(bot, side)) <= ANUBARAK_SIDE_AOE_HOLD_REACH;
}

enum class SideAoeKind : uint8
{
    Own,
    Other,
    Boss,
    Scarab,
};

struct SideAoeUnit
{
    Unit* unit;
    SideAoeKind kind;
};

struct SideAoeHits
{
    uint8 own = 0;
    bool other = false;
    bool boss = false;
};

enum class SideAoeVerdict : uint8
{
    Pass,
    Own,
    Other,
    Cap,
};

std::vector<SideAoeUnit> SideAoeUnits(Player* bot, AnubarakState const& state, uint8 side)
{
    std::vector<SideAoeUnit> units;
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    for (Creature* burrower : UpBurrowers(bot, state))
        units.push_back({burrower, SideIn(owners, burrower) == side ? SideAoeKind::Own : SideAoeKind::Other});

    for (Creature* scarab : ResolveAlive(bot, state.scarabs))
        units.push_back({scarab, SideAoeKind::Scarab});

    Creature* boss = GetAnubarak(bot);
    if (boss && Selectable(boss))
        units.push_back({boss, SideAoeKind::Boss});

    return units;
}

bool InsideArea(Position const& centre, Unit* unit, float radius)
{
    return Dist2d(centre, unit->GetPosition()) <= radius + unit->GetCombatReach();
}

void Tally(SideAoeHits& hits, SideAoeKind kind)
{
    hits.own += kind == SideAoeKind::Own ? 1 : 0;
    hits.other = hits.other || kind == SideAoeKind::Other;
    hits.boss = hits.boss || kind == SideAoeKind::Boss;
}

SideAoeHits AreaHits(std::vector<SideAoeUnit> const& units, Position const& centre, float radius, bool ground)
{
    float const margin = ground ? ANUBARAK_SIDE_AOE_GROUND_MARGIN : 0.0f;
    SideAoeHits hits;
    for (SideAoeUnit const& unit : units)
        if (InsideArea(centre, unit.unit, unit.kind == SideAoeKind::Own ? radius : radius + margin))
            Tally(hits, unit.kind);

    return hits;
}

SideAoeHits ChainHits(Player* bot, std::vector<SideAoeUnit> const& units, Unit* first, float jump, uint8 targets,
                      bool fromCaster)
{
    std::vector<Unit*> hit = {first};
    SideAoeHits hits;
    for (SideAoeUnit const& unit : units)
        if (unit.unit == first)
            Tally(hits, unit.kind);

    while (hit.size() < targets)
    {
        Unit* from = fromCaster ? static_cast<Unit*>(bot) : hit.back();
        SideAoeUnit const* next = nullptr;
        float best = 0.0f;
        for (SideAoeUnit const& unit : units)
        {
            if (std::find(hit.begin(), hit.end(), unit.unit) != hit.end() ||
                (fromCaster && !bot->HasInArc(static_cast<float>(M_PI), unit.unit)))
                continue;

            float const dist = Dist2d(from->GetPosition(), unit.unit->GetPosition());
            if (dist > jump + from->GetCombatReach() + unit.unit->GetCombatReach() || (next && dist >= best))
                continue;

            next = &unit;
            best = dist;
        }

        if (!next)
            break;

        hit.push_back(next->unit);
        Tally(hits, next->kind);
    }

    return hits;
}

SideAoeVerdict JudgeHits(SideAoeHits const& hits, bool capped, bool needOwn)
{
    if (hits.other)
        return SideAoeVerdict::Other;

    if (needOwn && hits.own < ANUBARAK_BURROWERS_PER_SIDE)
        return SideAoeVerdict::Own;

    return hits.boss && capped ? SideAoeVerdict::Cap : SideAoeVerdict::Pass;
}

SideAoeSpell const* FindSideAoeSpell(std::string const& name)
{
    for (SideAoeSpell const& spell : SIDE_AOE_SPELLS)
        if (name == spell.name)
            return &spell;

    return nullptr;
}

float SideAoeRadius(Player* bot, uint32 spellId, SideAoeSpell const& spell)
{
    if (spell.shape == SideAoeShape::Bounce || spell.shape == SideAoeShape::CasterChain)
        return spell.radius;

    float radius = 0.0f;
    if (SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId))
        for (SpellEffectInfo const& effect : info->Effects)
            if (effect.HasRadius())
                radius = std::max(radius, effect.CalcRadius(bot));

    return radius > 0.0f ? radius : spell.radius;
}

bool Diseased(Player* bot, Unit* target)
{
    return AiOf(bot)->GetAura("blood plague", target, true) || AiOf(bot)->GetAura("frost fever", target, true);
}

SideAoeHits SideAoeCastHits(Player* bot, SideAoeSpell const& spell, uint32 spellId, Unit* target,
                            Position const& centre, std::vector<SideAoeUnit> const& units)
{
    float const radius = SideAoeRadius(bot, spellId, spell);
    switch (spell.shape)
    {
        case SideAoeShape::Caster:
            return AreaHits(units, bot->GetPosition(), radius, spell.ground);
        case SideAoeShape::Point:
            return AreaHits(units, centre, radius, spell.ground);
        case SideAoeShape::Disease:
            return AreaHits(units, target->GetPosition(), radius, false);
        case SideAoeShape::Bounce:
            return ChainHits(bot, units, target, radius, spell.targets, false);
        default:
            return ChainHits(bot, units, target, radius, spell.targets, true);
    }
}

bool SideAoeInReach(Player* bot, SideAoeSpell const& spell, Unit* target, Position const& centre)
{
    switch (spell.shape)
    {
        case SideAoeShape::Caster:
            return true;
        case SideAoeShape::Point:
            return Dist2d(bot->GetPosition(), centre) <= ANUBARAK_SIDE_AOE_RANGED;
        default:
            return spell.radius < 10.0f
                       ? bot->IsWithinCombatRange(target, ANUBARAK_SIDE_AOE_RANGED) && bot->IsWithinLOSInMap(target)
                       : bot->IsWithinMeleeRange(target);
    }
}

uint32 QueuedSwingSpell(Player* bot)
{
    Spell* queued = bot->GetCurrentSpell(CURRENT_MELEE_SPELL);
    return queued ? queued->m_spellInfo->Id : 0;
}

bool SideAoeRunesReady(Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    SpellRuneCostEntry const* cost =
        info && info->PowerType == POWER_RUNE ? sSpellRuneCostStore.LookupEntry(info->RuneCostID) : nullptr;
    if (!cost || cost->NoRuneCost())
        return true;

    // RuneCost is in RuneType order, same as Spell::CheckRuneCost reads it
    int32 need[RUNE_DEATH];
    for (uint8 type = 0; type < RUNE_DEATH; ++type)
        need[type] = static_cast<int32>(cost->RuneCost[type]);

    int32 death = 0;
    for (uint8 i = 0; i < MAX_RUNES; ++i)
    {
        if (bot->GetRuneCooldown(i))
            continue;

        RuneType const rune = bot->GetCurrentRune(i);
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

AnubarakNearHold NearHoldOf(AnubarakState const& state, uint8 side)
{
    return static_cast<AnubarakNearHold>(side == 0 ? state.near0.Get() : state.near1.Get());
}

bool SideTankTouches(Player* tank, Creature* burrower) { return tank->GetExactDist2d(burrower) <= ANUBARAK_SIDE_TOUCH; }

bool NextWaveLeft(Player* bot, AnubarakState const& state, uint32 now)
{
    if (state.phaseValue == AnubarakPhase::Swarm)
        return state.waveLeave;

    return SurfacedLeftMs(state, now) - AnubarakMsUntilWave(state, now) <= ANUBARAK_LATE_WAVE_LEFT_MS &&
           UsableSideTank(bot, state, 0) && UsableSideTank(bot, state, 1);
}

AnubarakNearHold NextNearHold(Player* bot, AnubarakState& state, uint8 side, uint32 now)
{
    Player* tank = UsableSideTank(bot, state, side);
    if (!state.nearValid || !tank || state.sending.Get())
        return AnubarakNearHold::None;

    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    uint8 fought = 0;
    uint8 held = 0;
    uint8 touching = 0;
    bool left = false;
    bool offFrost = false;
    for (Creature* burrower : UpBurrowers(bot, state))
    {
        bool const onTank = burrower->GetVictim() == tank;
        if (!onTank && SideIn(owners, burrower) != side)
            continue;

        if (LeftToSideTank(bot, state, burrower))
        {
            left = true;
            continue;
        }

        ++fought;
        held += onTank ? 1 : 0;
        if (!onTank || !SideTankTouches(tank, burrower))
            continue;

        ++touching;
        offFrost = offFrost || !UnitOnPermafrost(burrower);
    }

    if (held && NearHoldOf(state, side) == AnubarakNearHold::Back)
        return AnubarakNearHold::Back;

    if (!IsAnubarakSurfaced(state.phaseValue) || (!fought && (left || NextWaveLeft(bot, state, now))))
        return AnubarakNearHold::None;

    if (!touching || Dist2d(tank->GetPosition(), state.nearMeet[side]) > ANUBARAK_TANK_PATCH_ARRIVE)
    {
        state.nearTouchMs[side] = 0;
        return AnubarakNearHold::Meet;
    }

    if (!state.nearTouchMs[side])
        state.nearTouchMs[side] = now;

    return touching == fought || offFrost || getMSTimeDiff(state.nearTouchMs[side], now) >= ANUBARAK_SIDE_TOUCH_WAIT_MS
               ? AnubarakNearHold::Back
               : AnubarakNearHold::Meet;
}
}

void TrackNearHolds(Player* bot, AnubarakState& state, uint32 now)
{
    if (state.Patch(0) != state.nearPatches[0] || state.Patch(1) != state.nearPatches[1])
    {
        state.nearPatches[0] = state.Patch(0);
        state.nearPatches[1] = state.Patch(1);
        state.nearValid = false;
        Creature* const spheres[2] = {LatchedTankPatch(bot, state, 0), LatchedTankPatch(bot, state, 1)};
        if (spheres[0] && spheres[1])
        {
            AnubarakPursuit::NearHolds const holds =
                AnubarakPursuit::NearHoldsOf(ToPoint(spheres[0]->GetPosition()), ToPoint(spheres[1]->GetPosition()));
            state.nearValid = holds.valid;
            for (uint8 side = 0; side < 2 && state.nearValid; ++side)
            {
                float const z = spheres[side]->GetPositionZ();
                state.nearValid =
                    OnFloor(bot, Position(holds.meet[side].x, holds.meet[side].y, z), state.nearMeet[side]) &&
                    OnFloor(bot, Position(holds.back[side].x, holds.back[side].y, z), state.nearBack[side]);
            }
        }
    }

    state.near0 = static_cast<uint32>(NextNearHold(bot, state, 0, now));
    state.near1 = static_cast<uint32>(NextNearHold(bot, state, 1, now));
}

static bool AnubarakSideTankWaitsIn(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    if (!state)
        return false;

    int8 const side = GetAnubarakBurrowerTankSide(bot);
    return state->phaseValue == AnubarakPhase::Swarm ||
           (side >= 0 && NearHoldOf(*state, static_cast<uint8>(side)) == AnubarakNearHold::Meet);
}

Position GetAnubarakSideTankHold(Player* bot, uint8 side)
{
    AnubarakState const* state = StateOf(bot);
    if (state)
        for (GripDuty const& duty : state->gripDuties)
            if (duty.dk == bot->GetGUID() && duty.side == side)
                return duty.stand;

    Position send;
    if (state && GetAnubarakSendStand(bot, *state, side, send) != AnubarakSendStand::None)
        return send;

    Creature* patch = GetAnubarakTankPatch(bot, side);
    if (!patch)
        return GetAnubarakTankSpot(bot, side);

    AnubarakNearHold const stand = state ? NearHoldOf(*state, side) : AnubarakNearHold::None;
    if (stand == AnubarakNearHold::Meet)
        return state->nearMeet[side];

    Position const centre = patch->GetPosition();
    bool const backs = stand == AnubarakNearHold::Back;
    if (backs && Dist2d(*bot, centre) > AnubarakPursuit::NEAR_BACK + ANUBARAK_TANK_PATCH_ARRIVE)
        return state->nearBack[side];

    for (Creature* burrower : UpBurrowers(bot))
        if (burrower->GetVictim() == bot && !UnitOnPermafrost(burrower) &&
            (!backs || SideTankTouches(bot, burrower) ||
             Dist2d(burrower->GetPosition(), state->nearBack[side]) <= ANUBARAK_SIDE_TOUCH))
            return centre;

    if (backs)
        return state->nearBack[side];

    Position const anchor = GetAnubarakBossAnchor(bot);
    if (Dist2d(centre, anchor) < ANUBARAK_SIDE_TANK_RIM)
        return centre;

    Vec2 const dir = Toward(centre, anchor);
    Creature* other = GetAnubarakTankPatch(bot, 1 - side);
    if (!other)
        return Offset(centre, dir, ANUBARAK_SIDE_TANK_RIM);

    Position const otherCentre = other->GetPosition();
    Vec2 const otherDir = Toward(otherCentre, anchor, {-dir.x, -dir.y}, 0.1f);
    Creature* boss = GetAnubarak(bot);
    Position const lean = state && state->raidPointValid ? state->raidPoint : boss ? boss->GetPosition() : anchor;
    AnubarakPursuit::HoldDirs const dirs =
        AnubarakPursuit::SideHoldDirs(ToPoint(centre), ToPoint(otherCentre), {dir.x, dir.y}, {otherDir.x, otherDir.y},
                                      ToPoint(lean), ANUBARAK_SIDE_TANK_RIM, ANUBARAK_FRENZY_APART);
    if (!dirs.turned)
        return Offset(centre, dir, ANUBARAK_SIDE_TANK_RIM);

    Position valid;
    return OnFloor(bot, Offset(centre, {dirs.a.x, dirs.a.y}, ANUBARAK_SIDE_TANK_RIM), valid) ? valid : centre;
}

Position GetAnubarakSideTankRest(Player* bot, uint8 side)
{
    AnubarakState const* state = StateOf(bot);
    return state && state->nearValid && !state->sending.Get() ? state->nearBack[side]
                                                              : GetAnubarakSideTankHold(bot, side);
}

static bool AnubarakSideTankBacksUp(Player* bot, Position const& hold)
{
    bool const leads = AnubarakLeadsBurrowers(bot);
    std::vector<AnubarakPursuit::Point> onTank;
    for (Creature* burrower : UpBurrowers(bot))
    {
        if (burrower->GetVictim() != bot)
            continue;

        if (!leads && !UnitOnPermafrost(burrower))
        {
            RaidObs::NoteDerived(bot, "anub.backup", "frost");
            return false;
        }

        if (bot->GetExactDist2d(burrower) <= ANUBARAK_SIDE_BACKUP_REACH)
            onTank.push_back(ToPoint(burrower->GetPosition()));
    }

    bool const backs = AnubarakPursuit::BackUpKeepsFront(ToPoint(bot->GetPosition()), ToPoint(hold), onTank);
    RaidObs::NoteDerived(bot, "anub.backup", backs ? "back" : onTank.empty() ? "none" : "fore");
    return backs;
}

bool AnubarakSideTankKeepsLongDefensives(Player* bot)
{
    if (!bot->IsAlive() || !AnubarakEngaged(bot) || !AnubarakHeroic(bot) || GetAnubarakBurrowerTankSide(bot) < 0)
        return false;

    AnubarakState const* state = StateOf(bot);
    bool const earlyWave = state && state->phaseValue == AnubarakPhase::Surface && !AnubarakLateWaveLanded(*state);
    return bot->GetHealthPct() >= (earlyWave ? ANUBARAK_SIDE_EARLY_WAVE_KEEP_PCT : ANUBARAK_SIDE_DEFENSIVE_PCT);
}

bool AnubarakSideTankKeepsDefensive(Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && AnubarakSideTankKeepsLongDefensives(bot) &&
           std::max(info->RecoveryTime, info->CategoryRecoveryTime) >= ANUBARAK_SIDE_DEFENSIVE_KEEP_COOLDOWN_MS;
}

namespace
{
BurrowerPick PickBurrower(Player* bot)
{
    BurrowerPick pick;
    int8 const side = GetAnubarakBurrowerTankSide(bot);
    AnubarakState const* state = side >= 0 ? StateOf(bot) : nullptr;
    if (!state)
        return pick;

    pick.hold = GetAnubarakSideTankHold(bot, static_cast<uint8>(side));

    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, *state);
    Unit* current = CurrentTargetOf(bot);
    std::unordered_map<Player*, uint8> onMember;
    std::unordered_map<Player*, uint8> allOnMember;
    std::unordered_map<Player*, float> farOnMember;
    uint8 heldCount = 0;
    bool looseOnHealer = false;
    float looseDist = 0.0f;
    for (Creature* burrower : UpBurrowers(bot))
    {
        if (AnubarakCastsUnder(bot, *state, burrower))
            continue;

        if (burrower->GetVictim() == bot)
        {
            ++heldCount;
            bool const taunted = TauntedBy(burrower, bot);
            if (!pick.held || (taunted && !pick.heldTaunted) || (taunted == pick.heldTaunted && burrower == current))
            {
                pick.held = burrower;
                pick.heldTaunted = taunted;
            }

            continue;
        }

        Player* victim = burrower->GetVictim() ? burrower->GetVictim()->ToPlayer() : nullptr;
        if (victim)
            ++allOnMember[victim];

        bool const shouted = Dist2d(*bot, *burrower) <= ANUBARAK_SIDE_SHOUT_RADIUS;
        if (SideIn(owners, burrower) != side)
        {
            pick.otherNear = pick.otherNear || shouted;
            continue;
        }

        if (victim)
        {
            ++onMember[victim];
            float& farthest = farOnMember[victim];
            farthest = std::max(farthest, bot->GetExactDist2d(burrower));
        }

        pick.looseNear += shouted ? 1 : 0;
        bool const onHealer = victim && PlayerbotAI::IsHeal(victim);
        float const dist = Dist2d(burrower->GetPosition(), pick.hold);
        if (!pick.loose || (onHealer && !looseOnHealer) || (onHealer == looseOnHealer && dist < looseDist))
        {
            pick.loose = burrower;
            looseOnHealer = onHealer;
            looseDist = dist;
        }
    }

    bool const swarm = state->phaseValue == AnubarakPhase::Swarm;
    uint8 most = 0;
    for (auto const& [member, count] : onMember)
    {
        bool const rescue = !swarm && member->GetHealthPct() < ANUBARAK_TAUNT_RESCUE_PCT;
        uint8 const taken = rescue ? count : allOnMember[member];
        if (GetAnubarakBurrowerTankSide(member) >= 0 || heldCount + taken > ANUBARAK_BURROWERS_PER_SIDE)
            continue;

        if (count > most || (count == most && pick.rescue && member->GetGUID() < pick.rescue->GetGUID()))
        {
            pick.rescue = member;
            pick.rescueFar = farOnMember[member];
            most = count;
        }
    }

    return pick;
}

bool BossCapped(Player* bot)
{
    AnubarakMine* mine = StateOf(bot) ? Mine(bot) : nullptr;
    if (!mine || GetAnubarakBurrowerTankSide(bot) < 0)
        return false;

    ThreatCapLatch& latch = mine->sideBossCap;
    if (!latch.memo.Begin(getMSTime()))
        return latch.value;

    Creature* boss = GetAnubarak(bot);
    Unit* victim = boss ? boss->GetVictim() : nullptr;
    latch.value = victim && victim != bot &&
                  LatchThreatCap(bot, boss, victim, latch.capped, ANUBARAK_SIDE_BOSS_CAP, ANUBARAK_SIDE_BOSS_RELEASE);
    return latch.value;
}

struct SideAoe
{
    char const* spell = nullptr;
    Unit* target = nullptr;
    bool point = false;
    Position pos;
};

bool FindSideAoe(Player* bot, SideAoe& out)
{
    int8 const side = GetAnubarakBurrowerTankSide(bot);
    AnubarakState const* state = side >= 0 ? StateOf(bot) : nullptr;
    if (!state || !IsAnubarakSurfaced(state->phaseValue) || bot->HasAura(SPELL_MARK))
        return false;

    std::vector<SideAoeUnit> const units = SideAoeUnits(bot, *state, static_cast<uint8>(side));
    Unit* current = CurrentTargetOf(bot);
    std::vector<Unit*> own;
    for (SideAoeUnit const& unit : units)
        if (unit.kind == SideAoeKind::Own && bot->GetExactDist2d(unit.unit) <= ANUBARAK_SIDE_AOE_NEAR)
            own.push_back(unit.unit);

    std::sort(own.begin(), own.end(),
              [bot, current](Unit* a, Unit* b)
              {
                  if ((a == current) != (b == current))
                      return a == current;
                  return bot->GetExactDist2d(a) < bot->GetExactDist2d(b);
              });

    char const* why = "none";
    if (own.size() >= ANUBARAK_BURROWERS_PER_SIDE)
    {
        bool const capped = BossCapped(bot);
        Creature* boss = GetAnubarak(bot);
        Position const mid((own[0]->GetPositionX() + own[1]->GetPositionX()) / 2.0f,
                           (own[0]->GetPositionY() + own[1]->GetPositionY()) / 2.0f, own[0]->GetPositionZ());
        Vec2 const away = boss ? Toward(*boss, mid, {0.0f, 0.0f}, 0.01f) : Vec2{0.0f, 0.0f};
        bool const atHold = AtSideTankHold(bot, static_cast<uint8>(side));
        for (SideAoeSpell const& spell : SIDE_AOE_SPELLS)
        {
            uint32 const spellId = SpellIdOf(bot, spell.name);
            if (!spellId || !bot->HasSpell(spellId))
                continue;

            if (std::strcmp(spell.name, "holy wrath") == 0 &&
                AnubarakGoingUnderNear(bot, bot->GetPosition(), spell.radius))
                continue;

            char const* const wait = spell.ground && !atHold            ? "walk"
                                     : !SideAoeRunesReady(bot, spellId) ? "runes"
                                     : QueuedSwingSpell(bot) == spellId ? "queued"
                                                                        : nullptr;
            if (wait)
            {
                why = std::strcmp(why, "none") == 0 ? wait : why;
                continue;
            }

            std::vector<std::pair<Unit*, Position>> tries;
            if (spell.shape == SideAoeShape::Point)
                for (float shift : ANUBARAK_SIDE_AOE_SHIFTS)
                    tries.emplace_back(own[0], Offset(mid, away, shift));
            else if (spell.shape == SideAoeShape::Caster)
                tries.emplace_back(own[0], bot->GetPosition());
            else
                for (Unit* target : own)
                    if (spell.shape != SideAoeShape::Disease || Diseased(bot, target))
                        tries.emplace_back(target, target->GetPosition());

            for (auto const& [target, centre] : tries)
            {
                if (!SideAoeInReach(bot, spell, target, centre) || !AiOf(bot)->CanCastSpell(spell.name, target))
                    continue;

                SideAoeVerdict const verdict =
                    JudgeHits(SideAoeCastHits(bot, spell, spellId, target, centre, units), capped, true);
                if (verdict == SideAoeVerdict::Pass)
                {
                    out = {spell.name, target, spell.shape == SideAoeShape::Point, centre};
                    RaidObs::NoteDerived(bot, "anub.saoe", spell.name);
                    return true;
                }

                if (verdict == SideAoeVerdict::Cap)
                    why = "cap";
                else if (verdict == SideAoeVerdict::Other && std::strcmp(why, "cap") != 0)
                    why = "other";
            }
        }
    }

    RaidObs::NoteDerived(bot, "anub.saoe", why);
    return false;
}
}

bool AnubarakSideTankAoeDue(Player* bot)
{
    SideAoe aoe;
    return FindSideAoe(bot, aoe);
}

bool CastAnubarakSideTankAoe(Player* bot)
{
    SideAoe aoe;
    if (!FindSideAoe(bot, aoe))
        return false;

    if (!aoe.point)
        return AiOf(bot)->CastSpell(aoe.spell, aoe.target);

    uint32 const spellId = SpellIdOf(bot, aoe.spell);
    return spellId &&
           AiOf(bot)->CastSpell(spellId, aoe.pos.GetPositionX(), aoe.pos.GetPositionY(), aoe.pos.GetPositionZ());
}

bool AnubarakSideTankAreaAllowed(Player* bot, std::string const& spellName, Unit* target, bool area)
{
    int8 const side = GetAnubarakBurrowerTankSide(bot);
    AnubarakState const* state = side >= 0 ? StateOf(bot) : nullptr;
    if (!state)
        return true;

    if (spellName == "heroic strike")
    {
        uint32 const cleave = SpellIdOf(bot, "cleave");
        return !cleave || QueuedSwingSpell(bot) != cleave;
    }

    SideAoeSpell const* spell = FindSideAoeSpell(spellName);
    if (!spell && !area)
        return true;

    uint32 const spellId = SpellIdOf(bot, spellName);
    if (spell && spell->ground && (!AtSideTankHold(bot, static_cast<uint8>(side)) || !SideAoeRunesReady(bot, spellId)))
        return false;

    std::vector<SideAoeUnit> const units = SideAoeUnits(bot, *state, static_cast<uint8>(side));
    Unit* aimed = target && target != bot ? target : CurrentTargetOf(bot);
    if (!spell)
        return std::none_of(
            units.begin(), units.end(),
            [&](SideAoeUnit const& unit)
            {
                return unit.kind == SideAoeKind::Other &&
                       (InsideArea(bot->GetPosition(), unit.unit, ANUBARAK_SIDE_AOE_OTHER_REACH) ||
                        (aimed && InsideArea(aimed->GetPosition(), unit.unit, ANUBARAK_SIDE_AOE_OTHER_REACH)));
            });

    if (!aimed && spell->shape != SideAoeShape::Caster)
        return true;

    if (spell->shape == SideAoeShape::Disease && !Diseased(bot, aimed))
        return true;

    Position const centre = aimed ? aimed->GetPosition() : bot->GetPosition();
    return JudgeHits(SideAoeCastHits(bot, *spell, spellId, aimed ? aimed : bot, centre, units), BossCapped(bot),
                     false) == SideAoeVerdict::Pass;
}

namespace
{
bool StillRuns(Creature* burrower)
{
    Unit* victim = burrower ? burrower->GetVictim() : nullptr;
    return burrower && (!victim || !burrower->IsWithinMeleeRange(victim));
}
}

bool AnubarakSideTankSwarmLeash(Player* bot)
{
    if (!AnubarakEngaged(bot) || !AnubarakSideTankWaitsIn(bot))
        return false;

    int8 const side = GetAnubarakBurrowerTankSide(bot);
    Unit* target = CurrentTargetOf(bot);
    if (side < 0 || !IsNpc(target, ToCNpcs::NPC_NERUBIAN_BURROWER))
        return false;

    return target->GetVictim() == bot || StillRuns(target->ToCreature()) ||
           (AnubarakLeechingSwarmActive(bot) &&
            Dist2d(*target, GetAnubarakSideTankHold(bot, static_cast<uint8>(side))) > ANUBARAK_TAUNT_ARRIVE);
}

namespace
{
Creature* ScarabToPickUp(Player* bot)
{
    AnubarakState const* state = SweepOf(bot);
    if (!state)
        return nullptr;

    bool const heroic = AnubarakHeroic(bot);
    bool const ownOnly = heroic && state->phaseValue == AnubarakPhase::Submerged && IsAnubarakPickupTank(bot);
    bool const healersOnly = heroic && GetAnubarakBurrowerTankSide(bot) >= 0;
    auto const loose = [&](Creature* scarab)
    {
        Unit* victim = scarab->GetVictim();
        if (!Selectable(scarab) || scarab->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) || !victim ||
            (victim == bot) != ownOnly || bot->GetExactDist2d(scarab) > ANUBARAK_SCARAB_PICKUP_RANGE)
            return false;

        Player* player = victim->ToPlayer();
        return ownOnly || (!IsAnubarakTankPlayer(player) && (!healersOnly || (player && PlayerbotAI::IsHeal(player))));
    };
    return Lowest(ResolveAlive(bot, state->scarabs), loose,
                  [bot](Creature* scarab) { return bot->GetExactDist2d(scarab); });
}

bool TauntLands(Unit* victim, float dist, bool swarm)
{
    return dist <= ANUBARAK_TAUNT_ARRIVE || (!swarm && victim && victim->GetHealthPct() < ANUBARAK_TAUNT_RESCUE_PCT);
}

bool PickUpLoose(Player* bot, BurrowerPick const& pick, bool& tooFar)
{
    tooFar = false;
    float stop = 0.0f;
    PlayerbotAI* botAI = AiOf(bot);
    bool const swarm = AnubarakLeechingSwarmActive(bot);
    Creature* boss = GetAnubarak(bot);
    bool const bossOnRescue = boss && pick.rescue && boss->GetVictim() == pick.rescue;
    if (pick.rescue && pick.rescue != bot && !bossOnRescue && botAI->CanCastSpell("righteous defense", pick.rescue) &&
        AnubarakSpellInReach(bot, pick.rescue, "righteous defense", stop))
    {
        if (TauntLands(pick.rescue, pick.rescueFar, swarm))
            return botAI->CastSpell("righteous defense", pick.rescue);

        tooFar = true;
    }

    bool const bossClear = !boss || Dist2d(*bot, *boss) > ANUBARAK_SIDE_SHOUT_RADIUS + boss->GetCombatReach();
    if (pick.looseNear >= 2 && !pick.otherNear && bossClear && CastAreaShout(botAI))
        return true;

    if (TauntLands(pick.loose->GetVictim(), Dist2d(*bot, *pick.loose), swarm))
    {
        if (TryAnubarakTaunt(bot, pick.loose))
            return true;
    }
    else if (ReadyAnubarakTaunt(bot, pick.loose))
        tooFar = true;

    bool const gripOwed = static_cast<bool>(GetAnubarakGripDuty(bot));
    bool const charges = !AnubarakSideTankWaitsIn(bot) || !StillRuns(pick.loose);
    for (BurrowerCloser const& closer : BURROWER_CLOSERS)
        if (!(gripOwed && std::strcmp(closer.name, "death grip") == 0) && (charges || !closer.charges) &&
            botAI->CanCastSpell(closer.name, pick.loose) && AnubarakSpellInReach(bot, pick.loose, closer.name, stop))
            return botAI->CastSpell(closer.name, pick.loose);

    return false;
}
}

bool AnubarakSideTankBusy(Player* player) { return AiOf(player) && PickBurrower(player); }

bool AnubarakBurrowerPickupDue(Player* bot)
{
    return AnubarakEngaged(bot) && !AnubarakMainTankHoldsBoss(bot) && PickBurrower(bot);
}

bool HoldAnubarakBurrowers(AnubarakHoldAction& act, Player* bot)
{
    BurrowerPick const pick = PickBurrower(bot);
    Creature* target = pick.held ? pick.held : pick.loose;
    if (!target)
        return false;

    bool tooFar = false;
    if (pick.loose && PickUpLoose(bot, pick, tooFar))
    {
        RaidObs::NoteDerived(bot, "anub.sidetank", "pickup");
        return true;
    }

    RaidObs::NoteDerived(bot, "anub.sidetank", tooFar ? "far" : pick.held ? "hold" : "pickup");
    if (act.Attack(target))
        return true;

    if (pick.held ? pick.heldTaunted && !bot->IsWithinMeleeRange(pick.held)
                  : !AnubarakSideTankWaitsIn(bot) || !StillRuns(target))
        return false;

    if (Dist2d(*bot, pick.hold) <= ANUBARAK_TANK_PATCH_ARRIVE)
        return false;

    Position const walk = GetAnubarakSideTankWalk(bot, pick.hold);
    bool const backwards = AnubarakSideTankBacksUp(bot, walk);
    return !AnubarakSpikeReachesFirst(bot, pick.hold, backwards) &&
           Go(act, bot, walk, MovementPriority::MOVEMENT_COMBAT, backwards);
}

bool AnubarakSideTankReadyDue(Player* bot)
{
    return AnubarakEngaged(bot) && GetAnubarakBurrowerTankSide(bot) >= 0 && !bot->HasAura(SPELL_MARK) &&
           !AnubarakMainTankHoldsBoss(bot) && !PickBurrower(bot) && !AnubarakGathers(bot) && !IsAnubarakEscort(bot);
}

bool ReadyAnubarakSideTank(AnubarakHoldAction& act, Player* bot)
{
    int8 const side = GetAnubarakBurrowerTankSide(bot);
    if (side < 0)
        return false;

    RaidObs::NoteDerived(bot, "anub.sidetank", "ready");

    for (Unit* attacker : bot->getAttackers())
        if (IsNpc(attacker, ToCNpcs::NPC_SWARM_SCARAB) && act.Attack(attacker))
            return true;

    Position const hold = GetAnubarakSideTankHold(bot, static_cast<uint8>(side));
    Position const walk = GetAnubarakSideTankWalk(bot, hold);
    return Dist2d(*bot, hold) > ANUBARAK_TANK_PATCH_ARRIVE && !AnubarakSpikeReachesFirst(bot, hold) &&
           !WalkInFlight(bot, walk) && Go(act, bot, walk);
}

bool AnubarakSideTankHolds(Player* bot) { return AnubarakEngaged(bot) && GetAnubarakBurrowerTankSide(bot) >= 0; }

bool AnubarakSideTankDefensiveDue(Player* bot)
{
    if (!AnubarakSideTankHolds(bot) || !bot->IsAlive() ||
        (bot->GetAuraCount(sSpellMgr->GetSpellIdForDifficulty(SPELL_EXPOSE_WEAKNESS, bot)) <
             ANUBARAK_SIDE_DEFENSIVE_STACKS &&
         bot->GetHealthPct() >= ANUBARAK_SIDE_DEFENSIVE_PCT))
        return false;

    uint32 const defensive = NextTankDefensive(AiOf(bot), bot, nullptr, !AnubarakLeechingSwarmActive(bot));
    if (!defensive || !AnubarakSideTankKeepsDefensive(bot, defensive))
        return defensive != 0;

    RaidObs::NoteDerived(bot, "anub.defensive",
                         bot->GetHealthPct() < ANUBARAK_SIDE_DEFENSIVE_PCT ? "kept early" : "kept");
    return false;
}

bool AnubarakScarabPickupDue(Player* bot)
{
    if (!AnubarakEngaged(bot) || !IsAnubarakTankPlayer(bot))
        return false;

    AnubarakPhase const phase = PhaseOf(bot);
    if (IsAnubarakPickupTank(bot) && phase != AnubarakPhase::Submerged)
        return false;

    if (GetAnubarakBurrowerTankSide(bot) >= 0 &&
        ((!IsAnubarakSurfaced(phase) && !AnubarakHeroic(bot)) || AnubarakWaveImminent(bot) ||
         bot->HasAura(SPELL_MARK) || IsAnubarakEscort(bot)))
        return false;

    return !PickBurrower(bot) && ScarabToPickUp(bot);
}

bool PickUpAnubarakScarab(RaidRows::RaidTankAction& act, Player* bot)
{
    Creature* scarab = ScarabToPickUp(bot);
    if (!scarab)
        return false;

    bool const taunted = scarab->GetVictim() != bot && TryAnubarakTaunt(bot, scarab);
    return act.Attack(scarab) || taunted;
}
}
