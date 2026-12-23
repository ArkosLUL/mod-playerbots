/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimGauntlet.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <list>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "Group.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "ThorimColossus.h"
#include "ThorimSquads.h"
#include "ThorimStartPack.h"
#include "ThorimState.h"
#include "ThorimTargets.h"
#include "Timer.h"

namespace UldThorim
{
namespace
{
struct GauntletWaypoint
{
    Position const* position;
    float radius;
};

std::array<GauntletWaypoint, ULDUAR_THORIM_GAUNTLET_WAYPOINTS> const leftLaneWaypoints = {{
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_6_YARDS_1, 6.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_6_YARDS_2, 6.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_5_YARDS_1, 5.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_10_YARDS_1, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_10_YARDS_2, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_10_YARDS_3, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_10_YARDS_4, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_LEFT_SIDE_2_YARDS_1, 2.0f},
}};

std::array<GauntletWaypoint, ULDUAR_THORIM_GAUNTLET_WAYPOINTS> const rightLaneWaypoints = {{
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_6_YARDS_1, 6.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_6_YARDS_2, 6.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_5_YARDS_1, 5.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_10_YARDS_1, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_10_YARDS_2, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_10_YARDS_3, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_10_YARDS_4, 10.0f},
    {&ULDUAR_THORIM_GAUNTLET_RIGHT_SIDE_2_YARDS_1, 2.0f},
}};

std::array<GauntletWaypoint, ULDUAR_THORIM_GAUNTLET_WAYPOINTS> const& LaneWaypoints(bool leftLane)
{
    return leftLane ? leftLaneWaypoints : rightLaneWaypoints;
}

constexpr uint32 THORIM_ARENA_LEVER_ENTRY = 194264;
constexpr float THORIM_LEVER_SEARCH_RANGE = 150.0f;
constexpr uint32 THORIM_FIRST_COLOSSUS_DOORS_ENTRY = 194557;

constexpr uint8 THORIM_FIRST_PACK_SPOT = 2;
constexpr uint8 THORIM_SECOND_PACK_SPOT = 6;
constexpr float THORIM_PACK_SPLIT_Y = -320.0f;

Position const THORIM_RUNE_GIANT_SPAWN(2134.57f, -440.318f, 438.331f);
constexpr float THORIM_RAMP_ADD_SEARCH_RANGE = 100.0f;

bool OnThisInstance(Player const* member, Player const* bot)
{
    return member && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
           member->GetInstanceId() == bot->GetInstanceId();
}

bool ThorimGauntletSquadWithin(Player* bot, ThorimEncounterState const& state, float distance)
{
    if (getMSTimeDiff(state.leadStepMs, getMSTime()) >= ULDUAR_THORIM_LEAD_STALL_MS)
        return true;

    Group* group = bot->GetGroup();
    if (!group)
        return true;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member == bot || !OnThisInstance(member, bot) || !member->IsAlive() || !IsBotPlayer(member) ||
            PlayerbotAI::IsHeal(member) || SquadOf(state, member) != ThorimSquad::Gauntlet)
            continue;

        if (bot->GetDistance2d(member) > distance)
            return false;
    }

    return true;
}

bool ThorimColossusDoorsOpen(PlayerbotAI* botAI, Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    GameObject* doors = state && state->colossusDoorsGuid ? botAI->GetGameObject(state->colossusDoorsGuid) : nullptr;
    return doors && doors->GetGoState() == GO_STATE_ACTIVE;
}

bool ThorimGauntletLeaderFighting(PlayerbotAI* botAI, Player* bot)
{
    if (ThorimGauntletFighting(botAI, bot))
        return true;

    for (Unit* attacker : bot->getAttackers())
        if (attacker && attacker->IsAlive() && IsThorimGauntletMob(attacker))
            return true;

    return false;
}

bool ThorimCorridorTrashNear(PlayerbotAI* botAI)
{
    ThorimEncounterTargets targets;
    GatherThorimEncounterTargets(botAI, targets);

    auto const corridorTrash = [](Unit* unit)
    { return unit->GetEntry() == NPC_IRON_RING_GUARD || unit->GetEntry() == NPC_DARK_RUNE_ACOLYTE_G; };

    return std::any_of(targets.guards.begin(), targets.guards.end(), corridorTrash) ||
           std::any_of(targets.acolytes.begin(), targets.acolytes.end(), corridorTrash);
}

