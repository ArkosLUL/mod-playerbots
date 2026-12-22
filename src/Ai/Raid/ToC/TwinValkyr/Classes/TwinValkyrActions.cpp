#include "TwinValkyrActions.h"
#include "ToCData.h"
#include "RaidDefensive.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrCover.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrInterrupts.h"
#include "TwinValkyrOrbs.h"
#include "TwinValkyrSoak.h"
#include "TwinValkyrTanks.h"
#include "TwinValkyrTargets.h"
#include "TwinValkyrVortex.h"
#include "Playerbots.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "LastMovementValue.h"
#include "MoveSpline.h"
#include "RaidObs.h"
#include "Spell.h"
#include "Timer.h"
#include "Unit.h"

#include <algorithm>
#include <cmath>
#include <cstring>

using namespace TrialOfTheCrusaderHelpers;
using namespace ToCTwinValkyr;
using namespace EncounterHelpers;

namespace
{
constexpr uint32 STALLED_WALK_MS = 500;
constexpr float SAME_WALK_DESTINATION = 1.0f;
constexpr uint32 DODGE_SPOT_LATCH_MS = 1000;
constexpr float TWIN_FETCH_STOP = 25.0f;
constexpr float CAMP_FLOOR_TOLERANCE = 3.0f;
constexpr int32 CAMP_WALK_CHANNEL_WAIT_MS = 1500;
constexpr float TWIN_LEAD_TRIGGER = 7.5f;
constexpr uint32 TWIN_PARK_SETTLE_MS = 3000;
constexpr uint32 TWIN_OUT_SETTLE_MS = 500;
constexpr uint32 TWIN_STEP_WAIT_MS = 600;
constexpr uint32 TWIN_STEP_CAP_MS = 5000;
constexpr uint32 TWIN_STEP_PAUSE_MS = 3000;
constexpr uint32 TWIN_STEP_GIVE_UP_MS = 15000;
constexpr uint32 TWIN_STEP_MISSES = 3;
constexpr float ORB_CAST_CLIP_MARGIN = 0.5f;

bool LongChannel(Player* bot)
{
    Spell* channel = bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    return channel && channel->getState() == SPELL_STATE_CASTING &&
           channel->GetCastTimeRemaining() > CAMP_WALK_CHANNEL_WAIT_MS;
}

Position CampFloor(Player* bot, Position const& spot)
{
    float const ground = bot->GetMapWaterOrGroundLevel(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ());
    if (std::fabs(ground - spot.GetPositionZ()) > CAMP_FLOOR_TOLERANCE)
        return spot;

    return Position(spot.GetPositionX(), spot.GetPositionY(), ground);
}

void ReleaseWalk(PlayerbotAI* botAI, Player* bot, Position const& destination, bool releaseElsewhere)
{
    LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    if (!last.msTime)
        return;

    bool const stalled = !bot->isMoving() && getMSTimeDiff(last.msTime, getMSTime()) > STALLED_WALK_MS;
    bool const elsewhere = last.lastMoveShort.GetExactDist2d(destination.GetPositionX(),
                                                             destination.GetPositionY()) > SAME_WALK_DESTINATION;
    if (stalled || (releaseElsewhere && elsewhere))
        last.clear();
}

bool StandForWait(PlayerbotAI* botAI, Player* bot, TwinWalkWait wait)
{
    if (bot->isMoving())
        bot->StopMoving();

    botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get().clear();
    return wait != TwinWalkWait::Heal && !PlayerbotAI::IsHeal(bot) &&
           !TwinOrbThreatens(botAI, TWIN_ORB_DODGE_CLEARANCE);
}
}

bool TwinValkyrInterruptPactAction::Execute(Event /*event*/)
{
    Unit* twin = GetTwinCastingPact(botAI);
    if (!twin)
        return false;

    char const* interrupt = TwinReadyInterrupt(bot, twin);
    return interrupt && botAI->CastSpell(interrupt, twin);
}

bool TwinValkyrEssenceActionBase::Execute(Event /*event*/)
{
    TwinEssenceWant const want = GetWantedEssence(botAI);
    if ((want.reason == TwinEssenceReason::Vortex) != _vortex || want.colour == TwinColour::None)
        return false;

    return AcquireEssence(want.colour, want.reason);
}

