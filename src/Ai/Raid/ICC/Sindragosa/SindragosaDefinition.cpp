/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "Creature.h"
#include "Group.h"
#include "SindragosaActions.h"
#include "ICCData.h"
#include "ICCEncounterGate.h"
#include "ICCSharedHelpers.h"
#include "SindragosaMultipliers.h"
#include "ICCSeams.h"
#include "SindragosaCommon.h"
#include "SindragosaHeals.h"
#include "SindragosaState.h"
#include "SindragosaSupport.h"
#include "SindragosaTanks.h"
#include "SindragosaTargets.h"
#include "SindragosaUnchained.h"
#include "SindragosaWalks.h"
#include "SindragosaTriggers.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccSindragosa;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
void ApplyHeroicBuffs(PlayerbotAI* botAI)
{
    if (!sPlayerbotAIConfig.EnableICCBuffs || !IccSindragosaDefinition().Live(botAI))
        return;

    Player* bot = botAI->GetBot();
    Difficulty const diff = GetRaidMapDifficulty(bot);
    if (diff != RAID_DIFFICULTY_10MAN_HEROIC && diff != RAID_DIFFICULTY_25MAN_HEROIC)
        return;

    Creature* boss = GetSgBoss(botAI);
    Group* group = bot->GetGroup();
    if (!boss || !boss->IsInCombat() || !group)
        return;

    for (GroupReference* itr = group->GetFirstMember(); itr; itr = itr->next())
    {
        Player* member = itr->GetSource();
        if (!member || !member->IsAlive() || !member->IsInWorld())
            continue;

        IccApplyHeroicBuffToMember(bot, member, false, true, "sg.heroicbuff");

        if (PlayerbotAI::IsMainTank(member) && boss->GetVictim() != member && !member->HasAura(SPELL_SPITEFULL_FURY))
        {
            member->AddAura(SPELL_SPITEFULL_FURY, member);
            IccNoteCheat(bot, "sg.spitefulfury", member);
        }
    }
}

void TickSindragosa(PlayerbotAI* botAI)
{
    TickSgEncounter(botAI);
    ApplyHeroicBuffs(botAI);
}

bool OnSgPlatform(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && bot->GetExactDist2d(ICC_SG_LAND) <= GATE_RANGE;
}

