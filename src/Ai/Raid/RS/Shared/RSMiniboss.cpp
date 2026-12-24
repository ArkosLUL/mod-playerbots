/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RSMiniboss.h"

#include <algorithm>
#include <cmath>
#include <list>

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSData.h"
#include "RaidEncounter.h"
#include "RaidHumanTankCall.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include "Timer.h"

namespace RsMiniboss
{
namespace
{
constexpr float STAND_PARK = 0.75f;
constexpr float STAND_UNPARK = 2.5f;
constexpr float YIELD_CAP = 0.9f;
constexpr float YIELD_RELEASE = 0.8f;
constexpr float AREA_TAUNT_RANGE = 10.0f;
constexpr float RIGHTEOUS_DEFENSE_RANGE = 40.0f;
constexpr uint32 HUMAN_LOOSE_MS = 3000;
constexpr float FLOOR_PROBE_LIFT = 2.0f;
constexpr float FLOOR_MAX_SLOPE = 0.6f;
constexpr float FLOOR_MAX_DETOUR = 1.3f;
constexpr float FLOOR_END_SLACK = 1.5f;
constexpr uint32 SPELL_TAUNT_WARRIOR = 355;
constexpr uint32 SPELL_TAUNT_PALADIN = 62124;
constexpr uint32 SPELL_TAUNT_DEATH_KNIGHT = 56222;
constexpr uint32 SPELL_TAUNT_DRUID = 6795;

char const* AreaTauntName(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return "righteous defense";
        case CLASS_WARRIOR:
            return "challenging shout";
        case CLASS_DRUID:
            return "challenging roar";
        default:
            return nullptr;
    }
}

bool Contains(std::vector<ObjectGuid> const& guids, Player* player)
{
    return std::find(guids.begin(), guids.end(), player->GetGUID()) != guids.end();
}

Player* PickSeat(std::vector<Player*> const& tanks, std::vector<ObjectGuid> const& busy, Player* skipped,
                 bool freeOnly)
{
    for (Player* tank : tanks)
        if (tank != skipped && !(freeOnly && Contains(busy, tank)))
            return tank;

    return nullptr;
}
}

bool IsDutyBot(Player* player) { return player && GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsTankPlayer(Player* player)
{
    return player && (PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true));
}

bool IsHealer(Player* player) { return player && PlayerbotAI::IsHeal(player) && !IsTankPlayer(player); }

bool IsBackline(Player* player)
{
    return player && !IsTankPlayer(player) && (PlayerbotAI::IsHeal(player) || PlayerbotAI::IsRanged(player));
}

bool IsDutyTank(Player* player) { return IsDutyBot(player) && IsTankPlayer(player); }

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        if (bot->IsAlive())
            members.push_back(bot);

        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && member->IsInWorld() && member->GetMapId() == bot->GetMapId() &&
            member->GetInstanceId() == bot->GetInstanceId())
            members.push_back(member);
    }

    std::sort(members.begin(), members.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
    return members;
}

std::vector<Player*> TankOrder(std::vector<Player*> const& members)
{
    std::vector<Player*> tanks;
    std::copy_if(members.begin(), members.end(), std::back_inserter(tanks), &IsTankPlayer);
    std::stable_partition(tanks.begin(), tanks.end(), [](Player* tank) { return PlayerbotAI::IsMainTank(tank); });
    return tanks;
}

Player* PlayerOf(Player* bot, ObjectGuid const& guid)
{
    Player* player = guid ? ObjectAccessor::GetPlayer(*bot, guid) : nullptr;
    return player && player->IsAlive() ? player : nullptr;
}

Creature* CreatureOf(Player* bot, ObjectGuid const& guid)
{
    Creature* creature = guid ? bot->GetMap()->GetCreature(guid) : nullptr;
    return creature && creature->IsAlive() ? creature : nullptr;
}

std::vector<Creature*> CreaturesNear(Unit* centre, std::vector<uint32> const& entries, float range)
{
    std::list<Creature*> found;
    centre->GetCreatureListWithEntryInGrid(found, entries, range);

    std::vector<Creature*> alive;
    std::copy_if(found.begin(), found.end(), std::back_inserter(alive),
                 [](Creature* creature) { return creature && creature->IsAlive(); });
    std::sort(alive.begin(), alive.end(), [](Creature* a, Creature* b) { return a->GetGUID() < b->GetGUID(); });
    return alive;
}

bool IsCharscale(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_CHARSCALE_INVOKER || unit->GetEntry() == NPC_CHARSCALE_ASSAULTER ||
                    unit->GetEntry() == NPC_CHARSCALE_ELITE || unit->GetEntry() == NPC_CHARSCALE_COMMANDER);
}