bool TwinValkyrEssenceActionBase::AcquireEssence(TwinColour colour, TwinEssenceReason reason)
{
    bool const urgent = reason == TwinEssenceReason::Vortex;
    Creature* portal = GetEssencePortal(bot, colour, urgent);
    if (!portal)
        return false;

    if (bot->GetDistance(portal) > INTERACTION_DISTANCE)
    {
        TwinWalkWait const wait = TwinValkyrWalkWait(botAI, portal->GetPosition(), reason, TwinColour::None, _orbWait);
        if (wait != TwinWalkWait::None)
            return StandForWait(botAI, bot, wait);

        if (bot->IsMovementPreventedByCasting() && (urgent || LongChannel(bot)))
            bot->InterruptNonMeleeSpells(true);

        TwinValkyrBoostEssenceWalk(botAI, reason, portal);
        ReleaseWalk(botAI, bot, portal->GetPosition(), urgent);

        if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, portal->GetPositionX(), portal->GetPositionY(),
                   portal->GetPositionZ(), false, false, false, false, MovementPriority::MOVEMENT_FORCED, true, false))
            return true;

        return bot->isMoving();
    }

    TwinWalkWait const wait = TwinValkyrWalkWait(botAI, portal->GetPosition(), reason, colour, _orbWait);
    if (wait != TwinWalkWait::None)
        return StandForWait(botAI, bot, wait);

    bot->CastStop();
    bot->SetFacingToObject(portal);
    portal->HandleSpellClick(bot);

    if (EssenceOf(bot) != colour)
        return false;

    if (bot->isMoving())
    {
        bot->StopMoving();
        AI_VALUE(LastMovement&, "last movement").clear();
    }

    return true;
}

bool TwinValkyrWalkToNextPortalAction::Execute(Event /*event*/)
{
    Position spot;
    Creature* portal = nullptr;
    TwinEssenceReason reason = TwinEssenceReason::None;
    if (!TwinValkyrNextPortalDue(botAI, spot, portal, reason))
        return false;

    TwinWalkWait const wait = TwinValkyrWalkWait(botAI, spot, reason, TwinColour::None, _orbWait);
    if (wait != TwinWalkWait::None)
        return StandForWait(botAI, bot, wait);

    if (bot->IsMovementPreventedByCasting() && LongChannel(bot))
        bot->InterruptNonMeleeSpells(true);

    ReleaseWalk(botAI, bot, spot, false);

    if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false,
               false, false, false, MovementPriority::MOVEMENT_FORCED, true, false))
        return true;

    return bot->isMoving();
}

bool TwinValkyrDodgeOrbAction::Execute(Event /*event*/)
{
    if (bot->IsMovementPreventedByCasting() && TwinOrbThreatens(botAI, TWIN_ORB_TRIGGER_RADIUS + ORB_CAST_CLIP_MARGIN))
        bot->InterruptNonMeleeSpells(true);

    uint32 const now = getMSTime();
    bool const kept = _dodgeSpotMs && getMSTimeDiff(_dodgeSpotMs, now) < DODGE_SPOT_LATCH_MS &&
                      TwinOrbSpotClear(botAI, _dodgeSpot, TWIN_ORB_DODGE_CLEARANCE);
    if (!kept && !FindTwinOrbDodgeSpot(botAI, _dodgeSpot))
    {
        _dodgeSpotMs = 0;
        return false;
    }

    _dodgeSpotMs = now;

    if (bot->GetExactDist2d(_dodgeSpot.GetPositionX(), _dodgeSpot.GetPositionY()) <= CONTACT_DISTANCE)
        return false;

    ReleaseWalk(botAI, bot, _dodgeSpot, true);

    if (MoveTo(bot->GetMapId(), _dodgeSpot.GetPositionX(), _dodgeSpot.GetPositionY(), _dodgeSpot.GetPositionZ(),
               false, false, false, true, MovementPriority::MOVEMENT_FORCED, true, false))
        return true;

    return bot->isMoving();
}

bool TwinValkyrSoakOrbAction::Execute(Event /*event*/)
{
    Position target;
    if (!TwinValkyrSoakWalkDue(botAI, target))
        return false;

    Position const spot = CampFloor(bot, target);
    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    ReleaseWalk(botAI, bot, spot, true);

    if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false,
               false, false, true, MovementPriority::MOVEMENT_FORCED, true, false))
        return true;

    return bot->isMoving();
}

bool TwinValkyrCastOrbCoverAction::Execute(Event /*event*/)
{
    char const* spell = TwinOrbCoverSpell(botAI);
    if (!spell)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (!botAI->CastSpell(spell, bot))
        return false;

    if (std::strcmp(spell, "divine sacrifice") == 0)
        FinishRaidCover(botAI, RaidCover::DivineSacrifice);

    return true;
}

bool TwinValkyrCastVortexDefensiveAction::Execute(Event /*event*/)
{
    RaidPredictedHit hit;
    RaidPersonalPick const pick =
        GetRaidPersonalDefensive(botAI, TOC_DEFENSIVE_SCOPE, GetTwinVortexHit(botAI, hit) ? &hit : nullptr);
    if (!pick)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    return pick.consumable ? botAI->DoSpecificAction(pick.consumable, Event(), true)
                           : botAI->CastSpell(pick.spellId, bot);
}

