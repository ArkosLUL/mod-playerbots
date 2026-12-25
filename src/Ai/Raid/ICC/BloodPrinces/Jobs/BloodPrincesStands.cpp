/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesStands.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <unordered_set>
#include <vector>

#include "BloodPrincesBombs.h"
#include "BloodPrincesFlames.h"
#include "BloodPrincesNuclei.h"
#include "BloodPrincesPlaces.h"
#include "BloodPrincesTanks.h"
#include "BloodPrincesVortex.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccBloodPrinces
{
namespace
{
constexpr float HEAL_TAKE = 36.0f;
constexpr float HEAL_KEEP = 38.0f;
constexpr uint8 BPC_PRINCE_PAIR = BPC_PRINCE_VALANAR | BPC_PRINCE_TALDARAM;
constexpr float VALANAR_RANGED_ZONE = 28.0f;
constexpr float VALANAR_RANGED_FLOOR_TAKE = 20.0f;
constexpr float VALANAR_RANGED_FLOOR_KEEP = 18.0f;
constexpr float RANGED_STAGE_COST = 1000.0f;
constexpr uint32 LEAD_WAIT_MS = 6000;
constexpr float HEALER_ZONE_COST = 1500.0f;
constexpr float HEALER_SHORT_COST = 1000.0f;
constexpr float OPENING_MARGIN = 3.0f;
constexpr float BPC_NITRO_THROWN = 20.0f;
constexpr uint32 BPC_NITRO_THROWN_MS = 5000;
constexpr float TANK_VORTEX_EDGE = VORTEX_CLEAR + 0.5f;
constexpr float TANK_EDGE_RISE = 2.5f;
constexpr float TANK_EDGE_THROUGH = 1.0f;

constexpr uint32 BPC_PRISON_REST_STACKS = 6;

constexpr float WALK_IN_SLACK = 1.5f;
constexpr float WALK_IN_RISE = 2.5f;
constexpr uint32 REGAIN_AFTER_MS = 5000;
constexpr float REGAIN_REACH = TAUNT_RANGE - 5.0f;

using IcecrownHelpers::IsHeroic;

bool TaldaramOwnSpot(BpcState const& st)
{
    return std::any_of(st.tank.begin(), st.tank.end(), [](auto const& entry)
                       { return entry.second == BPC_PRINCE_TALDARAM || entry.second == BPC_PRINCE_VALANAR; });
}

std::vector<Position> TankSpotsInUse(BpcState const& st)
{
    uint8 owned = 0;
    for (auto const& entry : st.tank)
        owned |= entry.second;

    std::vector<Position> spots;
    if (owned & BPC_PRINCE_VALANAR)
        spots.push_back(ICC_BPC_VALANAR_SPOT);
    if (owned & BPC_PRINCE_KELESETH)
        spots.push_back(ICC_BPC_KELESETH_SPOT);
    if (TaldaramOwnSpot(st))
        spots.push_back(ICC_BPC_TALDARAM_SPOT);

    return spots;
}

bool NodeUsable(BpcState const& st, uint8 id)
{
    if (id < 1 || id > BPC_NODE_COUNT || id == BPC_VALANAR_NODE)
        return false;

    if (id == BPC_TALDARAM_NODE && TaldaramOwnSpot(st))
        return false;

    return !InVortex(st, NodeSpot(id), VORTEX_CLEAR);
}

bool ReachesSpot(uint8 id, Position const& spot, float reach) { return NodeSpot(id).GetExactDist2d(spot) <= reach; }

bool InValanarZone(uint8 id) { return ReachesSpot(id, ICC_BPC_VALANAR_SPOT, VALANAR_RANGED_ZONE); }

bool InMeleeField(uint8 id) { return id >= BPC_STAGE_FIRST_NODE; }

void AssignHealers(BpcState& st, std::vector<Player*> const& healers, bool (&used)[BPC_NODE_COUNT + 1])
{
    std::vector<Position> const spots = TankSpotsInUse(st);
    uint8 const needed = static_cast<uint8>((healers.size() + 1) / 2);
    std::vector<uint8> reached(spots.size(), 0);
    auto const reachesAny = [&](uint8 id, float reach)
    {
        return spots.empty() || std::any_of(spots.begin(), spots.end(), [&](Position const& spot)
                                            { return ReachesSpot(id, spot, reach); });
    };
    auto const take = [&](uint8 id)
    {
        used[id] = true;
        for (size_t i = 0; i < spots.size(); ++i)
            reached[i] += ReachesSpot(id, spots[i], HEAL_TAKE) ? 1 : 0;
    };

    std::vector<Player*> open;
    for (Player* healer : healers)
    {
        auto const held = st.slot.find(healer->GetGUID());
        uint8 const id = held != st.slot.end() ? held->second : 0;
        if (NodeUsable(st, id) && !used[id] && !InMeleeField(id) && reachesAny(id, HEAL_KEEP))
            take(id);
        else
            open.push_back(healer);
    }

    for (Player* healer : open)
    {
        uint8 best = 0;
        float bestScore = 0.0f;
        for (uint8 node = 1; node <= BPC_NODE_COUNT; ++node)
        {
            if (used[node] || !NodeUsable(st, node) || InMeleeField(node) || !reachesAny(node, HEAL_TAKE))
                continue;

            float score = healer->GetExactDist2d(NodeSpot(node)) + (InValanarZone(node) ? HEALER_ZONE_COST : 0.0f);
            for (size_t i = 0; i < spots.size(); ++i)
                if (reached[i] < needed && !ReachesSpot(node, spots[i], HEAL_TAKE))
                    score += HEALER_SHORT_COST;

            if (!best || score < bestScore)
            {
                best = node;
                bestScore = score;
            }
        }

        if (best)
        {
            take(best);
            st.slot[healer->GetGUID()] = best;
        }
        else
            st.slot.erase(healer->GetGUID());
    }
}

bool HealerWithin(Player* bot, float range)
{
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive() && PlayerbotAI::IsHeal(member) && bot->GetExactDist(member) <= range)
            return true;

    return false;
}

bool StandInStays(BpcState const& st, Player* bot)
{
    return IsHeroic(bot) && !IsTankPlayer(bot) && OwnedBy(st, bot) == BPC_PRINCE_KELESETH;
}

bool KelesethWalkIn(BpcState const& st, Player* bot, Stand& stand, Position& spot)
{
    Creature* keleseth = PlayerbotAI::IsRanged(bot) ? nullptr : LivePrince(bot, BPC_PRINCE_KELESETH);
    if (!keleseth || keleseth != EmpoweredPrince(bot) || keleseth->GetVictim() != bot)
    {
        stand.walkedIn = false;
        NoteDerived(bot, "bpc.walkin", "none");
        return false;
    }

    stand.walkedIn = stand.walkedIn || bot->IsWithinMeleeRange(keleseth);
    if (stand.walkedIn)
    {
        NoteDerived(bot, "bpc.walkin", "in");
        return false;
    }

    float const reach = bot->GetMeleeRange(keleseth) - WALK_IN_SLACK;
    float const angle = keleseth->GetAngle(bot);
    float const x = keleseth->GetPositionX() + reach * std::cos(angle);
    float const y = keleseth->GetPositionY() + reach * std::sin(angle);
    float const z = bot->GetMapHeight(x, y, keleseth->GetPositionZ() + WALK_IN_RISE);
    spot.Relocate(x, y, z > INVALID_HEIGHT ? z : keleseth->GetPositionZ());
    bool const clear = !InVortex(st, spot, VORTEX_CLEAR);
    NoteDerived(bot, "bpc.walkin", clear ? "walk" : "wait");
    return clear;
}

bool KelesethRegain(BpcState const& st, Player* bot, Stand& stand, Position& spot)
{
    Creature* keleseth = LivePrince(bot, BPC_PRINCE_KELESETH);
    if (!keleseth || !keleseth->GetVictim() || keleseth->GetVictim() == bot)
    {
        stand.lostMs = 0;
        stand.regained = false;
        NoteDerived(bot, "bpc.regain", "none");
        return false;
    }

    uint32 const now = getMSTime();
    if (!stand.lostMs)
        stand.lostMs = now ? now : 1;

    if (stand.regained || getMSTimeDiff(stand.lostMs, now) < REGAIN_AFTER_MS)
    {
        NoteDerived(bot, "bpc.regain", "off");
        return false;
    }

    uint32 const tauntId = IcecrownHelpers::TauntSpellId(bot);
    bool const reach = tauntId ? EncounterHelpers::IsInSpellReach(bot, keleseth, tauntId)
                               : bot->GetExactDist(keleseth) <= TAUNT_RANGE;
    if (reach && bot->IsWithinLOSInMap(keleseth))
    {
        stand.regained = true;
        NoteDerived(bot, "bpc.regain", "in");
        return false;
    }

    float const angle = keleseth->GetAngle(bot);
    float const x = keleseth->GetPositionX() + REGAIN_REACH * std::cos(angle);
    float const y = keleseth->GetPositionY() + REGAIN_REACH * std::sin(angle);
    float const z = bot->GetMapHeight(x, y, keleseth->GetPositionZ() + WALK_IN_RISE);
    spot.Relocate(x, y, z > INVALID_HEIGHT ? z : keleseth->GetPositionZ());
    bool const clear = !InVortex(st, spot, VORTEX_CLEAR);
    NoteDerived(bot, "bpc.regain", clear ? "walk" : "wait");
    return clear;
}

bool OwnerMayRest(BpcState const& st, Player* bot)
{
    uint8 const owned = OwnedBy(st, bot);
    if (!owned)
        return true;

    if (PrinceBit(EmpoweredPrince(bot)) == BPC_PRINCE_KELESETH || !HealerWithin(bot, HEAL_KEEP))
        return false;

    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
        if (owned & bit)
            if (Creature* prince = LivePrince(bot, bit))
                if (prince->GetVictim() != bot)
                    return false;

    return true;
}

bool TankStandClear(BpcState const& st, Player* bot, Stand const& held, Position const& spot, bool edge,
                    Position& out)
{
    Position const* cover = nullptr;
    for (Position const& vortex : st.vortices)
        if (vortex.GetExactDist2d(spot) < VORTEX_CLEAR &&
            (!cover || vortex.GetExactDist2d(spot) < cover->GetExactDist2d(spot)))
            cover = &vortex;

    if (!cover)
    {
        out = spot;
        return true;
    }

    if (!edge)
        return false;

    if (held.kind == StandKind::Tank && !InVortex(st, held.spot, VORTEX_CLEAR) &&
        held.spot.GetExactDist2d(cover) <= TANK_VORTEX_EDGE + TANK_EDGE_THROUGH)
    {
        out = held.spot;
        return true;
    }

    for (Position const* through : {&spot, static_cast<Position const*>(bot)})
    {
        if (cover->GetExactDist2d(through) < TANK_EDGE_THROUGH)
            continue;

        float const angle = cover->GetAngle(through);
        float const x = cover->GetPositionX() + TANK_VORTEX_EDGE * std::cos(angle);
        float const y = cover->GetPositionY() + TANK_VORTEX_EDGE * std::sin(angle);
        float const z = bot->GetMapHeight(x, y, spot.GetPositionZ() + TANK_EDGE_RISE);
        if (z <= INVALID_HEIGHT || std::fabs(z - spot.GetPositionZ()) > TANK_EDGE_RISE)
            continue;

        out.Relocate(x, y, z);
        if (!InVortex(st, out, VORTEX_CLEAR))
            return true;
    }

    return false;
}

Stand const* HeldStand(PlayerbotAI* botAI)
{
    BpcState const* st = StandState(botAI);
    if (!st)
        return nullptr;

    auto const itr = st->stands.find(botAI->GetBot()->GetGUID());
    return itr != st->stands.end() && itr->second.kind != StandKind::None ? &itr->second : nullptr;
}

void HoldStand(Stand& stand, Player* bot, StandKind kind, Position const& spot)
{
    if (kind == StandKind::None)
    {
        stand.kind = StandKind::None;
        return;
    }

    if (stand.spot.GetExactDist2d(spot) > 0.5f)
        stand.settled = false;

    if (stand.kind != kind || stand.spot.GetExactDist2d(spot) > 0.5f)
    {
        stand.kind = kind;
        stand.spot = spot;
        stand.parked = false;
    }

    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = stand.parked ? distance <= BPC_STAND_UNPARK : distance <= BPC_STAND_PARK;
    stand.settled = stand.settled || stand.parked;
}

bool PathClear(Creature* prince, Position const& from, Position const& to, float clearance)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const lengthSq = dx * dx + dy * dy;
    float const along =
        lengthSq > 0.0f ? std::clamp(((prince->GetPositionX() - from.GetPositionX()) * dx +
                                      (prince->GetPositionY() - from.GetPositionY()) * dy) / lengthSq,
                                     0.0f, 1.0f)
                        : 0.0f;
    Position const nearest(from.GetPositionX() + dx * along, from.GetPositionY() + dy * along, from.GetPositionZ());
    return prince->GetExactDist2d(nearest) >= clearance;
}

