/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AnubarakTargets.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <utility>
#include <vector>

#include "AnubarakBurrowers.h"
#include "AnubarakDodge.h"
#include "AnubarakSends.h"
#include "AnubarakSpheres.h"
#include "AnubarakStands.h"
#include "AnubarakTanks.h"
#include "AnubarakThreat.h"
#include "Creature.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ToCData.h"
#include "ToCSharedHelpers.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr uint32 ANUBARAK_BERSERK_MS = 600000;
constexpr float ANUBARAK_SWARM_BERSERK_MARGIN_S = 30.0f;

bool SwarmBerserkBehind(AnubarakState const& state, Creature* boss, uint32 now)
{
    uint32 const since = getMSTimeDiff(state.swarmMs, now);
    if (!state.swarm || since < ANUBARAK_SWARM_TTD_WINDOW_MS)
        return false;

    float const health = boss->GetHealthPct();
    float const perS = (state.swarmHpPct - health) * IN_MILLISECONDS / since;
    float const berserkLeftS =
        static_cast<float>(static_cast<int32>(state.pullMs + ANUBARAK_BERSERK_MS - now)) / IN_MILLISECONDS;
    return perS <= 0.0f || health / perS > berserkLeftS - ANUBARAK_SWARM_BERSERK_MARGIN_S;
}

constexpr float ANUBARAK_MELEE_LOOSE_BURROWER = 10.0f;
constexpr float ANUBARAK_MELEE_BOSS_REACH_SLACK = 1.0f;
constexpr float ANUBARAK_MELEE_STAND_ARRIVE = 1.5f;
constexpr float ANUBARAK_MELEE_STAND_DRIFT = 1.5f;
constexpr float ANUBARAK_MELEE_LAST_PCT = 50.0f;

Creature* LooseBurrowerNear(Player* bot, AnubarakState const& state)
{
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    auto const loose = [&](Creature* burrower)
    {
        Unit* victim = burrower->GetVictim();
        Player* player = victim ? victim->ToPlayer() : nullptr;
        int8 const side = SideIn(owners, burrower);
        return player && !IsAnubarakTankPlayer(player) &&
               bot->GetExactDist2d(burrower) <= ANUBARAK_MELEE_LOOSE_BURROWER &&
               !LeftToSideTank(bot, state, burrower) && (side < 0 || !UsableSideTank(bot, state, side));
    };
    return Lowest(UpBurrowers(bot, state), loose, [bot](Creature* unit) { return bot->GetExactDist2d(unit); });
}

bool IsAnubarakSkullTarget(Unit* unit)
{
    return unit->IsCreature() && (IsNpc(unit, ToCNpcs::NPC_ANUBARAK) || IsNpc(unit, ToCNpcs::NPC_NERUBIAN_BURROWER) ||
                                  IsNpc(unit, ToCNpcs::NPC_SWARM_SCARAB));
}

template <class Keep>
Creature* NearestScarab(Player* bot, AnubarakState const& state, Keep const& keep)
{
    auto const open = [&](Creature* scarab)
    {
        return Selectable(scarab) && !scarab->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) && scarab->IsInCombat() &&
               keep(scarab);
    };
    return Lowest(ResolveAlive(bot, state.scarabs), open, [bot](Creature* unit) { return bot->GetExactDist2d(unit); });
}

Creature* NearestDpsScarab(Player* bot, AnubarakState const& state, float reach = ANUBARAK_SCARAB_PICKUP_RANGE)
{
    return NearestScarab(bot, state, [bot, reach](Creature* scarab) { return bot->GetExactDist2d(scarab) <= reach; });
}

Creature* GatheredMeleeScarab(Player* bot, AnubarakState const& state)
{
    Position gather;
    bool const centre = GatherCentre(bot, state, gather);
    return NearestScarab(bot, state,
                         [&](Creature* scarab)
                         {
                             return bot->IsWithinMeleeRange(scarab) ||
                                    (centre && Dist2d(scarab->GetPosition(), gather) <= ANUBARAK_GATHER_SCARAB_REACH);
                         });
}