struct EngagedPack
{
    bool engaged = false;
    bool carried = true;
    uint8 spot = THORIM_SECOND_PACK_SPOT;
};

EngagedPack FindThorimEngagedPack(PlayerbotAI* botAI, Player* bot)
{
    ThorimEncounterTargets targets;
    GatherThorimEncounterTargets(botAI, targets);

    EngagedPack pack;
    for (std::vector<Unit*> const* mobs : {&targets.guards, &targets.acolytes})
        for (Unit* mob : *mobs)
        {
            if (!mob->IsInCombat() || !IsThorimCorridorMob(mob))
                continue;

            pack.engaged = true;
            if (mob->ToCreature()->GetHomePosition().GetPositionY() > THORIM_PACK_SPLIT_Y)
                pack.spot = THORIM_FIRST_PACK_SPOT;

            if (mob->GetEntry() == NPC_IRON_RING_GUARD && mob->GetVictim() != bot)
                pack.carried = false;
        }

    return pack;
}

bool ThorimLeadShortOfPullLine(PlayerbotAI* botAI, Player* bot)
{
    if (!ThorimRunicSmashImminent(botAI))
        return false;

    bool leftLane = false;
    ThorimPreferredGauntletLane(botAI, leftLane);
    GauntletWaypoint const& pullLine = LaneWaypoints(leftLane)[ULDUAR_THORIM_GAUNTLET_WAYPOINTS - 1];
    return bot->GetPositionY() > pullLine.position->GetPositionY() + pullLine.radius;
}
}

Position const& GetThorimGauntletWaypoint(bool leftLane, uint8 index)
{
    return *LaneWaypoints(leftLane)[std::min<uint8>(index, ULDUAR_THORIM_GAUNTLET_WAYPOINTS - 1)].position;
}

bool ThorimGauntletLaneIndexInLane(WorldObject const* who, bool leftLane, uint8& index)
{
    if (!who)
        return false;

    auto const& lane = LaneWaypoints(leftLane);

    bool standing = false;
    uint8 nearest = 0;
    float nearestDistance = std::numeric_limits<float>::max();

    for (uint8 i = 0; i < ULDUAR_THORIM_GAUNTLET_WAYPOINTS; ++i)
    {
        float const distance = who->GetDistance(*lane[i].position);
        if (distance < lane[i].radius)
            standing = true;

        if (distance < nearestDistance)
        {
            nearestDistance = distance;
            nearest = i;
        }
    }

    if (!standing)
        return false;

    index = nearest;
    return true;
}

bool ThorimGauntletLaneIndex(WorldObject const* who, uint8& index, bool& leftLane)
{
    if (ThorimGauntletLaneIndexInLane(who, true, index))
    {
        leftLane = true;
        return true;
    }

    if (ThorimGauntletLaneIndexInLane(who, false, index))
    {
        leftLane = false;
        return true;
    }

    return false;
}

bool ThorimResolveGauntletIndex(PlayerbotAI* botAI, Player* bot, uint8& index)
{
    if (!botAI || !bot)
        return false;

    bool lane = false;
    if (Player* leader = ThorimGauntletLeader(botAI))
        if (ThorimGauntletLaneIndex(leader, index, lane))
            return true;

    return ThorimGauntletLaneIndex(bot, index, lane);
}

namespace
{
Player* ThorimGauntletLeaderAmong(PlayerbotAI* botAI, bool withPlayers)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    Group* group = bot ? bot->GetGroup() : nullptr;
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!group || !state || !state->squadsAssigned)
        return nullptr;

    if (ThorimPhase2Active(botAI))
        return nullptr;

    Player* tank = nullptr;
    Player* fallback = nullptr;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!OnThisInstance(member, bot) || !member->IsAlive())
            continue;

        if (!IsBotPlayer(member))
        {
            if (withPlayers && HumanInGauntlet(member))
                return member;

            continue;
        }

        if (SquadOf(*state, member) != ThorimSquad::Gauntlet)
            continue;

        if (PlayerbotAI::IsTank(member))
            tank = tank ? tank : member;
        else if (!fallback && !PlayerbotAI::IsHeal(member))
            fallback = member;
    }

    return tank ? tank : fallback;
}
}

