/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaPoison.h"

#include "Creature.h"
#include "MaexxnaCocoons.h"
#include "MaexxnaSpray.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"

namespace NaxxMaexxna
{
namespace
{
constexpr uint32 SPELL_NECROTIC_POISON_10 = 54121;
constexpr uint32 SPELL_NECROTIC_POISON_25 = 28776;
constexpr uint32 SPELL_CLEANSING_TOTEM = 8170;

constexpr uint32 ABOLISH_LEAD_MS = 5000;
constexpr float TOTEM_DROP_YARDS = 27.0f;
constexpr float TANK_SETTLED_YARDS = 5.0f;

Player* TotemPatient(Player* bot)
{
    if (!IsTotemShaman(bot) || IsCrew(bot))
        return nullptr;

    Player* tank = HoldingTank(bot);
    bool const settled = Distance(At(tank), BOSS_TANK_PLACE) <= TANK_SETTLED_YARDS;
    return settled && CleansingTotemDue(bot, tank) ? tank : nullptr;
}
}

Player* PoisonedPatient(Player* bot)
{
    return Fighting(bot) ? PoisonedFor(bot, {SPELL_NECROTIC_POISON_10, SPELL_NECROTIC_POISON_25}, false) : nullptr;
}

Unit* AbolishPatient(Player* bot)
{
    Player* tank = bot->getClass() == CLASS_DRUID && SprayWithin(bot, ABOLISH_LEAD_MS) ? HoldingTank(bot) : nullptr;
    if (!tank || tank->HasAura(SPELL_ABOLISH_POISON))
        return nullptr;

    Player* druid = Lowest(LivingRaiders(bot),
                           [tank](Player* member)
                           {
                               return member->getClass() == CLASS_DRUID && IsDutyBot(member) &&
                                      !PlayerbotAI::IsTank(member) &&
                                      AiOf(member)->CanCastSpell(SPELL_ABOLISH_POISON, tank);
                           },
                           [](Player* member) { return member->GetGUID(); });
    return druid == bot ? tank : nullptr;
}

bool IsTotemShaman(Player* bot)
{
    Player* tank = bot->getClass() == CLASS_SHAMAN ? HoldingTank(bot) : nullptr;
    return tank && bot == Lowest(LivingRaiders(bot),
                                 [tank](Player* member)
                                 {
                                     return member->getClass() == CLASS_SHAMAN && IsDutyBot(member) &&
                                            member->HasSpell(SPELL_CLEANSING_TOTEM) && member->IsInPartyWith(tank);
                                 },
                                 [](Player* member) { return member->GetGUID(); });
}

std::optional<Stand> TotemStand(Player* bot)
{
    Player* tank = TotemPatient(bot);
    return tank && bot->GetExactDist(tank) > TOTEM_DROP_YARDS
               ? std::optional<Stand>({MELEE_PLACE, STAND_TOLERANCE, false, MELEE_FLOOR_Z})
               : std::nullopt;
}

bool TotemDue(Player* bot) { return TotemPatient(bot) && !TotemStand(bot); }
}
