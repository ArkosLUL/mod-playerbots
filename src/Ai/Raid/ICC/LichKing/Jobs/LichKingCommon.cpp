/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingCommon.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

#include "Creature.h"
#include "GameObject.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCSharedHelpers.h"
#include "InstanceScript.h"
#include "LichKing.h"
#include "LichKingFall.h"
#include "LichKingLust.h"
#include "LichKingState.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "RaidResistAura.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float FM_GATE_RANGE = 50.0f;
constexpr float FLOOR_Z_TOLERANCE = 2.0f;
constexpr float SOLID_RADIUS = 44.0f;
constexpr float FM_SPOT_RADIUS = 20.0f;
constexpr float FLOOR_MAX_R = 44.0f;
constexpr float REACH_LEAD = 3.0f;
constexpr float STAIRS_FROM_DEG = 155.0f;
constexpr float STAIRS_TO_DEG = 205.0f;
constexpr float SIDE_EAST_DEG = 270.0f;
constexpr float SIDE_WEST_DEG = 90.0f;

struct FloorMemo
{
    uint32 instance = 0;
    uint32 ms = 0;
    std::unordered_map<ObjectGuid, FloorContext> floors;
};

GameObjectDestructibleState PlatformState(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    GameObject* platform =
        instance ? ObjectAccessor::GetGameObject(*bot, instance->GetGuidData(LK_DATA_ARTHAS_PLATFORM)) : nullptr;
    return platform ? platform->GetDestructibleState() : GO_DESTRUCTIBLE_INTACT;
}

bool FloorReads(Player* bot, float x, float y, float floorZ)
{
    return std::fabs(bot->GetMapHeight(x, y, floorZ) - floorZ) <= FLOOR_Z_TOLERANCE;
}

FloorContext MakeFloorContext(Player* bot)
{
    FloorContext ctx;
    ctx.frostmourne = bot->GetExactDist2d(LK_FROSTMOURNE) <= FM_GATE_RANGE;
    ctx.heightKnown =
        FloorReads(bot, bot->GetPositionX(), bot->GetPositionY(), ctx.frostmourne ? FM_FLOOR_Z : FLOOR_Z);
    ctx.ringStandable = RingStandable(bot);
    return ctx;
}

bool OnRim(float x, float y, float r)
{
    float const deg = Position::NormalizeOrientation(LK_CENTER.GetAbsoluteAngle(x, y)) * 180.0f / static_cast<float>(M_PI);
    return r <= RING_OUTER && (deg < STAIRS_FROM_DEG || deg > STAIRS_TO_DEG);
}

bool ClearOf(std::vector<HazardCircle> const& circles, Position const& p)
{
    for (HazardCircle const& circle : circles)
        if (circle.first.GetExactDist2d(p) < circle.second)
            return false;

    return true;
}

uint8 IccRemorselessWinterCastOf(Unit* boss)
{
    if (!boss || !boss->HasUnitState(UNIT_STATE_CASTING))
        return 0;

    for (uint32 const spellId : ICC_LK_FIRST_WINTER)
        if (boss->FindCurrentSpellBySpellId(spellId))
            return 1;

    for (uint32 const spellId : ICC_LK_SECOND_WINTER)
        if (boss->FindCurrentSpellBySpellId(spellId))
            return 2;

    return 0;
}

bool IsOffFloor(PlayerbotAI* botAI, std::string const& unitValue)
{
    if (!IsLkRingDown(botAI->GetBot()))
        return false;

    Unit* unit = botAI->GetAiObjectContext()->GetValue<Unit*>(unitValue)->Get();
    return unit && IsLkOffFloor(unit);
}
}

std::string Tag(char const* rule, ObjectGuid const& guid)
{
    return guid ? std::string(rule) + " " + std::to_string(guid.GetCounter()) : std::string(rule);
}

std::string Tag(char const* rule, Unit const* unit)
{
    return unit ? Tag(rule, unit->GetGUID()) : std::string(rule);
}