Player* ThorimGauntletLeader(PlayerbotAI* botAI) { return ThorimGauntletLeaderAmong(botAI, true); }

bool ThorimIsBotGauntletLeader(PlayerbotAI* botAI, Player* bot)
{
    return IsBotPlayer(bot) && ThorimGauntletLeader(botAI) == bot;
}

bool ThorimIsLeverBot(PlayerbotAI* botAI, Player* bot)
{
    return IsBotPlayer(bot) && ThorimGauntletLeaderAmong(botAI, false) == bot;
}

bool ThorimGauntletFighting(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot)
        return false;

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    if (!target || !target->IsAlive() || !target->IsInCombat() || !target->IsHostileTo(bot))
        return false;

    return IsThorimGauntletMob(target) && bot->GetDistance(target) <= ULDUAR_THORIM_DPS_TARGET_RANGE;
}

bool IsThorimCorridorMob(Unit const* unit)
{
    if (unit->GetEntry() != NPC_IRON_RING_GUARD && unit->GetEntry() != NPC_DARK_RUNE_ACOLYTE_G)
        return false;

    Creature const* mob = unit->ToCreature();
    return mob && mob->GetHomePosition().GetPositionY() > ULDUAR_THORIM_RAMP_BOX_MAX_Y;
}

bool ThorimMayOpenPack(PlayerbotAI* botAI, Player* bot, Unit const* mob)
{
    Player* leader = ThorimGauntletLeader(botAI);
    if (!leader || leader == bot)
        return true;

    if (!PlayerbotAI::IsRangedDps(bot) || leader->GetExactDist2d(mob) > bot->GetExactDist2d(mob))
        return false;

    auto const& attackers = leader->getAttackers();
    return std::none_of(attackers.begin(), attackers.end(), [](Unit const* attacker)
                        { return attacker && attacker->IsAlive() && IsThorimCorridorMob(attacker); });
}

namespace
{
bool ThorimOpeningPack(PlayerbotAI* botAI, Player* bot)
{
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    return target && target->IsAlive() && !target->IsInCombat() && IsThorimCorridorMob(target) &&
           ThorimMayOpenPack(botAI, bot, target);
}
}

bool ThorimTrailsGauntletLeader(PlayerbotAI* botAI, Player* bot, Player* leader)
{
    if (!bot || !leader)
        return false;

    bool const healer = PlayerbotAI::IsHeal(bot);
    bool const corridor = PastThorimPortcullis(leader) && leader->GetPositionY() > ULDUAR_THORIM_RAMP_BOX_MAX_Y;
    float const follow = corridor ? ULDUAR_THORIM_CORRIDOR_FOLLOW_DISTANCE : ULDUAR_THORIM_LEAD_FOLLOW_DISTANCE;
    float const trail = healer ? ULDUAR_THORIM_GAUNTLET_TETHER_DISTANCE : follow;
    if (bot->GetDistance2d(leader) <= trail)
        return false;

    return healer || (!ThorimGauntletFighting(botAI, bot) && !ThorimFightingStartPack(botAI, bot));
}

namespace
{
bool ThorimPathShortOf(Player* bot, Position const& spot, float standoff, Position& out)
{
    PathGenerator path(bot);
    path.CalculatePath(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false);
    if (!(path.GetPathType() & PATHFIND_NORMAL) || path.GetPath().size() < 2)
        return false;

    path.ShortenPathUntilDist(G3D::Vector3(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ()), standoff);
    G3D::Vector3 const& end = path.GetPath().back();
    out = Position(end.x, end.y, end.z);
    return true;
}
}

Position ThorimGauntletTrailSpot(Player* bot, Player* leader)
{
    Position const spot = leader->GetPosition();
    Position trail;
    if (!PlayerbotAI::IsHeal(bot) ||
        !ThorimPathShortOf(bot, spot, ULDUAR_THORIM_GAUNTLET_HEALER_STANDOFF, trail))
        return spot;

    return trail;
}

