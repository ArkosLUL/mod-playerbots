/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazorscaleCommon.h"

#include "Playerbots.h"
#include "Timer.h"

namespace UldRazorscale
{
namespace
{
std::vector<Unit*> ReadHostiles(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    AiObjectContext* context = botAI->GetAiObjectContext();
    std::vector<Unit*> hostiles;
    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "nearest hostile npcs"))
        if (guid.GetEntry() == UNIT_DEVOURING_FLAME || guid.GetEntry() == UNIT_DARK_RUNE_SENTINEL)
            if (Unit* unit = botAI->GetUnit(guid); unit && unit->IsAlive())
                hostiles.push_back(unit);

    return hostiles;
}
}

bool RazorscaleBossHelper::IsGroundPhaseFor(Unit* boss)
{
    return boss && boss->IsAlive() && !IsAirborne(boss) &&
           boss->GetHealthPct() < RAZORSCALE_PERMANENT_GROUND_HEALTH_PCT && !boss->HasAura(SPELL_STUN_AURA);
}

bool RazorscaleBossHelper::IsFlyingPhaseFor(Unit* boss) { return boss && !IsGroundPhaseFor(boss); }

RazorscaleView& RazorscaleScan::View()
{
    uint32 const now = getMSTime();
    if (!_atMs || _atMs != now)
    {
        AiObjectContext* context = _botAI->GetAiObjectContext();
        Unit* boss = AI_VALUE2(Unit*, "find target", "razorscale");
        _view = RazorscaleView();
        _view.boss = boss && boss->IsAlive() ? boss : nullptr;
        _atMs = now;
    }

    return _view;
}

RazorscaleView& ViewOf(Player* bot)
{
    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    return AI_VALUE(RazorscaleScan*, "razorscale scan")->View();
}

bool IsAirborne(Unit* boss) { return boss->GetPositionZ() >= RazorscaleBossHelper::RAZORSCALE_FLYING_Z_THRESHOLD; }

std::vector<Unit*> Hostiles(Player* bot, uint32 entry)
{
    std::vector<Unit*> found = Once(ViewOf(bot).hostiles, [bot] { return ReadHostiles(bot); });
    std::erase_if(found, [entry](Unit* unit) { return unit->GetEntry() != entry; });
    return found;
}

std::vector<float> Fan(float middle, float step, int stepsPerSide)
{
    std::vector<float> bearings{middle};
    // Whole steps on purpose: summing the step as a float overshoots and drops the two widest bearings.
    for (int i = 1; i <= stepsPerSide; ++i)
        for (float sign : {1.0f, -1.0f})
            bearings.push_back(middle + sign * static_cast<float>(i) * step);

    return bearings;
}
}