Position PolarSpot(Polar const& polar)
{
    float const angle = polar.deg * static_cast<float>(M_PI) / 180.0f;
    return Position(LK_CENTER.GetPositionX() + polar.r * std::cos(angle),
                    LK_CENTER.GetPositionY() + polar.r * std::sin(angle), FLOOR_Z);
}

Position AtRadius(Position const& pos, float r)
{
    float const angle = LK_CENTER.GetAngle(pos.GetPositionX(), pos.GetPositionY());
    return Position(LK_CENTER.GetPositionX() + r * std::cos(angle), LK_CENTER.GetPositionY() + r * std::sin(angle),
                    FLOOR_Z);
}

Position Toward(Position const& from, Position const& to, float distance)
{
    float const dx = to.GetPositionX() - from.GetPositionX();
    float const dy = to.GetPositionY() - from.GetPositionY();
    float const len = std::max(std::sqrt(dx * dx + dy * dy), 0.001f);
    return Position(from.GetPositionX() + dx / len * distance, from.GetPositionY() + dy / len * distance,
                    from.GetPositionZ());
}

float OffDeg(Position const& at, Position const& a, Position const& b)
{
    float const pi = static_cast<float>(M_PI);
    float const diff = Position::NormalizeOrientation(at.GetAbsoluteAngle(a) - at.GetAbsoluteAngle(b));
    return std::min(diff, 2.0f * pi - diff) * 180.0f / pi;
}

bool InRoom(Player* bot)
{
    return bot->GetExactDist2d(LK_CENTER) <= GATE_RANGE || bot->GetExactDist2d(LK_FROSTMOURNE) <= FM_GATE_RANGE;
}

Creature* BossUnit(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    return instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(LK_DATA_THE_LICH_KING)) : nullptr;
}

bool IsLive(Creature const* boss) { return boss && (boss->IsInCombat() || boss->IsCombatDisallowed()); }

bool IsIntro(Creature const* boss)
{
    return boss && !boss->IsInCombat() && boss->IsImmuneToPC() && !boss->HasAura(SPELL_LK_SIT);
}

bool IsWinter(IccLichKingPhaseId phase)
{
    return phase == IccLichKingPhaseId::Winter1 || phase == IccLichKingPhaseId::Winter2;
}

bool Harvested(Player* bot)
{
    if (IccLichKingInFrostmourne(bot))
        return true;

    for (uint32 const spellId : ICC_LK_HARVEST_SOULS)
        if (bot->HasAura(spellId))
            return true;

    return false;
}

bool HarvestStunned(Player* bot)
{
    if (IccLichKingInFrostmourne(bot) || !bot->HasUnitState(UNIT_STATE_STUNNED))
        return false;

    for (uint32 const spellId : ICC_LK_HARVEST_SOUL)
        if (bot->HasAura(spellId))
            return true;

    for (uint32 const spellId : ICC_LK_HARVEST_SOULS)
        if (bot->HasAura(spellId))
            return true;

    return false;
}

IccLichKingPhaseId PhaseOf(Unit* boss, bool harvested, bool pastThree, uint8 winters)
{
    if (!boss || boss->GetEntry() != NPC_THE_LICH_KING)
        return IccLichKingPhaseId::One;

    if (boss->IsCombatDisallowed())
        return IccLichKingPhaseId::Outro;

    Creature const* const lichKing = boss->ToCreature();
    bool const passive = lichKing && lichKing->HasReactState(REACT_PASSIVE);
    uint8 const winter = IccRemorselessWinterOf(boss);
    if (winter == 1)
        return IccLichKingPhaseId::Winter1;

    if (winter == 2)
        return IccLichKingPhaseId::Winter2;

    if (boss->HealthAbovePct(70))
        return IccLichKingPhaseId::One;

    if (!passive)
    {
        if (!(winters & WINTER_FIRST))
            return IccLichKingPhaseId::One;

        return boss->HealthAbovePct(40) || !(winters & WINTER_SECOND) ? IccLichKingPhaseId::Two
                                                                       : IccLichKingPhaseId::Three;
    }

    if (boss->HealthAbovePct(40))
        return IccLichKingPhaseId::Winter1;

    if (boss->GetMap()->IsHeroic() && (harvested || pastThree))
        return IccLichKingPhaseId::Frostmourne;

    return IccLichKingPhaseId::Winter2;
}