bool OpeningClear(std::vector<Creature*> const& princes, Player* bot, Position const& from, Position const& to)
{
    return std::all_of(princes.begin(), princes.end(),
                       [&](Creature* prince)
                       {
                           float const clearance =
                               prince->GetAggroRange(bot) + prince->m_CombatDistance + OPENING_MARGIN;
                           return prince->GetExactDist2d(to) >= clearance && PathClear(prince, from, to, clearance);
                       });
}

bool LeaderInRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* leader = botAI->GetGroupLeader();
    return IccSameInstance(bot, leader) && leader->GetExactDist2d(ICC_BPC_ROOM_CENTER) <= BPC_ROOM_RANGE;
}

bool OpeningStand(BpcState const& st, PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();
    if (!st.openingReady || !bot->IsAlive() || !IsDutyBot(bot) || bot->IsInCombat() || !LeaderInRoom(botAI))
        return false;

    auto const held = st.slot.find(bot->GetGUID());
    if (held == st.slot.end() || held->second < 1 || held->second > BPC_NODE_COUNT)
        return false;

    std::vector<Creature*> princes;
    for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
        if (Creature* prince = PrinceUnit(bot, bit))
            if (prince->IsAlive())
                princes.push_back(prince);

    Position const& node = NodeSpot(held->second);
    Position const from = bot->GetPosition();
    if (!OpeningClear(princes, bot, node, node))
        return false;

    if (OpeningClear(princes, bot, from, node))
    {
        spot = node;
        return true;
    }

    float left = from.GetExactDist2d(node);
    bool routed = false;
    for (uint8 via = 1; via <= BPC_NODE_COUNT; ++via)
    {
        float const rest = NodeSpot(via).GetExactDist2d(node);
        if (rest < left && OpeningClear(princes, bot, from, NodeSpot(via)))
        {
            left = rest;
            spot = NodeSpot(via);
            routed = true;
        }
    }

    return routed;
}
}