namespace
{
void RefreshThorimColossusDoors(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    GameObject* doors = state.colossusDoorsGuid ? botAI->GetGameObject(state.colossusDoorsGuid) : nullptr;
    if (!doors)
    {
        doors = bot->FindNearestGameObject(THORIM_FIRST_COLOSSUS_DOORS_ENTRY, ULDUAR_THORIM_COLOSSUS_SEARCH_RANGE);
        state.colossusDoorsGuid = doors ? doors->GetGUID() : ObjectGuid::Empty;
    }
}

void LatchThorimLever(ThorimEncounterState& state, Player* bot)
{
    if (state.leverPulled)
        return;

    GameObject* lever = bot->FindNearestGameObject(THORIM_ARENA_LEVER_ENTRY, THORIM_LEVER_SEARCH_RANGE);

    bool const locked = lever && lever->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

    if ((!locked && PastThorimPortcullis(bot)) || (lever && !locked && lever->GetGoState() != GO_STATE_READY))
    {
        state.leverPulled = true;
        state.leadStepMs = getMSTime();
    }
}
}

bool ThorimLeverUsable(Player* bot, ObjectGuid& leverGuid)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || state->leverPulled)
        return false;

    GameObject* lever = bot->FindNearestGameObject(THORIM_ARENA_LEVER_ENTRY, THORIM_LEVER_SEARCH_RANGE);

    bool const locked = lever && lever->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE);

    if (!locked && PastThorimPortcullis(bot))
        return false;

    if (!lever || locked)
        return false;

    if (lever->GetGoState() != GO_STATE_READY)
        return false;

    leverGuid = lever->GetGUID();
    return true;
}

bool ThorimLeverWaiting(PlayerbotAI* botAI, Player* bot, ObjectGuid& leverGuid)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || state->leverPulled || GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet ||
        !ThorimSplitActive(botAI) || PastThorimPortcullis(bot) || !ThorimIsLeverBot(botAI, bot) ||
        ThorimStartPackOn(bot))
        return false;

    GameObject* lever = bot->FindNearestGameObject(THORIM_ARENA_LEVER_ENTRY, THORIM_LEVER_SEARCH_RANGE);
    if (!lever || !lever->HasGameObjectFlag(GO_FLAG_NOT_SELECTABLE))
        return false;

    leverGuid = lever->GetGUID();
    return true;
}

namespace
{
void AdvanceThorimGauntletLead(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    if (!state.leverPulled || state.leadNext >= ULDUAR_THORIM_GAUNTLET_WAYPOINTS)
        return;

    if (bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || ThorimPhase2Active(botAI))
        return;

    bool leftLane = false;
    ThorimPreferredGauntletLane(botAI, leftLane);

    uint32 const now = getMSTime();

    if (PastThorimPortcullis(bot))
    {
        while (state.leadNext < ULDUAR_THORIM_GAUNTLET_WAYPOINTS &&
               bot->GetPositionY() < GetThorimGauntletWaypoint(leftLane, state.leadNext).GetPositionY())
        {
            ++state.leadNext;
            state.leadStepMs = now;
        }

        if (state.leadNext >= ULDUAR_THORIM_GAUNTLET_WAYPOINTS)
            return;
    }

    uint8 index = 0;
    if (ThorimGauntletLaneIndexInLane(bot, leftLane, index) && index >= state.leadNext)
    {
        state.leadNext = index + 1;
        state.leadStepMs = now;
    }
}
}

bool ThorimGauntletLeadStep(PlayerbotAI* botAI, Player* bot, Position& out)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->leverPulled || !ThorimIsBotGauntletLeader(botAI, bot))
        return false;

    if (bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || ThorimPhase2Active(botAI))
        return false;

    uint8 next = state->leadNext;
    if (next >= ULDUAR_THORIM_GAUNTLET_WAYPOINTS)
    {
        if (!ThorimLeadShortOfPullLine(botAI, bot))
            return false;

        next = ULDUAR_THORIM_GAUNTLET_WAYPOINTS - 1;
    }

    bool leftLane = false;
    ThorimPreferredGauntletLane(botAI, leftLane);

    EngagedPack const pack = FindThorimEngagedPack(botAI, bot);
    if (pack.engaged)
    {
        if (!PlayerbotAI::IsTank(bot) || !pack.carried || next > pack.spot || IsThorimRunicSmashDodgeDue(botAI, bot))
            return false;
    }
    else if (ThorimGauntletLeaderFighting(botAI, bot) ||
             !ThorimGauntletSquadWithin(bot, *state, ULDUAR_THORIM_LEAD_COHESION_DISTANCE))
        return false;

    out = GetThorimGauntletWaypoint(leftLane, next);
    return true;
}

