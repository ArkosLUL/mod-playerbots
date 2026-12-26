/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThaddiusFight.h"
#include "AreaDefines.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "Spell.h"
#include "SpellInfo.h"
#include <algorithm>

namespace NaxxThaddius
{
namespace
{
constexpr uint32 NPC_THADDIUS = 15928;
constexpr uint32 NPC_THADDIUS_40 = 351000;
constexpr uint32 NPC_STALAGG = 15929;
constexpr uint32 NPC_STALAGG_40 = 351001;
constexpr uint32 NPC_FEUGEN = 15930;
constexpr uint32 NPC_FEUGEN_40 = 351002;

constexpr uint32 SPELL_POLARITY_SHIFT = 28089;

constexpr Point ROOM_CENTER = {3479.54f, -2961.29f};
constexpr float ROOM_RADIUS = 100.0f;
constexpr float ROOM_FLOOR_Z = 295.0f;

RaidCreatureList creatures({ROOM_CENTER.x, ROOM_CENTER.y, ROOM_FLOOR_Z, 0.0f}, ROOM_RADIUS,
                           {NPC_THADDIUS, NPC_THADDIUS_40, NPC_STALAGG, NPC_STALAGG_40, NPC_FEUGEN, NPC_FEUGEN_40});
RaidTickViews<FightView> tickViews;

Creature* Standing(Player* bot, std::vector<uint32> const& entries)
{
    std::vector<Creature*> const found = creatures.All(bot, entries);
    return found.empty() || EncounterHelpers::IsDownOrFeigning(found.front()) ? nullptr : found.front();
}

bool Fights(Creature* creature) { return creature && creature->IsInCombat(); }

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_THADDIUS, NPC_THADDIUS_40});
    if (bosses.empty())
        return view;

    view.boss = bosses.front();
    view.stalagg = Standing(bot, {NPC_STALAGG, NPC_STALAGG_40});
    view.feugen = Standing(bot, {NPC_FEUGEN, NPC_FEUGEN_40});
    if (!Fights(view.boss) && !Fights(view.stalagg) && !Fights(view.feugen))
        return view;

    bool const asleep = view.boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
    view.phase = view.stalagg || view.feugen ? Phase::Adds : asleep ? Phase::Crossing : Phase::Thaddius;

    Spell* cast = view.boss->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (cast && cast->GetSpellInfo()->Id == SPELL_POLARITY_SHIFT)
        view.shiftInMs = static_cast<uint32>(std::max(0, cast->GetCastTimeRemaining()));
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).phase != Phase::None; }

bool InPhase(Player* bot, Phase phase) { return ViewOf(bot).phase == phase; }

bool InRoom(Player* player)
{
    return player && player->GetMapId() == MAP_NAXXRAMAS && player->GetPositionZ() > ROOM_FLOOR_Z &&
           Distance(At(player), ROOM_CENTER) <= ROOM_RADIUS;
}

Creature* AddOf(Player* bot, Side side)
{
    FightView const& view = ViewOf(bot);
    return side == Side::Stalagg ? view.stalagg : side == Side::Feugen ? view.feugen : nullptr;
}

Player* BossTank(Player* bot) { return TankAt(TanksOf(bot, ViewOf(bot).boss), 0); }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_THADDIUS || entry == NPC_THADDIUS_40 || entry == NPC_STALAGG || entry == NPC_STALAGG_40 ||
           entry == NPC_FEUGEN || entry == NPC_FEUGEN_40;
}
}