Unit* FoeOf(Player* bot, ObjectGuid const& guid)
{
    Creature* unit = guid ? ObjectAccessor::GetCreature(*bot, guid) : nullptr;
    return unit && unit->IsAlive() && unit->IsInCombat() && bot->IsValidAttackTarget(unit) ? unit : nullptr;
}

uint32 SpellIdOf(PlayerbotAI* ai, char const* name)
{
    return ai->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
}

SpellInfo const* KnownReady(Player* member, uint32 spellId)
{
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info || !member->HasSpell(spellId) || member->GetSpellHistory()->HasCooldown(spellId) || !CanPayFor(member, info) ||
        info->CheckShapeshift(member->GetShapeshiftForm()) != SPELL_CAST_OK)
        return nullptr;

    return info;
}

Aura* PlagueAura(Unit* unit)
{
    if (Aura* aura = unit->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_NECROTIC_PLAGUE, unit)))
        return aura;

    return unit->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_LK_NECROTIC_PLAGUE_JUMP, unit));
}

bool HasPlague(Unit* unit) { return PlagueAura(unit) != nullptr; }

bool UnableToAct(Player* member)
{
    return !member->IsAlive() || member->GetVehicle() || IccLichKingInFrostmourne(member) || HarvestStunned(member);
}

bool IsTakenAway(Player* member)
{
    Unit const* ride = member->GetVehicleBase();
    return ride && ride->GetEntry() != NPC_LK_VALKYR;
}

bool RingStandable(Player* bot) { return PlatformState(bot) == GO_DESTRUCTIBLE_INTACT; }

FloorContext FloorContextOf(Player* bot)
{
    LkState const* st = LkStateOf(bot);
    if (!st)
        return MakeFloorContext(bot);

    thread_local FloorMemo memo;
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.floors.clear();
    }

    auto cached = memo.floors.find(bot->GetGUID());
    if (cached == memo.floors.end())
    {
        FloorContext ctx = MakeFloorContext(bot);
        ctx.rim = st->phase == IccLichKingPhaseId::One && ctx.ringStandable;
        cached = memo.floors.emplace(bot->GetGUID(), ctx).first;
    }

    return cached->second;
}

bool FloorAccepts(Player* bot, float x, float y, FloorContext const& ctx)
{
    if (ctx.frostmourne)
        return LK_FROSTMOURNE.GetExactDist2d(x, y) <= FM_SPOT_RADIUS &&
               (!ctx.heightKnown || FloorReads(bot, x, y, FM_FLOOR_Z));

    float const r = LK_CENTER.GetExactDist2d(x, y);
    if (r > SOLID_RADIUS &&
        (ctx.rim ? !OnRim(x, y, r) : (r < RING_INNER || r > RING_OUTER || !ctx.ringStandable)))
        return false;

    return !ctx.heightKnown || FloorReads(bot, x, y, FLOOR_Z);
}

std::string Counter(ObjectGuid const& guid) { return std::to_string(guid.GetCounter()); }

float FloorZ() { return LK_CENTER.GetPositionZ(); }

bool InFrostmourne(Player* player) { return IccLichKingInFrostmourne(player); }

bool OnPlatform(Player* player)
{
    return !InFrostmourne(player) && !player->GetVehicle() && player->GetExactDist2d(LK_CENTER) <= PLATFORM_REACH;
}

Position PointAt(Position const& centre, float deg, float r)
{
    float const angle = deg * static_cast<float>(M_PI) / 180.0f;
    return Position(centre.GetPositionX() + r * std::cos(angle), centre.GetPositionY() + r * std::sin(angle),
                    centre.GetPositionZ());
}