Unit* NoteDpsPick(Player* bot, Unit* pick, char const* branch)
{
    RaidObs::NoteDerived(bot, "anub.dps", branch);
    return pick;
}

struct MeleeRing
{
    float reach;
    float clearance;
};

MeleeRing MeleeBurrowerRing(Player* bot, AnubarakState const& state, Unit const* burrower)
{
    if (state.phaseValue == AnubarakPhase::Swarm && AnubarakHeroic(bot))
        return {bot->GetMeleeRange(burrower) - ANUBARAK_SWARM_MELEE_REACH_MARGIN, ANUBARAK_SWARM_MELEE_PATCH_CLEARANCE};

    return {ANUBARAK_MELEE_BURROWER_REACH, ANUBARAK_MELEE_PATCH_CLEARANCE};
}

bool BurrowerNearPatch(Creature* burrower, std::vector<Position> const& patches, MeleeRing const& ring)
{
    return AnyWithin(patches, burrower->GetPosition(), ring.clearance + ring.reach);
}

constexpr float ANUBARAK_MELEE_STAND_TURNS_DEG[] = {0.0f,   20.0f, -20.0f, 40.0f,  -40.0f, 60.0f,
                                                    -60.0f, 80.0f, -80.0f, 100.0f, -100.0f};

bool MeleeBurrowerStand(Player* bot, Creature* burrower, std::vector<Position> const& patches, MeleeRing const& ring,
                        bool floorChecked, Position& out)
{
    Creature* boss = GetAnubarak(bot);
    if (boss && !Selectable(boss))
        boss = nullptr;

    Position const at = burrower->GetPosition();
    auto const nearest = std::min_element(patches.begin(), patches.end(), [&at](Position const& a, Position const& b)
                                          { return Dist2d(at, a) < Dist2d(at, b); });
    if (nearest == patches.end())
        return false;

    Vec2 const away = Toward(*nearest, at, {1.0f, 0.0f}, 0.1f);
    float const outer = std::min(ring.reach + 0.5f, bot->GetMeleeRange(burrower));
    auto const clear = [&](Position const& point)
    { return Dist2d(point, at) <= outer && !AnyWithin(patches, point, ring.clearance); };

    float const bossReach = boss ? bot->GetMeleeRange(boss) - ANUBARAK_MELEE_BOSS_REACH_SLACK : 0.0f;
    struct Candidate
    {
        uint8 tier;
        float dist;
        Position pos;
    };

    std::vector<Candidate> candidates;
    for (float degrees : ANUBARAK_MELEE_STAND_TURNS_DEG)
    {
        Position const raw = Offset(at, Rotate(away, degrees * ANUBARAK_DEG_TO_RAD), ring.reach);
        if (!clear(raw))
            continue;

        uint8 tier = 2;
        float dist = boss ? Dist2d(boss->GetPosition(), raw) : Dist2d(bot->GetPosition(), raw);
        if (boss && dist <= bossReach)
        {
            tier = boss->HasInArc(static_cast<float>(M_PI), &raw) ? 1 : 0;
            dist = Dist2d(bot->GetPosition(), raw);
        }

        candidates.push_back({tier, dist, raw});
    }

    std::sort(candidates.begin(), candidates.end(), [](Candidate const& a, Candidate const& b)
              { return a.tier != b.tier ? a.tier < b.tier : a.dist < b.dist; });

    for (Candidate const& candidate : candidates)
    {
        out = candidate.pos;
        if (!floorChecked || (OnFloor(bot, candidate.pos, out) && clear(out)))
            return true;
    }

    return false;
}

bool MeleeReachesBurrower(Player* bot, AnubarakState const& state, Creature* burrower)
{
    std::vector<Position> const patches = PatchPositions(bot, state);
    MeleeRing const ring = MeleeBurrowerRing(bot, state, burrower);
    Position stand;
    return !BurrowerNearPatch(burrower, patches, ring) ||
           MeleeBurrowerStand(bot, burrower, patches, ring, false, stand);
}

