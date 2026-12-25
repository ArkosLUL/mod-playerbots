/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ValithriaActions.h"

#include <algorithm>
#include <cmath>
#include <iterator>
#include <limits>

#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "MotionMaster.h"
#include "Player.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include "ValithriaControl.h"
#include "ValithriaDream.h"
#include "ValithriaHazards.h"
#include "ValithriaHealers.h"
#include "ValithriaKite.h"
#include "ValithriaPush.h"
#include "ValithriaTanks.h"

using namespace IccValithria;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float REAIM = 2.0f;
constexpr float FLIGHT_ARRIVE = 1.5f;

constexpr float HEAL_RANGE = 36.0f;
constexpr float HEAL_WALK_TO = 25.0f;
constexpr int32 HOT_REFRESH_MS = 2000;

struct Heal
{
    char const* spell;
    uint8 keep;
    bool viaPet = false;
};

constexpr Heal DRUID_HEALS[] = {{"lifebloom", 3},   {"rejuvenation", 1}, {"regrowth", 1},
                                {"wild growth", 0}, {"nourish", 0},      {"healing touch", 0}};
constexpr Heal PRIEST_HEALS[] = {{"renew", 1}, {"penance", 0}, {"greater heal", 0}, {"flash heal", 0}};
constexpr Heal SHAMAN_HEALS[] = {{"riptide", 1}, {"healing wave", 0}, {"lesser healing wave", 0}};
constexpr Heal PALADIN_HEALS[] = {{"holy shock", 0}, {"holy light", 0, true}, {"flash of light", 0}};

constexpr Heal DRUID_DREAMER_HEALS[] = {
    {"rejuvenation", 1}, {"swiftmend", 0}, {"nourish", 0}, {"regrowth", 1}, {"healing touch", 0}};
constexpr Heal PRIEST_DREAMER_HEALS[] = {{"renew", 1}, {"penance", 0}, {"flash heal", 0}, {"greater heal", 0}};
constexpr Heal SHAMAN_DREAMER_HEALS[] = {{"riptide", 1}, {"lesser healing wave", 0}, {"healing wave", 0}};
constexpr Heal PALADIN_DREAMER_HEALS[] = {{"holy shock", 0}, {"holy light", 0}, {"flash of light", 0}};

constexpr uint32 STOP_RETRY_MS = 2000;

bool HealsFor(uint8 klass, bool dreamer, Heal const*& begin, Heal const*& end)
{
    switch (klass)
    {
        case CLASS_DRUID:
            begin = dreamer ? std::begin(DRUID_DREAMER_HEALS) : std::begin(DRUID_HEALS);
            end = dreamer ? std::end(DRUID_DREAMER_HEALS) : std::end(DRUID_HEALS);
            return true;
        case CLASS_PRIEST:
            begin = dreamer ? std::begin(PRIEST_DREAMER_HEALS) : std::begin(PRIEST_HEALS);
            end = dreamer ? std::end(PRIEST_DREAMER_HEALS) : std::end(PRIEST_HEALS);
            return true;
        case CLASS_SHAMAN:
            begin = dreamer ? std::begin(SHAMAN_DREAMER_HEALS) : std::begin(SHAMAN_HEALS);
            end = dreamer ? std::end(SHAMAN_DREAMER_HEALS) : std::end(SHAMAN_HEALS);
            return true;
        case CLASS_PALADIN:
            begin = dreamer ? std::begin(PALADIN_DREAMER_HEALS) : std::begin(PALADIN_HEALS);
            end = dreamer ? std::end(PALADIN_DREAMER_HEALS) : std::end(PALADIN_HEALS);
            return true;
        default:
            return false;
    }
}

int32 CastMs(PlayerbotAI* botAI, char const* spell)
{
    uint32 const id = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get();
    SpellInfo const* info = id ? sSpellMgr->GetSpellInfo(id) : nullptr;
    if (!info)
        return 0;

    return info->IsChanneled() ? info->GetDuration() : static_cast<int32>(info->CalcCastTime(botAI->GetBot()));
}

bool DreamerHealOnGcd(PlayerbotAI* botAI)
{
    Heal const* begin = nullptr;
    Heal const* end = nullptr;
    if (!HealsFor(botAI->GetBot()->getClass(), true, begin, end))
        return false;

    uint32 const id = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", (end - 1)->spell)->Get();
    SpellInfo const* info = id ? sSpellMgr->GetSpellInfo(id) : nullptr;
    return info && botAI->GetBot()->GetSpellHistory()->HasGlobalCooldown(info);
}

