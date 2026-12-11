/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangOpening.h"

#include <string>
#include <vector>

#include "GameObject.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SaurfangStands.h"
#include "SaurfangState.h"
#include "Timer.h"

namespace IccSaurfang
{
namespace
{
constexpr uint32 ARMY_LEAD_MS = 10000;
constexpr uint32 ARMY_LAST_MS = 4500;
constexpr uint32 OPENING_NOTE_MS = 10000;
constexpr float CIRCLE_SLOT_REACH = 3.0f;

constexpr char const* ARMY = "army of the dead";
constexpr char const* CIRCLE_SUMMON = "demonic circle: summon";

std::string Seconds(uint32 ms)
{
    uint32 const tenths = (ms + 50) / 100;
    return std::to_string(tenths / 10) + "." + std::to_string(tenths % 10);
}
}

void CaptureOpening(DbsState& state, std::vector<Player*> const& members, uint32 now)
{
    for (Player* member : members)
    {
        if (!IsDutyBot(member))
            continue;

        Opening& opening = state.opening[member->GetGUID()];
        auto const stand = state.stands.find(member->GetGUID());
        if (stand == state.stands.end() || !stand->second.held)
            opening.stand = "none";
        else
            opening.stand = stand->second.parked ? "parked" : "walking";

        if (member->getClass() == CLASS_DEATH_KNIGHT)
        {
            auto const cast = state.armyMs.find(member->GetGUID());
            opening.army = cast == state.armyMs.end() ? "none" : Seconds(getMSTimeDiff(cast->second, now));
        }

        if (member->getClass() == CLASS_WARLOCK)
            opening.circle = member->GetGameObject(SPELL_DBS_DEMONIC_CIRCLE) ? "1" : "0";
    }
}

void NoteOpening(DbsState const& state, std::vector<Player*> const& members, uint32 now)
{
    if (getMSTimeDiff(state.pullMs, now) > OPENING_NOTE_MS)
        return;

    for (Player* member : members)
    {
        auto const opening = state.opening.find(member->GetGUID());
        if (opening == state.opening.end())
            continue;

        if (opening->second.stand)
            NoteDerived(member, "dbs.opening", opening->second.stand);
        if (!opening->second.army.empty())
            NoteDerived(member, "dbs.army", opening->second.army);
        if (opening->second.circle)
            NoteDerived(member, "dbs.circle", opening->second.circle);
    }
}

bool IsDbsArmyDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    DbsState const* state = bot->getClass() == CLASS_DEATH_KNIGHT && IsDutyBot(bot) ? IntroState(botAI) : nullptr;
    if (!state || !state->stepSeen || state->armyMs.count(bot->GetGUID()))
        return false;

    uint32 const tail = state->horde ? DBS_INTRO_TAIL_HORDE_MS : DBS_INTRO_TAIL_ALLIANCE_MS;
    uint32 const since = getMSTimeDiff(state->stepMs, getMSTime());
    if (since + ARMY_LEAD_MS < tail || since + ARMY_LAST_MS > tail)
        return false;

    Stand const* stand = GetDbsHeldStand(botAI);
    return (!stand || stand->parked) && botAI->CanCastSpell(ARMY, bot);
}

bool IsDbsCircleDue(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARLOCK || !IsDutyBot(bot))
        return false;

    Stand const* stand = GetDbsHeldStand(botAI);
    if (!stand || stand->kind != StandKind::Own || !stand->parked || stand->id < 1 || stand->id > DBS_SLOT_COUNT)
        return false;

    GameObject* circle = bot->GetGameObject(SPELL_DBS_DEMONIC_CIRCLE);
    return (!circle || circle->GetExactDist2d(stand->spot) > CIRCLE_SLOT_REACH) && botAI->CanCastSpell(CIRCLE_SUMMON, bot);
}
}
