/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "JormungarsThreat.h"

#include <vector>

#include "Creature.h"
#include "Group.h"
#include "JormungarsState.h"
#include "Map.h"
#include "NorthrendBeastsTanks.h"
#include "Player.h"
#include "RaidCombatHelpers.h"
#include "RaidRedirectThreat.h"
#include "Timer.h"

namespace ToCNorthrendBeasts
{
namespace
{
int32 HunterIndex(Player* bot, JormungarsState const& state)
{
    Group* group = bot->GetGroup();
    if (!group)
        return -1;

    std::vector<ObjectGuid> const& hunters = state.hunters.Get(bot, [group](std::vector<ObjectGuid>& out)
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsAlive() && member->getClass() == CLASS_HUNTER)
                out.push_back(member->GetGUID());
        }
    });

    for (size_t i = 0; i < hunters.size(); ++i)
        if (hunters[i] == bot->GetGUID())
            return static_cast<int32>(i);

    return -1;
}
}

Unit* GetWormRedirectTarget(PlayerbotAI* botAI, Player*& holder)
{
    holder = nullptr;
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsAlive() || (bot->getClass() != CLASS_HUNTER && bot->getClass() != CLASS_ROGUE))
        return nullptr;

    JormungarsState* state = Refresh(botAI);
    if (!state || !state->engaged)
        return nullptr;

    bool const hunter = bot->getClass() == CLASS_HUNTER;
    int32 const index = hunter ? HunterIndex(bot, *state) : 0;
    if (index < 0)
        return nullptr;

    BeastsTankDuty duty = index % 2 == 0 ? BeastsTankDuty::WormMobile : BeastsTankDuty::WormStationary;
    Player* dutyHolder = GetBeastsDutyHolder(botAI, duty);
    Unit* worm = GetBeastOfDuty(botAI, duty);
    if (duty == BeastsTankDuty::WormStationary && (!dutyHolder || !worm))
    {
        duty = BeastsTankDuty::WormMobile;
        dutyHolder = GetBeastsDutyHolder(botAI, duty);
        worm = GetBeastOfDuty(botAI, duty);
    }

    if (!dutyHolder || !worm || !dutyHolder->IsAlive() || dutyHolder == bot)
        return nullptr;

    bool const chargesLeft = hunter && bot->HasAura(SPELL_MISDIRECTION_PROC);
    if (!IsWormSubmerged(worm) && worm->GetVictim() == dutyHolder && !chargesLeft)
        return nullptr;

    holder = dutyHolder;
    return worm;
}

namespace
{
uint8 WormBrakeBits(PlayerbotAI* botAI, JormungarsState*& state)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    state = bot ? Refresh(botAI) : nullptr;
    if (!state || !state->engaged || !IsRaidDpsBot(bot))
        return 0;

    ObjectGuid const guid = bot->GetGUID();
    auto const held = state->brake.find(guid);
    uint8 const bits = held != state->brake.end() ? held->second : 0;
    uint32 const now = getMSTime();
    auto const stamp = state->brakeReadMs.find(guid);
    if (stamp != state->brakeReadMs.end() && stamp->second == now)
        return bits;

    state->brakeReadMs[guid] = now;
    Map* map = bot->GetMap();
    uint8 next = 0;
    for (size_t slot = 0; bot->IsAlive() && slot < SLOT_COUNT; ++slot)
    {
        Creature* worm = IsUp(state->worms[slot]) ? map->GetCreature(state->worms[slot].guid) : nullptr;
        Player* holder = worm ? GetBeastsDutyHolder(botAI, GetDutyOfBeast(botAI, worm)) : nullptr;
        if (!holder || holder == bot)
            continue;

        uint8 const bit = static_cast<uint8>(1u << slot);
        float const top = worm->GetThreatMgr().GetThreat(holder);
        float const own = worm->GetThreatMgr().GetThreat(bot);
        float const share = (bits & bit) ? WORM_THREAT_RELEASE : WORM_THREAT_CAP;
        if (top > 0.0f && own > 0.0f && own >= share * top)
            next |= bit;
    }

    if (next != bits)
        state->brake.Set(guid, next);

    return next;
}
}

bool IsWormThreatBraked(PlayerbotAI* botAI, Unit* unit)
{
    if (!IsWormEntry(unit))
        return false;

    JormungarsState* state = nullptr;
    uint8 const bits = WormBrakeBits(botAI, state);
    for (size_t slot = 0; bits && slot < SLOT_COUNT; ++slot)
        if ((bits & (1u << slot)) && state->worms[slot].guid == unit->GetGUID())
            return true;

    return false;
}

bool IsWormThreatBraking(PlayerbotAI* botAI)
{
    JormungarsState* state = nullptr;
    return WormBrakeBits(botAI, state) != 0;
}

bool IsWormThreatBrakedNear(PlayerbotAI* botAI, Position const& at, float range)
{
    JormungarsState* state = nullptr;
    uint8 const bits = WormBrakeBits(botAI, state);
    for (size_t slot = 0; bits && slot < SLOT_COUNT; ++slot)
        if ((bits & (1u << slot)) && state->worms[slot].pos.GetExactDist2d(at) <= range)
            return true;

    return false;
}
}