Creature* EngagedCharscale(PlayerbotAI* botAI)
{
    return UnitGateLiveUnit<NPC_CHARSCALE_INVOKER, NPC_CHARSCALE_ASSAULTER, NPC_CHARSCALE_ELITE,
                            NPC_CHARSCALE_COMMANDER>(botAI);
}

uint32 Stacks(Unit* unit, uint32 spellId)
{
    Aura const* aura = unit ? unit->GetAura(spellId) : nullptr;
    return aura ? aura->GetStackAmount() : 0;
}

bool Casting(Unit* unit, std::initializer_list<uint32> spellIds)
{
    for (CurrentSpellTypes const slot : {CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL})
    {
        Spell const* spell = unit ? unit->GetCurrentSpell(slot) : nullptr;
        if (spell && spell->GetSpellInfo() &&
            std::find(spellIds.begin(), spellIds.end(), spell->GetSpellInfo()->Id) != spellIds.end())
            return true;
    }

    return false;
}

Player* TankHolding(Creature* unit)
{
    Unit* victim = unit ? unit->GetVictim() : nullptr;
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    return IsTankPlayer(holder) ? holder : nullptr;
}

void SeatTank(TankSeat& seat, Creature* unit, std::vector<Player*> const& tanks,
              std::vector<ObjectGuid> const& busy, uint32 now)
{
    Player* holder = TankHolding(unit);
    if (holder && !IsDutyBot(holder))
    {
        seat = TankSeat();
        seat.tank = holder->GetGUID();
        return;
    }

    auto const at = std::find_if(tanks.begin(), tanks.end(),
                                 [&seat](Player* tank) { return tank->GetGUID() == seat.tank; });
    Player* seated = at == tanks.end() ? nullptr : *at;
    if (seated && Contains(busy, seated) && PickSeat(tanks, busy, seated, true))
        seated = nullptr;

    Player* skipped = nullptr;
    if (seated && unit && !IsDutyBot(seated))
    {
        if (!seat.loose)
        {
            seat.loose = true;
            seat.looseMs = now;
        }

        if (getMSTimeDiff(seat.looseMs, now) < HUMAN_LOOSE_MS)
            return;

        skipped = seated;
        seated = nullptr;
    }

    if (seated)
        return;

    std::vector<Player*> bots;
    std::copy_if(tanks.begin(), tanks.end(), std::back_inserter(bots), &IsDutyBot);
    Player* pick = skipped ? PickSeat(bots, busy, nullptr, true) : PickSeat(tanks, busy, nullptr, true);
    if (!pick && skipped)
        pick = PickSeat(bots, busy, nullptr, false);
    if (!pick)
        pick = PickSeat(tanks, busy, nullptr, false);

    if (pick && pick->GetGUID() == seat.tank)
        return;

    seat = TankSeat();
    if (pick)
        seat.tank = pick->GetGUID();
}

bool SpellUsable(Player* member, char const* name)
{
    PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
    uint32 const spellId = memberAI ? memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get() : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && !member->GetSpellHistory()->HasCooldown(spellId) &&
           info->CheckShapeshift(member->GetShapeshiftForm()) == SPELL_CAST_OK;
}

char const* TauntName(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return "hand of reckoning";
        case CLASS_DEATH_KNIGHT:
            return "dark command";
        case CLASS_DRUID:
            return "growl";
        case CLASS_WARRIOR:
            return "taunt";
        default:
            return nullptr;
    }
}

uint32 HumanTauntSpell(Player* player)
{
    switch (player->getClass())
    {
        case CLASS_PALADIN:
            return SPELL_TAUNT_PALADIN;
        case CLASS_DEATH_KNIGHT:
            return SPELL_TAUNT_DEATH_KNIGHT;
        case CLASS_DRUID:
            return SPELL_TAUNT_DRUID;
        case CLASS_WARRIOR:
            return SPELL_TAUNT_WARRIOR;
        default:
            return 0;
    }
}

bool TauntUsable(Player* member)
{
    char const* taunt = TauntName(member);
    return taunt && SpellUsable(member, taunt);
}

bool AreaTauntReady(Player* bot, Creature* unit)
{
    char const* name = AreaTauntName(bot);
    if (!name || !SpellUsable(bot, name))
        return false;

    if (bot->getClass() != CLASS_PALADIN)
        return bot->IsWithinCombatRange(unit, AREA_TAUNT_RANGE);

    Unit* victim = unit->GetVictim();
    return victim && victim->IsPlayer() && bot->IsWithinCombatRange(victim, RIGHTEOUS_DEFENSE_RANGE);
}