Unit* ThorimGauntletLeadColossus(PlayerbotAI* botAI, Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || state->leadNext < ULDUAR_THORIM_GAUNTLET_WAYPOINTS ||
        bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || !ThorimIsBotGauntletLeader(botAI, bot) ||
        ThorimGauntletLeaderFighting(botAI, bot) || ThorimLeadShortOfPullLine(botAI, bot))
        return nullptr;

    Unit* colossus = GetThorimRunicColossus(botAI);
    if (!colossus || !colossus->IsAlive())
        return nullptr;

    if (bot->GetDistance(colossus) > ULDUAR_THORIM_LEAD_COLOSSUS_DISTANCE)
        return colossus;

    return colossus->IsInCombat() || ThorimCorridorTrashNear(botAI) ? nullptr : colossus;
}

Unit* ThorimGauntletColossusPull(PlayerbotAI* botAI, Player* bot)
{
    Unit* colossus = ThorimGauntletLeadColossus(botAI, bot);
    return colossus && bot->GetDistance(colossus) <= ULDUAR_THORIM_LEAD_COLOSSUS_DISTANCE ? colossus : nullptr;
}

Unit* ThorimGauntletColossusHeld(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !PlayerbotAI::IsTank(bot) || ThorimPhase2Active(botAI) || !PastThorimPortcullis(bot) ||
        bot->GetPositionZ() > ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD || !ThorimIsLeverBot(botAI, bot))
        return nullptr;

    Unit* colossus = GetThorimRunicColossus(botAI);
    return colossus && colossus->IsInCombat() && colossus->GetVictim() == bot ? colossus : nullptr;
}

bool ThorimGauntletColossusHold(PlayerbotAI* botAI, Player* bot, Position& out)
{
    if (!ThorimGauntletColossusHeld(botAI, bot) ||
        bot->GetExactDist2d(&ULDUAR_THORIM_COLOSSUS_DOOR_SPOT) <= ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE ||
        FindThorimEngagedPack(botAI, bot).engaged)
        return false;

    out = ULDUAR_THORIM_COLOSSUS_DOOR_SPOT;
    return true;
}

Unit* ThorimGauntletLeadRuneGiant(PlayerbotAI* botAI, Player* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || state->leadNext < ULDUAR_THORIM_GAUNTLET_WAYPOINTS || !PastThorimPortcullis(bot) ||
        bot->GetExactDist(THORIM_RUNE_GIANT_SPAWN) > ULDUAR_THORIM_COLOSSUS_SEARCH_RANGE ||
        !ThorimIsBotGauntletLeader(botAI, bot))
        return nullptr;

    Unit* giant = GetThorimAncientRuneGiant(botAI);
    if (!giant || giant->IsInCombat())
        return nullptr;

    if (!ThorimColossusDoorsOpen(botAI, bot))
        return nullptr;

    return giant;
}

bool ThorimGiantBehindWalk(Player const* bot, Unit const* giant, Position const& spot, bool backing)
{
    float const off = AbsAngleDelta(bot->GetAbsoluteAngle(&spot), bot->GetAbsoluteAngle(giant));
    return off > (backing ? ULDUAR_THORIM_BACK_AWAY_KEEP : ULDUAR_THORIM_BACK_AWAY_FROM);
}

Unit* ThorimGauntletGiantHeld(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || ThorimPhase2Active(botAI) || !PastThorimPortcullis(bot) ||
        bot->GetExactDist(THORIM_RUNE_GIANT_SPAWN) > ULDUAR_THORIM_COLOSSUS_SEARCH_RANGE ||
        !ThorimIsLeverBot(botAI, bot))
        return nullptr;

    Unit* giant = GetThorimAncientRuneGiant(botAI);
    return giant && giant->IsInCombat() && giant->GetVictim() == bot ? giant : nullptr;
}

