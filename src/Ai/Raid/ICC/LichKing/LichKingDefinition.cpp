/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ICCDefinitions.h"

#include "LichKingActions.h"
#include "LichKingLateActions.h"
#include "ICCEncounterGate.h"
#include "LichKingCommon.h"
#include "LichKingControl.h"
#include "LichKingDefile.h"
#include "LichKingFall.h"
#include "LichKingFrostmourne.h"
#include "LichKingHealers.h"
#include "LichKingHots.h"
#include "LichKingInfest.h"
#include "LichKingMultipliers.h"
#include "LichKingPets.h"
#include "LichKingSaves.h"
#include "ICCSeams.h"
#include "LichKingSight.h"
#include "LichKingState.h"
#include "LichKingSword.h"
#include "LichKingTanks.h"
#include "LichKingTargets.h"
#include "LichKingTraps.h"
#include "LichKingValkyrs.h"
#include "LichKingVile.h"
#include "LichKingTriggers.h"
#include "LichKingLateTriggers.h"
#include "LichKingWalks.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "Strategy.h"

using namespace IccLichKing;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
bool IsLkAnyMovementOwned(PlayerbotAI* botAI) { return IsLkMovementOwned(botAI) || IsLkLateMovementOwned(botAI); }

void TickLichKing(PlayerbotAI* botAI)
{
    TickLkFalls(botAI);
    if (IsLkFalling(botAI->GetBot()))
        return;

    TickLkEncounter(botAI);
    TickLkLate(botAI);
}

bool OnFrozenThrone(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->GetMapId() == ICC_MAP_ID && InRoom(bot);
}