void AssignOpeningNodes(BpcState& st, std::vector<Player*> const& members)
{
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    std::unordered_set<ObjectGuid> roster;
    for (Player* member : members)
    {
        bool const heals = PlayerbotAI::IsHeal(member);
        if (!IsDutyBot(member) || IsTankPlayer(member) || OwnedBy(st, member) ||
            (!heals && !PlayerbotAI::IsRanged(member)))
            continue;

        (heals ? healers : ranged).push_back(member);
        roster.insert(member->GetGUID());
    }

    std::sort(healers.begin(), healers.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());
    for (auto itr = st.slot.begin(); itr != st.slot.end();)
        itr = roster.count(itr->first) ? std::next(itr) : st.slot.erase(itr);

    bool used[BPC_NODE_COUNT + 1] = {};
    AssignHealers(st, healers, used);

    auto const rangedNode = [&](Player* member, uint8 id, bool keep)
    {
        float const distance = NodeUsable(st, id) ? NodeSpot(id).GetExactDist2d(ICC_BPC_VALANAR_SPOT) : 0.0f;
        return distance >= (keep ? VALANAR_RANGED_FLOOR_KEEP : VALANAR_RANGED_FLOOR_TAKE) &&
               distance <= RangedReach(member, keep) && !used[id];
    };
    for (Player* member : ranged)
    {
        auto const held = st.slot.find(member->GetGUID());
        if (held != st.slot.end() && rangedNode(member, held->second, true))
        {
            used[held->second] = true;
            continue;
        }

        uint8 best = 0;
        float bestScore = 0.0f;
        for (uint8 node = 1; node <= BPC_NODE_COUNT; ++node)
        {
            if (!rangedNode(member, node, false))
                continue;

            float const score =
                member->GetExactDist2d(NodeSpot(node)) + (InMeleeField(node) ? RANGED_STAGE_COST : 0.0f);
            if (!best || score < bestScore)
            {
                best = node;
                bestScore = score;
            }
        }

        if (best)
        {
            used[best] = true;
            st.slot[member->GetGUID()] = best;
        }
        else
            st.slot.erase(member->GetGUID());
    }
}

