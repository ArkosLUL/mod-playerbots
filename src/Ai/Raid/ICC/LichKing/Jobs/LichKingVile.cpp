/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingVile.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "LichKingDefile.h"
#include "LichKingInfest.h"
#include "LichKingStack.h"
#include "LichKingTanks.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDefensive.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float SOAK_OFFSETS[] = {22.0f, 25.0f, 20.0f};
constexpr float SOAK_TURNS_DEG[] = {0.0f, 15.0f, -15.0f, 30.0f, -30.0f};
constexpr float SOAK_NEAR = 18.0f;
constexpr float SOAK_FAR = 27.0f;
constexpr float SOAK_OFF_STACK = 10.0f;
constexpr float BURST_FROM = 5.0f;
constexpr float VILE_CLOSING_SPEED = 4.0f;
constexpr float VILE_SPEED = 6.1f;
constexpr float MEET_HEIGHT = 4.0f;
constexpr float MEET_OFF_RAID = 9.5f;
constexpr float MEET_SLACK = 2.0f;
constexpr float MEET_MIN_PCT = 50.0f;
constexpr uint32 MEET_STEP_MS = 200;
constexpr uint32 MEET_AGAIN_MS = 500;
constexpr size_t LANDING_MIN = 3;
constexpr float TRAP_DROP = 2.0f;
constexpr uint32 VILE_WAVE_MIN_MS = 5000;
constexpr uint32 CROSS_WAIT_MS = 4000;
constexpr uint32 CROSS_BACK_BEFORE_MS = 20000;
constexpr uint32 CROSS_BACK_LATEST_MS = 25000;
constexpr uint32 CROSS_BEFORE_HARVEST_MS = 12000;
constexpr uint32 LATE_SPELL_VILE_SPIRITS = 70498;
constexpr float SACRIFICE_REACH = 12.0f;
constexpr float SACRIFICE_MIN_PCT = 50.0f;

struct VileMeet
{
    ObjectGuid spirit;
    Position at;
    uint32 inMs = 0;
    uint32 lastMs = 0;
};

Position SideSpot(uint8 side)
{
    return PointAt(Position(LK_CENTER.GetPositionX(), LK_CENTER.GetPositionY(), FloorZ()), SideDeg(side), SIDE_R);
}

bool SoakStands(LateState const& st, Player* bot, Position const& p)
{
    return PlatformAccepts(bot, p) && !PuddleFouls(st, p);
}

bool FindSoakSpot(LateState const& st, Player* bot, Position& out)
{
    float const facing =
        st.stackCentre.GetAbsoluteAngle(SideSpot(st.oldSide)) * 180.0f / static_cast<float>(M_PI);
    for (float const offset : SOAK_OFFSETS)
        for (float const turn : SOAK_TURNS_DEG)
        {
            Position const spot = PointAt(st.stackCentre, facing + turn, offset);
            if (SoakStands(st, bot, spot))
            {
                out = spot;
                return true;
            }
        }

    return false;
}

float ApartFromRaid(LateState const& st, Position const& p)
{
    return std::min(p.GetExactDist2d(st.stackCentre), p.GetExactDist2d(st.camp));
}

bool FrostTrapReady(Player* member)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    if (!memberAI || member->getClass() != CLASS_HUNTER)
        return false;

    uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "frost trap")->Get();
    return spellId && !member->GetSpellHistory()->HasCooldown(spellId);
}

Player* VileSoaker(LateState const& st, Player* bot)
{
    LkState const* lk = LkStateOf(bot);
    Player* tank = lk ? LkReaperTaker(*lk, bot) : PlayerOf(bot, st.freeTank);
    return tank && tank->IsAlive() && OnPlatform(tank) ? tank : nullptr;
}

