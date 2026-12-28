/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionActions.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "HalionAdds.h"
#include "HalionArmor.h"
#include "HalionAuras.h"
#include "HalionBuffs.h"
#include "HalionCarriers.h"
#include "HalionCovers.h"
#include "HalionCurse.h"
#include "HalionGrips.h"
#include "HalionHeals.h"
#include "HalionLust.h"
#include "HalionMana.h"
#include "HalionPortals.h"
#include "HalionPredict.h"
#include "HalionSnare.h"
#include "HalionState.h"
#include "HalionTanks.h"
#include "HalionTargets.h"
#include "HalionThreat.h"
#include "HalionWalks.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "SpellAuraEffects.h"
#include "Timer.h"
#include "WorldPacket.h"
#include "WorldSession.h"

using namespace RsHalion;

namespace
{
constexpr float WALK_SPOT_TOLERANCE = 0.5f;
constexpr uint32 WALK_STALL_MS = 500;
constexpr float NITRO_FROM = 20.0f;

bool Near(Position const& a, float x, float y)
{
    return std::fabs(a.GetPositionX() - x) <= WALK_SPOT_TOLERANCE &&
           std::fabs(a.GetPositionY() - y) <= WALK_SPOT_TOLERANCE;
}

void CancelAbilityLocks(Player* bot)
{
    std::vector<uint32> locks;
    for (AuraEffect const* effect : bot->GetAuraEffectsByType(SPELL_AURA_ALLOW_ONLY_ABILITY))
        locks.push_back(effect->GetId());

    for (uint32 const spellId : locks)
    {
        WorldPacket data(CMSG_CANCEL_AURA);
        data << spellId;
        bot->GetSession()->HandleCancelAuraOpcode(data);
    }
}
}

bool RsHalionWalkAction::WalkFor(bool (*getter)(PlayerbotAI*, Position&), MovementPriority priority, bool interrupt,
                                 bool busyWhileWalking)
{
    Position spot;
    if (!getter(botAI, spot))
    {
        walking = false;
        return false;
    }

    if (walking && bot->isMoving() && Booked(walkSpot) && Near(walkSpot, spot.GetPositionX(), spot.GetPositionY()))
        return busyWhileWalking;

    return WalkTo(spot, priority, interrupt);
}

bool RsHalionWalkAction::Booked(Position const& spot)
{
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    return Near(spot, last.lastMoveShort.GetPositionX(), last.lastMoveShort.GetPositionY());
}

bool RsHalionWalkAction::WalkTo(Position const& spot, MovementPriority priority, bool interrupt)
{
    if (bot->IsMovementPreventedByCasting())
    {
        if (!interrupt)
            return false;

        bot->InterruptNonMeleeSpells(true);
    }

    uint32 const now = getMSTime();
    LastMovement& last = AI_VALUE(LastMovement&, "last movement");
    bool const ours = walking && Booked(walkSpot);
    bool const redirect = ours && !Near(walkSpot, spot.GetPositionX(), spot.GetPositionY());
    bool const stalled = ours && !bot->isMoving() && getMSTimeDiff(walkIssuedMs, now) > WALK_STALL_MS;
    HalionMine const* mine = MineOf(bot);
    bool const sibling = !ours && mine && mine->walkBooked &&
                         Booked(Position(mine->booked.x, mine->booked.y, spot.GetPositionZ()));
    if (redirect || stalled || sibling)
        last.clear();

    walkSpot = spot;
    walking = true;
    walkIssuedMs = now;
    if (!MoveTo(bot->GetMapId(), spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), false, false, false,
                false, priority))
        return false;

    SetWalkBooked(bot, {spot.GetPositionX(), spot.GetPositionY()});
    return true;
}

bool RsHalionPortalAction::Execute(Event /*event*/)
{
    GameObject* portal = GetHalionPortal(botAI);
    if (!portal)
    {
        uint32 const form = GetHalionShift(botAI);
        return (form && RetakeForm(botAI, form)) ||
               WalkFor(&GetHalionWalk<HalionStep::Portal>, MovementPriority::MOVEMENT_FORCED, true, true);
    }

    CancelAbilityLocks(bot);
    WorldPacket data(CMSG_GAMEOBJ_USE);
    data << portal->GetGUID();
    bot->GetSession()->HandleGameObjectUseOpcode(data);
    SetPortalUsed(bot, getMSTime());
    return true;
}

