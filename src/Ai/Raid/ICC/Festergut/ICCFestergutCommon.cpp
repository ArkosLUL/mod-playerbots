/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCFestergutCommon.h"

#include <algorithm>

#include "Creature.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCEncounterGate.h"
#include "ICCHelpers_Shared.h"
#include "InstanceScript.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellMgr.h"

namespace IccFestergut
{
namespace
{
constexpr float ROOM_RADIUS = 60.0f;
}

bool IsTankPlayer(Player* player) { return PlayerbotAI::IsTank(player) || PlayerbotAI::IsTank(player, true); }

bool IsDutyBot(Player* player) { return GET_PLAYERBOT_AI(player) && !IsSelfBot(player); }

bool IsCloseRole(Player* player)
{
    return IsTankPlayer(player) || (!PlayerbotAI::IsHeal(player) && !PlayerbotAI::IsRanged(player));
}

void Note(Player* bot, char const* key, char const* value)
{
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, key, value);
}

uint32 Stacks(Unit* unit, uint32 spellId)
{
    Aura const* aura = unit->GetAura(spellId);
    return aura ? aura->GetStackAmount() : 0;
}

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
        if (member && member->IsAlive() && IccSameInstance(bot, member))
            members.push_back(member);
    }

    return members;
}

Creature* BossInCombat(Player* bot)
{
    InstanceScript* instance = bot->GetMapId() == ICC_MAP_ID ? bot->GetInstanceScript() : nullptr;
    Creature* boss = instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_FESTERGUT)) : nullptr;
    return boss && boss->IsAlive() && boss->IsInCombat() ? boss : nullptr;
}

bool ClearOf(Position const& spot, std::vector<Position> const& impacts, float radius)
{
    return std::none_of(impacts.begin(), impacts.end(),
                        [&spot, radius](Position const& impact) { return impact.GetExactDist2d(spot) < radius; });
}

uint32 BloatId(Creature* boss) { return sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_GASTRIC_BLOAT, boss); }

uint32 BlightStacks(Creature* boss)
{
    return Stacks(boss, sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_INHALED_BLIGHT, boss));
}

Creature* GetFgBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    Creature* boss = bot && bot->IsAlive() ? BossInCombat(bot) : nullptr;
    return boss && bot->GetExactDist2d(ICC_FG_BOSS_SPOT) <= ROOM_RADIUS ? boss : nullptr;
}

bool IsFgFight(PlayerbotAI* botAI) { return GetFgBoss(botAI) != nullptr; }
}
