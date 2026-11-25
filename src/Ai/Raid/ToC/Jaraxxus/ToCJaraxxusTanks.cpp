/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ToCJaraxxusTanks.h"

#include <algorithm>

#include "Creature.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "ToCJaraxxusState.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCJaraxxus
{
namespace
{
Creature* SecondAlive(Player* bot, std::vector<ObjectGuid> const& guids)
{
    bool skipped = false;
    for (ObjectGuid guid : guids)
    {
        Creature* creature = ResolveAlive(bot, guid);
        if (!creature)
            continue;

        if (skipped)
            return creature;

        skipped = true;
    }

    return nullptr;
}

Unit* PickInfernal(Player* bot, JaraxxusScan const& scan)
{
    Unit* lowest = nullptr;
    Unit* onBot = nullptr;
    for (ObjectGuid guid : scan.infernals)
    {
        Creature* infernal = ResolveAlive(bot, guid);
        if (!infernal)
            continue;

        if (!lowest)
            lowest = infernal;

        Unit* victim = infernal->GetVictim();
        if (victim && victim != bot && victim->ToPlayer())
            return infernal;

        if (!onBot && victim == bot)
            onBot = infernal;
    }

    return onBot ? onBot : lowest;
}

bool AnyLivingAssistTankOne(Player* bot)
{
    thread_local GroupMemo<bool> assistTankOne;
    return assistTankOne.Get(bot, [bot](bool& any)
    {
        std::vector<Player*> const members = AliveMembersOnMap(bot);
        any = std::any_of(members.begin(), members.end(),
                          [](Player* member) { return PlayerbotAI::IsAssistTankOfIndex(member, 1, true); });
    });
}
}

Unit* GetJaraxxusAssistTankAdd(PlayerbotAI* botAI, uint8 index)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    JaraxxusScan const* scan = ScanFor(bot);
    if (!scan)
        return nullptr;

    Unit* add = nullptr;
    if (index == 0)
    {
        add = FirstAlive(bot, scan->mistresses);
        if (!add && !AnyLivingAssistTankOne(bot))
            add = PickInfernal(bot, *scan);
    }
    else if (index == 1)
    {
        add = PickInfernal(bot, *scan);
        if (!add)
            add = SecondAlive(bot, scan->mistresses);
    }

    return add;
}

void TraceAddTanks(PlayerbotAI* botAI, JaraxxusState& state)
{
    Player* bot = botAI->GetBot();
    for (uint8 index = 0; index < 2; ++index)
    {
        if (!PlayerbotAI::IsAssistTankOfIndex(bot, index, true))
            continue;

        if (RaidObs::Active())
        {
            std::vector<Player*> const members = AliveMembersOnMap(bot);
            std::vector<ObjectGuid> gone;
            for (auto const& entry : state.addTank)
            {
                ObjectGuid const tank = entry.first;
                if (std::none_of(members.begin(), members.end(),
                                 [tank](Player* member) { return member->GetGUID() == tank; }))
                    gone.push_back(tank);
            }

            for (ObjectGuid tank : gone)
                state.addTank.erase(tank);
        }

        if (Unit* add = GetJaraxxusAssistTankAdd(botAI, index))
            state.addTank.Set(bot->GetGUID(), add->GetGUID());
        else
            state.addTank.erase(bot->GetGUID());
    }
}

bool JaraxxusMainTankHolds(PlayerbotAI* botAI)
{
    if (!botAI || !PlayerbotAI::IsMainTank(botAI->GetBot()))
        return false;

    Unit* jaraxxus = GetJaraxxus(botAI);
    return jaraxxus && jaraxxus->IsInCombat();
}

bool JaraxxusAssistTankHolds(PlayerbotAI* botAI, uint8 index)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    return bot && PlayerbotAI::IsAssistTankOfIndex(bot, index, true) && GetJaraxxusAssistTankAdd(botAI, index);
}
}