bool MeetsOnLine(LateState const& st, Player* soaker, LateSpiritInfo const& vile, VileMeet& meet)
{
    Player* victim = vile.woken && vile.victim != soaker->GetGUID() ? PlayerOf(soaker, vile.victim) : nullptr;
    if (!victim)
        return false;

    Position const feet(victim->GetPositionX(), victim->GetPositionY(), FloorZ());
    float const height = std::max(vile.pos.GetPositionZ() - FloorZ(), 0.0f);
    uint32 const flightMs = static_cast<uint32>(vile.pos.GetExactDist(feet) / VILE_SPEED * 1000.0f);
    float const speed = std::max(soaker->GetSpeed(MOVE_RUN), 1.0f);
    bool found = false;
    for (uint32 ms = 0; ms < flightMs; ms += MEET_STEP_MS)
    {
        float const flown = static_cast<float>(ms) / static_cast<float>(flightMs);
        Position const at(vile.pos.GetPositionX() + (feet.GetPositionX() - vile.pos.GetPositionX()) * flown,
                          vile.pos.GetPositionY() + (feet.GetPositionY() - vile.pos.GetPositionY()) * flown, FloorZ());
        if (height * (1.0f - flown) > MEET_HEIGHT || ApartFromRaid(st, at) < MEET_OFF_RAID)
            continue;

        meet.lastMs = ms;
        float const run = std::max(soaker->GetExactDist2d(at) - MEET_SLACK, 0.0f);
        if (found || run / speed * 1000.0f > static_cast<float>(ms) || !SoakStands(st, soaker, at))
            continue;

        found = true;
        meet.spirit = vile.guid;
        meet.at = at;
        meet.inMs = ms;
    }

    return found;
}

bool FindMeet(LateState const& st, Player* soaker, VileMeet& out)
{
    if (soaker->GetHealthPct() < MEET_MIN_PCT)
        return false;

    bool found = false;
    for (LateSpiritInfo const& vile : st.viles)
    {
        VileMeet meet;
        if (MeetsOnLine(st, soaker, vile, meet) && (!found || meet.lastMs < out.lastMs))
        {
            out = meet;
            found = true;
        }
    }

    return found;
}

uint32 SacrificeReady(Player* member)
{
    PlayerbotAI* ai = member->getClass() == CLASS_PALADIN ? GET_PLAYERBOT_AI(member) : nullptr;
    uint32 const spellId = ai ? RaidCoverSpellId(ai, RaidCover::DivineSacrifice) : 0;
    return spellId && KnownReady(member, spellId) && member->GetHealthPct() >= SACRIFICE_MIN_PCT ? spellId : 0;
}

bool VilesWoken(LateState const& st)
{
    return std::any_of(st.viles.begin(), st.viles.end(), [](LateSpiritInfo const& vile) { return vile.woken; });
}

bool SpiritAtRaid(LateState const& st)
{
    return std::any_of(st.viles.begin(), st.viles.end(), [&](LateSpiritInfo const& vile)
                       { return vile.woken && ApartFromRaid(st, vile.pos) <= SACRIFICE_REACH; });
}

ObjectGuid ElectSacrificer(LateState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    bool bestGuardian = false;
    for (Player* member : members)
    {
        if (!IsLkDutyBot(member) || !member->IsAlive() || !OnPlatform(member) || member->GetGUID() == st.soaker ||
            UnableToAct(member) || !SacrificeReady(member))
            continue;

        bool const guardian = RaidHasDivineGuardian(member);
        if (!best || (guardian != bestGuardian ? guardian : member->GetGUID() < best->GetGUID()))
        {
            best = member;
            bestGuardian = guardian;
        }
    }

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

ObjectGuid ElectTrapper(LateState const& st, std::vector<Player*> const& members)
{
    Player* best = nullptr;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->IsAlive() && OnPlatform(member) && member->GetGUID() != st.soaker &&
            FrostTrapReady(member) && (!best || member->GetGUID() < best->GetGUID()))
            best = member;

    return best ? best->GetGUID() : ObjectGuid::Empty;
}

bool CrossWaits(LateState const& st, Player* bot, uint32 now)
{
    if (getMSTimeDiff(st.waveMs, now) >= CROSS_WAIT_MS || PuddleFouls(st, st.holderSpot))
        return false;

    LkState const* lk = LkStateOf(bot);
    if (lk && !lk->heroic && IsLkHarvestDue(*lk, now, CROSS_BEFORE_HARVEST_MS))
        return false;

    return VilesWoken(st) &&
           std::none_of(st.nodes.begin(), st.nodes.end(), [&st](Position const& node) { return PuddleFouls(st, node); });
}

void StartWave(LateState& st, uint32 now)
{
    st.wave = true;
    st.waveMs = now;
}

