/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutCommon.h"

#include <algorithm>

#include "Creature.h"
#include "Festergut.h"
#include "Group.h"
#include "GroupReference.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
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

bool IsCloseRole(Player* player)
{
    return IsTankPlayer(player) || (!PlayerbotAI::IsHeal(player) && !PlayerbotAI::IsRanged(player));
}

uint32 Stacks(Unit* unit, uint32 spellId)
{
    Aura const* aura = unit->GetAura(spellId);
    return aura ? aura->GetStackAmount() : 0;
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

bool InFgReach(Creature* boss, Player* bot, Position const& spot)
{
    return boss->GetExactDist2d(spot) < boss->GetMeleeRange(bot) + LEEWAY_BONUS_RANGE + FG_OPENING_MARGIN;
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

bool InFgRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_FG_BOSS_SPOT) <= ROOM_RADIUS;
}

Creature* GetFgIdleBoss(PlayerbotAI* botAI)
{
    Player* bot = botAI && InFgRoom(botAI) ? botAI->GetBot() : nullptr;
    InstanceScript* instance = bot && bot->IsAlive() ? bot->GetInstanceScript() : nullptr;
    Creature* boss = instance ? ObjectAccessor::GetCreature(*bot, instance->GetGuidData(ICC_BOSS_FESTERGUT)) : nullptr;
    return boss && boss->IsAlive() && !boss->IsInCombat() && !boss->IsInEvadeMode() ? boss : nullptr;
}

bool FgLeaderInRoom(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Player* leader = botAI->GetGroupLeader();
    return IccSameInstance(bot, leader) && leader->GetExactDist2d(ICC_FG_BOSS_SPOT) <= ROOM_RADIUS;
}

bool FgGateLive(PlayerbotAI* botAI, uint32 encounterId)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return BossStateGateLive(botAI, encounterId) || (bot && BossInCombat(bot));
}

std::vector<uint32> const& GetFgOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_FG_FESTERGUT};
    return bosses;
}
}
