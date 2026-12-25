/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "XT002Tanks.h"

#include "EncounterHelpers.h"
#include "Group.h"

namespace UldXT002
{
namespace
{
char const* DescribeDuty(XT002TankRoles const& roles, Player* bot)
{
    if (roles.holder == bot)
        return roles.pummeller == bot ? "holds XT, pummellers" : "holds XT";

    return roles.pummeller == bot ? "pummellers" : "none";
}

Player* HolderAmong(std::vector<Player*> const& tanks, Unit* xt002)
{
    if (!xt002)
        return tanks.front();

    Unit* victim = xt002->GetVictim();
    if (!victim && xt002->CanHaveThreatList())
        victim = xt002->GetThreatMgr().GetLastVictim();

    auto const held = std::find(tanks.begin(), tanks.end(), victim);
    if (held != tanks.end())
        return *held;

    return *std::ranges::max_element(tanks, {},
                                     [xt002](Player* tank) { return xt002->GetThreatMgr().GetThreat(tank); });
}
}

XT002TankRoles TankRolesFor(Player* bot, Unit* xt002)
{
    std::vector<Player*> tanks = LivingRaiders(bot);
    std::erase_if(tanks, [](Player* member) { return !PlayerbotAI::IsTank(member); });
    if (tanks.empty())
        return {};

    Group* group = bot->GetGroup();
    ObjectGuid const flagged = PlayerbotAI::GetMainTankGuid(group);
    std::ranges::stable_sort(
        tanks, {}, [&](Player* tank)
        { return tank->GetGUID() == flagged ? 0 : group->IsAssistant(tank->GetGUID()) ? 1 : 2; });

    XT002TankRoles roles;
    roles.holder = HolderAmong(tanks, xt002);
    auto const other = std::ranges::find_if(tanks, [&](Player* tank) { return tank != roles.holder; });
    roles.pummeller = other != tanks.end() ? *other : roles.holder;
    if (ViewOf(bot).tank)
        NoteDerived(bot, "xt002.tank", DescribeDuty(roles, bot));

    return roles;
}

XT002TankRoles const& TankRolesOf(Player* bot)
{
    XT002View& view = ViewOf(bot);
    return Once(view.roles, [&] { return TankRolesFor(bot, view.xt002); });
}

Unit* PummellerToTaunt(Player* bot)
{
    XT002View const& view = ViewOf(bot);
    if (!view.tank || !view.xt002 || TankRolesOf(bot).pummeller != bot)
        return nullptr;

    Unit* pummeller = NearestAdd(bot, PB_NPC_XT002_PUMMELLER, ULDUAR_XT002_TAUNT_RANGE);
    return pummeller && pummeller->GetTarget() != bot->GetGUID() ? pummeller : nullptr;
}

bool TauntPummeller(Player* bot) { return EncounterHelpers::CastClassTaunt(AiOf(bot), PummellerToTaunt(bot)); }
}