bool TauntDue(Player* bot, Creature* unit, bool area, bool offHuman)
{
    if (!unit || !unit->IsInCombat() || unit->GetVictim() == bot || unit->HasAuraType(SPELL_AURA_MOD_TAUNT) ||
        !bot->IsWithinLOSInMap(unit))
        return false;

    Player* holder = TankHolding(unit);
    if (holder && !IsDutyBot(holder) && !offHuman)
        return false;

    return (bot->IsWithinCombatRange(unit, RS_TAUNT_RANGE) && TauntUsable(bot)) || (area && AreaTauntReady(bot, unit));
}

bool CastAreaTaunt(PlayerbotAI* botAI, Creature* unit)
{
    Player* bot = botAI->GetBot();
    if (!AreaTauntReady(bot, unit))
        return false;

    Unit* target = bot->getClass() == CLASS_PALADIN ? unit->GetVictim() : bot;
    return botAI->CanCastSpell(AreaTauntName(bot), target) && botAI->CastSpell(AreaTauntName(bot), target);
}

bool OverThreat(Player* bot, Creature* unit, bool yielding)
{
    Unit* holder = unit ? unit->GetVictim() : nullptr;
    if (!holder || holder == bot)
        return false;

    float const top = unit->GetThreatMgr().GetThreat(holder);
    float const own = unit->GetThreatMgr().GetThreat(bot);
    return top > 0.0f && own > 0.0f && own >= (yielding ? YIELD_RELEASE : YIELD_CAP) * top;
}

bool CallHumanTank(Player* sender, Player* human, uint32 spellId, std::string const& why, char const* key)
{
    return human && human->IsAlive() && !IsDutyBot(human) && spellId &&
           CallHumanTankDefensive(sender, human, spellId, 0, why, key);
}

bool Due(uint32& lastMs, uint32 now, uint32 intervalMs)
{
    if (lastMs && getMSTimeDiff(lastMs, now) < intervalMs)
        return false;

    lastMs = now;
    return true;
}

void HoldStand(Stand& stand, Player* bot, bool wanted, uint8 id, Position const& spot, bool urgent)
{
    if (!wanted)
    {
        stand.held = false;
        return;
    }

    bool const moved = urgent && stand.spot.GetExactDist2d(spot) > STAND_PARK;
    if (!stand.held || stand.id != id || moved)
    {
        stand.id = id;
        stand.held = true;
        stand.parked = false;
    }

    stand.spot = spot;
    stand.urgent = urgent;
    float const distance = bot->GetExactDist2d(stand.spot);
    stand.parked = distance <= (stand.parked ? STAND_UNPARK : STAND_PARK);
}

bool StandWalk(Stand const* stand, Walk& walk)
{
    if (!stand || !stand->held || stand->parked)
        return false;

    walk.spot = stand->spot;
    walk.urgent = stand->urgent;
    return true;
}

Position Around(Position const& centre, float degrees, float distance)
{
    float const angle = degrees * static_cast<float>(M_PI) / 180.0f;
    return Position(centre.GetPositionX() + distance * std::cos(angle),
                    centre.GetPositionY() + distance * std::sin(angle), centre.GetPositionZ());
}

Position OnFloor(Player* bot, Position const& spot)
{
    float z = spot.GetPositionZ() + FLOOR_PROBE_LIFT;
    bot->UpdateAllowedPositionZ(spot.GetPositionX(), spot.GetPositionY(), z);
    return Position(spot.GetPositionX(), spot.GetPositionY(), z);
}

bool FloorWay(Player* bot, Position const& from, Position const& wanted, Position& spot)
{
    Position const floor = OnFloor(bot, wanted);
    float const straight = from.GetExactDist2d(floor);
    if (std::fabs(floor.GetPositionZ() - from.GetPositionZ()) > FLOOR_MAX_SLOPE * straight + FLOOR_PROBE_LIFT)
        return false;

    PathGenerator path(bot);
    if (!path.CalculatePath(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), floor.GetPositionX(),
                            floor.GetPositionY(), floor.GetPositionZ(), false) ||
        path.GetPathType() != PATHFIND_NORMAL || path.GetPath().empty())
        return false;

    float length = 0.0f;
    for (size_t i = 1; i < path.GetPath().size(); ++i)
        length += (path.GetPath()[i] - path.GetPath()[i - 1]).length();

    G3D::Vector3 const& end = path.GetPath().back();
    if (std::hypot(end.x - floor.GetPositionX(), end.y - floor.GetPositionY()) > FLOOR_END_SLACK ||
        length > straight * FLOOR_MAX_DETOUR + FLOOR_END_SLACK)
        return false;

    spot = floor;
    return true;
}

void NoteDerived(Player* bot, char const* key, std::string const& value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}
}