void DefineSindragosa(EncounterBuilder& e)
{
    e.Node<IccSindragosaRaidCoverTrigger, IccSindragosaRaidCoverAction>(ACTION_EMERGENCY + 7);
    e.Node<IccSindragosaCoverTrigger, IccSindragosaCoverAction>(ACTION_EMERGENCY + 6.6f);
    e.Node<IccSindragosaCircleTeleportTrigger, IccSindragosaCircleTeleportAction>(ACTION_EMERGENCY + 6.5f);
    e.Node<IccSindragosaColdLeapTrigger, IccSindragosaColdLeapAction>(ACTION_EMERGENCY + 6.4f);
    e.Node<IccSindragosaColdTrigger, IccSindragosaColdAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccSindragosaSplashTrigger, IccSindragosaSplashAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<IccSindragosaBombHideTrigger, IccSindragosaBombHideAction>(ACTION_EMERGENCY + 4, EncounterRow::Mover);
    e.Node<IccSindragosaBeaconTrigger, IccSindragosaBeaconAction>(ACTION_EMERGENCY + 3, EncounterRow::Mover);
    e.Node<IccSindragosaPurgeTrigger, IccSindragosaPurgeAction>(ACTION_RAID + 12);
    e.Node<IccSindragosaTankDefensiveTrigger, IccSindragosaCastTankDefensiveAction>(ACTION_RAID + 10);
    e.Node<IccSindragosaTauntTrigger, IccSindragosaTauntAction>(ACTION_RAID + 9);
    e.Node<IccSindragosaBuffetHideTrigger, IccSindragosaBuffetHideAction>(ACTION_RAID + 8, EncounterRow::Mover);
    e.Node<IccSindragosaUnchainedTrigger, IccSindragosaUnchainedAction>(ACTION_RAID + 7, EncounterRow::Mover);
    e.Node<IccSindragosaSpikeHealTrigger, IccSindragosaSpikeHealAction>(ACTION_RAID + 6.5f);
    e.Node<IccSindragosaFreedomTrigger, IccSindragosaFreedomAction>(ACTION_RAID + 6);
    e.Node<IccSindragosaBeaconHealTrigger, IccSindragosaBeaconHealAction>(ACTION_RAID + 5);
    e.Node<IccSindragosaLightBeaconTrigger, IccSindragosaLightBeaconAction>(ACTION_RAID + 4.75f);
    e.Node<IccSindragosaHealAheadTrigger, IccSindragosaHealAheadAction>(ACTION_RAID + 4.5f);
    e.Node<IccSindragosaLightJudgeTrigger, IccSindragosaLightJudgeAction>(ACTION_RAID + 4.25f);
    e.Node<IccSindragosaHoldTrigger, IccSindragosaHoldAction>(ACTION_RAID + 4);
    e.Node<IccSindragosaTargetTrigger, IccSindragosaTargetAction>(ACTION_RAID + 3);
    e.Node<IccSindragosaTombAoeTrigger, IccSindragosaTombAoeAction>(ACTION_RAID + 2.5f);
    e.Node<IccSindragosaHealTrigger, IccSindragosaHealAction>(ACTION_MEDIUM_HEAL + 7.5f);
    e.BetweenPulls(&OnSgPlatform,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccSindragosaTankStanceTrigger, IccSindragosaTankStanceAction>(ACTION_RAID + 12);
                       s.Node<IccSindragosaFlyInShieldTrigger, IccSindragosaFlyInShieldAction>(ACTION_RAID + 5);
                       s.Node<IccSindragosaCircleSummonTrigger, IccSindragosaCircleSummonAction>(ACTION_RAID + 4.5f);
                       s.Node<IccSindragosaStandTrigger, IccSindragosaStandAction>(ACTION_RAID + 2,
                                                                                   EncounterRow::Mover);
                   });

    e.LiveMultiplier<IccSindragosaBrakeMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccSindragosaTombMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccSindragosaHolderHealMultiplier>(Family::Spell);
    e.LiveMultiplier<IccSindragosaCarrierCastMultiplier>(Family::Spell);
    e.LiveMultiplier<IccSindragosaTickMultiplier>(Family::Spell);

    e.OwnTargeting("icc sindragosa targeting", Role::Any, &IccResolverPicks<&GetSgTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc sindragosa target hold", Role::Any, &IsSgTargetHeld,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom | Family::PetAttack);
    e.Block("icc sindragosa unchained hold", Role::Any, &IsSgUnchainedHeld, Family::Spell,
            {IccSindragosaFreedomAction::Name, IccSindragosaBeaconHealAction::Name, IccSindragosaRaidCoverAction::Name});
    e.Block("icc sindragosa raid cover hold", Role::Any, &IsSgLive, 0, {"aura mastery", "divine sacrifice"});
    e.Block("icc sindragosa hymn hold", Role::Any, &IsSgHymnSaved, 0, {"divine hymn"});
    e.Block("icc sindragosa wrath hold", Role::Any, &IsSgWrathHeld, 0, {"avenging wrath"});
    e.Block("icc sindragosa light beacon hold", Role::Any, &IsSgLightBeaconHeld, 0,
            {"beacon of light on tank", "beacon of light on main tank"});
    e.Block("icc sindragosa wisdom hold", Role::Any, &IsSgWisdomHeld, 0, {"judgement of wisdom"});
    e.Block("icc sindragosa held tomb summons", Role::Any, &IsSgOnHeldTomb, 0,
            {"army of the dead", "summon gargoyle", "mirror image", "force of nature", "fire elemental totem"});
    e.BetweenPulls(&OnSgPlatform,
                   [](EncounterBuilder& s)
                   {
                       s.OwnMovement("icc sindragosa movement", Role::Any, &IsSgMovementOwned, Family::Attack);
                       s.Block("icc sindragosa spell movers", Role::Any, &IsSgMovementOwned,
                               Family::Charge | Family::Blink | Family::Disengage);
                   });
    e.Block("icc sindragosa beacon spree", Role::Any, &IsSgSpreeHeld, 0, {"killing spree"});
    e.Block("icc sindragosa tricks hold", Role::Any, &IsSgTricksHeld, 0, {"tricks of the trade"});
    e.Block("icc sindragosa avoid aoe", Role::Any, &IsSgLive, Family::AvoidAoe);
    e.Block("icc sindragosa taunts", Role::Tank, &IsSgLive, Family::Taunt);
    e.Block("icc sindragosa tank intervene", Role::Tank, &IsSgLive, 0, {"intervene"});
    e.BetweenPulls(&OnSgPlatform, [](EncounterBuilder& s)
                   { s.Block("icc sindragosa tank form", Role::Tank, &IsSgPresent, 0, {"caster form"}); });
    e.Block("icc sindragosa tank defensive hold", Role::Tank, &IsSgTankDefensiveHeld, 0, HeldTankDefensiveNames());

    e.BetweenPulls(&OnSgPlatform, [](EncounterBuilder& s) { s.Tick(&TickSindragosa); });
}
}

EncounterDefinition const& IccSindragosaDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_SINDRAGOSA, BossStateGate, "sindragosa", &DefineSindragosa);
    return definition;
}