void DropOpeningNodes(BpcState& st)
{
    std::vector<ObjectGuid> dealt;
    for (auto const& entry : st.slot)
        dealt.push_back(entry.first);

    for (ObjectGuid const& guid : dealt)
        st.slot.erase(guid);
}

void UpdateStand(BpcState& st, Player* bot)
{
    Stand& stand = st.stands[bot->GetGUID()];
    StandKind kind = StandKind::None;
    Position spot;
    uint8 const owned = OwnedBy(st, bot);
    if (!owned || !StandInStays(st, bot))
    {
        stand.lostMs = 0;
        stand.regained = false;
    }

    if (owned)
    {
        bool holdingAll = true;
        for (uint8 bit : {BPC_PRINCE_VALANAR, BPC_PRINCE_KELESETH, BPC_PRINCE_TALDARAM})
            if (owned & bit)
                if (Creature* prince = LivePrince(bot, bit))
                    holdingAll = holdingAll && prince->GetVictim() == bot;

        uint32 const now = getMSTime();
        if (!holdingAll)
            stand.holdingMs = 0;
        else if (!stand.holdingMs)
            stand.holdingMs = now ? now : 1;

        bool const stays = StandInStays(st, bot);
        bool const leading = !holdingAll || stays || stand.arrived == owned ||
                             getMSTimeDiff(stand.holdingMs, now) >= LEAD_WAIT_MS || LeadsOwnPrinces(bot, owned);
        NoteDerived(bot, "bpc.lead", leading ? "go" : "wait");
        holdingAll = holdingAll && leading;

        spot = (owned & BPC_PRINCE_VALANAR)    ? ICC_BPC_VALANAR_SPOT
               : (owned & BPC_PRINCE_KELESETH) ? ICC_BPC_KELESETH_SPOT
                                               : ICC_BPC_TALDARAM_SPOT;
        bool const letGo =
            stays ? HealerWithin(bot, stand.kind == StandKind::Tank && !stand.walkingIn ? HEAL_TAKE : HEAL_KEEP)
                  : owned == BPC_PRINCE_KELESETH && st.kelesethParked && !PlayerbotAI::IsRanged(bot);
        Position walkIn;
        bool const walksIn = stays && KelesethWalkIn(st, bot, stand, walkIn);
        Position regain;
        bool const regains = stays && KelesethRegain(st, bot, stand, regain);
        stand.walkingIn = false;
        Position clear;
        if (holdingAll && !letGo && TankStandClear(st, bot, stand, spot, (owned & BPC_PRINCE_PAIR) != 0, clear))
        {
            kind = StandKind::Tank;
            spot = clear;
        }
        else if (walksIn && letGo)
        {
            kind = StandKind::Tank;
            spot = walkIn;
            stand.walkingIn = true;
        }
        else if (regains)
        {
            kind = StandKind::Tank;
            spot = regain;
        }
    }
    else if (PlaceStand(st, bot, spot))
        kind = StandKind::Node;

    HoldStand(stand, bot, kind, spot);
    if (kind == StandKind::Tank && stand.parked)
        stand.arrived = owned;
}