void DefineLichKing(EncounterBuilder& e)
{
    e.Node<IccLichKingShockwaveTrigger, IccLichKingStunAction>(ACTION_EMERGENCY + 7);
    // above the Quake walk, which takes every tick until it arrives
    e.Node<IccLichKingAsideTauntTrigger, IccLichKingTauntAction>(ACTION_EMERGENCY + 6.5f);
    e.Node<IccLichKingAsideDefensiveTrigger, IccLichKingCastTankDefensiveAction>(ACTION_EMERGENCY + 6.25f);
    e.Node<IccLichKingMomentSaveTrigger, IccLichKingCastTankDefensiveAction>(ACTION_EMERGENCY + 6.25f);
    e.Node<IccLichKingMomentExternalTrigger, IccLichKingReaperExternalAction>(ACTION_EMERGENCY + 6.2f);
    e.Node<IccLichKingQuakeTrigger, IccLichKingQuakeAction>(ACTION_EMERGENCY + 6, EncounterRow::Mover);
    e.Node<IccLichKingShadowTrapTrigger, IccLichKingShadowTrapAction>(ACTION_EMERGENCY + 5, EncounterRow::Mover);
    e.Node<IccLichKingReaperTauntTrigger, IccLichKingTauntAction>(ACTION_EMERGENCY + 4.5f);
    e.Node<IccLichKingDefileTrigger, IccLichKingDefileAction>(ACTION_EMERGENCY + 4, EncounterRow::Mover);
    e.Node<IccLichKingVileTauntTrigger, IccLichKingTauntAction>(ACTION_EMERGENCY + 3.5f);
    e.Node<IccLichKingVileSpiritsTrigger, IccLichKingVileSpiritsAction>(ACTION_EMERGENCY + 3, EncounterRow::Mover);
    e.Node<IccLichKingVileSacrificeTrigger, IccLichKingVileSacrificeAction>(ACTION_EMERGENCY + 2.5f);
    e.Node<IccLichKingRaiseTrigger, IccLichKingRaiseAction>(ACTION_EMERGENCY + 2.4f);
    e.Node<IccLichKingSwordCoverTrigger, IccLichKingInfestCoverAction>(ACTION_EMERGENCY + 2.3f);
    e.Node<IccLichKingSwordHealTrigger, IccLichKingSwordHealAction>(ACTION_EMERGENCY + 2.2f);
    e.Node<IccLichKingFrostmourneTrigger, IccLichKingFrostmourneAction>(ACTION_EMERGENCY + 2, EncounterRow::Mover);
    e.Node<IccLichKingTotemTrigger, IccLichKingTotemAction>(ACTION_RAID + 15);
    e.BetweenPulls(&OnFrozenThrone,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccLichKingTankStanceTrigger, IccLichKingTankStanceAction>(ACTION_RAID + 14.5f);
                       s.Node<IccLichKingPetHoldTrigger, IccLichKingPetHoldAction>(ACTION_RAID + 14.25f);
                       s.Block("icc lich king tank form", Role::Tank, &IsLkTankFormDue, 0, {"caster form"});
                   });
    e.Node<IccLichKingTankDefensiveTrigger, IccLichKingCastTankDefensiveAction>(ACTION_RAID + 14);
    e.Node<IccLichKingTauntTrigger, IccLichKingTauntAction>(ACTION_RAID + 13);
    e.Node<IccLichKingSpiritThrowTrigger, IccLichKingSpiritThrowAction>(ACTION_RAID + 12.85f);
    e.Node<IccLichKingGhoulPickupTrigger, IccLichKingGhoulPickupAction>(ACTION_RAID + 12.75f);
    e.Node<IccLichKingReaperExternalTrigger, IccLichKingReaperExternalAction>(ACTION_RAID + 12.5f);
    e.Node<IccLichKingSiphonTauntTrigger, IccLichKingSiphonTauntAction>(ACTION_RAID + 12);
    e.Node<IccLichKingPlagueCureTrigger, IccLichKingPlagueCureAction>(ACTION_RAID + 11);
    e.Node<IccLichKingInfestCoverTrigger, IccLichKingInfestCoverAction>(ACTION_RAID + 10.5f);
    e.Node<IccLichKingSpikeHealTrigger, IccLichKingSpikeHealAction>(ACTION_RAID + 10.25f);
    e.Node<IccLichKingPlagueWalkTrigger, IccLichKingPlagueWalkAction>(ACTION_RAID + 10, EncounterRow::Mover);
    e.Node<IccLichKingInfestWardTrigger, IccLichKingInfestWardAction>(ACTION_RAID + 9.75f);
    e.Node<IccLichKingInfestLiftTrigger, IccLichKingInfestLiftAction>(ACTION_RAID + 9.6f);
    e.Node<IccLichKingInfestShieldTrigger, IccLichKingInfestShieldAction>(ACTION_RAID + 9.5f);
    e.Node<IccLichKingLateLustTrigger, IccLichKingLateLustAction>(ACTION_RAID + 9.45f);
    e.Node<IccLichKingHealAheadTrigger, IccLichKingHealAheadAction>(ACTION_RAID + 9.4f);
    e.Node<IccLichKingSplashStopTrigger, IccLichKingSplashStopAction>(ACTION_RAID + 9.25f);
    e.Node<IccLichKingTranquilizeTrigger, IccLichKingTranquilizeAction>(ACTION_RAID + 9);
    e.Node<IccLichKingStunTrigger, IccLichKingStunAction>(ACTION_RAID + 8);
    e.Node<IccLichKingValkyrControlTrigger, IccLichKingValkyrControlAction>(ACTION_RAID + 7);
    e.Node<IccLichKingSilenceDispelTrigger, IccLichKingSilenceDispelAction>(ACTION_RAID + 6);
    e.Node<IccLichKingInfestHotTrigger, IccLichKingInfestHotAction>(ACTION_RAID + 5.5f);
    e.Node<IccLichKingHarvestSoulTrigger, IccLichKingHarvestSoulAction>(ACTION_RAID + 5);
    e.Node<IccLichKingSpiritRedirectTrigger, IccLichKingSpiritRedirectAction>(ACTION_RAID + 4.25f);
    e.Node<IccLichKingShamblingRedirectTrigger, IccLichKingShamblingRedirectAction>(ACTION_RAID + 4.25f);
    e.Node<IccLichKingTargetTrigger, IccLichKingTargetAction>(ACTION_RAID + 4);
    e.Node<IccLichKingEdgeCastTrigger, IccLichKingEdgeCastAction>(ACTION_RAID + 3.5f);
    e.Node<IccLichKingStackTrigger, IccLichKingStackAction>(ACTION_RAID + 3, EncounterRow::Mover);
    e.BetweenPulls(&OnFrozenThrone,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccLichKingStandTrigger, IccLichKingStandAction>(ACTION_RAID + 2, EncounterRow::Mover);
                   });
    e.Node<IccLichKingBeaconTrigger, IccLichKingBeaconAction>(ACTION_RAID + 1.75f);
    e.Node<IccLichKingSplitHealTrigger, IccLichKingSplitHealAction>(ACTION_RAID + 1.5f);
    e.Node<IccLichKingValkyrBurstTrigger, IccLichKingValkyrBurstAction>(ACTION_RAID + 1.25f);
    e.Node<IccLichKingBrakeTrigger, IccLichKingBrakeStopAction>(ACTION_RAID + 1);
    e.BetweenPulls(&OnFrozenThrone,
                   [](EncounterBuilder& s)
                   {
                       s.Node<IccLichKingSoulstoneTrigger, IccLichKingSoulstoneAction>(ACTION_RAID + 0.5f);
                       s.Block("icc lich king soulstone hold", Role::Any, &IsLkSoulstoneHeld, 0, {"soulstone"});
                   });

    e.BetweenPulls(&OnFrozenThrone,
                   [](EncounterBuilder& s) { s.Multiplier<IccLichKingFallMultiplier>(Family::AnyAction); });
    e.LiveMultiplier<IccLichKingBrakeMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccLichKingSplashMultiplier>(Family::Spell | Family::Melee);
    e.LiveMultiplier<IccLichKingCureHoldMultiplier>(Family::Spell);
    e.LiveMultiplier<IccLichKingRedirectMultiplier>(Family::Spell);
    e.LiveMultiplier<IccLichKingWaveHoldMultiplier>(Family::AnyAction);
    e.LiveMultiplier<IccLichKingFloorGuardMultiplier>(Family::Reach | Family::ReachHeal | Family::SetBehind |
                                                      Family::RearFlank | Family::TankFace | Family::Charge |
                                                      Family::Blink | Family::Disengage);

    e.OwnTargeting("icc lich king targeting", Role::Any, &IccResolverPicks<&GetLkTarget>,
                   Family::DpsAssist | Family::TankAssist | Family::DpsAoe);
    e.Block("icc lich king target hold", Role::Any, &IsLkTargetHeld,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti | Family::Follow |
                Family::MoveRandom | Family::PetAttack);
    e.Block("icc lich king add dot hold", Role::Any, &IsLkAddDotHeld, Family::DebuffOnAttacker);
    e.Block("icc lich king healer target hold", Role::Any, &IsLkHealerTargetHeld,
            Family::DpsAssist | Family::TankAssist | Family::DpsAoe | Family::AggressiveTarget |
                Family::AttackAnything | Family::AttackLeastHp | Family::AttackRti);
    e.Block("icc lich king stun hold", Role::Any, &IsLkStunKept, 0,
            {"hammer of justice", "hammer of justice on enemy healer", "hammer of justice on snare target",
             "concussion blow", "bash", "bash on enemy healer", "kidney shot"});
    e.Block("icc lich king fury hold", Role::Any, &IsLkFuryHeld, 0, {"shadowfury"});
    e.Block("icc lich king wave stun hold", Role::Any, &IsLkWaveStunHeld, 0,
            {"shockwave", "shockwave on snare target", "holy wrath", "shadowfury", "war stomp", "intimidation"});
    e.Block("icc lich king vile stun hold", Role::Any, &IsLkVileStunHeld, 0, {"intimidation"});
    e.Block("icc lich king form hold", Role::Any, &IsLkFormHeld, 0,
            {"battle stance", "tree form", "innervate", "innervate on healer", "intimidation"});
    e.Block("icc lich king bear hold", Role::Any, &IsLkBearHeld, 0, {"cat form", "moonkin form"});
    e.Block("icc lich king army hold", Role::Any, &IsLkArmyHeld, 0, {"army of the dead"});
    e.Block("icc lich king image hold", Role::Any, &IsLkImageHeld, 0, {"mirror image"});
    e.Block("icc lich king summon hold", Role::Any, &IsLkSummonHeld, 0,
            {"force of nature", "feral spirit", "summon water elemental", "summon gargoyle", "shadowfiend"});
    e.Block("icc lich king channel hold", Role::Any, &IsLkChannelHeld, 0,
            {"blizzard", "hurricane", "volley", "mind sear", "rain of fire"});
    e.Block("icc lich king area hold", Role::Any, &IsLkAreaHeld, 0,
            {"blizzard", "hurricane", "volley", "mind sear", "rain of fire", "flamestrike", "fan of knives",
             "swipe (cat)"});
    e.Block("icc lich king cover hold", Role::Any, &IsLkCoverHeld, 0, RaidCoverClassNodes());
    e.Block("icc lich king rebirth hold", Role::Any, &IsLkRebirthHeld, 0, {"rebirth"});
    e.Block("icc lich king sword channel hold", Role::Any, &IsLkSwordChannelHeld, 0, {"divine hymn", "tranquility"});
    e.Block("icc lich king hymn hold", Role::Any, &IsLkHymnHeld, 0, {"hymn of hope", "divine hymn"});
    e.Block("icc lich king group heal hold", Role::Any, &IsLkGroupHealHeld, 0,
            {"wild growth on party", "wild growth blanket", "circle of healing on party"});
    e.Block("icc lich king chain heal hold", Role::Any, &IsLkChainHealHeld, 0, {"chain heal on party"});
    e.Block("icc lich king external hold", Role::Any, &IsLkExternalHeld, 0,
            {"pain suppression", "pain suppression on party", "guardian spirit on party"});
    e.Block("icc lich king sacrifice hold", Role::Any, &IsLkSacrificeHeld, 0, {"hand of sacrifice on party"});
    e.Block("icc lich king save hold", Role::Any, &IsLkSaveHeld, 0,
            {"pain suppression", "pain suppression on party", "guardian spirit on party", "hand of sacrifice on party",
             "lay on hands on party"});
    e.Block("icc lich king beacon hold", Role::Any, &IsLkBeaconHeld, 0,
            {"beacon of light on tank", "beacon of light on main tank"});
    e.BetweenPulls(&OnFrozenThrone, [](EncounterBuilder& s)
                   { s.OwnMovement("icc lich king movement", Role::Any, &IsLkMovementOwned, Family::Attack); });
    e.OwnMovement("icc lich king late movement", Role::Any, &IsLkLateMovementOwned);
    e.OwnMovement("icc lich king late reach hold", Role::Any, &IsLkLateReachHeld, Family::Attack);
    e.BetweenPulls(&OnFrozenThrone,
                   [](EncounterBuilder& s)
                   {
                       s.Block("icc lich king spell movers", Role::Any, &IsLkAnyMovementOwned,
                               Family::Charge | Family::Blink | Family::Disengage);
                   });
    e.Block("icc lich king floor guard spells", Role::Any, &IsLkTargetOffFloor, 0,
            {"killing spree", "intercept on enemy healer", "intercept on snare target"});
    e.Block("icc lich king spree hold", Role::Any, &IsLkSpreeHeld, 0, {"killing spree"});
    e.Block("icc lich king floor guard intervene", Role::Any, &IsLkProtectOffFloor, 0, {"intervene"});
    e.Exclusive("icc lich king floor gap", Role::Any, &IsLkFloorGone, Family::Attack);
    e.Block("icc lich king floor gap spells", Role::Any, &IsLkFloorGone,
            Family::Charge | Family::Blink | Family::Disengage,
            {"killing spree", "intervene", "intercept on enemy healer", "intercept on snare target"});
    e.Block("icc lich king avoid aoe", Role::Any, &IsLkLive, Family::AvoidAoe);
    e.Block("icc lich king trap guard", Role::Any, &IsLkTrapNear, Family::SetBehind | Family::RearFlank);
    e.Block("icc lich king shard guard", Role::Any, &IsLkRearBlind, Family::SetBehind | Family::RearFlank);
    e.Block("icc lich king taunts", Role::Tank, &IsLkLive, Family::Taunt);
    e.Block("icc lich king pickup hold", Role::Any, &IsLkPickupSpellHeld, 0, {"avenger's shield", "death and decay"});
    e.Block("icc lich king throw hold", Role::Tank, &IsLkThrowHeld, 0,
            {"faerie fire (feral)", "heroic throw", "heroic throw on snare target", "icy touch", "icy touch on attacker",
             "judgement", "judgement of light", "judgement of wisdom", "judgement of justice", "avenger's shield"});
    e.Block("icc lich king tank defensive hold", Role::Tank, &IsLkTankDefensiveHeld, 0, HeldTankDefensiveNames());

    e.BetweenPulls(&OnFrozenThrone, [](EncounterBuilder& s) { s.Tick(&TickLichKing); });
    e.OnFightEnd(&ResetLkEncounter);
}
}

EncounterDefinition const& IccLichKingDefinition()
{
    static EncounterDefinition const definition(ICC_BOSS_THE_LICH_KING, BossStateGate, "the-lich-king",
                                                &DefineLichKing);
    return definition;
}
