/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FrostGiantCommon.h"

#include "Group.h"
#include "GroupReference.h"
#include "ICCData.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidEncounter.h"

namespace IccFrostGiant
{
bool Carries(Unit* unit) { return unit->HasAura(SPELL_DEATH_PLAGUE); }

bool Cured(Unit* unit) { return unit->HasAura(SPELL_RFG_RECENTLY_INFECTED); }

std::vector<Player*> MembersOnMap(Player* bot)
{
    std::vector<Player*> members;
    Group* group = bot->GetGroup();
    if (!group)
    {
        members.push_back(bot);
        return members;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && member->IsInMap(bot))
            members.push_back(member);
    }

    return members;
}

Creature* RfgGiant(PlayerbotAI* botAI)
{
    return UnitGateLiveUnit<NPC_ROTTING_FROST_GIANT_10, NPC_ROTTING_FROST_GIANT_25>(botAI);
}
}
