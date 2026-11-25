/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ToCJaraxxusTargets.h"

#include "Creature.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Timer.h"
#include "ToCEncounterGate.h"
#include "ToCJaraxxusState.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCJaraxxus
{
namespace
{
Creature* FirstSelectable(Player* bot, std::vector<ObjectGuid> const& guids)
{
    for (ObjectGuid guid : guids)
    {
        Creature* creature = ResolveAlive(bot, guid);
        if (creature && !creature->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            return creature;
    }

    return nullptr;
}
}

Unit* GetJaraxxusFocusAdd(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    JaraxxusState* state = StateFor(bot);
    if (!state)
        return nullptr;

    JaraxxusScan const& scan = ScanOf(bot, *state);

    Unit* focus = FirstSelectable(bot, scan.portals);
    if (!focus)
        focus = FirstSelectable(bot, scan.volcanoes);
    if (!focus)
        focus = FirstAlive(bot, scan.mistresses);
    if (!focus)
        focus = FirstAlive(bot, scan.infernals);

    state->focus = focus ? focus->GetGUID() : ObjectGuid::Empty;
    return focus;
}

Unit* GetJaraxxusDpsTarget(PlayerbotAI* botAI)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!StateFor(bot) || !IsRaidDpsBot(bot))
        return nullptr;

    Unit* target = nullptr;
    char const* branch = "none";
    if (ToCEncounterGateOpen(botAI, ToCEncounter::Jaraxxus))
    {
        auto const belongs = [](Unit* unit)
        { return IsJaraxxusAdd(unit) || unit->GetEntry() == static_cast<uint32>(ToCNpcs::NPC_JARAXXUS); };

        target = GetRaidHumanSkull(botAI, belongs);
        if (target)
        {
            branch = "skull";
            if (RaidObs::Active())
                GetJaraxxusFocusAdd(botAI);
        }
        else if (Unit* focus = GetJaraxxusFocusAdd(botAI))
        {
            target = focus;
            branch = "add";
        }
        else if (Unit* boss = GetJaraxxus(botAI); boss && boss->IsInCombat())
        {
            target = boss;
            branch = "boss";
        }
    }

    RaidObs::NoteDerived(bot, "jaraxxus.dps", branch);
    return target;
}

bool JaraxxusThreatCapped(Player* bot)
{
    JaraxxusState* state = StateFor(bot);
    if (!state || !IsRaidDpsBot(bot))
        return false;

    ThreatCapLatch& cap = state->threatCaps[bot->GetGUID()];
    uint32 const now = getMSTime();
    if (cap.memoValid && cap.memoMs == now)
        return cap.value;

    cap.memoValid = true;
    cap.memoMs = now;
    cap.value = false;

    Unit* boss = FindJaraxxus(bot);
    Unit* victim = boss ? boss->GetVictim() : nullptr;
    Player* tank = victim ? victim->ToPlayer() : nullptr;
    if (!tank || tank == bot || (!PlayerbotAI::IsTank(tank) && !PlayerbotAI::IsTank(tank, true)))
        return false;

    float const own = boss->GetThreatMgr().GetThreat(bot);
    float const held = boss->GetThreatMgr().GetThreat(tank);
    if (!cap.capped && own > 0.0f && own >= JARAXXUS_THREAT_CAP * held)
        cap.capped = true;
    else if (cap.capped && own < JARAXXUS_THREAT_RELEASE * held)
        cap.capped = false;

    cap.value = cap.capped;
    return cap.value;
}
}
