/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "Creature.h"
#include "Group.h"
#include "PutricideActions.h"
#include "ICCData.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "PutricideMultipliers.h"
#include "ICCSeams.h"
#include "PutricideTriggers.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "PutricideAbomination.h"
#include "PutricideCommon.h"
#include "PutricideKite.h"
#include "PutricidePlague.h"
#include "PutricideStack.h"
#include "PutricideStands.h"
#include "PutricideState.h"
#include "PutricideTanks.h"
#include "PutricideTargets.h"
#include "RaidDifficulty.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccPutricide;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool IsPpDutyHeld(PlayerbotAI* botAI)
{
    return IsPpStacking(botAI) || IsPpPlagueCarrier(botAI) || IsPpPlagueReceiving(botAI);
}

void TickHeroicBuffs(PlayerbotAI* botAI)
{
    if (!sPlayerbotAIConfig.EnableICCBuffs)
        return;

    Player* bot = botAI->GetBot();
    Difficulty const diff = GetRaidMapDifficulty(bot);
    if (diff != RAID_DIFFICULTY_10MAN_HEROIC && diff != RAID_DIFFICULTY_25MAN_HEROIC)
        return;

    Creature* boss = GetPpBoss(botAI);
    Group* group = bot->GetGroup();
    if (!boss || !group)
        return;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || !member->IsInWorld())
            continue;

        IccApplyHeroicBuffToMember(bot, member, false, true, "pp.heroicbuff");

        if (PlayerbotAI::IsTank(member) && !member->HasAura(SPELL_SPITEFULL_FURY) && boss->GetVictim() != member)
        {
            member->AddAura(SPELL_SPITEFULL_FURY, member);
            IccNoteCheat(bot, "pp.spitefulfury", member);
        }
    }
}

void TickPutricide(PlayerbotAI* botAI)
{
    TickPpOpening(botAI);
    TickPpEncounter(botAI);
    if (IccPutricideDefinition().Live(botAI))
        TickHeroicBuffs(botAI);
}

