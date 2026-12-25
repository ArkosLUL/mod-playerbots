/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DeathwhisperActions.h"

#include <algorithm>
#include <string>
#include <string_view>

#include "DeathwhisperBrake.h"
#include "DeathwhisperCleave.h"
#include "DeathwhisperDefensives.h"
#include "DeathwhisperDominateMind.h"
#include "DeathwhisperHazards.h"
#include "DeathwhisperHealers.h"
#include "DeathwhisperInterrupts.h"
#include "DeathwhisperKite.h"
#include "DeathwhisperPlatform.h"
#include "DeathwhisperPurge.h"
#include "DeathwhisperSalvation.h"
#include "DeathwhisperShadeEscape.h"
#include "DeathwhisperStuns.h"
#include "DeathwhisperThreatDrop.h"
#include "DeathwhisperWaves.h"
#include "EncounterHelpers.h"
#include "RaidCombatHelpers.h"
#include "ICCSharedHelpers.h"
#include "LastMovementValue.h"
#include "Pet.h"
#include "Playerbots.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace IccDeathwhisper;

namespace
{
constexpr uint32 LDW_STALL_MS = 500;
constexpr float LDW_CC_STANDOFF = 3.0f;
constexpr float LDW_WALK_BOOKED = 1.0f;
constexpr float LDW_NITRO_LEG = 10.0f;
constexpr float LDW_KITE_BOOKED = 3.0f;
constexpr float LDW_TRAP_ARRIVED = 2.5f;
}

bool IccDeathwhisperDodgeAction::Dodge(std::vector<LdwHazard> const& hazards, LdwHazardKind kind)
{
    if (hazards.empty())
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > LDW_STALL_MS)
        last.clear();

    auto outsideAll = [&hazards](float x, float y)
    {
        return std::none_of(hazards.begin(), hazards.end(), [x, y](LdwHazard const& hazard)
                            { return hazard.pos.GetExactDist2d(x, y) < hazard.trigger; });
    };

    Creature* shade = kind == LdwHazardKind::Shade ? LdwShadeChasing(botAI) : nullptr;
    bool const walking = bot->isMoving() && last.msTime && last.priority == MovementPriority::MOVEMENT_FORCED;
    Position const booked(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY(), last.lastMoveShort.GetPositionZ());
    if (walking &&
        (shade ? LdwShadeEscapeHolds(bot, shade, hazards, booked) : outsideAll(booked.GetPositionX(), booked.GetPositionY())))
        return true;

    Position spot = shade ? FindLdwShadeEscape(bot, shade, hazards) : Position();
    if (LdwIsEmpty(spot))
        spot = FindLdwDodgeSpot(bot, AI_VALUE(Unit*, "current target"), hazards, kind);
    if (LdwIsEmpty(spot))
        return false;

    if ((kind == LdwHazardKind::Shade || kind == LdwHazardKind::Blast || kind == LdwHazardKind::Deformed) &&
        bot->IsMovementPreventedByCasting())
        bot->InterruptNonMeleeSpells(true);

    if (shade && LdwShadeNitroDue(bot) && bot->GetExactDist2d(spot) >= LDW_NITRO_LEG &&
        EncounterHelpers::UseNitroBoosts(bot))
        RaidObs::Note(bot, "ldw.nitro", "shade");

    last.clear();
    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_FORCED, true);
}

bool IccDarkReckoningAction::Execute(Event /*event*/)
{
    return Dodge(LdwDarkReckoningHazards(botAI), LdwHazardKind::DarkReckoning);
}

bool IccLadyDeathwhisperDodgeAction::Execute(Event /*event*/)
{
    LdwHazardKind const kind = LdwDodgeKind(botAI);
    if (kind == LdwHazardKind::None)
        return false;

    return Dodge(LdwHazardsFor(botAI), kind);
}

bool IccLadyDeathwhisperCleaveAction::Execute(Event /*event*/)
{
    Position spot;
    if (!LdwCleaveWalk(botAI, spot))
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > LDW_STALL_MS)
        last.clear();

    if (bot->isMoving() && last.msTime && spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_WALK_BOOKED)
        return true;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperHealerAction::Execute(Event /*event*/)
{
    Position spot;
    if (!LdwHealerWalk(botAI, spot))
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > LDW_STALL_MS)
        last.clear();

    if (bot->isMoving() && last.msTime && spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_WALK_BOOKED)
        return true;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperDoorAction::Execute(Event /*event*/)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    Position spot;
    if (!LdwDoorWalk(botAI, spot))
    {
        if (!LdwDoorWalkStale(botAI))
            return false;

        last.clear();
        bot->StopMoving();
        RaidObs::Note(bot, "ldw.release", "stand");
        return true;
    }

    if (bot->isMoving() && last.msTime && spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_DOOR_ARRIVED)
        return true;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperCenterAction::Execute(Event /*event*/)
{
    Position spot;
    if (!LdwCenterWalk(botAI, spot))
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (bot->isMoving() && last.msTime && spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_DOOR_ARRIVED)
        return true;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperPurgeAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Creature* add = LdwPurgeDuty(botAI, spell);
    return add && spell && botAI->CastSpell(spell, add);
}

bool IccLadyDeathwhisperVolleyCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetLdwVolleyCover(botAI);
    uint32 const spellId = RaidCoverSpellId(botAI, cover);
    if (!spellId)
        return false;

    if (bot->IsNonMeleeSpellCast(false))
        bot->InterruptNonMeleeSpells(false);

    if (IsRaidCoverChannel(cover) && bot->isMoving())
        bot->StopMoving();

    if (!botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, cover);
    return true;
}

bool IccLadyDeathwhisperRedirectAction::Execute(Event event)
{
    Player* tank = nullptr;
    Unit* add = LdwMisdirectDuty(botAI, tank);
    if (!add)
        return RaidRedirectThreatAction::Execute(event);

    if (bot->HasAura(SPELL_MISDIRECTION_PROC))
        return botAI->CanCastSpell("steady shot", add) && botAI->CastSpell("steady shot", add);

    if (bot->HasAura(SPELL_LDW_MISDIRECTION) || CurrentTarget(botAI) != add)
        return false;

    Spell* autoShot = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    if (autoShot && autoShot->m_targets.GetUnitTargetGUID() != add->GetGUID())
        bot->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);

    return botAI->CanCastSpell("misdirection", tank) && botAI->CastSpell("misdirection", tank);
}

bool IccLadyDeathwhisperFrostboltAction::Execute(Event /*event*/)
{
    Creature* boss = LdwBoss(botAI);
    char const* interrupt = boss ? LdwReadyInterrupt(bot, boss) : nullptr;
    return interrupt && botAI->CastSpell(interrupt, boss);
}

bool IccLadyDeathwhisperBoltKickAction::Execute(Event /*event*/)
{
    Creature* add = LdwBoltKickDuty(botAI);
    char const* interrupt = add ? LdwReadyInterrupt(bot, add) : nullptr;
    return interrupt && botAI->CastSpell(interrupt, add);
}

bool IccLadyDeathwhisperDefensiveAction::Execute(Event /*event*/)
{
    uint32 const defensive = LdwTankDefensive(botAI);
    return defensive && botAI->CastSpell(defensive, bot);
}

bool IccLadyDeathwhisperDominateMindAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    bool waiting = false;
    Unit* victim = LdwCcDuty(botAI, spell, waiting);
    if (!victim || !spell)
        return false;

    uint32 const spellId = AI_VALUE2(uint32, "spell id", spell);
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return false;

    float const range = bot->GetSpellMaxRangeForTarget(victim, info);
    if (!bot->IsWithinCombatRange(victim, range) || !bot->IsWithinLOSInMap(victim))
        return MoveTo(victim, std::max(range - LDW_CC_STANDOFF, 1.0f), MovementPriority::MOVEMENT_COMBAT);

    if (waiting)
        return false;

    LdwLeaveFormFor(botAI, spell);
    return botAI->CastSpell(spell, victim);
}

bool IccLadyDeathwhisperKiteAction::Execute(Event /*event*/)
{
    Creature* add = LdwDeformedOn(botAI);
    if (!add)
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > LDW_STALL_MS)
        last.clear();

    if (bot->isMoving() && last.msTime &&
        add->GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) > add->GetMeleeRange(bot) + LDW_KITE_BOOKED)
        return true;

    Position const spot = FindLdwKiteSpot(botAI);
    if (LdwIsEmpty(spot))
        return false;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperPlatformAction::Execute(Event /*event*/)
{
    Position spot;
    if (!LdwPlatformWalk(botAI, spot))
        return false;

    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    if (!bot->isMoving() && last.msTime && getMSTimeDiff(last.msTime, getMSTime()) > LDW_STALL_MS)
        last.clear();

    if (bot->isMoving() && last.msTime && spot.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_WALK_BOOKED)
        return true;

    return MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                  false, MovementPriority::MOVEMENT_COMBAT);
}

bool IccLadyDeathwhisperFrostTrapAction::Execute(Event /*event*/)
{
    if (!LdwFrostTrapDue(botAI))
        return false;

    if (bot->GetExactDist2d(LDW_FROST_TRAP_SPOT) > LDW_TRAP_ARRIVED)
    {
        LastMovement& last = AI_VALUE(LastMovement&, "last movement");
        if (bot->isMoving() && last.msTime &&
            LDW_FROST_TRAP_SPOT.GetExactDist2d(last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY()) <= LDW_WALK_BOOKED)
            return true;

        return MoveTo(bot->GetMapId(), LDW_FROST_TRAP_SPOT.GetPositionX(), LDW_FROST_TRAP_SPOT.GetPositionY(),
                      LDW_FROST_TRAP_SPOT.GetPositionZ(), false, false, false, false, MovementPriority::MOVEMENT_COMBAT);
    }

    if (bot->isMoving())
        bot->StopMoving();

    return botAI->CastSpell(SPELL_LDW_FROST_TRAP, bot);
}