bool ThorimGauntletGiantHold(PlayerbotAI* botAI, Player* bot, Position& out)
{
    Position const& spot =
        ThorimGiantClimbing(bot) ? ULDUAR_THORIM_RUNE_GIANT_DOOR_SPOT : ULDUAR_THORIM_RUNE_GIANT_HOLD_SPOT;
    if (!ThorimGauntletGiantHeld(botAI, bot) || bot->GetExactDist2d(&spot) <= ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE)
        return false;

    out = spot;
    return true;
}

bool ThorimGiantClimbing(Player const* bot)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    return state && state->giantClimb;
}

namespace
{
Player* ThorimGiantTank(Unit const* giant)
{
    Unit* victim = giant ? giant->GetVictim() : nullptr;
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return holder && PlayerbotAI::IsTank(holder) ? holder : nullptr;
}
}

Player* ThorimGauntletTrailed(PlayerbotAI* botAI, Player* bot)
{
    Player* tank = ThorimGiantClimbing(bot) ? ThorimGiantTank(GetThorimAncientRuneGiant(botAI)) : nullptr;
    return tank ? tank : ThorimGauntletLeader(botAI);
}

Unit* ThorimClimbTrailed(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !ThorimGiantClimbing(bot) || !bot->IsAlive() || !PlayerbotAI::IsRangedDps(bot) ||
        ThorimPhase2Active(botAI) || GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet || !PastThorimPortcullis(bot))
        return nullptr;

    Unit* giant = GetThorimAncientRuneGiant(botAI);
    if (!giant || !giant->IsInCombat() || giant->GetVictim() == bot)
        return nullptr;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    auto const pick = state->dpsTargets.find(bot->GetGUID());
    bool const busy = pick != state->dpsTargets.end() && !pick->second.IsEmpty() && pick->second != giant->GetGUID();
    return busy ? nullptr : giant;
}

bool ThorimClimbTrailStep(PlayerbotAI* botAI, Player* bot, Position& out)
{
    Unit* giant = ThorimClimbTrailed(botAI, bot);
    if (!giant)
        return false;

    float const away = bot->GetExactDist2d(giant);
    if (away <= ULDUAR_THORIM_RUNE_GIANT_TRAIL_RANGE && bot->IsWithinLOSInMap(giant))
        return false;

    Position const& door = ULDUAR_THORIM_RUNE_GIANT_DOOR_SPOT;
    Position const& camp = ULDUAR_THORIM_RUNE_GIANT_RANGED_SPOT;
    if (giant->GetExactDist2d(&door) + ULDUAR_THORIM_RUNE_GIANT_TRAIL_CLEARANCE <= camp.GetExactDist2d(&door))
    {
        out = camp;
        return bot->GetExactDist2d(&camp) > ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE;
    }

    if (away <= ULDUAR_THORIM_RUNE_GIANT_TRAIL_CLEARANCE + ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE)
        return false;

    if (!ThorimPathShortOf(bot, giant->GetPosition(), ULDUAR_THORIM_RUNE_GIANT_TRAIL_CLEARANCE, out))
        out = giant->GetPosition();

    return true;
}

namespace
{
Unit* ThorimGiantFoughtBy(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !bot->IsAlive() || ThorimPhase2Active(botAI) || PlayerbotAI::IsHeal(bot) ||
        GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet || !PastThorimPortcullis(bot) ||
        ThorimIsBotGauntletLeader(botAI, bot))
        return nullptr;

    Unit* giant = GetThorimAncientRuneGiant(botAI);
    if (!giant || !giant->IsAlive() || !giant->IsInCombat() || giant->GetVictim() == bot ||
        bot->GetExactDist2d(giant) > ULDUAR_THORIM_RUNE_GIANT_SIGHT_RANGE)
        return nullptr;

    return giant;
}
}