bool RsHalionEscapeAction::Execute(Event /*event*/)
{
    return WalkFor(&GetHalionWalk<HalionStep::Escape>, MovementPriority::MOVEMENT_FORCED, true);
}

bool RsHalionLureAction::Execute(Event /*event*/)
{
    return WalkFor(&GetHalionWalk<HalionStep::Lure>, MovementPriority::MOVEMENT_FORCED, true);
}

bool RsHalionCarryAction::Execute(Event /*event*/)
{
    Position slot;
    bool const longRun = GetHalionStep(botAI, HalionStep::Carry, slot) && bot->GetExactDist2d(slot) > NITRO_FROM;
    bool const walked = WalkFor(&GetHalionWalk<HalionStep::Carry>, MovementPriority::MOVEMENT_FORCED, true);
    if (walked && longRun)
        EncounterHelpers::UseNitroBoosts(bot);

    return walked;
}

bool RsHalionCrossAction::Execute(Event /*event*/)
{
    return WalkFor(&GetHalionWalk<HalionStep::Cross>, MovementPriority::MOVEMENT_FORCED, true);
}

bool RsHalionBeamAction::Execute(Event /*event*/)
{
    return WalkFor(&GetHalionWalk<HalionStep::Beam>, MovementPriority::MOVEMENT_FORCED, true);
}

bool RsHalionHaltAction::Execute(Event /*event*/)
{
    bot->StopMoving();
    AI_VALUE(LastMovement&, "last movement").clear();
    return true;
}

bool RsHalionStandAction::Execute(Event /*event*/)
{
    return WalkFor(&GetHalionWalk<HalionStep::Stand>, MovementPriority::MOVEMENT_COMBAT, false);
}

bool RsHalionTargetAction::Execute(Event /*event*/)
{
    Unit* target = GetHalionTarget(botAI);
    if (!target)
        return false;

    bool const turned = AttackDirect(target);
    Unit* swing = GetHalionSwing(botAI, target);
    return (swing && bot->GetVictim() != swing && bot->Attack(swing, true)) || turned;
}

bool RsHalionTauntAction::Execute(Event /*event*/)
{
    if (HalionAreaTauntDue(botAI))
        return EncounterHelpers::CastAreaShout(botAI);

    if (Player* defended = GetHalionDefended(botAI))
        return botAI->CastSpell("righteous defense", defended);

    Unit* target = GetHalionTauntTarget(botAI);
    if (!target || !EncounterHelpers::CastClassTaunt(botAI, target))
        return false;

    AttackDirect(target);
    return true;
}

bool RsHalionGripAction::Execute(Event /*event*/)
{
    Creature* ember = GetHalionGripTarget(botAI);
    return ember && botAI->CastSpell("death grip", ember);
}

Player* RsHalionRedirectAction::GetRedirectTank() { return GetHalionRedirectTank(botAI); }

Unit* RsHalionRedirectAction::GetThreatDumpTarget() { return GetHalionRedirectDump(botAI); }

bool RsHalionPullAction::Execute(Event /*event*/)
{
    std::vector<char const*> spells;
    Creature* inferno = GetHalionPull(botAI, spells);
    return std::any_of(spells.begin(), spells.end(),
                       [&](char const* spell) { return botAI->CastSpell(spell, inferno); });
}

bool RsHalionDispelAction::Execute(Event /*event*/)
{
    Player* carrier = GetHalionDispelTarget(botAI);
    char const* spell = HalionDispelName(bot);
    return carrier && spell && botAI->CastSpell(spell, carrier);
}

bool RsHalionLustAction::Execute(Event /*event*/)
{
    char const* name = GetHalionLust(botAI);
    return name && botAI->CastSpell(name, bot);
}

bool RsHalionTankDefensiveAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetHalionTankDefensive(botAI, "hal.defensive");
    return spellId && botAI->CastSpell(spellId, bot);
}

bool RsHalionExternalAction::Execute(Event /*event*/)
{
    std::string spell;
    Player* tank = GetHalionExternalTarget(botAI, spell);
    return tank && botAI->CanCastSpell(spell, tank) && botAI->CastSpell(spell, tank);
}