bool MeleeTakesLast(Player* bot, AnubarakState const& state, uint8 side)
{
    Creature* focus = FocusOf(bot, state, side);
    if (!focus)
        return false;

    thread_local ToCGroupMemo<bool> takesMemo[2];
    return takesMemo[side].Get(
        bot,
        [&](bool& takes)
        {
            for (auto const& [guid, served] : state.dpsSide)
            {
                Player* member = served == side ? LivingPlayer(bot, guid) : nullptr;
                if (member && PlayerbotAI::IsMelee(member) && MeleeReachesBurrower(member, state, focus))
                {
                    takes = true;
                    return;
                }
            }
        },
        focus->GetGUID());
}

Creature* SwarmLeftover(Player* bot, AnubarakState const& state, int8 side)
{
    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    Creature* best = nullptr;
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
    {
        int8 const owner = SideIn(owners, burrower);
        if (!state.swarmBurrowers.count(burrower->GetGUID()) || owner < 0 || (side >= 0 && owner != side) ||
            !IsFocusableBurrower(bot, state, burrower) || !MeleeReachesBurrower(bot, state, burrower) ||
            AnubarakBurrowerThreatCapped(bot, burrower))
            continue;

        float const pct = burrower->GetHealthPct();
        if (!best || pct < best->GetHealthPct() ||
            (!(best->GetHealthPct() < pct) && burrower->GetGUID() < best->GetGUID()))
            best = burrower;
    }

    return best;
}

bool AimWaveAreas(Player* bot, AnubarakState& state, Creature* boss)
{
    state.waveAims.clear();
    if (!boss || !IsAnubarakSurfaced(state.phaseValue) || state.sending.Get())
        return false;

    std::unordered_map<ObjectGuid, uint8> const& owners = BurrowerOwners(bot, state);
    std::vector<AnubarakPursuit::AreaTarget> targets;
    size_t sides[2] = {0, 0};
    bool all = true;
    for (Creature* burrower : ResolveAlive(bot, state.burrowers))
    {
        int8 const side = SideIn(owners, burrower);
        if (side < 0 || LeftToSideTank(bot, state, burrower))
            continue;

        if (!IsFocusableBurrower(bot, state, burrower))
        {
            all = false;
            continue;
        }

        ++sides[side];
        targets.push_back({ToPoint(burrower->GetPosition()), burrower->GetCombatReach(), side});
    }

    if (!sides[0] || !sides[1])
        return false;

    size_t const burrowers = targets.size();
    targets.push_back({ToPoint(boss->GetPosition()), boss->GetCombatReach(), -1});
    state.waveAims = AnubarakPursuit::AreaAims(targets, ANUBARAK_WAVE_AREA_RADIUS);
    auto const reachesAll = [&](std::vector<AnubarakPursuit::AreaAim> const& aims)
    { return !aims.empty() && static_cast<size_t>(aims.front().burrowers) == burrowers; };
    return all && (reachesAll(state.waveAims) ||
                   (state.together.Get() && reachesAll(AnubarakPursuit::AreaAims(
                                                targets, ANUBARAK_WAVE_AREA_RADIUS + ANUBARAK_WAVE_AREA_KEEP))));
}
}

Creature* AnubarakSideMeleeFocus(Player* bot)
{
    AnubarakState const* state = StateOf(bot);
    if (!state || state->phaseValue != AnubarakPhase::Submerged || !state->sideMelee.count(bot->GetGUID()) ||
        bot->HasAura(SPELL_MARK))
        return nullptr;

    int8 const side = DpsSideOf(bot, *state);
    Creature* focus = side >= 0 ? FocusOf(bot, *state, static_cast<uint8>(side)) : nullptr;
    return focus && focus->IsAlive() && Selectable(focus) && MeleeReachesBurrower(bot, *state, focus) &&
                   !AnubarakBurrowerThreatCapped(bot, focus)
               ? focus
               : nullptr;
}

void TrackWaveAims(Player* bot, AnubarakState& state, Creature* boss)
{
    state.together = AimWaveAreas(bot, state, boss) ? 1 : 0;
}

