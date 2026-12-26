/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsCommon.h"

#include <algorithm>

#include "Creature.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "MotionMaster.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
using enum ToCFactionChampions;

struct KindRow
{
    ChampionKind kind;
    ToCFactionChampions alliance;
    ToCFactionChampions horde;
};

constexpr KindRow KINDS[] = {
    {ChampionKind::HolyPaladin, NPC_ALLIANCE_PALADIN_HOLY, NPC_HORDE_PALADIN_HOLY},
    {ChampionKind::DisciplinePriest, NPC_ALLIANCE_PRIEST_DISCIPLINE, NPC_HORDE_PRIEST_DISCIPLINE},
    {ChampionKind::RestorationShaman, NPC_ALLIANCE_SHAMAN_RESTORATION, NPC_HORDE_SHAMAN_RESTORATION},
    {ChampionKind::RestorationDruid, NPC_ALLIANCE_DRUID_RESTORATION, NPC_HORDE_DRUID_RESTORATION},
    {ChampionKind::Hunter, NPC_ALLIANCE_HUNTER, NPC_HORDE_HUNTER},
    {ChampionKind::Mage, NPC_ALLIANCE_MAGE, NPC_HORDE_MAGE},
    {ChampionKind::Warlock, NPC_ALLIANCE_WARLOCK, NPC_HORDE_WARLOCK},
    {ChampionKind::ShadowPriest, NPC_ALLIANCE_PRIEST_SHADOW, NPC_HORDE_PRIEST_SHADOW},
    {ChampionKind::BalanceDruid, NPC_ALLIANCE_DRUID_BALANCE, NPC_HORDE_DRUID_BALANCE},
    {ChampionKind::Rogue, NPC_ALLIANCE_ROGUE, NPC_HORDE_ROGUE},
    {ChampionKind::DeathKnight, NPC_ALLIANCE_DEATH_KNIGHT, NPC_HORDE_DEATH_KNIGHT},
    {ChampionKind::Warrior, NPC_ALLIANCE_WARRIOR, NPC_HORDE_WARRIOR},
    {ChampionKind::RetributionPaladin, NPC_ALLIANCE_PALADIN_RETRIBUTION, NPC_HORDE_PALADIN_RETRIBUTION},
    {ChampionKind::EnhancementShaman, NPC_ALLIANCE_SHAMAN_ENHANCEMENT, NPC_HORDE_SHAMAN_ENHANCEMENT},
};
}

std::vector<uint32> const& ChampionEntries()
{
    static std::vector<uint32> const entries = []
    {
        std::vector<uint32> list;
        for (KindRow const& row : KINDS)
            for (ToCFactionChampions entry : {row.alliance, row.horde})
                list.push_back(static_cast<uint32>(entry));

        return list;
    }();

    return entries;
}

ChampionKind KindOf(uint32 entry)
{
    auto const champion = static_cast<ToCFactionChampions>(entry);
    for (KindRow const& row : KINDS)
        if (champion == row.alliance || champion == row.horde)
            return row.kind;

    return ChampionKind::None;
}

ChampionKind KindOf(Unit const* champion) { return KindOf(champion->GetEntry()); }

bool IsHealer(ChampionKind kind) { return kind <= ChampionKind::RestorationDruid; }

bool IsMelee(ChampionKind kind) { return kind >= ChampionKind::Rogue && kind != ChampionKind::None; }

bool IsMelee(Unit const* champion) { return IsMelee(KindOf(champion)); }

bool IsFactionChampion(uint32 entry) { return KindOf(entry) != ChampionKind::None; }

bool IsChampion(Unit const* unit) { return unit && unit->IsCreature() && IsFactionChampion(unit->GetEntry()); }

std::vector<Player*> Fighters(Player* bot)
{
    std::vector<Player*> fighters = LivingRaiders(bot);
    if (!bot->GetGroup() && bot->IsAlive())
        fighters.push_back(bot);

    return fighters;
}

Creature* AliveCreature(Player* bot, ObjectGuid guid)
{
    Map* map = bot->FindMap();
    if (!map || guid.IsEmpty())
        return nullptr;

    Creature* creature = map->GetCreature(guid);
    return creature && creature->IsAlive() ? creature : nullptr;
}

bool InControl(Player* player)
{
    return !player->HasUnitState(UNIT_STATE_LOST_CONTROL) && !player->HasUnitFlag(UNIT_FLAG_SILENCED);
}

bool MidJump(Unit* unit)
{
    return unit->GetMotionMaster()->GetMotionSlotType(MOTION_SLOT_CONTROLLED) == EFFECT_MOTION_TYPE;
}

bool MayMove(Unit* unit)
{
    return !unit->HasUnitState(UNIT_STATE_LOST_CONTROL) && !unit->HasAuraType(SPELL_AURA_MOD_ROOT);
}

float SwingReach(Unit* champion, Unit* victim) { return champion->GetMeleeRange(victim) + LEEWAY_BONUS_RANGE; }

float StrikeReach(Unit* champion, Unit* victim)
{
    return SwingReach(champion, victim) + NOMINAL_MELEE_RANGE - MIN_MELEE_REACH;
}

bool IsPackTank(Player* player) { return AiOf(player) && PlayerbotAI::IsTank(player); }

bool CanGrip(Player* player)
{
    return player->getClass() == CLASS_DEATH_KNIGHT && AiOf(player) && player->HasSpell(SPELL_DEATH_GRIP) &&
           InControl(player);
}

bool StandForCast(Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!bot->isMoving() || !info || !info->CalcCastTime(bot))
        return true;

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (last.priority == MovementPriority::MOVEMENT_FORCED)
        return false;

    bot->StopMoving();
    last.clear();
    return true;
}

bool ShiftForCast(Player* bot, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || bot->getClass() != CLASS_DRUID || info->CheckShapeshift(bot->GetShapeshiftForm()) == SPELL_CAST_OK)
        return true;

    if (bot->GetSpellHistory()->HasGlobalCooldown(info))
        return false;

    AiOf(bot)->RemoveShapeshift();
    return true;
}

bool Lands(uint32 spellId, Unit* target)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && !target->IsImmunedToSpell(info);
}

uint32 FirstKnownRank(Player* player, std::span<uint32 const> ranks)
{
    auto const known = std::ranges::find_if(ranks, [player](uint32 rank) { return player->HasSpell(rank); });
    return known != ranks.end() ? *known : 0;
}

bool CanPayFor(Player* player, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && info->PowerType < static_cast<uint32>(MAX_POWERS) &&
           info->CalcPowerCost(player, info->GetSchoolMask()) <=
               static_cast<int32>(player->GetPower(Powers(info->PowerType)));
}

bool SpellReady(Player* player, uint32 spellId)
{
    return spellId && player->HasSpell(spellId) && !player->GetSpellHistory()->HasCooldown(spellId) &&
           CanPayFor(player, spellId);
}

Point MeanOf(std::vector<Point> const& points)
{
    Point sum;
    for (Point const& point : points)
        sum = {sum.x + point.x, sum.y + point.y};

    return {sum.x / points.size(), sum.y / points.size()};
}
}