bool RsHalionPreHealAction::Execute(Event /*event*/)
{
    std::string spell;
    Player* tank = GetHalionPreHealTarget(botAI, spell);
    return tank && botAI->CastSpell(spell, tank);
}

bool RsHalionRaidCoverAction::Execute(Event /*event*/)
{
    RaidCover const cover = GetHalionRaidCover(botAI);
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

bool RsHalionFreedomAction::Execute(Event /*event*/)
{
    Player* snared = GetHalionFreedomTarget(botAI);
    return snared && botAI->CastSpell("hand of freedom", snared);
}

bool RsHalionShiftAction::Execute(Event /*event*/)
{
    uint32 const spellId = GetHalionShift(botAI);
    return spellId && RetakeForm(botAI, spellId);
}

bool RsHalionAuraAction::Execute(Event /*event*/)
{
    char const* aura = GetHalionAura(botAI);
    return aura && botAI->DoSpecificAction(aura, Event(), true);
}

bool RsHalionHoldAction::Execute(Event /*event*/)
{
    Creature* dragon = GetHalionHeldDragon(botAI);
    if (!dragon)
        return false;

    bool const stopped = EncounterHelpers::StopAttackingAndChanneling(bot);
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || (target != dragon && !IsHalionAiming(botAI)))
        return stopped;

    context->GetValue<Unit*>("current target")->Set(nullptr);
    return true;
}

bool RsHalionSpikeHealAction::Execute(Event /*event*/)
{
    PredictiveHealing::SpikeAnswer answer;
    Player* tank = GetHalionSpikeHeal(botAI, answer);
    if (!tank || !CastHalionSpikeHeal(botAI, answer, tank))
        return false;

    NoteHalionSpikeHeal(bot, answer);
    return true;
}

bool RsHalionSelfHealAction::Execute(Event /*event*/)
{
    std::string spell;
    return GetHalionSelfHeal(botAI, spell) && botAI->CastSpell(spell, bot);
}

bool RsHalionTankBuffAction::Execute(Event /*event*/)
{
    std::string spell;
    Player* tank = GetHalionTankBuff(botAI, spell);
    return tank && botAI->CastSpell(spell, tank);
}

bool RsHalionDecayAction::Execute(Event /*event*/)
{
    uint32 spellId = 0;
    Position spot;
    if (!GetHalionDecay(botAI, spellId, spot))
        return false;

    float const x = spot.GetPositionX();
    float const y = spot.GetPositionY();
    float const z = spot.GetPositionZ();
    return botAI->CanCastSpell(spellId, x, y, z) && botAI->CastSpell(spellId, x, y, z);
}

bool RsHalionExposeAction::Execute(Event /*event*/)
{
    Creature* dragon = GetHalionExposeTarget(botAI);
    return dragon && botAI->CanCastSpell("expose armor", dragon) && botAI->CastSpell("expose armor", dragon);
}

bool RsHalionCurseAction::Execute(Event /*event*/)
{
    Creature* dragon = GetHalionCurseTarget(botAI);
    return dragon && botAI->CanCastSpell("curse of weakness", dragon) && botAI->CastSpell("curse of weakness", dragon);
}

bool RsHalionHealAheadAction::Execute(Event /*event*/)
{
    PredictiveHealing::HealAhead plan;
    bool hold = false;
    Player* target = GetHalionHealAhead(botAI, plan, hold);
    if (!target || hold)
        return target != nullptr;

    if (!PredictiveHealing::CastAhead(botAI, plan, target))
        return false;

    NoteHalionHealAhead(bot, plan);
    return true;
}

bool RsHalionGroupHealAction::Execute(Event /*event*/)
{
    std::string spell;
    Player* centre = GetHalionGroupHeal(botAI, spell);
    return centre && botAI->CastSpell(spell, centre);
}

bool RsHalionChainHealAction::Execute(Event /*event*/)
{
    std::string spell;
    Player* target = GetHalionChainHeal(botAI, spell);
    return target && botAI->CastSpell(spell, target);
}

bool RsHalionInnervateAction::Execute(Event /*event*/)
{
    Player* healer = GetHalionInnervateTarget(botAI);
    return healer && botAI->CastSpell("innervate", healer);
}

bool RsHalionRealmHealAction::Execute(Event /*event*/)
{
    Player* target = GetHalionRealmHealTarget(botAI);
    return target && CastRaidThroughputHeal(botAI, target);
}