bool TwinValkyrMoveToCampStandAction::Execute(Event /*event*/)
{
    TwinStand const stand = GetTwinCampStand(bot);
    if (stand.role == TwinStandRole::None)
        return false;

    Position const spot = CampFloor(bot, stand.spot);
    if (bot->GetExactDist2d(spot) <= TWIN_STAND_PARK)
        return false;

    TwinWalkWait const wait = TwinValkyrWalkWait(botAI, spot, TwinEssenceReason::None, TwinColour::None, _orbWait);
    if (wait != TwinWalkWait::None)
        return StandForWait(botAI, bot, wait);

    ReleaseWalk(botAI, bot, spot, false);

    if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false,
               false, false, true, MovementPriority::MOVEMENT_COMBAT, true, false))
        return true;

    return bot->isMoving();
}

bool TwinValkyrTankHoldAction::HoldTwin(Unit* twin)
{
    bool const fetch = TwinValkyrFetchDue(botAI, twin);
    if (!twin->IsInCombat() && !fetch)
        return WalkToSpot(twin);

    if (AI_VALUE(Unit*, "current target") != twin && Attack(twin))
        return true;

    char const* form = TwinTankFormSpell(botAI);
    if (form && botAI->CastSpell(form, bot))
        return true;

    for (Unit* assigned : {GetFjola(botAI), GetEydis(botAI)})
        if (assigned && assigned->GetVictim() != bot && IsTwinTank(bot, assigned) &&
            CastClassTaunt(botAI, assigned))
            return true;

    return fetch ? FetchTwin(twin) : WalkToSpot(twin);
}

bool TwinValkyrTankHoldAction::FetchTwin(Unit* twin)
{
    _spotWalk = false;
    _stepping = false;
    _homeward = false;
    if (bot->GetExactDist2d(twin) <= TWIN_FETCH_STOP)
        return false;

    Position const spot = GetTwinTankSpot(bot, twin);
    float const span = twin->GetExactDist2d(spot);
    if (span <= 0.0f)
        return false;

    float const x = twin->GetPositionX() + (spot.GetPositionX() - twin->GetPositionX()) * TWIN_FETCH_STOP / span;
    float const y = twin->GetPositionY() + (spot.GetPositionY() - twin->GetPositionY()) * TWIN_FETCH_STOP / span;
    float const ground = bot->GetMapWaterOrGroundLevel(x, y, bot->GetPositionZ());
    float const z = ground > INVALID_HEIGHT ? ground : bot->GetPositionZ();

    ReleaseWalk(botAI, bot, Position(x, y, z), false);
    if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, x, y, z, false, false, false, false, MovementPriority::MOVEMENT_COMBAT,
               true, false))
        return true;

    return bot->isMoving();
}

bool TwinValkyrTankHoldAction::WalkToSpot(Unit* twin)
{
    Position const spot = CampFloor(bot, GetTwinTankSpot(bot, twin));
    Position const lead = CampFloor(bot, GetTwinLeadPoint(bot, twin));
    float const off = bot->GetExactDist2d(spot);

    bool const stepping = StepsIn(twin, spot, off);
    _spotWalk = _spotWalk && _home.GetExactDist2d(spot) <= TWIN_STAND_UNPARK;
    _homeward = _homeward && _spotWalk && bot->GetExactDist2d(_home) > TWIN_STAND_PARK;
    RaidObs::NoteDerived(bot, "tv.step", stepping ? "out" : _homeward ? "back" : "none");
    if (stepping)
        return !_stepReachedMs && WalkFacingTwin(_stepPoint, twin);

    if (twin->GetVictim() != bot)
        _leading = false;
    else if (!_leading && !_homeward && off > TWIN_LEAD_TRIGGER && bot->GetExactDist2d(lead) > TWIN_STAND_UNPARK)
    {
        _leading = true;
        _leadReachedMs = 0;
        _spotWalk = false;
    }

    if (_leading)
    {
        if (!_leadReachedMs && bot->GetExactDist2d(lead) > TWIN_STAND_PARK)
            return WalkFacingTwin(lead, twin);

        if (!_leadReachedMs)
            _leadReachedMs = getMSTime();

        if (!twin->movespline->Finalized() && getMSTimeDiff(_leadReachedMs, getMSTime()) < TWIN_PARK_SETTLE_MS)
            return false;

        _leading = false;
    }

    if (!_spotWalk)
    {
        if (off <= TWIN_STAND_UNPARK)
            return false;

        _home = twin->GetVictim() == bot ? CampFloor(bot, TwinTankHome(spot, twin)) : spot;
    }

    _spotWalk = bot->GetExactDist2d(_home) > TWIN_STAND_PARK;
    return _spotWalk && WalkFacingTwin(_home, twin);
}