float SideDeg(uint8 side) { return side == SIDE_WEST ? SIDE_WEST_DEG : SIDE_EAST_DEG; }
char const* SideName(uint8 side) { return side == SIDE_WEST ? "west" : "east"; }

Creature* CreatureOf(Player* bot, ObjectGuid const& guid)
{
    Creature* unit = guid ? ObjectAccessor::GetCreature(*bot, guid) : nullptr;
    return unit && unit->IsAlive() ? unit : nullptr;
}

bool HarvestStunned(Player* player, Unit* boss)
{
    return player->HasUnitState(UNIT_STATE_STUNNED) &&
           (player->HasAura(sSpellMgr->GetSpellIdForDifficulty(ICC_LK_HARVEST_SOUL[0], boss)) ||
            player->HasAura(sSpellMgr->GetSpellIdForDifficulty(ICC_LK_HARVEST_SOULS[0], boss)));
}

bool InReach(Player* bot, Unit* unit)
{
    return PlayerbotAI::IsRanged(bot) ? bot->IsWithinCombatRange(unit, RANGED_REACH) : bot->IsWithinMeleeRange(unit);
}

bool FloorSeen(Player* bot, Position const& p)
{
    return FloorReads(bot, p.GetPositionX(), p.GetPositionY(), FLOOR_Z);
}

bool PlatformAccepts(Player* bot, Position const& p)
{
    return p.GetExactDist2d(LK_CENTER) <= FLOOR_MAX_R && LkFloorAccepts(bot, p.GetPositionX(), p.GetPositionY());
}

bool Sweep(Position const& from, std::vector<HazardCircle> const& circles, float maxRadius, float step,
           Accept const& accept, Position const* preferNear, float z, Position& out)
{
    constexpr int BEARINGS = 16;
    for (float r = step; r <= maxRadius + 0.01f; r += step)
    {
        bool found = false;
        float best = 0.0f;
        for (int i = 0; i < BEARINGS; ++i)
        {
            float const angle = 2.0f * static_cast<float>(M_PI) * static_cast<float>(i) / BEARINGS;
            Position const p(from.GetPositionX() + r * std::cos(angle), from.GetPositionY() + r * std::sin(angle), z);
            if (!ClearOf(circles, p) || !accept(p))
                continue;

            if (!preferNear)
            {
                out = p;
                return true;
            }

            float const score = preferNear->GetExactDist2d(p);
            if (!found || score < best)
            {
                out = p;
                best = score;
                found = true;
            }
        }

        if (found)
            return true;
    }

    return false;
}

bool IccLichKingInFrostmourne(Unit const* unit)
{
    return unit->GetExactDistSq(LK_FROSTMOURNE.GetPositionX(), LK_FROSTMOURNE.GetPositionY(),
                                LK_FROSTMOURNE.GetPositionZ()) < 40.0f * 40.0f;
}

IccLichKingPhaseId IccLichKingPhase(Player* bot, Unit* boss)
{
    LkState const* st = LkStateOf(bot);
    IccLichKingPhaseId const phase =
        PhaseOf(boss, Harvested(bot), st && st->reachedThree, st ? st->winters : WINTERS_UNKNOWN);
    if (RaidObs::Active() && boss && boss->GetEntry() == NPC_THE_LICH_KING)
    {
        static char const* const NAMES[] = {"one", "winter1", "two", "winter2", "three", "frostmourne", "outro"};
        RaidObs::NoteDerived(bot, "lk.phase", NAMES[static_cast<uint8>(phase)]);
    }

    return phase;
}

bool IccBossCastingRemorselessWinter(Unit* boss) { return IccRemorselessWinterCastOf(boss) != 0; }