bool CrossBackDue(LateState const& st, LkState const& lk, uint32 now)
{
    if (!st.crossBack || lk.harvestCasting)
        return false;

    auto const sinceCast = [&st](uint32 when) { return when && static_cast<int32>(when - st.vileCastMs) > 0; };
    return sinceCast(lk.returnMs) ||
           (!sinceCast(lk.harvestMs) && getMSTimeDiff(st.vileCastMs, now) >= CROSS_BACK_LATEST_MS);
}

void Cross(LateState& st)
{
    st.crossDue = false;
    st.crossBack = false;
    st.crossed = true;
    st.oldSide = st.side.Get();
    st.side = st.side.Get() == SIDE_EAST ? SIDE_WEST : SIDE_EAST;
    st.soaker.Clear();
    st.trapper.Clear();
    st.trapDropped = false;
    st.sacrificer.Clear();
    st.sacrificed = false;
    st.soakValid = false;
    st.platformDutiesRan = false;
}
}

void UpdateVileWave(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase,
                    uint32 now)
{
    if (!st.wave)
        return;

    if (getMSTimeDiff(st.waveMs, now) > VILE_WAVE_MIN_MS && st.viles.empty())
    {
        st.wave = false;
        st.soaker.Clear();
        st.trapper.Clear();
        st.sacrificer.Clear();
        st.soakValid = false;
        return;
    }

    if (phase != IccLichKingPhaseId::Three || !st.stackValid)
    {
        st.soakValid = false;
        return;
    }

    float const apart = st.stackCentre.GetExactDist2d(st.soakSpot);
    if (!st.soakValid || apart < SOAK_NEAR || apart > SOAK_FAR || !SoakStands(st, bot, st.soakSpot))
        st.soakValid = FindSoakSpot(st, bot, st.soakSpot);
    if (st.soakValid)
        st.trapSpot = Position((st.stackCentre.GetPositionX() + st.soakSpot.GetPositionX()) / 2.0f,
                               (st.stackCentre.GetPositionY() + st.soakSpot.GetPositionY()) / 2.0f, FloorZ());

    Player* soaker = VilesWoken(st) ? VileSoaker(st, bot) : nullptr;
    st.soaker = soaker ? soaker->GetGUID() : ObjectGuid::Empty;

    Player* trapper = PlayerOf(bot, st.trapper);
    if (!st.trapDropped && (!trapper || !OnPlatform(trapper) || !FrostTrapReady(trapper)))
        st.trapper = ElectTrapper(st, members);

    Player* sacrificer = PlayerOf(bot, st.sacrificer);
    if (!st.sacrificed && (!sacrificer || !SacrificeReady(sacrificer)) && SpiritAtRaid(st))
        st.sacrificer = ElectSacrificer(st, members);
}

uint32 GetLkVileSacrifice(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || st->sacrificed || st->sacrificer != bot->GetGUID() || UnableToAct(bot))
        return 0;

    return SacrificeReady(bot);
}

void DetectVileCast(LateState& st, Player* bot, Creature* boss, IccLichKingPhaseId phase, uint32 now)
{
    bool const casting = boss->FindCurrentSpellBySpellId(LATE_SPELL_VILE_SPIRITS) != nullptr;
    LkState const* lk = LkStateOf(bot);
    if (casting && !st.vileCasting && phase == IccLichKingPhaseId::Three && st.side.Get())
    {
        st.vileCastMs = now;
        st.crossBack = lk && lk->heroic && IsLkHarvestDue(*lk, now, CROSS_BACK_BEFORE_MS);
        if (!st.crossBack)
        {
            StartWave(st, now);
            st.crossDue = true;
            PlanCrossVia(st, bot);
        }
    }

    st.vileCasting = casting;
    if (phase == IccLichKingPhaseId::Three && lk && CrossBackDue(st, *lk, now))
    {
        StartWave(st, now);
        Cross(st);
    }
    else if (st.crossDue && !CrossWaits(st, bot, now))
        Cross(st);
}

bool StandsLoose(LateState const& st, Player* bot) { return st.wave && !VileSoaker(st, bot); }

bool IsVileShieldDue(uint32 instanceId, uint32 now, uint32 windowMs)
{
    LateState const* st = LateStateIn(instanceId);
    return st && st->wave && getMSTimeDiff(st->waveMs, now) <= windowMs;
}

