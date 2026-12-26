/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrCommon.h"

#include <algorithm>

#include "TwinValkyrState.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 FIGHT_STALE_MS = 1000;

RaidTickViews<TwinView> tickViews;

TwinTankRole TankRoleOf(GuidVector const& tanks, ObjectGuid guid)
{
    if (tanks.empty() || (tanks[0] != guid && (tanks.size() == 1 || tanks[1] != guid)))
        return TwinTankRole::None;

    if (tanks[0] != guid)
        return TwinTankRole::Eydis;

    return tanks.size() == 1 ? TwinTankRole::Both : TwinTankRole::Fjola;
}

TwinView Look(Player* bot)
{
    TwinView view;
    view.held = EssenceOf(bot);
    TwinValkyrState const* state = StateOf(bot);
    if (!state || !state->fight.valid || getMSTimeDiff(state->fight.stampMs, getMSTime()) > FIGHT_STALE_MS)
        return view;

    TwinFight const& fight = state->fight;
    view.fight = &fight;
    view.role = TankRoleOf(fight.tanks, bot->GetGUID());
    for (TwinColour colour : COLOURS)
        view.twins[Slot(colour)] = LivingCreature(bot, fight.twins[Slot(colour)]);

    auto const stand = fight.stands.find(bot->GetGUID());
    if (stand != fight.stands.end())
        view.stand = stand->second;

    return view;
}
}

TwinView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

TwinColour TwinColourOf(Unit* unit)
{
    return FirstColour([unit](TwinColour colour) { return unit && unit->GetEntry() == KitOf(colour).twin; });
}

TwinColour EssenceOf(Unit* unit)
{
    return FirstColour([unit](TwinColour colour) { return ToCAura(unit, KitOf(colour).essence) != nullptr; });
}

TwinColour OtherColour(TwinColour colour)
{
    if (colour == TwinColour::None)
        return colour;

    return colour == TwinColour::Light ? TwinColour::Dark : TwinColour::Light;
}

char const* ColourName(TwinColour colour) { return ByColour<char const*>{"none", "light", "dark"}[Slot(colour)]; }

Creature* LivingCreature(Player* bot, ObjectGuid guid)
{
    Creature* creature = guid ? bot->GetMap()->GetCreature(guid) : nullptr;
    return creature && creature->IsAlive() ? creature : nullptr;
}
}
