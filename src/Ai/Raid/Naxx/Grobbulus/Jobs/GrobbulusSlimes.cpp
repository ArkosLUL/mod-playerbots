/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GrobbulusSlimes.h"
#include "Creature.h"
#include "GrobbulusState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidTankDefensive.h"
#include <algorithm>

namespace NaxxGrobbulus
{
namespace
{
constexpr std::size_t SLIMES_FOR_ALL = 3;

constexpr uint32 SPRAY_FIRST_MS = 10000;
constexpr uint32 SPRAY_EVERY_MS = 20000;
constexpr uint32 SPRAY_SOON_MS = 2000;
constexpr float SPRAY_BUTTON_PCT = 50.0f;

bool IsSlimeTank(Player* bot) { return PlayerbotAI::IsTank(bot) && MainTank(bot) != bot; }

bool KillsSlimes(Player* bot)
{
    if (!StandsOff(bot))
        return false;
    if (ViewOf(bot).slimes.size() >= SLIMES_FOR_ALL)
        return true;

    std::vector<Player*> const raid = LivingRaiders(bot);
    std::size_t const ahead =
        std::count_if(raid.begin(), raid.end(), [bot](Player* member)
                      { return StandsOff(member) && IsRaidDpsBot(member) && member->GetGUID() < bot->GetGUID(); });
    return ahead % 2 == 0;
}

Unit* SlimeFor(Player* bot)
{
    std::vector<Creature*> const& slimes = ViewOf(bot).slimes;
    if (slimes.empty())
        return nullptr;
    if (!IsSlimeTank(bot))
        return KillsSlimes(bot) ? NearestOrCurrent(bot, slimes, [bot](Creature* slime) { return InSpellRange(bot, slime); })
                                : nullptr;

    Creature* loose = NearestOrCurrent(bot, slimes,
                                       [](Creature* slime)
                                       {
                                           Player* holder = HeldBy(slime);
                                           return !holder || !PlayerbotAI::IsTank(holder);
                                       });
    return loose ? loose : NearestOrCurrent(bot, slimes, [](Creature*) { return true; });
}

uint32 MsToSpray(Player* bot)
{
    uint32 const fightMs = FightMs(bot);
    return fightMs < SPRAY_FIRST_MS ? SPRAY_FIRST_MS - fightMs
                                    : SPRAY_EVERY_MS - (fightMs - SPRAY_FIRST_MS) % SPRAY_EVERY_MS;
}
}

Unit* GrobbulusTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick,
                        [bot]
                        {
                            Unit* skull = PlayerbotAI::IsTank(bot) ? nullptr : GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
                            Unit* slime = skull ? skull : SlimeFor(bot);
                            return slime ? slime : ViewOf(bot).boss;
                        });
    NoteDerivedUnit(bot, "grobbulus.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool HoldsSlime(Player* bot)
{
    std::vector<Creature*> const& slimes = ViewOf(bot).slimes;
    return IsSlimeTank(bot) &&
           std::any_of(slimes.begin(), slimes.end(), [bot](Creature* slime) { return slime->GetVictim() == bot; });
}

bool LeavesTaunts(Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    Player* holder = boss ? HeldBy(boss) : nullptr;
    return holder && PlayerbotAI::IsTank(holder) && MainTank(bot) != bot && CurrentTargetOf(bot) == boss;
}

uint32 SprayButton(Player* bot, char const* note)
{
    bool const due = Fighting(bot) && HeldBy(ViewOf(bot).boss) == bot && bot->GetHealthPct() < SPRAY_BUTTON_PCT &&
                     MsToSpray(bot) <= SPRAY_SOON_MS;
    return due ? NextMagicDefensive(AiOf(bot), bot, note, MsToSpray(bot)) : 0;
}
}
