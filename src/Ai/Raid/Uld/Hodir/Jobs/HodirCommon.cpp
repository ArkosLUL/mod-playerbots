/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HodirCommon.h"

#include <cmath>

#include "Creature.h"
#include "Playerbots.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "UldScripts.h"
#include "UldTargets.h"

namespace UldHodir
{
const Position ULDUAR_HODIR_CENTRE = Position(1998.0f, -235.5f, 432.687f);

namespace
{
constexpr float ROOM_LIST_RADIUS = 150.0f;

RaidTickViews<HodirView> tickViews;
RaidCreatureList roomCreatures(ULDUAR_HODIR_CENTRE, ROOM_LIST_RADIUS,
                               {NPC_HODIR_ICICLE_SMALL, NPC_HODIR_ICICLE_DRIFT, NPC_SNOWPACKED_ICICLE,
                                NPC_TOASTY_FIRE, NPC_HODIR_FLASH_FREEZE_BLOCK, NPC_HODIR_FLASH_FREEZE_PLAYER});

HodirView Look(Player* bot)
{
    HodirView view;
    view.tank = PlayerbotAI::IsTank(bot);
    view.heal = PlayerbotAI::IsHeal(bot);
    view.ranged = PlayerbotAI::IsRanged(bot);
    view.hodir = GetUldUnitByEntry(AiOf(bot), NPC_HODIR);
    if (!view.hodir)
        return view;

    view.engaged = view.hodir->IsInCombat();
    view.freezing =
        view.hodir->HasUnitState(UNIT_STATE_CASTING) && view.hodir->FindCurrentSpellBySpellId(SPELL_FLASH_FREEZE);
    view.frozenBlows = view.hodir->GetAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_HODIR_FROZEN_BLOWS, bot));
    return view;
}
}

HodirView& ViewOf(Player* bot)
{
    if (bot->GetInstanceId())
        return tickViews.Of(bot, &Look);

    thread_local HodirView none;
    none = HodirView();
    return none;
}

void ForgetView(Player* bot) { tickViews.Forget(bot); }

TankSeat TankSeatOf(Player* bot)
{
    return Once(ViewOf(bot).seat,
                [bot]
                {
                    return PlayerbotAI::IsMainTank(bot)                         ? TankSeat::Main
                           : PlayerbotAI::IsAssistTankOfIndex(bot, 0, true) ? TankSeat::Off
                                                                            : TankSeat::None;
                });
}

std::vector<Creature*> const& CreaturesNear(Player* bot)
{
    return Once(ViewOf(bot).creatures,
                [bot]
                {
                    return roomCreatures.Near(
                        bot, {NPC_HODIR_ICICLE_SMALL, NPC_HODIR_ICICLE_DRIFT, NPC_SNOWPACKED_ICICLE, NPC_TOASTY_FIRE},
                        ULDUAR_HODIR_ROOM_SEARCH_RADIUS);
                });
}

std::vector<Creature*> IceBlocks(Player* bot, uint32 entry)
{
    return roomCreatures.Near(bot, {entry}, 2.0f * ROOM_LIST_RADIUS);
}

Creature* NearestCreature(Player* bot, WorldObject const* from, uint32 entry, float range)
{
    return Lowest(
        CreaturesNear(bot),
        [&](Creature* creature) { return creature->GetEntry() == entry && from->IsWithinDist(creature, range); },
        [&](Creature* creature) { return from->GetDistance(creature); });
}

std::vector<Player*> const& AlliesNear(Player* bot)
{
    return Once(ViewOf(bot).allies,
                [bot]
                {
                    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
                    std::vector<Player*> allies;
                    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "nearest friendly players"))
                    {
                        Unit* ally = AiOf(bot)->GetUnit(guid);
                        if (ally && ally->IsAlive() && ally->IsPlayer() && ally != bot)
                            allies.push_back(ally->ToPlayer());
                    }
                    return allies;
                });
}

std::vector<Position> const& StarlightZones(Player* bot)
{
    return Once(ViewOf(bot).starlight,
                [bot]
                {
                    return EncounterHelpers::GetDynamicObjectPositions(bot, ULDUAR_HODIR_STARLIGHT_SEARCH_RADIUS,
                                                                       SPELL_HODIR_STARLIGHT);
                });
}

bool IsEmptyPosition(Position const& position) { return !position.GetPositionX() && !position.GetPositionY(); }

float BearingTo(Position const& from, Position const& to)
{
    return std::atan2(to.GetPositionY() - from.GetPositionY(), to.GetPositionX() - from.GetPositionX());
}

Position FloorAhead(Player* bot, Position const& from, float bearing, float yards)
{
    return EncounterHelpers::ValidateStaticFloorPoint(
        bot, Position(from.GetPositionX() + std::cos(bearing) * yards, from.GetPositionY() + std::sin(bearing) * yards,
                      from.GetPositionZ()));
}

Position ClearSpot(Player* bot, std::vector<HazardCircle> const& hazards, float maxRadius, float step,
                   std::optional<Position> const& preferNear, std::function<bool(float, float)> const& accept)
{
    return EncounterHelpers::FindNearestPositionClearOfHazards(bot, hazards, maxRadius, step,
                                                               ULDUAR_HODIR_SWEEP_ANGLE_STEP,
                                                               preferNear ? &*preferNear : nullptr, accept);
}
}