void UpdateOpeningStand(BpcState& st, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Position spot;
    bool const wanted = OpeningStand(st, botAI, spot);
    HoldStand(st.stands[bot->GetGUID()], bot, wanted ? StandKind::Node : StandKind::None, spot);
}

bool IsBpcOpeningStill(PlayerbotAI* botAI)
{
    BpcState const* st = OpeningState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !st->openingReady || !IsDutyBot(bot) || bot->IsInCombat() || !LeaderInRoom(botAI))
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return !PrinceBit(bot->GetVictim()) && !PrinceBit(target);
}

char const* GetBpcNitroWalk(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st || !IsDutyBot(bot))
        return nullptr;

    auto const itr = st->stands.find(bot->GetGUID());
    if (itr != st->stands.end() && itr->second.kind == StandKind::Tank && itr->second.settled &&
        !itr->second.parked && bot->GetExactDist2d(itr->second.spot) > BPC_NITRO_THROWN && st->landedMs &&
        getMSTimeDiff(st->landedMs, getMSTime()) <= BPC_NITRO_THROWN_MS && !IsBpcPrisonResting(botAI))
        return "thrown";

    return BombWalkFar(*st, bot) ? "bomb" : nullptr;
}

bool IsBpcHoldingStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->kind == StandKind::Node;
}

