/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "BloodPrincesVortex.h"

#include <cmath>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"

using namespace EncounterHelpers;

namespace IccBloodPrinces
{
namespace
{
constexpr float DODGE_SWEEP = 20.0f;
constexpr float MELEE_KEEP = 4.0f;
}

bool InVortexWithoutNode(BpcState const& st, Player* bot)
{
    auto const stand = st.stands.find(bot->GetGUID());
    if (stand != st.stands.end() && stand->second.kind == StandKind::Node)
        return false;

    return InVortex(st, bot->GetPosition(), VORTEX_TRIGGER);
}

bool IsBpcInVortex(PlayerbotAI* botAI)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    bool const inside = InVortexWithoutNode(*st, bot);
    if (!inside)
        NoteDerived(bot, "bpc.dodge", "none");

    return inside;
}

bool FindBpcDodgeSpot(PlayerbotAI* botAI, Position& spot)
{
    BpcState const* st = LiveState(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return false;

    std::vector<HazardCircle> hazards;
    for (Position const& vortex : st->vortices)
        hazards.emplace_back(vortex, VORTEX_CLEAR);

    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    bool const melee = target && !PlayerbotAI::IsRanged(bot);
    Position found;
    if (melee)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, 2.0f, static_cast<float>(M_PI) / 8.0f,
                                                  nullptr,
                                                  [target](float x, float y)
                                                  {
                                                      return target->GetExactDist2d(x, y) <=
                                                             target->GetCombatReach() + MELEE_KEEP;
                                                  });

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
        found = FindNearestPositionClearOfHazards(bot, hazards, DODGE_SWEEP, nullptr);

    if (found.GetPositionX() == 0.0f && found.GetPositionY() == 0.0f)
    {
        NoteDerived(bot, "bpc.dodge", "blocked");
        return false;
    }

    NoteDerived(bot, "bpc.dodge", melee ? "melee" : "clear");
    spot = found;
    return true;
}
}