bool CastHeals(PlayerbotAI* botAI, Unit* target, bool dreamer, Creature* pet, int32 castWithinMs)
{
    Heal const* begin = nullptr;
    Heal const* end = nullptr;
    if (!HealsFor(botAI->GetBot()->getClass(), dreamer, begin, end))
        return false;

    for (Heal const* heal = begin; heal != end; ++heal)
    {
        if (heal->keep)
            if (Aura* hot = botAI->GetAura(heal->spell, target, true))
                if (hot->GetStackAmount() >= heal->keep && hot->GetDuration() > HOT_REFRESH_MS)
                    continue;

        if (CastMs(botAI, heal->spell) > castWithinMs)
            continue;

        Unit* on = heal->viaPet && pet ? pet : target;
        if (!botAI->CanCastSpell(heal->spell, on) || !botAI->CastSpell(heal->spell, on))
            continue;

        if (on == pet)
            botAI->MarkHealAhead();
        return true;
    }

    return false;
}
}

Position const* IccVdWalkAction::WalkInFlight()
{
    if (!walking || !bot->isMoving() || !BookedOnWalkSpot())
        return nullptr;

    return &walkSpot;
}

bool IccVdWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!interrupt)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    if (walking && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS && BookedOnWalkSpot())
        AI_VALUE(LastMovement&, "last movement").clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, priority);
}

bool IccVdWalkAction::BookedOnWalkSpot()
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return std::fabs(last.lastMoveShort.GetPositionX() - walkSpot.GetPositionX()) <= WALK_SPOT_TOLERANCE &&
           std::fabs(last.lastMoveShort.GetPositionY() - walkSpot.GetPositionY()) <= WALK_SPOT_TOLERANCE;
}