bool IsBpcHoldingTankStand(PlayerbotAI* botAI)
{
    Stand const* stand = HeldStand(botAI);
    return stand && stand->kind == StandKind::Tank;
}

bool GetBpcStandWalk(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = StandState(botAI);
    Stand const* stand = st ? HeldStand(botAI) : nullptr;
    if (!stand || stand->parked || InVortex(*st, stand->spot, VORTEX_TRIGGER) ||
        (stand->kind == StandKind::Tank && NucleusGrab(*st, botAI->GetBot())))
        return false;

    spot = stand->spot;
    return true;
}

bool IsBpcMovementOwned(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    return HeldStand(botAI) || st->soak.count(bot->GetGUID()) || BallChasing(*st, bot) ||
           InVortexWithoutPlace(*st, bot) || NucleusToWalkTo(*st, botAI) || IsBpcBallWaitHeld(botAI) ||
           IsBpcPrisonResting(botAI);
}

bool IsBpcPrisonHeld(PlayerbotAI* botAI) { return IsHeroic(botAI->GetBot()) && IsBpcLive(botAI); }

bool IsBpcStandInStaying(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    return st && StandInStays(*st, botAI->GetBot());
}

bool IsBpcPrisonResting(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    Creature* valanar = st && IsHeroic(bot) && IsDutyBot(bot) ? LivePrince(bot, BPC_PRINCE_VALANAR) : nullptr;
    if (!valanar)
        return false;

    uint32 const prisonId = sSpellMgr->GetSpellIdForDifficulty(SPELL_BPC_SHADOW_PRISON, valanar);
    bool const rest = bot->GetAuraCount(prisonId) >= BPC_PRISON_REST_STACKS && OwnerMayRest(*st, bot) &&
                      !st->scatterUntilMs && !InVortex(*st, bot->GetPosition(), VORTEX_TRIGGER) &&
                      !OnSideDuty(*st, bot) && !BombWalkFar(*st, bot) && PlaceWalkOf(*st, bot) != PlaceWalk::Bomb;
    NoteDerived(bot, "bpc.rest", rest ? "rest" : "none");
    return rest;
}
}