namespace
{
constexpr float ANUBARAK_BURROWER_REACH = 3.0f;
constexpr int ANUBARAK_WAVE_AREA_HITS = 3;

struct WaveAreaSpell
{
    uint8 cls;
    char const* name;
    float radius;
    bool lingers;
};

constexpr WaveAreaSpell WAVE_AREA_SPELLS[] = {
    {CLASS_MAGE, "flamestrike", 8.0f, true},
    {CLASS_MAGE, "blizzard", 8.0f, false},
    {CLASS_HUNTER, "volley", 8.0f, false},
    {CLASS_DRUID, "hurricane", 10.0f, false},
    {CLASS_DEATH_KNIGHT, "death and decay", 10.0f, false},
};

bool WaveAimPulls(Player* bot, Position const& at, float radius)
{
    float const reach = radius + ANUBARAK_BURROWER_REACH;
    return AnubarakBurrowerNear(bot, at, reach, true) || AnubarakBurrowerThreatCappedNear(bot, at, reach) ||
           AnubarakBurrowerAreaCappedNear(bot, at, radius);
}

struct WaveArea
{
    uint32 spellId = 0;
    char const* name = nullptr;
    int hits = 0;
    Position pos;
};

bool FindWaveArea(Player* bot, WaveArea& out)
{
    AnubarakState const* state = IsToCDpsBot(bot) ? StateOf(bot) : nullptr;
    if (!state || state->waveAims.empty() || state->waveAims.front().hits < ANUBARAK_WAVE_AREA_HITS ||
        (state->push && state->phaseValue == AnubarakPhase::Surface) || bot->GetCurrentSpell(CURRENT_GENERIC_SPELL) ||
        bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL) || AnubarakThreatCapped(bot))
        return false;

    int const most = state->waveAims.front().hits;
    if (std::any_of(state->waveAims.begin(), state->waveAims.end(),
                    [most](AnubarakPursuit::AreaAim const& aim) { return aim.hits == most && !aim.bothSides; }))
        return false;

    uint8 const cls = bot->getClass();
    PlayerbotAI* botAI = AiOf(bot);
    if ((cls != CLASS_DEATH_KNIGHT &&
         (!PlayerbotAI::IsRangedDps(bot) || !botAI->HasStrategy("aoe", BOT_STATE_COMBAT))) ||
        AnubarakSphereShooterHolds(bot))
        return false;

    Creature* boss = GetAnubarak(bot);
    for (WaveAreaSpell const& spell : WAVE_AREA_SPELLS)
    {
        if (spell.cls != cls)
            continue;

        uint32 const spellId = SpellIdOf(bot, spell.name);
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || !bot->HasSpell(spellId) || bot->GetSpellHistory()->HasCooldown(spellId) ||
            (spell.lingers && bot->GetDynObject(spellId)))
            continue;

        float const range = info->GetMaxRange(false, bot);
        for (AnubarakPursuit::AreaAim const& aim : state->waveAims)
        {
            if (aim.hits < most)
                break;

            Position const pos(aim.at.x, aim.at.y, boss ? boss->GetPositionZ() : ANUBARAK_ROOM_CENTER.GetPositionZ());
            if (bot->GetExactDist2d(&pos) > range || WaveAimPulls(bot, pos, spell.radius) ||
                !botAI->CanCastSpell(spellId, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ()))
                continue;

            out = {spellId, spell.name, aim.hits, pos};
            return true;
        }
    }

    return false;
}
}

bool AnubarakWaveAreaDue(Player* bot)
{
    WaveArea area;
    return FindWaveArea(bot, area);
}

bool CastAnubarakWaveArea(Player* bot)
{
    WaveArea area;
    if (!FindWaveArea(bot, area) ||
        !AiOf(bot)->CastSpell(area.spellId, area.pos.GetPositionX(), area.pos.GetPositionY(), area.pos.GetPositionZ()))
        return false;

    RaidObs::Note(bot, "anub.area", std::string(area.name) + ":" + std::to_string(area.hits));
    return true;
}