bool IsLkSoaking(LkState const& lk, Player* bot)
{
    LateState const* st = lk.phase == IccLichKingPhaseId::Three ? LateStateIn(bot->GetInstanceId()) : nullptr;
    return st && st->wave && st->soaker && st->soaker != lk.holder;
}

std::vector<VileContact> VilesComing(LkState const& lk, Player* tank)
{
    std::vector<VileContact> coming;
    LateState const* st = lk.phase == IccLichKingPhaseId::Three ? LateStateIn(tank->GetInstanceId()) : nullptr;
    if (!st)
        return coming;

    VileMeet meet;
    if (st->wave && st->soaker == tank->GetGUID() && FindMeet(*st, tank, meet))
        coming.push_back({meet.spirit, meet.inMs});

    for (LateSpiritInfo const& vile : st->viles)
        if (vile.woken && vile.victim == tank->GetGUID())
        {
            float const left = std::max(tank->GetExactDist(vile.pos) - BURST_FROM, 0.0f);
            coming.push_back({vile.guid, static_cast<uint32>(left / VILE_CLOSING_SPEED * 1000.0f)});
        }

    return coming;
}

bool LkLandingInMs(LkState const& lk, Player* tank, uint32& inMs)
{
    LateState const* st = IsLkSoaking(lk, tank) ? LateStateIn(tank->GetInstanceId()) : nullptr;
    if (!st || st->soaker != tank->GetGUID())
        return false;

    auto const woken = std::count_if(st->viles.begin(), st->viles.end(),
                                     [](LateSpiritInfo const& vile) { return vile.woken; });
    std::vector<VileContact> const coming = VilesComing(lk, tank);
    if (static_cast<size_t>(woken) < LANDING_MIN || coming.empty())
        return false;

    inMs = std::min_element(coming.begin(), coming.end(),
                            [](VileContact const& a, VileContact const& b) { return a.inMs < b.inMs; })
               ->inMs;
    return true;
}

ObjectGuid PassingVile(LkState const& lk, Player* soaker)
{
    LateState const* st = IsLkSoaking(lk, soaker) ? LateStateIn(soaker->GetInstanceId()) : nullptr;
    if (!st || st->soaker != soaker->GetGUID())
        return ObjectGuid::Empty;

    ObjectGuid passing;
    float nearest = 0.0f;
    for (LateSpiritInfo const& vile : st->viles)
    {
        float const apart = ApartFromRaid(*st, vile.pos);
        if (!vile.woken || vile.victim == st->soaker || apart < SOAK_OFF_STACK ||
            soaker->GetExactDist(vile.pos) > TAUNT_RANGE || (passing && apart >= nearest))
            continue;

        passing = vile.guid;
        nearest = apart;
    }

    return passing;
}

bool VileWalk(LateState const& st, LateBot& bs, PlayerbotAI* botAI, uint32 now, LateWalkKind& kind, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!st.wave)
        return false;

    if (bot->GetGUID() == st.soaker)
    {
        if (getMSTimeDiff(bs.meetMs, now) >= MEET_AGAIN_MS)
        {
            VileMeet meet;
            bs.meetMs = now;
            bs.meets = FindMeet(st, bot, meet);
            bs.meetSpot = meet.at;
        }

        Position step;
        if ((!bs.meets && !st.soakValid) || !PlanStep(st, bot, bs.meets ? bs.meetSpot : st.soakSpot, step))
            return false;

        kind = LateWalkKind::Soak;
        spot = step;
        return true;
    }

    if (bot->GetGUID() != st.trapper || st.trapDropped || !st.soakValid || !VilesWoken(st))
        return false;

    if (bot->GetExactDist2d(st.trapSpot) <= TRAP_DROP)
        bs.trapDue = FrostTrapReady(bot);

    kind = LateWalkKind::Trap;
    spot = st.trapSpot;
    return true;
}

bool IsLkTrapDue(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->trapDue && !st->trapDropped;
}

bool IsLkVileStunHeld(PlayerbotAI* botAI)
{
    LateState const* st = LiveLateStateOf(botAI);
    LateBot const* bs = st ? BotOf(*st, botAI->GetBot()) : nullptr;
    return bs && bs->phase == IccLichKingPhaseId::Three && IsLkDutyBot(botAI->GetBot());
}
}