bool ThorimGiantBehindBlind(PlayerbotAI* botAI, Player* bot)
{
    Unit* giant = ThorimGiantFoughtBy(botAI, bot);
    if (!giant || botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get() != giant)
        return false;

    float const distance = std::max(bot->GetExactDist(giant), bot->GetMeleeRange(giant) / 2.0f) -
                           bot->GetCombatReach() - giant->GetCombatReach();
    bool found = false;
    Position spot;
    for (float const side : {1.0f, -1.0f})
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        giant->GetNearPoint(bot, x, y, z, 0.0f, distance,
                            Position::NormalizeOrientation(giant->GetOrientation() +
                                                           side * 3.0f * static_cast<float>(M_PI) / 5.0f));
        if (!bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                            bot->GetPositionZ(), x, y, z))
            continue;

        if (!found || bot->GetExactDist(x, y, z) < bot->GetExactDist(spot))
        {
            spot = Position(x, y, z);
            found = true;
        }
    }

    return found && !ThorimSightFrom(bot, giant, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ());
}

bool ThorimGiantSightStep(PlayerbotAI* botAI, Player* bot, Position& out)
{
    Unit* giant = ThorimGiantFoughtBy(botAI, bot);
    if (!giant || bot->isMoving() || (bot->GetVictim() && bot->GetVictim() != giant))
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state)
        return false;

    auto const pick = state->dpsTargets.find(bot->GetGUID());
    if (pick == state->dpsTargets.end() || pick->second != giant->GetGUID() || bot->IsWithinLOSInMap(giant))
        return false;

    Position trail;
    if (ThorimClimbTrailStep(botAI, bot, trail))
        return false;

    float const reach = bot->GetMeleeRange(giant) - ULDUAR_THORIM_RUNE_GIANT_SIGHT_MELEE_MARGIN;
    float const radius = PlayerbotAI::IsMelee(bot)
                             ? reach
                             : std::clamp(bot->GetExactDist2d(giant), reach, ULDUAR_THORIM_RUNE_GIANT_SIGHT_RANGE);
    float const own = giant->GetAngle(bot);
    float const lift = std::max(bot->GetPositionZ(), giant->GetPositionZ()) + ULDUAR_THORIM_RUNE_GIANT_SIGHT_LIFT;
    for (int turn = 0; turn <= ULDUAR_THORIM_RUNE_GIANT_SIGHT_TURNS; ++turn)
    {
        for (int const side : {1, -1})
        {
            if (turn == 0 && side < 0)
                continue;

            float const bearing = own + static_cast<float>(side * turn) * ULDUAR_THORIM_RUNE_GIANT_SIGHT_TURN;
            float x = giant->GetPositionX() + radius * std::cos(bearing);
            float y = giant->GetPositionY() + radius * std::sin(bearing);
            float z = bot->GetMapWaterOrGroundLevel(x, y, lift);
            if (z <= INVALID_HEIGHT ||
                !bot->GetMap()->CheckCollisionAndGetValidCoords(bot, bot->GetPositionX(), bot->GetPositionY(),
                                                                bot->GetPositionZ(), x, y, z) ||
                !ThorimSightFrom(bot, giant, x, y, z))
                continue;

            out = Position(x, y, z);
            return true;
        }
    }

    return false;
}

bool ThorimGiantWalkBooked(LastMovement const& booking)
{
    return booking.priority == MovementPriority::MOVEMENT_COMBAT &&
           std::hypot(booking.lastMoveShort.GetPositionX() - THORIM_RUNE_GIANT_SPAWN.GetPositionX(),
                      booking.lastMoveShort.GetPositionY() - THORIM_RUNE_GIANT_SPAWN.GetPositionY()) <=
               ULDUAR_THORIM_RUNE_GIANT_HOLD_TOLERANCE;
}