bool IccLadyDeathwhisperBlastCoverAction::Execute(Event /*event*/)
{
    uint32 const spellId = RaidCoverSpellId(botAI, RaidCover::DivineSacrifice);
    if (!spellId || !botAI->CastSpell(spellId, bot))
        return false;

    FinishRaidCover(botAI, RaidCover::DivineSacrifice);
    RaidObs::Note(bot, "ldw.sacrifice", "blast");
    return true;
}

bool IccLadyDeathwhisperTakeoverAction::Execute(Event /*event*/)
{
    char const* name = LdwTakeoverCooldown(botAI);
    if (!name)
        return false;

    Unit* target = std::string(name) == "dancing rune weapon" ? static_cast<Unit*>(LdwBoss(botAI)) : bot;
    return target && botAI->CastSpell(name, target);
}

bool IccLadyDeathwhisperPickupNitroAction::Execute(Event /*event*/)
{
    Creature* boss = LdwBoss(botAI);
    if (!boss || !LdwPickupNitroDue(botAI) || !EncounterHelpers::UseNitroBoosts(bot))
        return false;

    RaidObs::Note(bot, "ldw.nitro", "pickup " + std::to_string(static_cast<int32>(bot->GetExactDist2d(boss))));
    return true;
}

bool IccLadyDeathwhisperCapSwapAction::Execute(Event /*event*/)
{
    if (!LdwSwingCapped(botAI))
        return false;

    Unit* swing = bot->GetVictim();
    bot->AttackStop();
    Unit* pick = LdwTarget(botAI);
    if (pick && pick != swing)
        Attack(pick);

    RaidObs::Note(bot, "ldw.capswap", pick && pick != swing ? "swap" : "stop");
    return true;
}

bool IccLadyDeathwhisperThreatDropAction::Execute(Event /*event*/)
{
    char const* spell = LdwThreatDrop(botAI);
    if (!spell || !botAI->CastSpell(spell, bot))
        return false;

    RaidObs::Note(bot, "ldw.drop", spell);
    return true;
}

bool IccLadyDeathwhisperSecondTauntAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Unit* target = LdwSecondTaunt(botAI, spell);
    if (!target || !botAI->CastSpell(spell, target))
        return false;

    RaidObs::Note(bot, "ldw.taunt2", spell);
    return true;
}

bool IccLadyDeathwhisperStunAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Creature* add = LdwStunDuty(botAI, spell);
    if (!add || !spell)
        return false;

    if (std::string_view(spell) != LDW_INTIMIDATION)
        return botAI->CastSpell(spell, add);

    Pet* pet = bot->GetPet();
    if (!pet)
        return false;

    EncounterHelpers::CommandPetAttack(pet, add);
    return botAI->CastSpell(spell, bot);
}

bool IccLadyDeathwhisperSalvationAction::Execute(Event /*event*/)
{
    Player* target = LdwSalvationDuty(botAI);
    return target && botAI->CastSpell("hand of salvation", target);
}

bool IccLadyDeathwhisperSnareAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Creature* add = LdwSnareDuty(botAI, spell);
    return add && spell && botAI->CastSpell(spell, add);
}

bool IccLadyDeathwhisperShadeFreeAction::Execute(Event /*event*/)
{
    char const* spell = nullptr;
    Player* target = LdwShadeFreeDuty(botAI, spell);
    return target && spell && botAI->CastSpell(spell, target);
}

bool IccLadyDeathwhisperShadeEscapeAction::Execute(Event /*event*/)
{
    char const* spell = LdwShadeEscapeSpell(botAI);
    if (!spell || !botAI->CastSpell(spell, bot))
        return false;

    if (std::string(spell) == "ice block")
        LdwNoteIceBlock(bot);

    RaidObs::Note(bot, "ldw.escape", spell);
    return true;
}

bool IccLadyDeathwhisperTargetAction::Execute(Event event)
{
    Unit* target = LdwTarget(botAI);
    if (!LdwPetIntimidating(bot) && !LdwPetHeld(botAI, target))
        return IccDirectAttackAction::Execute(event);

    return target && AI_VALUE(Unit*, "current target") != target && Attack(target);
}

bool IccLadyDeathwhisperPushStopAction::Execute(Event /*event*/) { return LdwStopPush(botAI); }

bool IccLadyDeathwhisperSplashStopAction::Execute(Event /*event*/) { return LdwStopSplash(botAI); }

bool IccLadyDeathwhisperHealFirstAction::Execute(Event /*event*/)
{
    Player* target = LdwHealFirst(botAI);
    return target && CastRaidThroughputHeal(botAI, target);
}

bool IccLadyDeathwhisperTauntAction::Execute(Event /*event*/)
{
    Unit* target = LdwLooseAddToTaunt(botAI);
    if (!target && LdwSwapTaunt(botAI))
        target = LdwBoss(botAI);

    if (!target || !IccCastClassTaunt(bot, botAI, target))
        return false;

    AttackDirect(target);
    return true;
}