bool IccValithriaDodgeAction::Execute(Event /*event*/)
{
    if (!IsVdInDanger(botAI))
    {
        DropWalk();
        return false;
    }

    if (WalkInFlight())
        return true;

    Position spot;
    if (!FindVdDodgeSpot(botAI, spot))
        return false;

    return WalkTo(spot, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccValithriaKiteAction::Execute(Event /*event*/)
{
    Position leg;
    if (!GetVdKiteLeg(botAI, leg))
    {
        DropWalk();
        return false;
    }

    if (IsVdNitroDue(botAI))
    {
        // drop the cast before the boots, they refuse a casting bot
        if (bot->IsNonMeleeSpellCast(false))
            bot->InterruptNonMeleeSpells(true);
        EncounterHelpers::UseNitroBoosts(bot);
    }

    Position const* inFlight = WalkInFlight();
    bool const walking = (inFlight && inFlight->GetExactDist2d(leg) <= REAIM) ||
                         WalkTo(leg, MovementPriority::MOVEMENT_FORCED, true);
    if (Player* self = GetVdKiteSelfHeal(botAI))
        CastHeals(botAI, self, true, nullptr, 0);

    return walking;
}

bool IccValithriaDreamAction::Execute(Event /*event*/)
{
    Position dest;
    switch (GetVdFlight(botAI, dest))
    {
        case VdFlight::Land:
            flying = false;
            return Land();
        case VdFlight::None:
        case VdFlight::Hover:
            flying = false;
            return false;
        case VdFlight::Approach:
            FlyTo(dest);
            return true;
        default:
            return FlyTo(dest);
    }
}

bool IccValithriaDreamAction::FlyTo(Position const& dest)
{
    if (bot->GetExactDist(dest) <= FLIGHT_ARRIVE)
    {
        flying = false;
        return false;
    }

    if (flying && bot->isMoving() && flightGoal.GetExactDist(dest) <= REAIM)
        return true;

    if (bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    bot->AddUnitMovementFlag(MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_DISABLE_GRAVITY | MOVEMENTFLAG_FLYING);

    MotionMaster* mm = bot->GetMotionMaster();
    mm->Clear(false);
    mm->MovePoint(0, dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
                  /*generatePath*/ false, /*forceDestination*/ true);
    bot->SendMovementFlagUpdate();

    flying = true;
    flightGoal = dest;
    float const speed = std::max(bot->GetSpeed(MOVE_FLIGHT), 1.0f);
    float const delay = std::min(IN_MILLISECONDS * bot->GetExactDist(dest) / speed,
                                 static_cast<float>(sPlayerbotAIConfig.MaxWaitForMove));
    AI_VALUE(LastMovement&, "last movement")
        .Set(bot->GetMapId(), dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), bot->GetOrientation(),
             MovementPriority::MOVEMENT_FORCED);
    SetNextMovementDelay(delay, MovementPriority::MOVEMENT_FORCED);
    if (RaidObs::Active())
        RaidObs::NoteMove(bot, RaidObs::MoveKind::Point, dest.GetPositionX(), dest.GetPositionY(),
                          dest.GetPositionZ(), ObjectGuid::Empty, RaidObs::MoveOutcome::Issued,
                          RaidObs::MovePriority::Forced);
    return true;
}

bool IccValithriaDreamAction::Land()
{
    bot->RemoveUnitMovementFlag(MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_DISABLE_GRAVITY | MOVEMENTFLAG_FLYING);
    bot->SendMovementFlagUpdate();

    float const x = bot->GetPositionX();
    float const y = bot->GetPositionY();
    float const startZ = bot->GetPositionZ();
    float groundZ = startZ;
    bot->UpdateAllowedPositionZ(x, y, groundZ);
    if (startZ - groundZ <= WALK_SPOT_TOLERANCE)
        return false;

    bot->GetMotionMaster()->MoveFall();
    MovementInfo fallInfo = bot->m_movementInfo;
    bot->SetFallInformation(0, startZ);
    fallInfo.pos.Relocate(x, y, groundZ);
    bot->HandleFall(fallInfo);
    bot->SetFallInformation(0, groundZ);
    bot->RemoveUnitMovementFlag(MOVEMENTFLAG_FALLING | MOVEMENTFLAG_FALLING_FAR);
    return true;
}

bool IccValithriaPortalAction::Execute(Event /*event*/)
{
    Position spot;
    Creature* portal = nullptr;
    if (!GetVdPortalWalk(botAI, spot, portal))
    {
        DropWalk();
        return false;
    }

    if (portal && portal->IsWithinDistInMap(bot, INTERACTION_DISTANCE))
    {
        DropWalk();
        botAI->RemoveShapeshift();
        if (bot->IsNonMeleeSpellCast(false))
            bot->InterruptNonMeleeSpells(false);

        bot->StopMoving();
        portal->HandleSpellClick(bot);
        return true;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    if (portal)
        AI_VALUE(LastMovement&, "last movement").clear();

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, portal != nullptr);
}

bool IccValithriaTauntAction::Execute(Event /*event*/)
{
    Unit* add = GetVdTankTaunt(botAI);
    if (!add || !IccCastClassTaunt(bot, botAI, add))
        return false;

    AttackDirect(add);
    return true;
}

bool IccValithriaTargetAction::Execute(Event event)
{
    if (IccDirectAttackAction::Execute(event))
    {
        EndSightWalk();
        return true;
    }

    Unit* hidden = GetVdHiddenSuppresser(botAI);
    if (!hidden || !ReachCombatTo(hidden))
        return false;

    LastMovement const& last = AI_VALUE(LastMovement&, "last movement");
    sightWalkSpot.Relocate(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY(), last.lastMoveShort.GetPositionZ());
    sightWalking = true;
    return true;
}

void IccValithriaTargetAction::EndSightWalk()
{
    if (!sightWalking)
        return;

    sightWalking = false;
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!PlayerbotAI::IsRanged(bot) || !bot->isMoving() ||
        std::fabs(last.lastMoveShort.GetPositionX() - sightWalkSpot.GetPositionX()) > WALK_SPOT_TOLERANCE ||
        std::fabs(last.lastMoveShort.GetPositionY() - sightWalkSpot.GetPositionY()) > WALK_SPOT_TOLERANCE)
        return;

    last.clear();
    bot->GetMotionMaster()->Clear(false);
    bot->StopMoving();
}

bool IccValithriaSnareAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* unit = GetVdSnareTarget(botAI, spell);
    if (!unit || !spell)
        return false;

    bool const cast = botAI->CastSpell(spell, unit);
    MarkVdSnareCast(bot, unit->GetGUID(), cast);
    return cast;
}

