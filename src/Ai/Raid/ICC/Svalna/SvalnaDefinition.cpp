/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "SvalnaActions.h"
#include "ICCEncounterGate.h"
#include "ICCSeams.h"
#include "SvalnaDefensives.h"
#include "SvalnaState.h"
#include "SvalnaTargets.h"
#include "SvalnaTriggers.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccSvalna;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool NearSvalna(PlayerbotAI* botAI) { return GetSsSvalna(botAI) != nullptr; }

void DefineSvalna(EncounterBuilder& e)
{
    e.Node<IccSvalnaSpearTrigger, IccSvalnaSpearAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.BetweenPulls(&NearSvalna,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccSvalnaInterruptTrigger, IccSvalnaInterruptAction>(ACTION_RAID + 9);
                       s.Node<IccSvalnaTankDefensiveTrigger, IccSvalnaCastTankDefensiveAction>(ACTION_RAID + 8);
                   });
    e.Node<IccSvalnaHurlTrigger, IccSvalnaHurlAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.BetweenPulls(&NearSvalna,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccSvalnaTauntTrigger, IccSvalnaTauntAction>(ACTION_RAID + 6);
                       s.Node<IccSvalnaTargetTrigger, IccSvalnaTargetAction>(ACTION_RAID + 5);

                       s.OwnTargeting("icc sister svalna targeting", Role::Any, &IccResolverPicks<&GetSsTarget>,
                                      Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
                       s.Block("icc sister svalna tank defensive hold", Role::Tank, &IsSsTankDefensiveHeld, 0,
                               HeldTankDefensiveNames());

                       s.Tick(&TickSsEncounter);
                   });
}
}

EncounterDefinition const& IccSvalnaDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_SISTER_SVALNA, BossStateGate, "sister-svalna",
                                                &DefineSvalna);
    return definition;
}
