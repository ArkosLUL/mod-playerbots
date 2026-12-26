#include "ToCDefinitions.h"

#include "EncounterHelpers.h"
#include "GenericSpellActions.h"
#include "JaraxxusCasts.h"
#include "JaraxxusDefensives.h"
#include "JaraxxusState.h"
#include "JaraxxusTanks.h"
#include "JaraxxusTargets.h"
#include "JaraxxusWalks.h"
#include "Strategy.h"
#include "ToCEncounterGate.h"

using namespace ToCJaraxxus;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr float AREA_THREAT_REACH = 30.0f;

bool InFlames(Player* bot) { return FlameRoleOf(bot) != FlameRole::None; }
bool HasDpsPick(Player* bot) { return DpsPick(bot); }
bool HasTankTarget(Player* bot) { return HoldsJaraxxus(bot) || AssistDutyOf(bot).add; }
bool ClearsPortal(Player* bot) { return PortalToClear(bot); }

bool LeavesTankSpot(Player* bot, Action* action, RaidSplashCache&)
{
    Unit* victim = bot->GetVictim();
    return dynamic_cast<CombatFormationMoveAction*>(action) && IsToCTank(bot) && victim &&
           KindOf(victim) < LEGION_FLAME;
}

bool TauntsOffTank(Player* bot, Action* action, RaidSplashCache&)
{
    if (!action || !EncounterHelpers::IsTauntAction(bot, action))
        return false;

    Unit* target = CurrentTargetOf(bot);
    Player* holder = target && KindOf(target) == JARAXXUS ? HeldBy(target) : nullptr;
    return holder && holder != bot && IsToCTank(holder);
}

bool CastsWhileKissed(Player* bot, Action* action, RaidSplashCache&)
{
    CastSpellAction* cast = dynamic_cast<CastSpellAction*>(action);
    return cast && IsKissed(bot) && HasCastTime(bot, cast->getSpell());
}

bool AvoidsFlameAsAoe(Player* bot, Action* action, RaidSplashCache&)
{
    return dynamic_cast<AvoidAoeAction*>(action) && !ScanOf(bot).flames.empty();
}

bool PassesThreatCap(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !ThreatCapped(bot))
        return false;

    Unit* boss = JaraxxusOf(bot);
    Unit* target = action->GetTarget();
    return target == boss || (!target && CurrentTargetOf(bot) == boss) ||
           (IsRaidAreaDamage(AiOf(bot), action, splash) && bot->GetExactDist2d(boss) <= AREA_THREAT_REACH);
}

void DefineJaraxxus(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("jaraxxus fel fireball interruptible", When(&InterruptsFelFireball), "jaraxxus interrupt fel fireball",
              Do(&InterruptFelFireball), ACTION_EMERGENCY + 9);

    rows.Node("jaraxxus raid cover", When(&DueRaidCover), "jaraxxus cast raid cover", Do(&CastRaidCover),
              ACTION_EMERGENCY + 8.6f);
    rows.Node("jaraxxus personal defensive", When(&DuePersonal), "jaraxxus cast personal defensive",
              Do(&CastPersonal), ACTION_EMERGENCY + 8.4f);
    rows.Node("jaraxxus legion flame nearby", When(&InFlames), "jaraxxus avoid legion flame", Walk(&AvoidFlame),
              ACTION_EMERGENCY + 8);
    rows.Node("jaraxxus pinned cast", When(&AnyPinnedCaster), "jaraxxus break pinned cast", Do(&ReleasePinnedCasters),
              ACTION_EMERGENCY + 7);
    rows.Node("jaraxxus portal spawn", When(&PortalTooNear), "jaraxxus leave portal", Walk(&LeavePortal),
              ACTION_EMERGENCY + 6);
    rows.Node("jaraxxus engaged by main tank", When(&HoldsJaraxxus), "jaraxxus main tank hold boss",
              JaraxxusTank(&HoldJaraxxus), ACTION_RAID + 5);
    rows.Node("jaraxxus add needs assist tank", When(&HoldsAdd<0>), "jaraxxus assist tank hold add",
              JaraxxusTank(&HoldAdd), ACTION_RAID + 4);
    rows.Node("jaraxxus second add needs assist tank", When(&HoldsAdd<1>), "jaraxxus assist tank hold second add",
              JaraxxusTank(&HoldAdd), ACTION_RAID + 3);
    rows.Node("jaraxxus nether power active", When(&RemovesNetherPower), "jaraxxus remove nether power",
              Do(&RemoveNetherPower), ACTION_RAID + 2);
    rows.Node("jaraxxus dps target", WhenOffPick(&DpsPick), "jaraxxus dps target", AttackPick(&DpsPick),
              ACTION_RAID + 1);

    rows.Node("jaraxxus incinerate flesh on raid", When(&CanHealIncinerate), "jaraxxus heal incinerate target",
              Do(&HealIncinerate), ACTION_MEDIUM_HEAL + 5);

    e.Multiplier<RaidVeto>(Family::AnyMovement, "jaraxxus control tank movement multiplier", &LeavesTankSpot);
    e.LiveMultiplier<RaidVeto>(Family::Spell, "jaraxxus taunt guard", &TauntsOffTank);
    e.Multiplier<RaidVeto>(Family::Spell, "jaraxxus kiss cast hold", &CastsWhileKissed);
    e.Multiplier<RaidVeto>(Family::AnyMovement, "jaraxxus avoid aoe guard", &AvoidsFlameAsAoe);

    e.OwnTargeting("jaraxxus dps target guard", Role::Any, &Rule<&HasDpsPick>, Family::DpsAssist);
    e.OwnTargeting("jaraxxus tank target guard", Role::Any, &Rule<&HasTankTarget>, Family::TankAssist);

    e.Block("jaraxxus portal hold", Role::Any, &Rule<&ClearsPortal>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow |
                Family::MoveRandom | Family::Charge,
            {"reach melee"});
    e.Block("jaraxxus flame stand", Role::Any, &Rule<&FlameNear>,
            Family::SetBehind | Family::RearFlank | Family::CombatFormationMove);
    e.Block("jaraxxus raid cover hold", Role::Any, &Rule<&SavesRaidCover>, 0, RaidCoverClassNodes());
    e.Block("jaraxxus magic button guard", Role::Any, &Rule<&TakesMagicHit>, 0, {"evasion", "deterrence"});

    e.Multiplier<RaidVeto>(Family::Spell | Family::Melee, "jaraxxus threat cap", &PassesThreatCap);

    e.Tick(&TickJaraxxus);
}
}

EncounterDefinition const& ToCJaraxxusDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::Jaraxxus), ToCGate,
                                                "lord-jaraxxus", &DefineJaraxxus);
    return definition;
}