bool IccValithriaDistractAction::Execute(Event /*event*/)
{
    Unit* zombie = GetVdDistract(botAI);
    if (!zombie || IsVdDistractOnGcd(botAI))
        return false;

    if (bot->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
        bot->InterruptSpell(CURRENT_CHANNELED_SPELL);

    if (!botAI->CastSpell("distracting shot", zombie))
        return false;

    MarkVdDistractCast(bot, zombie->GetGUID());
    return true;
}

bool IccValithriaAmplifyAction::Execute(Event /*event*/)
{
    Creature* valithria = GetVdAmplifyTarget(botAI);
    return valithria && botAI->CastSpell("amplify magic", valithria);
}

bool IccValithriaDreamAuraAction::Execute(Event /*event*/)
{
    return WantsVdDreamAura(botAI) && botAI->CastSpell("crusader aura", bot);
}

bool IccValithriaDreamMasteryAction::Execute(Event /*event*/)
{
    return WantsVdDreamMastery(botAI) && botAI->CastSpell("aura mastery", bot);
}

bool IccValithriaNovaAction::Execute(Event /*event*/)
{
    Position spot;
    switch (GetVdNova(botAI, spot))
    {
        case VdNova::Cast:
            DropWalk();
            if (bot->IsNonMeleeSpellCast(false))
                bot->InterruptNonMeleeSpells(false);

            return botAI->CastSpell("frost nova", bot) || IsVdNovaOnGcd(botAI);
        case VdNova::Walk:
        {
            if (Position const* inFlight = WalkInFlight())
                if (inFlight->GetExactDist2d(spot) <= REAIM)
                    return true;

            LastMovement& last = AI_VALUE(LastMovement&, "last movement");
            if (last.priority <= MovementPriority::MOVEMENT_COMBAT)
                last.clear();

            return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, true);
        }
        default:
            DropWalk();
            return false;
    }
}

bool IccValithriaTrapAction::Execute(Event /*event*/)
{
    Position spot;
    switch (GetVdTrap(botAI, spot))
    {
        case VdTrap::Cast:
            DropWalk();
            if (bot->IsNonMeleeSpellCast(false))
                bot->InterruptNonMeleeSpells(false);

            return botAI->CastSpell("frost trap", bot);
        case VdTrap::Walk:
        {
            if (Position const* inFlight = WalkInFlight())
                if (inFlight->GetExactDist2d(spot) <= REAIM)
                    return true;

            LastMovement& last = AI_VALUE(LastMovement&, "last movement");
            if (last.priority <= MovementPriority::MOVEMENT_COMBAT)
                last.clear();

            return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT, true);
        }
        default:
            DropWalk();
            return false;
    }
}

bool IccValithriaKiteSlowAction::Execute(Event /*event*/)
{
    Unit* zombie = nullptr;
    char const* spell = GetVdKiteSlow(botAI, zombie);
    if (!spell || !zombie)
        return false;

    std::string const name = spell;
    bool const self = name == "frost trap" || name == "disengage";
    if (name == "disengage")
        bot->SetOrientation(bot->GetAngle(zombie));

    bool const cast = botAI->CastSpell(name, self ? static_cast<Unit*>(bot) : zombie);
    MarkVdSnareCast(bot, zombie->GetGUID(), cast);
    return cast;
}

bool IccValithriaPetAction::Execute(Event /*event*/)
{
    Position spot;
    Pet* pet = GetVdPetToPark(botAI, spot);
    if (!pet)
        return false;

    ParkVdPet(pet, spot);
    return true;
}

bool IccValithriaTankStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetVdTankStand(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccValithriaRaidStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetVdRaidStand(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccValithriaRangedStandAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetVdRangedStand(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (Position const* inFlight = WalkInFlight())
        if (inFlight->GetExactDist2d(spot) <= WALK_SPOT_TOLERANCE)
            return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccValithriaVoidAction::Execute(Event /*event*/)
{
    Position spot;
    if (!GetVdVoidStep(botAI, spot))
    {
        DropWalk();
        return false;
    }

    if (WalkInFlight())
        return true;

    return WalkTo(spot, MovementPriority::MOVEMENT_COMBAT);
}

bool IccValithriaInterruptAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* archmage = GetVdInterrupt(botAI, spell);
    return archmage && spell && botAI->CastSpell(spell, archmage);
}

bool IccValithriaBurstKickAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* zombie = GetVdBurstKick(botAI, spell);
    return zombie && spell && botAI->CastSpell(spell, zombie);
}

bool IccValithriaFreedomAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* kiter = GetVdFreedom(botAI, spell);
    return kiter && spell && botAI->CastSpell(spell, kiter);
}