bool IsThorimGauntletFollowDue(PlayerbotAI* botAI, Player* bot)
{
    if (bot->GetDistance(ULDUAR_THORIM_NEAR_ARENA_CENTER) > ULDUAR_THORIM_ENCOUNTER_PROXIMITY)
        return false;

    if (GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return false;

    Player* leader = ThorimGauntletTrailed(botAI, bot);
    if (!leader || leader == bot)
        return false;

    if (leader->GetDistance(ULDUAR_THORIM_NEAR_ENTRANCE_POSITION) < ULDUAR_THORIM_GATE_RADIUS)
        return bot->GetDistance2d(leader) > ULDUAR_THORIM_GATE_FOLLOW_DISTANCE &&
               !ThorimFightingStartPack(botAI, bot);

    if (ThorimClimbTrailed(botAI, bot))
    {
        Position trail;
        return ThorimClimbTrailStep(botAI, bot, trail);
    }

    if (ThorimOpeningPack(botAI, bot))
        return false;

    uint8 leaderIndex = 0;
    bool leftLane = false;
    if (ThorimGauntletLaneIndex(leader, leaderIndex, leftLane))
    {
        bool preferredLane = false;
        if (ThorimPreferredGauntletLane(botAI, preferredLane))
            leftLane = preferredLane;

        uint8 botIndex = 0;
        if (!ThorimGauntletLaneIndexInLane(bot, leftLane, botIndex))
            return bot->GetPositionZ() <= ULDUAR_THORIM_AXIS_Z_FLOOR_THRESHOLD;

        return botIndex < leaderIndex && !ThorimGauntletFighting(botAI, bot);
    }

    return ThorimTrailsGauntletLeader(botAI, bot, leader);
}

bool IsThorimLeverDue(PlayerbotAI* botAI, Player* bot)
{
    if (!NearThorimEncounter(bot) || GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return false;

    if (!ThorimIsLeverBot(botAI, bot))
        return false;

    ObjectGuid lever;
    if (ThorimLeverUsable(bot, lever))
        return true;

    if (!ThorimLeverWaiting(botAI, bot, lever))
        return false;

    GameObject* go = botAI->GetGameObject(lever);
    return go && !go->IsAtInteractDistance(bot);
}

bool IsThorimGauntletLeadDue(PlayerbotAI* botAI, Player* bot)
{
    if (!NearThorimEncounter(bot) || GetThorimSquad(botAI, bot) != ThorimSquad::Gauntlet)
        return false;

    if (!ThorimIsLeverBot(botAI, bot))
        return false;

    Position next;
    return ThorimGauntletLeadStep(botAI, bot, next) || ThorimGauntletLeadColossus(botAI, bot) ||
           ThorimGauntletColossusHold(botAI, bot, next) || ThorimGauntletLeadRuneGiant(botAI, bot) ||
           ThorimGauntletGiantHold(botAI, bot, next);
}

namespace
{
bool ThorimRampAddsUp(Player* bot)
{
    std::list<Creature*> adds;
    bot->GetCreatureListWithEntryInGrid(adds, std::vector<uint32>{NPC_IRON_HONOR_GUARD, NPC_DARK_RUNE_ACOLYTE_G},
                                        THORIM_RAMP_ADD_SEARCH_RANGE);
    return std::any_of(adds.begin(), adds.end(),
                       [](Creature const* add) { return add->IsAlive() && !IsThorimCorridorMob(add); });
}

void LatchThorimGiantClimb(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    Unit* giant = GetThorimAncientRuneGiant(botAI);
    if (!giant || !giant->IsInCombat())
    {
        state.giantClimb = false;
        return;
    }

    if (state.giantClimb || (giant->GetVictim() != bot && !ThorimGiantTank(giant)) ||
        getMSTimeDiff(state.giantClimbScanMs, getMSTime()) < ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS)
        return;

    state.giantClimbScanMs = getMSTime();
    state.giantClimb = !ThorimRampAddsUp(bot);
}
}

void UpdateThorimGauntletLead(ThorimEncounterState& state, PlayerbotAI* botAI, Player* bot)
{
    if (!ThorimIsLeverBot(botAI, bot))
        return;

    LatchThorimLever(state, bot);

    if (GetThorimSquad(botAI, bot) == ThorimSquad::Gauntlet && ThorimIsBotGauntletLeader(botAI, bot))
        AdvanceThorimGauntletLead(state, botAI, bot);

    if (!ThorimPhase2Active(botAI) && PastThorimPortcullis(bot) &&
        bot->GetExactDist(THORIM_RUNE_GIANT_SPAWN) <= ULDUAR_THORIM_COLOSSUS_SEARCH_RANGE)
    {
        RefreshThorimRuneGiant(state, bot);
        RefreshThorimColossusDoors(state, botAI, bot);
        LatchThorimGiantClimb(state, botAI, bot);
    }
}
}
