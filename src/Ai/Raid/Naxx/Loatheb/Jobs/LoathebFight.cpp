/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LoathebFight.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellAuras.h"
#include <algorithm>

namespace NaxxLoatheb
{
namespace
{
constexpr uint32 NPC_LOATHEB = 16011;
constexpr uint32 NPC_LOATHEB_40 = 351020;
constexpr uint32 NPC_SPORE = 16286;
constexpr uint32 NPC_SPORE_40 = 351066;

RaidCreatureList creatures({2909.0f, -3997.0f, 274.0f, 0.0f}, 70.0f,
                           {NPC_LOATHEB, NPC_LOATHEB_40, NPC_SPORE, NPC_SPORE_40});
RaidTickViews<FightView> tickViews;

FightView Look(Player* bot)
{
    FightView view;
    std::vector<Creature*> const bosses = creatures.All(bot, {NPC_LOATHEB, NPC_LOATHEB_40});
    if (bosses.empty() || !bosses.front()->IsInCombat())
        return view;

    view.boss = bosses.front();
    view.spores = creatures.All(bot, {NPC_SPORE, NPC_SPORE_40});
    view.tanks = TanksOf(bot, view.boss);
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit->GetEntry();
    return entry == NPC_LOATHEB || entry == NPC_LOATHEB_40 || entry == NPC_SPORE || entry == NPC_SPORE_40;
}

Player* HolderTank(Player* bot)
{
    Player* holder = Fighting(bot) ? HeldBy(ViewOf(bot).boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder) ? holder : nullptr;
}

Player* BossTank(Player* bot)
{
    Player* holder = HolderTank(bot);
    return holder ? holder : TankAt(ViewOf(bot).tanks, 0);
}

Player* FreeTank(Player* bot)
{
    Player* const his = BossTank(bot);
    std::vector<Player*> const& tanks = ViewOf(bot).tanks;
    auto const free =
        std::find_if(tanks.begin(), tanks.end(), [his](Player* tank) { return tank != his && IsDutyBot(tank); });
    return free == tanks.end() ? nullptr : *free;
}

std::optional<uint32> AuraSince(Unit* unit, std::vector<uint32> const& spells, uint32 now)
{
    for (uint32 const spellId : spells)
        if (Aura const* aura = unit->GetAura(spellId))
            return now - static_cast<uint32>(std::max(0, aura->GetMaxDuration() - aura->GetDuration()));

    return std::nullopt;
}
}