bool TwinValkyrTankHoldAction::StepDue(Unit* twin, float off, uint32 now)
{
    if (_leading || _homeward || off > TWIN_LEAD_TRIGGER || !twin->movespline->Finalized() ||
        !TwinValkyrStepOpen(botAI, twin) || !TwinOffTheStack(botAI, twin))
    {
        _outMs = 0;
        return false;
    }

    if (!_outMs)
        _outMs = now;

    uint32 const pause = _stepMisses < TWIN_STEP_MISSES ? TWIN_STEP_PAUSE_MS : TWIN_STEP_GIVE_UP_MS;
    if (getMSTimeDiff(_outMs, now) < TWIN_OUT_SETTLE_MS || (_stepDoneMs && getMSTimeDiff(_stepDoneMs, now) < pause))
        return false;

    _stepPoint = CampFloor(bot, GetTwinStepPoint(bot, twin, _stepMisses));
    return TwinOrbStepClear(botAI, _stepPoint);
}

void TwinValkyrTankHoldAction::JudgeStep(Unit* twin)
{
    if (!_stepUnjudged || _homeward)
        return;

    bool const open = TwinValkyrStepOpen(botAI, twin);
    if (open && !twin->movespline->Finalized())
        return;

    _stepUnjudged = false;
    if (open)
        _stepMisses = TwinOffTheStack(botAI, twin) ? std::min(_stepMisses + 1, TWIN_STEP_MISSES) : 0;
}

bool TwinValkyrTankHoldAction::StepsIn(Unit* twin, Position const& spot, float off)
{
    uint32 const now = getMSTime();
    if (!_stepping)
    {
        JudgeStep(twin);
        _stepping = StepDue(twin, off, now);
        _stepMs = now;
        _stepReachedMs = 0;
        return _stepping;
    }

    bool const open = TwinValkyrStepOpen(botAI, twin);
    if (!_stepReachedMs && bot->GetExactDist2d(_stepPoint) <= TWIN_STAND_PARK)
        _stepReachedMs = now;

    bool const settled = _stepReachedMs && getMSTimeDiff(_stepReachedMs, now) >= TWIN_STEP_WAIT_MS &&
                         twin->movespline->Finalized();
    if (open && !settled && getMSTimeDiff(_stepMs, now) < TWIN_STEP_CAP_MS)
        return true;

    _stepping = false;
    _stepUnjudged = open;
    _stepDoneMs = now;
    _outMs = 0;
    _spotWalk = true;
    _homeward = true;
    _home = CampFloor(bot, TwinTankHome(spot, twin));
    return false;
}

bool TwinValkyrTankHoldAction::WalkFacingTwin(Position const& to, Unit* twin)
{
    ReleaseWalk(botAI, bot, to, false);

    float const toSpotX = to.GetPositionX() - bot->GetPositionX();
    float const toSpotY = to.GetPositionY() - bot->GetPositionY();
    float const toTwinX = twin->GetPositionX() - bot->GetPositionX();
    float const toTwinY = twin->GetPositionY() - bot->GetPositionY();
    bool const backwards = twin->GetVictim() == bot && toSpotX * toTwinX + toSpotY * toTwinY < 0.0f;

    if (MoveTo(TRIAL_OF_THE_CRUSADER_MAP_ID, to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), false, false,
               false, true, MovementPriority::MOVEMENT_COMBAT, true, backwards))
        return true;

    return bot->isMoving();
}

bool TwinValkyrMainTankHoldLightTwinAction::Execute(Event /*event*/)
{
    Unit* fjola = GetFjola(botAI);
    if (!fjola)
        return false;

    return HoldTwin(fjola);
}

bool TwinValkyrAssistTankHoldDarkTwinAction::Execute(Event /*event*/)
{
    Unit* eydis = GetEydis(botAI);
    if (!eydis)
        return false;

    return HoldTwin(eydis);
}

Player* TwinValkyrRedirectThreatAction::GetRedirectTank()
{
    Unit* twin = GetTwinDpsTarget(botAI);
    if (!twin)
        return nullptr;

    Player* tank = GetTwinTank(bot, twin);
    return tank && tank->IsAlive() ? tank : nullptr;
}

Unit* TwinValkyrRedirectThreatAction::GetThreatDumpTarget() { return GetTwinDpsTarget(botAI); }

bool TwinValkyrFocusTwinAction::Execute(Event /*event*/) { return AttackDirect(GetTwinDpsTarget(botAI)); }
