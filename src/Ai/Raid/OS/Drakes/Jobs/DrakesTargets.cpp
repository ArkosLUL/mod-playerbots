/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DrakesTargets.h"

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"

namespace OsDrakes
{
namespace
{
constexpr float WHELP_REACH = 40.0f;

bool IsDrakeFightUnit(Unit* unit)
{
    if (!unit)
        return false;

    uint32 const entry = unit->GetEntry();
    return entry == NpcId::Tenebron || entry == NpcId::Shadron || entry == NpcId::Vesperon ||
           entry == NpcId::TwilightWhelp || entry == NpcId::DiscipleOfShadron || entry == NpcId::DiscipleOfVesperon;
}

Unit* Noted(Player* bot, SoloDrake drake, Unit* pick, char const* why)
{
    if (pick && RaidObs::Active())
        NoteDrakeTarget(bot, drake, std::string(why) + " " + RaidObs::DescribeAssignment(pick->GetGUID()));

    return pick;
}
}

Unit* GetDrakeTarget(PlayerbotAI* botAI, SoloDrake drake)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !IsRaidDpsBot(bot) || !SoloDrakeFightLive(bot, drake))
        return nullptr;

    if (Unit* skull = GetRaidHumanSkull(botAI, &IsDrakeFightUnit))
        return Noted(bot, drake, skull, "skull");

    if (HasTwilightShift(bot))
    {
        uint32 const disciple = DiscipleEntry(drake);
        return disciple ? Noted(bot, drake, FindNearDrakeUnit(bot, {disciple}, DRAKE_FIGHT_RADIUS), "disciple")
                        : nullptr;
    }

    if (drake == SoloDrake::Tenebron)
        if (Unit* whelp = FindNearDrakeUnit(bot, {NpcId::TwilightWhelp}, WHELP_REACH))
            return Noted(bot, drake, whelp, "whelp");

    return Noted(bot, drake, GetSoloDrake(bot, drake), "drake");
}
}
