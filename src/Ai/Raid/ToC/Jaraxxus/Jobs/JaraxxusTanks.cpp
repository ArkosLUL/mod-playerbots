/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JaraxxusTanks.h"

#include <algorithm>

#include "EncounterHelpers.h"
#include "JaraxxusWalks.h"

namespace ToCJaraxxus
{
namespace
{
Unit* LooseInfernal(Player* bot)
{
    std::vector<Creature*> const& infernals = UnitsOf(bot, INFERNAL);
    auto const urgency = [bot](Creature* infernal)
    { return infernal->GetVictim() == bot ? 1 : HeldBy(infernal) ? 0 : 2; };
    auto const pick = std::ranges::min_element(infernals, {}, urgency);
    return pick != infernals.end() ? *pick : nullptr;
}

Unit* AddFor(Player* bot, int32 index)
{
    std::vector<Creature*> const& mistresses = UnitsOf(bot, MISTRESS);
    if (index == 0)
    {
        if (!mistresses.empty())
            return mistresses.front();

        bool const covered = std::ranges::any_of(
            ToCFighters(bot), [](Player* member) { return PlayerbotAI::IsAssistTankOfIndex(member, 1, true); });
        return covered ? nullptr : LooseInfernal(bot);
    }

    Unit* infernal = LooseInfernal(bot);
    return infernal || mistresses.size() < 2 ? infernal : mistresses[1];
}
}

AssistDuty const& AssistDutyOf(Player* bot)
{
    return Once(ViewOf(bot).assist,
                [bot]
                {
                    for (int32 index : {0, 1})
                        if (PlayerbotAI::IsAssistTankOfIndex(bot, index, true))
                            return AssistDuty{index, AddFor(bot, index)};

                    return AssistDuty{};
                });
}

bool HoldsJaraxxus(Player* bot)
{
    return PlayerbotAI::IsMainTank(bot) && JaraxxusOf(bot) && JaraxxusOf(bot)->IsInCombat();
}

bool HoldJaraxxus(ToCTankAction& tank, Player* bot)
{
    Unit* boss = JaraxxusOf(bot);
    if (!boss)
        return false;

    if (CurrentTargetOf(bot) != boss)
        return tank.Attack(boss);

    float const toCenter = bot->GetExactDist2d(ARENA_CENTER);
    if (boss->GetVictim() != bot || toCenter <= TOC_DRAG_DONE)
        return false;

    Point const step = Ahead(At(bot), Bearing(At(bot), {ARENA_CENTER.GetPositionX(), ARENA_CENTER.GetPositionY()}),
                             std::min(TOC_DRAG_STEP, toCenter));
    if (!WalkCrossesFlame(bot, Position(step.x, step.y)))
        return tank.DragBossToAnchor(boss, ARENA_CENTER);

    std::optional<Position> const detour = StepRoundFlames(bot, TOC_DRAG_STEP);
    return detour && tank.MoveTo(bot->GetMapId(), detour->GetPositionX(), detour->GetPositionY(),
                                 detour->GetPositionZ(), false, false, false, false, MovementPriority::MOVEMENT_COMBAT,
                                 true, true);
}

bool HoldAdd(ToCTankAction& tank, Player* bot)
{
    Unit* add = AssistDutyOf(bot).add;
    if (!add)
        return false;

    bool const attacked = CurrentTargetOf(bot) != add && tank.Attack(add);
    bool const loose = HeldBy(add) && HeldBy(add) != bot;
    return (loose && EncounterHelpers::CastClassTaunt(AiOf(bot), add)) || attacked;
}
}