uint8 IccRemorselessWinterOf(Unit* boss)
{
    if (!boss)
        return 0;

    for (uint32 const spellId : ICC_LK_FIRST_WINTER)
        if (boss->HasAura(spellId))
            return 1;

    for (uint32 const spellId : ICC_LK_SECOND_WINTER)
        if (boss->HasAura(spellId))
            return 2;

    return IccRemorselessWinterCastOf(boss);
}

bool IccBossHasRemorselessWinter(Unit* boss) { return IccRemorselessWinterOf(boss) != 0; }

Creature* GetLkBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsInWorld() || bot->GetMapId() != ICC_MAP_ID || !InRoom(bot))
        return nullptr;

    Creature* boss = BossUnit(bot);
    return boss && boss->IsAlive() ? boss : nullptr;
}

bool IsLkLive(PlayerbotAI* botAI) { return IsLive(GetLkBoss(botAI)); }

bool IsLkRingStandable(Player* bot) { return bot && RingStandable(bot); }

bool IsLkRingDown(Player* bot) { return PlatformState(bot) == GO_DESTRUCTIBLE_DAMAGED && OnPlatform(bot); }

bool IsLkOffFloor(Position const& p, float spare)
{
    return p.GetExactDist2d(LK_CENTER) + spare > SOLID_RADIUS || p.GetPositionZ() < FLOOR_Z - FLOOR_Z_TOLERANCE;
}

bool IsLkOffFloor(Unit const* unit, float spare)
{
    Position at = unit->GetPosition();
    if (unit->isMoving())
        at.RelocatePolarOffset(0.0f, REACH_LEAD);

    return IsLkOffFloor(at, spare);
}

bool IsLkTargetOffFloor(PlayerbotAI* botAI) { return IsOffFloor(botAI, "current target"); }

bool IsLkProtectOffFloor(PlayerbotAI* botAI) { return IsOffFloor(botAI, "party member to protect no tank"); }

bool IsLkFloorGone(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return PlatformState(bot) == GO_DESTRUCTIBLE_DESTROYED && OnPlatform(bot);
}

bool IsLkFloorUnder(Player* player)
{
    float const r = player->GetExactDist2d(LK_CENTER);
    return r <= SOLID_RADIUS || (r <= RING_OUTER && RingStandable(player)) ||
           FloorReads(player, player->GetPositionX(), player->GetPositionY(), FLOOR_Z);
}

bool LkFloorAccepts(Player* bot, float x, float y) { return bot && FloorAccepts(bot, x, y, FloorContextOf(bot)); }

std::vector<Player*> LkMembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        if (bot->IsAlive())
            members.push_back(bot);
        return members;
    }

    bool const falls = IsAnyLkFall(bot);
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && IccSameInstance(bot, member) && !(falls && IsLkFalling(member)))
            members.push_back(member);
    }

    return members;
}

bool IsLkDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsLkTankPlayer(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

bool IsLkHealer(Player* player) { return player && PlayerbotAI::IsHeal(player) && !IsLkTankPlayer(player); }

RaidBurstWindow IccLichKingBurstWindow(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    Creature* boss = nullptr;
    LkState const* st = StateOf(botAI, &boss);
    if (!boss || !boss->IsInCombat())
        return window;

    IccLichKingPhaseId const phase = PhaseOf(boss, false, false, st ? st->winters : WINTERS_UNKNOWN);
    LateState const* late = phase == IccLichKingPhaseId::Two ? LateStateOf(botAI) : nullptr;
    window.allowAll = phase != IccLichKingPhaseId::Two || (late && late->focus.Get());
    window.allowLust = (phase == IccLichKingPhaseId::One && (!st || IsLkLustAtThePull(*st))) ||
                       (phase == IccLichKingPhaseId::Three && st && st->spirits.empty());
    return window;
}

std::vector<uint32> const& GetLkOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_THE_LICH_KING};
    return bosses;
}

uint8 IccLichKingResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/)
{
    return static_cast<uint8>(RAID_RESIST_SHADOW | RAID_RESIST_FROST);
}
}
