/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "VezaxCommon.h"

#include <algorithm>
#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "InstanceScript.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "UldHardMode.h"
#include "UldScripts.h"

namespace UldVezax
{
namespace
{
constexpr char const* FLOOR_NAMES[] = {"on", "edge", "off"};

RaidTickViews<VezaxView> tickViews;

VezaxView Look(Player* bot)
{
    VezaxView view;
    InstanceScript* instance = bot->GetInstanceScript();
    Creature* vezax = instance ? instance->GetCreature(ULD_DATA_VEZAX) : nullptr;
    view.vezax = vezax && vezax->IsAlive() ? vezax : nullptr;
    view.engaged = view.vezax && view.vezax->IsInCombat();
    view.tank = PlayerbotAI::IsTank(bot);
    view.mainTank = PlayerbotAI::IsMainTank(bot);
    view.heal = PlayerbotAI::IsHeal(bot);
    view.ranged = PlayerbotAI::IsRanged(bot);
    return view;
}
}

const Position ULDUAR_VEZAX_ANCHOR = Position(1852.78f, 81.3856f, 342.461f);

VezaxView const& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool HardMode(Player* bot) { return IsVezaxHardModeActive(AiOf(bot)); }

Unit* AnimusTarget(Player* bot)
{
    Unit* target = CurrentTargetOf(bot);
    return target && target->IsAlive() && target->GetEntry() == NPC_VEZAX_SARONITE_ANIMUS ? target : nullptr;
}

Position SpotAt(Position const& from, float bearing, float yards)
{
    return Position(from.GetPositionX() + std::cos(bearing) * yards, from.GetPositionY() + std::sin(bearing) * yards,
                    from.GetPositionZ());
}

Floor CheckFloor(Player* bot, Position const& from, Position& point)
{
    float x = point.GetPositionX();
    float y = point.GetPositionY();
    float z = from.GetPositionZ();
    if (!bot->GetMap()->CheckCollisionAndGetValidCoords(bot, from.GetPositionX(), from.GetPositionY(),
                                                        from.GetPositionZ(), x, y, z) ||
        std::fabs(z - bot->GetPositionZ()) > ULDUAR_VEZAX_FLOOR_STEP)
        return Floor::Off;

    bool const clipped = point.GetExactDist2d(x, y) > ULDUAR_VEZAX_FLOOR_CLIP;
    point.Relocate(x, y, z);
    return clipped ? Floor::Edge : Floor::On;
}

void NoteFloor(Player* bot, Floor floor)
{
    NoteDerived(bot, "vezax.floor", FLOOR_NAMES[static_cast<uint8>(floor)]);
}

bool PutOnFloor(Player* bot, Position& point)
{
    Floor const floor = CheckFloor(bot, bot->GetPosition(), point);
    NoteFloor(bot, floor);
    return floor != Floor::Off;
}

std::optional<Position> SpotClearOf(Player* bot, Position const& centre, float berth, float farthest)
{
    float const height = bot->GetPositionZ();
    auto const onFloor = [bot, height](float x, float y)
    {
        float const ground = bot->GetMapWaterOrGroundLevel(x, y, height);
        return ground > INVALID_HEIGHT && std::fabs(ground - height) <= ULDUAR_VEZAX_FLOOR_STEP;
    };
    std::vector<EncounterHelpers::HazardCircle> const avoid = {{centre, berth}};
    Position const spot = EncounterHelpers::FindNearestPositionClearOfHazards(
        bot, avoid, farthest, 2.0f, static_cast<float>(M_PI) / 8.0f, nullptr, onFloor);
    return spot == Position() ? std::nullopt : std::optional(spot);
}

bool GoTo(RaidWalkAction& walker, Player* bot, Position const& spot, MovementPriority priority)
{
    return walker.MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false,
                         false, true, priority, true);
}

void ReleaseOtherWalk(RaidWalkAction& walker, Position const& spot)
{
    LastMovement& last = walker.Booked();
    if (last.lastMoveShort.GetExactDist(spot) > ULDUAR_VEZAX_MARK_SPOT_TOLERANCE)
        last.clear();
}

SpellInfo const* SpellNamed(Player* bot, std::string const& spell)
{
    uint32 const spellId = AiOf(bot)->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

bool SpellInReach(Player* bot, char const* spell, Unit* target)
{
    SpellInfo const* info = SpellNamed(bot, spell);
    if (!info || bot->GetSpellHistory()->HasCooldown(info->Id) ||
        info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
        return false;

    if (info->PowerType < MAX_POWERS &&
        info->CalcPowerCost(bot, info->GetSchoolMask()) > static_cast<int32>(bot->GetPower(Powers(info->PowerType))))
        return false;

    float const maxRange = bot->GetSpellMaxRangeForTarget(target, info);
    if (info->RangeEntry && (info->RangeEntry->Flags & SPELL_RANGE_MELEE))
    {
        float const reach = bot->GetLeewayBonusRange(target) > 0.0f ? MIN_MELEE_REACH : 2.0f * MIN_MELEE_REACH;
        return bot->IsWithinMeleeRange(target, std::max(maxRange - reach, 0.0f));
    }

    return bot->IsWithinCombatRange(target, maxRange);
}
}
