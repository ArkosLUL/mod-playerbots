/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MarrowgarCommon.h"

#include <algorithm>

#include "Creature.h"
#include "ICCEncounterGate.h"
#include "Marrowgar.h"
#include "InstanceScript.h"
#include "Map.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidObs.h"

namespace IccMarrowgar
{
Player* GetMainTank(Player* bot)
{
    Player* mainTank = nullptr;
    ForEachMember(bot,
                  [&mainTank](Player* member)
                  {
                      if (!mainTank && member->IsAlive() && PlayerbotAI::IsMainTank(member))
                          mainTank = member;
                  });
    return mainTank;
}

Position Offset(Position const& origin, float angle, float distance)
{
    return Position(origin.GetPositionX() + distance * std::cos(angle),
                    origin.GetPositionY() + distance * std::sin(angle), origin.GetPositionZ());
}

Position BaitSlot(Position const& him, size_t index)
{
    float const bearing = LM_BAIT_BEARINGS_DEG[index % LM_BAIT_BEARINGS_DEG.size()] * DEG;
    float const dx = him.GetPositionX() - ICC_LM_BOSS_SPOT.GetPositionX();
    float const dy = him.GetPositionY() - ICC_LM_BOSS_SPOT.GetPositionY();
    float const along = dx * std::cos(bearing) + dy * std::sin(bearing);
    float const across = dy * std::cos(bearing) - dx * std::sin(bearing);
    float const reach = std::sqrt(std::max(LM_BAIT_RADIUS * LM_BAIT_RADIUS - across * across, 0.0f));
    return Offset(ICC_LM_BOSS_SPOT, bearing, std::clamp(along + reach, LM_BAIT_RADIUS, LM_BAIT_FARTHEST));
}

int32 IndexOf(std::vector<ObjectGuid> const& guids, ObjectGuid guid)
{
    auto const itr = std::find(guids.begin(), guids.end(), guid);
    return itr == guids.end() ? -1 : static_cast<int32>(itr - guids.begin());
}

bool ClearOf(Position const& spot, std::vector<Position> const& circles, float radius)
{
    return std::none_of(circles.begin(), circles.end(),
                        [&spot, radius](Position const& circle) { return circle.GetExactDist2d(spot) < radius; });
}

IccLmPhase ReadPhase(Creature* boss)
{
    if (boss->HasAura(SPELL_LM_BONE_STORM))
        return IccLmPhase::Storm;

    return boss->FindCurrentSpellBySpellId(SPELL_LM_BONE_STORM) ? IccLmPhase::StormCast : IccLmPhase::Normal;
}

bool IsLmLive(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || bot->GetMapId() != ICC_MAP_ID)
        return false;

    InstanceScript* instance = bot->GetInstanceScript();
    return instance && instance->GetBossState(ICC_BOSS_LORD_MARROWGAR) == IN_PROGRESS;
}

IccLmPhase GetLmPhase(Player* bot, Creature* boss)
{
    IccLmPhase const phase = ReadPhase(boss);
    if (RaidObs::Active())
        RaidObs::NoteDerived(bot, "lm.phase",
                             phase == IccLmPhase::Storm       ? "bonestorm"
                             : phase == IccLmPhase::StormCast ? "stormcast"
                                                              : "normal");
    return phase;
}

std::vector<uint32> const& GetLmOpenerBosses(PlayerbotAI* /*botAI*/)
{
    static std::vector<uint32> const bosses = {NPC_LORD_MARROWGAR};
    return bosses;
}
}
