/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FreyaArmy.h"

#include "FreyaState.h"
#include "FreyaTremor.h"
#include "Group.h"
#include "PetDefines.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Unit.h"

#include <algorithm>

using namespace EncounterHelpers;

namespace UldFreya
{
bool IsFreyaArmyTurn(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group)
        return true;

    // No early return: every DK's ghouls go into the mark, this bot's own included.
    bool turn = true;
    uint32 ghoulMark = 0;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMapId() != bot->GetMapId() ||
            member->getClass() != CLASS_DEATH_KNIGHT)
            continue;

        for (Unit* minion : member->m_Controlled)
        {
            if (minion && minion->IsAlive() && minion->GetEntry() == NPC_ARMY_OF_THE_DEAD)
            {
                turn = false;
                ghoulMark = std::max(ghoulMark, minion->GetGUID().GetCounter());
            }
        }

        if (member == bot)
            continue;

        if (IsFreyaArmyChanneling(member))
            turn = false;

        if (GET_PLAYERBOT_AI(member) && member->IsInCombat() && member->GetGUID() < bot->GetGUID() &&
            member->HasSpell(SPELL_ARMY_OF_THE_DEAD) && !member->HasSpellCooldown(SPELL_ARMY_OF_THE_DEAD))
            turn = false;
    }

    if (ghoulMark && bot->GetInstanceId())
    {
        FreyaArmyState& army = freyaArmyStates.For(bot->GetInstanceId());
        army.ghoulMark = std::max(army.ghoulMark, ghoulMark);
    }

    return turn;
}

bool HasUncoveredFreyaLasher(PlayerbotAI* botAI, FreyaWaveState const& state)
{
    uint32 const instanceId = botAI->GetBot()->GetInstanceId();
    FreyaArmyState const* army = instanceId ? freyaArmyStates.Find(instanceId) : nullptr;
    uint32 const ghoulMark = army ? army->ghoulMark : 0;

    for (Unit* lasher : state.detonatingLashers)
    {
        if (lasher && lasher->IsAlive() && lasher->GetGUID().GetCounter() > ghoulMark)
            return true;
    }

    return false;
}

bool IsFreyaSummonArmyDue(PlayerbotAI* botAI, Player* bot)
{
    if (bot->getClass() != CLASS_DEATH_KNIGHT)
        return false;

    Unit* boss = GetFreyaScan(botAI).Boss();
    if (!boss || !boss->IsAlive())
        return false;

    FreyaWaveState state;
    GatherFreyaWaveState(botAI, state);

    if (state.detonatingLashers.empty())
        return false;

    // Keep the order: IsFreyaArmyTurn writes the ghoul mark HasUncoveredFreyaLasher reads.
    if (!IsFreyaArmyTurn(botAI) || !HasUncoveredFreyaLasher(botAI, state))
        return false;

    if (IsFreyaGroundTremorCasting(GetFreyaBossByEntry(botAI)))
        return false;

    return botAI->CanCastSpell("army of the dead", bot);
}
}
