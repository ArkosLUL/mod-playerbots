/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCMarrowgarCommon.h"

#include <algorithm>

#include "Creature.h"
#include "ICCEncounterGate.h"
#include "ICCMarrowgar.h"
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

Position BaitSlot(Position const& from, size_t index)
{
    int32 const rank = static_cast<int32>(index);
    int32 const steps = (rank % 2 ? 1 : -1) * ((rank + 1) / 2);
    float const bearing = ICC_LM_TANK_SPOT.GetAngle(&ICC_LM_BOSS_SPOT) + steps * LM_BAIT_SPACING_DEG * DEG;
    return Offset(from, bearing, LM_BAIT_RADIUS);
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
