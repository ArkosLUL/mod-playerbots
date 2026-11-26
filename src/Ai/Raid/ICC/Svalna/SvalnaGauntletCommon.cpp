/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SvalnaGauntletCommon.h"

#include "Creature.h"
#include "Map.h"
#include "Player.h"

namespace IccSvalna
{
namespace
{
bool InGroup(Player* bot, Unit* victim)
{
    Player* player = victim ? victim->GetCharmerOrOwnerPlayerOrPlayerItself() : nullptr;
    return player && bot->IsInSameRaidWith(player);
}

bool Engaged(Player* bot, Creature* add)
{
    return add && add->IsAlive() && add->IsInCombat() &&
           (InGroup(bot, add->GetVictim()) || bot->IsInCombatWith(add)) && bot->IsValidAttackTarget(add);
}
}

std::vector<Creature*> EngagedAdds(GauntletState const& st, Player* bot)
{
    std::vector<Creature*> adds;
    for (ObjectGuid const& guid : st.adds)
        if (Creature* add = bot->GetMap()->GetCreature(guid))
            if (Engaged(bot, add))
                adds.push_back(add);

    return adds;
}
}
