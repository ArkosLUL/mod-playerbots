/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazorscaleTargets.h"

#include <algorithm>
#include <utility>

#include "EncounterHelpers.h"
#include "Group.h"
#include "Playerbots.h"
#include "RtiTargetValue.h"

using namespace EncounterHelpers;

namespace UldRazorscale
{
namespace
{
constexpr uint32 ADD_KILL_ORDER[] = {UNIT_DARK_RUNE_SENTINEL, UNIT_DARK_RUNE_WATCHER, UNIT_DARK_RUNE_GUARDIAN};

auto AddRank(Unit* add) { return std::ranges::find(ADD_KILL_ORDER, add->GetEntry()) - ADD_KILL_ORDER; }

Unit* PickAdd(Player* bot)
{
    PlayerbotAI* botAI = AiOf(bot);
    AiObjectContext* context = botAI->GetAiObjectContext();
    std::vector<Unit*> adds;
    for (ObjectGuid const& guid : AI_VALUE(GuidVector, "possible targets no los"))
        adds.push_back(botAI->GetUnit(guid));

    return Lowest(
        adds, [](Unit* add) { return add && add->IsAlive() && AddRank(add) < std::ssize(ADD_KILL_ORDER); },
        [](Unit* add)
        {
            bool const isSentinel = add->GetEntry() == UNIT_DARK_RUNE_SENTINEL;
            return std::make_pair(AddRank(add), isSentinel ? add->GetHealth() : 0);
        });
}

Unit* AddToKill(Player* bot)
{
    return Once(ViewOf(bot).add, [bot] { return PickAdd(bot); });
}
}

Unit* TargetToMark(Player* bot)
{
    Unit* boss = IsMechanicTrackerBot(bot, ULDUAR_MAP_ID) ? ViewOf(bot).boss : nullptr;
    if (!boss)
        return nullptr;

    Unit* target = IsAirborne(boss) ? AddToKill(bot) : boss;
    Group* group = bot->GetGroup();
    bool const marked = target && group && group->GetTargetIcon(RtiTargetValue::skullIndex) == target->GetGUID();
    return marked ? nullptr : target;
}

bool MarkKillTarget(Player* bot)
{
    Unit* target = TargetToMark(bot);
    if (!target)
        return false;

    SetSkull(bot, target);
    return true;
}

bool HasPetToSend(Player* bot) { return ViewOf(bot).boss && bot->GetGuardianPet(); }

bool SendPet(Player* bot)
{
    Unit* boss = ViewOf(bot).boss;
    if (!boss)
        return false;

    if (Unit* target = IsAirborne(boss) ? AddToKill(bot) : boss)
        CommandPetAttack(AiOf(bot), target);
    else
        StopPet(AiOf(bot));

    return false;
}
}