Unit* GetAnubarakDpsTarget(Player* bot)
{
    AnubarakState const* state = IsToCDpsBot(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return nullptr;

    if (AnubarakSphereShooterHolds(bot))
        return NoteDpsPick(bot, nullptr, "none");

    Creature* focus[2] = {FocusOf(bot, *state, 0), FocusOf(bot, *state, 1)};
    int8 const side = DpsSideOf(bot, *state);
    bool const melee = PlayerbotAI::IsMelee(bot);
    bool const swarm = state->phaseValue == AnubarakPhase::Swarm && AnubarakHeroic(bot);
    AnubarakRangedSide const ranged =
        swarm || state->together.Get() ? GetAnubarakRangedSide(bot, *state) : AnubarakRangedSide();
    if (swarm && !melee)
        for (uint8 i = 0; i < 2; ++i)
            if (ranged.last[i] && MeleeTakesLast(bot, *state, i))
                focus[i] = nullptr;

    int8 const first = !melee && ranged.side >= 0 ? ranged.side : side;
    Creature* own = first >= 0 ? focus[first] : (focus[0] ? focus[0] : focus[1]);
    Creature* other = first >= 0 ? focus[1 - first] : nullptr;
    if (own && melee && !MeleeReachesBurrower(bot, *state, own))
        own = nullptr;

    bool const capped = own && AnubarakBurrowerThreatCapped(bot, own);
    if (capped)
        own = nullptr;

    bool const otherCapped = other && !melee && AnubarakBurrowerThreatCapped(bot, other);
    if (otherCapped)
        other = nullptr;

    char const* ownBranch = "burrower";
    if (!melee && ranged.side >= 0)
    {
        ownBranch = !own ? "rest" : ranged.more ? "more" : "weak";
        if (!own)
            std::swap(own, other);
    }

    if (Unit* skull = GetToCHumanSkull(AiOf(bot), &IsAnubarakSkullTarget))
        return NoteDpsPick(bot, skull, "skull");

    bool const gathered = melee && AnubarakGathers(bot);
    if (gathered)
        if (Creature* scarab = GatheredMeleeScarab(bot, *state))
            return NoteDpsPick(bot, scarab, "scarab");

    if (melee)
        if (Creature* loose = LooseBurrowerNear(bot, *state))
            return NoteDpsPick(bot, loose, "loose");

    if (melee && !gathered)
        if (Creature* sideFocus = AnubarakSideMeleeFocus(bot))
        {
            RaidObs::NoteDerived(bot, "anub.gather", "side");
            return NoteDpsPick(bot, sideFocus, "side");
        }

    if (gathered)
        return NoteDpsPick(bot, nullptr, "none");

    if (state->push && state->phaseValue == AnubarakPhase::Surface && !AnubarakThreatCapped(bot))
        if (Creature* him = GetAnubarak(bot); him && Selectable(him))
            return NoteDpsPick(bot, him, "push");

    if (swarm && !melee)
        if (Creature* send = GetAnubarakSendTarget(bot, *state))
            return NoteDpsPick(bot, send, "send");

    bool const swarmMelee = melee && swarm;
    if (own && swarmMelee && side >= 0 && ranged.last[side] &&
        (ranged.up[side] == 1 || own->GetHealthPct() < ANUBARAK_MELEE_LAST_PCT))
        return NoteDpsPick(bot, own, "last");

    if (own && swarmMelee)
        if (Creature* him = GetAnubarak(bot); him && SwarmBerserkBehind(*state, him, getMSTime()))
        {
            Creature* left = state->swarmBurrowers.count(own->GetGUID()) ? own : SwarmLeftover(bot, *state, side);
            return left ? NoteDpsPick(bot, left, "left") : NoteDpsPick(bot, him, "berserk");
        }

    if (own)
        return NoteDpsPick(bot, own, ownBranch);

    bool const surfaced = IsAnubarakSurfaced(state->phaseValue);
    if (surfaced)
        if (Creature* scarab =
                melee ? NearestDpsScarab(bot, *state, ANUBARAK_GATHER_MELEE_SCARAB) : NearestDpsScarab(bot, *state))
            return NoteDpsPick(bot, scarab, "scarab");

    if (!melee && other)
        return NoteDpsPick(bot, other, "burrower");

    if (swarmMelee)
        if (Creature* left = SwarmLeftover(bot, *state, side))
            return NoteDpsPick(bot, left, "left");

    Creature* boss = GetAnubarak(bot);
    if (boss && Selectable(boss))
        return NoteDpsPick(bot, boss, capped || otherCapped ? "capped" : "boss");

    if (Creature* scarab = state->phaseValue == AnubarakPhase::Submerged ? NearestDpsScarab(bot, *state) : nullptr)
        return NoteDpsPick(bot, scarab, "scarab");

    return NoteDpsPick(bot, nullptr, "none");
}

namespace
{
bool HeldMeleeStand(Player* bot, Creature* burrower, Position& out)
{
    AnubarakState const* state = StateOf(bot);
    AnubarakMine* mine = state ? Mine(bot) : nullptr;
    if (!mine)
        return false;

    std::vector<Position> const patches = PatchPositions(bot, *state);
    MeleeRing const ring = MeleeBurrowerRing(bot, *state, burrower);
    if (!BurrowerNearPatch(burrower, patches, ring))
        return false;

    std::optional<MeleeStandLatch> const& held = mine->meleeStand;
    if (held && held->burrower == burrower->GetGUID() &&
        Dist2d(burrower->GetPosition(), held->at) <= ANUBARAK_MELEE_STAND_DRIFT &&
        Dist2d(burrower->GetPosition(), held->stand) <= bot->GetMeleeRange(burrower) &&
        !AnyWithin(patches, held->stand, ring.clearance))
    {
        out = held->stand;
        return true;
    }

    if (!MeleeBurrowerStand(bot, burrower, patches, ring, true, out))
        return false;

    mine->meleeStand = MeleeStandLatch{burrower->GetGUID(), burrower->GetPosition(), out};
    return true;
}
}

bool AnubarakMeleeBurrowerStandApplies(Player* bot)
{
    if (!IsToCDpsBot(bot) || !PlayerbotAI::IsMelee(bot) || bot->HasAura(SPELL_MARK))
        return false;

    AnubarakState const* state = StateOf(bot);
    Unit* target = CurrentTargetOf(bot);
    Creature* burrower = target ? target->ToCreature() : nullptr;
    if (!state || !IsNpc(burrower, ToCNpcs::NPC_NERUBIAN_BURROWER))
        return false;

    std::vector<Position> const patches = PatchPositions(bot, *state);
    MeleeRing const ring = MeleeBurrowerRing(bot, *state, burrower);
    Position stand;
    return BurrowerNearPatch(burrower, patches, ring) && MeleeBurrowerStand(bot, burrower, patches, ring, false, stand);
}

bool AnubarakMeleeNeedsBurrowerStand(Player* bot)
{
    AnubarakState const* state =
        AnubarakMeleeBurrowerStandApplies(bot) && !IsAnubarakDodgeHeld(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    Unit* burrower = CurrentTargetOf(bot);
    float const clearance = MeleeBurrowerRing(bot, *state, burrower).clearance;
    if (AnyWithin(PatchPositions(bot, *state), bot->GetPosition(), clearance) || !bot->IsWithinMeleeRange(burrower))
        return true;

    AnubarakMine const* mine = MineOf(bot);
    return mine && mine->meleeStand && mine->meleeStand->burrower == burrower->GetGUID() &&
           Dist2d(bot->GetPosition(), mine->meleeStand->stand) > ANUBARAK_MELEE_STAND_ARRIVE;
}

bool WalkToAnubarakMeleeStand(RaidWalkAction& walk, Player* bot)
{
    Unit* target = CurrentTargetOf(bot);
    Creature* burrower = target ? target->ToCreature() : nullptr;
    Position stand;
    if (!burrower || !HeldMeleeStand(bot, burrower, stand))
    {
        RaidObs::NoteDerived(bot, "anub.mstand", "none");
        return false;
    }

    Position const leg = GetAnubarakPatchSafeLeg(bot, stand);
    bool const clear = AnubarakWalkClearOfSpike(bot, stand);
    RaidObs::NoteDerived(bot, "anub.mstand", clear ? "walk" : "wait");
    if (clear)
        return GoUnlessUnderWay(walk, bot, leg);

    StopWalkTo(bot, leg, stand);
    return false;
}
}