void DefinePutricide(EncounterBuilder& e)
{
    e.Node<IccPutricideDodgeTrigger, IccPutricideDodgeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccPutricideFeignTrigger, IccPutricideFeignAction>(ACTION_EMERGENCY + 5);
    e.Node<IccPutricideVictimBlinkTrigger, IccPutricideVictimBlinkAction>(ACTION_EMERGENCY + 4.8f);
    e.Node<IccPutricideHandTrigger, IccPutricideHandAction>(ACTION_RAID + 12);
    e.Node<IccPutricidePainSuppressionTrigger, IccPutricidePainSuppressionAction>(ACTION_RAID + 11.5f);
    e.Node<IccPutricideSwapTrigger, IccPutricideSwapAction>(ACTION_RAID + 11);
    e.Node<IccPutricideCoverTrigger, IccPutricideCastCoverAction>(ACTION_RAID + 10.5f);
    e.Node<IccPutricideSoulstoneTrigger, IccPutricideSoulstoneAction>(ACTION_RAID + 10.4f);
    e.Node<IccPutricideTankDefensiveTrigger, IccPutricideCastTankDefensiveAction>(ACTION_RAID + 10);
    e.Node<IccPutricideKiteBoostTrigger, IccPutricideKiteBoostAction>(ACTION_RAID + 9.5f);
    e.Node<IccPutricideKiteTrigger, IccPutricideKiteAction>(ACTION_RAID + 9, EncounterRow::Mover);
    e.Node<IccPutricidePlagueTrigger, IccPutricidePlagueAction>(ACTION_RAID + 8, EncounterRow::Mover);
    e.Node<IccPutricideStackTrigger, IccPutricideStackAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.Node<IccPutricideAbominationTrigger, IccPutricideAbominationAction>(ACTION_RAID + 6, EncounterRow::Mover);
    e.Node<IccPutricideBrakeTrigger, IccPutricideBrakeStopAction>(ACTION_RAID + 5);
    e.Node<IccPutricideTargetTrigger, IccPutricideTargetAction>(ACTION_RAID + 4);
    e.Node<IccPutricideSpikeHealTrigger, IccPutricideSpikeHealAction>(ACTION_RAID + 3.5f);
    e.Node<IccPutricideHealAheadTrigger, IccPutricideHealAheadAction>(ACTION_RAID + 3.4f);
    e.Node<IccPutricideHolderHealTrigger, IccPutricideHolderHealAction>(ACTION_RAID + 3.2f);
    e.Node<IccPutricideRejuvTrigger, IccPutricideRejuvAction>(ACTION_RAID + 3.15f);
    e.Node<IccPutricideCircleTrigger, IccPutricideCircleAction>(ACTION_RAID + 3.1f);
    e.Node<IccPutricideStandTrigger, IccPutricideStandAction>(ACTION_RAID + 3, EncounterRow::Mover);
    e.BetweenPulls(&InPpLab,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccPutricidePetHoldTrigger, IccPutricidePetHoldAction>(ACTION_RAID + 12.5f);
                       s.Node<IccPutricideCirclePrepullTrigger, IccPutricideCirclePrepullAction>(
                           ACTION_RAID + 2, EncounterRow::Mover);
                       s.Node<IccPutricideOpeningTrigger, IccPutricideOpeningAction>(ACTION_RAID + 1.9f,
                                                                                    EncounterRow::Mover);
                       s.OwnMovement("icc putricide opening hold", Role::Any, &IsPpOpeningHeld,
                                     Family::Attack | Family::ReachHeal,
                                     {IccPutricideOpeningAction::Name, IccPutricideCirclePrepullAction::Name,
                                      "reach party member to resurrect"});
                       s.Block("icc putricide ritual hold", Role::Any, &IsPpOpeningReady, 0, {"ritual of souls"});
                       s.Block("icc putricide pet spell hold", Role::Any, &IsPpPetHeld, 0, {"pet acid spit"});
                       s.Tick(&TickPutricide);
                   });

    e.LiveMultiplier<IccPutricideBrakeMultiplier>(Family::Spell | Family::Melee);

    e.OwnTargeting("icc putricide targeting", Role::Any, &IccResolverPicks<&GetPpTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc putricide brake hold", Role::Any, &IsPpBraked,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom);
    e.OwnMovement("icc putricide stand hold", Role::Any, &IsPpHoldingStand, Family::Attack | Family::ReachHeal,
                  {IccPutricideStandAction::Name, IccPutricideDodgeAction::Name, "reach party member to resurrect"});
    e.OwnMovement("icc putricide kite hold", Role::Any, &IsPpKiter, Family::Attack, {IccPutricideKiteAction::Name});
    e.OwnMovement("icc putricide duty hold", Role::Any, &IsPpDutyHeld, Family::Attack,
                  {IccPutricideStackAction::Name, IccPutricidePlagueAction::Name, IccPutricideDodgeAction::Name});
    e.OwnMovement("icc putricide driver hold", Role::Any, &IsPpDriver, 0,
                  {IccPutricideAbominationAction::Name, IccPutricideSwapAction::Name, IccPutricidePlagueAction::Name});
    e.Block("icc putricide spell movers", Role::Any, &IsPpMovementOwned,
            Family::Charge | Family::Blink | Family::Disengage);
    e.Block("icc putricide avoid aoe", Role::Any, &IsPpLive, Family::AvoidAoe);
    e.Block("icc putricide taunts", Role::Any, &IsPpLive, Family::Taunt);
    e.Block("icc putricide raid cover hold", Role::Any, &IsPpLive, 0, {"aura mastery", "divine sacrifice"});
    e.Block("icc putricide hand of protection reserve", Role::Any, &IsPpLive, 0, {"hand of protection on party"});
    e.Block("icc putricide kiter ice block", Role::Any, &IsPpKiter, 0, {"ice block"});
    e.Block("icc putricide killing spree hold", Role::Dps, &IsPpSpreeHeld, 0, {"killing spree"});
    e.Block("icc putricide speed boost hold", Role::Any, &IsPpLive, 0, {"sprint", "dash"});
    e.Block("icc putricide tank form", Role::Tank, &IsPpLive, 0, {"caster form"});
    e.Block("icc putricide tank defensive hold", Role::Tank, &IsPpTankDefensiveHeld, 0, HeldTankDefensiveNames());

    e.OnFightEnd(&ResetPpEncounter);
}
}

EncounterDefinition const& IccPutricideDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_PROFESSOR_PUTRICIDE, BossStateGate, "professor-putricide",
                                                &DefinePutricide);
    return definition;
}