bool IccValithriaCastTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetVdTankDefensive(botAI, "vd.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool IccValithriaLustAction::Execute(Event /*event*/)
{
    char const* lust = GetVdLust(botAI);
    return lust && botAI->CastSpell(lust, bot);
}

bool IccValithriaGuardianSpiritAction::Execute(Event /*event*/)
{
    Creature* valithria = GetVdGuardianSpiritTarget(botAI);
    return valithria && botAI->CastSpell("guardian spirit", valithria);
}

bool IccValithriaBeaconAction::Execute(Event /*event*/)
{
    Creature* valithria = GetVdBeaconTarget(botAI);
    return valithria && botAI->CastSpell("beacon of light", valithria);
}

bool IccValithriaInnervateAction::Execute(Event /*event*/)
{
    Player* healer = GetVdInnervateTarget(botAI);
    return healer && botAI->CastSpell("innervate", healer);
}

std::vector<NextAction> IccValithriaInnervateAction::getPrerequisites()
{
    ShapeshiftForm const form = bot->GetShapeshiftForm();
    if (form == FORM_NONE || form == FORM_TREE || form == FORM_MOONKIN)
        return {};

    return {NextAction("caster form")};
}

bool IccValithriaHealAction::Execute(Event /*event*/)
{
    Unit* target = GetVdHealTarget(botAI);
    if (!target)
        return false;

    if (Player* dreamer = target->ToPlayer())
        return CastHeals(botAI, dreamer, true, nullptr, std::numeric_limits<int32>::max());

    Creature* valithria = target->ToCreature();
    if (!bot->IsWithinDistInMap(valithria, HEAL_RANGE) || !bot->IsWithinLOSInMap(valithria))
    {
        float const angle = valithria->GetAngle(bot);
        return MoveTo(bot->GetMapId(), valithria->GetPositionX() + HEAL_WALK_TO * std::cos(angle),
                      valithria->GetPositionY() + HEAL_WALK_TO * std::sin(angle), valithria->GetPositionZ(), false,
                      false, false, false, MovementPriority::MOVEMENT_COMBAT);
    }

    return CastHeal(valithria);
}

bool IccValithriaHealAction::CastHeal(Creature* valithria)
{
    Creature* pet = bot->getClass() == CLASS_PALADIN ? GetVdParkedPet(botAI) : nullptr;
    return CastHeals(botAI, valithria, false, pet, std::numeric_limits<int32>::max());
}

bool IccValithriaDreamHealAction::Execute(Event /*event*/)
{
    Player* target = nullptr;
    int32 castWithinMs = 0;
    switch (GetVdDreamHeal(botAI, target, castWithinMs))
    {
        case VdDreamHeal::Hold:
            return true;
        case VdDreamHeal::Fly:
            return CastHeals(botAI, target, true, nullptr, 0);
        case VdDreamHeal::Descent:
        {
            Aura* dream = bot->GetAura(SPELL_DREAM_STATE);
            Position landing;
            bool const down =
                GetVdFlight(botAI, landing) == VdFlight::Descend && bot->GetExactDist(landing) <= FLIGHT_ARRIVE;
            return CastHeals(botAI, target, true, nullptr, dream && down ? dream->GetDuration() : 0);
        }
        case VdDreamHeal::Heal:
        {
            if (CastHeals(botAI, target, true, nullptr, castWithinMs))
            {
                stoppedMs = 0;
                return true;
            }

            uint32 const now = getMSTime();
            if (!bot->isMoving() || DreamerHealOnGcd(botAI) ||
                (stoppedMs && getMSTimeDiff(stoppedMs, now) < STOP_RETRY_MS))
                return false;

            stoppedMs = now;
            bot->GetMotionMaster()->Clear(false);
            bot->StopMoving();
            return true;
        }
        default:
            return false;
    }
}
