/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_WARRIORTRIGGERS_H
#define PLAYERBOTS_WARRIORTRIGGERS_H

#include "GenericTriggers.h"
#include "PlayerbotAI.h"

class BattleShoutTrigger : public BuffTrigger
{
public:
    BattleShoutTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "battle shout") {}
    bool IsActive() override;
};

BUFF_TRIGGER(BattleStanceTrigger, "battle stance");
BUFF_TRIGGER(DefensiveStanceTrigger, "defensive stance");
BUFF_TRIGGER(BerserkerStanceTrigger, "berserker stance");
BUFF_TRIGGER(ShieldBlockTrigger, "shield block");
BUFF_TRIGGER(CommandingShoutTrigger, "commanding shout");
DEBUFF_TRIGGER(DisarmDebuffTrigger, "disarm");
DEBUFF_TRIGGER(SunderArmorDebuffTrigger, "sunder armor");
DEBUFF_TRIGGER(MortalStrikeDebuffTrigger, "mortal strike");
// DEBUFF_ENEMY_TRIGGER(RendDebuffOnAttackerTrigger, "rend");

class RendDebuffOnAttackerTrigger : public DebuffOnMeleeAttackerTrigger
{
public:
    RendDebuffOnAttackerTrigger(PlayerbotAI* botAI) : DebuffOnMeleeAttackerTrigger(botAI, "rend") {}
};

CAN_CAST_TRIGGER(RevengeAvailableTrigger, "revenge");
CAN_CAST_TRIGGER(OverpowerAvailableTrigger, "overpower");
CAN_CAST_TRIGGER(MortalStrikeAvailableTrigger, "mortal strike");
CAN_CAST_TRIGGER(BladestormAvailableTrigger, "bladestorm");
BUFF_TRIGGER(RampageAvailableTrigger, "rampage");
BUFF_TRIGGER_A(BloodrageBuffTrigger, "bloodrage");
CAN_CAST_TRIGGER(VictoryRushTrigger, "victory rush");
HAS_AURA_TRIGGER(SwordAndBoardTrigger, "sword and board");
SNARE_TRIGGER(ConcussionBlowTrigger, "concussion blow");
SNARE_TRIGGER(HamstringTrigger, "hamstring");
SNARE_TRIGGER(MockingBlowTrigger, "mocking blow");
SNARE_TRIGGER(ThunderClapSnareTrigger, "thunder clap");
DEBUFF_TRIGGER(ThunderClapTrigger, "thunder clap");
SNARE_TRIGGER(TauntSnareTrigger, "taunt");
SNARE_TRIGGER(InterceptSnareTrigger, "intercept");
CD_TRIGGER(InterceptCanCastTrigger, "intercept");
SNARE_TRIGGER(ShockwaveSnareTrigger, "shockwave");
DEBUFF_TRIGGER(ShockwaveTrigger, "shockwave");
BOOST_TRIGGER(DeathWishTrigger, "death wish");
BOOST_TRIGGER(RecklessnessTrigger, "recklessness");
BUFF_TRIGGER(BloodthirstBuffTrigger, "bloodthirst");
BUFF_TRIGGER(WhirlwindTrigger, "whirlwind");
BUFF_TRIGGER(BerserkerRageBuffTrigger, "berserker rage");
INTERRUPT_HEALER_TRIGGER(ShieldBashInterruptEnemyHealerSpellTrigger, "shield bash");
INTERRUPT_TRIGGER(ShieldBashInterruptSpellTrigger, "shield bash");
INTERRUPT_HEALER_TRIGGER(PummelInterruptEnemyHealerSpellTrigger, "pummel");
INTERRUPT_TRIGGER(PummelInterruptSpellTrigger, "pummel");
INTERRUPT_HEALER_TRIGGER(InterceptInterruptEnemyHealerSpellTrigger, "intercept");
INTERRUPT_TRIGGER(InterceptInterruptSpellTrigger, "intercept");
DEFLECT_TRIGGER(SpellReflectionTrigger, "spell reflection");
HAS_AURA_TRIGGER(SuddenDeathTrigger, "sudden death");
HAS_AURA_TRIGGER(SlamInstantTrigger, "slam!");
HAS_AURA_TRIGGER(TasteForBloodTrigger, "taste for blood");

class RendDebuffTrigger : public DebuffTrigger
{
public:
    RendDebuffTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "rend", 1, true) {}
};

// own Rend missing, or all its ticks already landed. A recast resets the tick timer, so casting
// any earlier throws away part of a tick
bool ShouldCastRend(PlayerbotAI* botAI, Unit* target);

class RendRefreshTrigger : public DebuffTrigger
{
public:
    RendRefreshTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "rend", 1, true) {}

    std::string const getName() override { return "rend refresh"; }
    bool IsActive() override { return ShouldCastRend(botAI, GetTarget()); }
};

// Fury goes to Battle Stance for Rend or Overpower only on a free GCD with Bloodthirst and Whirlwind
// still cooling down, so the swap never delays either by more than a GCD
class BattleStanceDanceTrigger : public Trigger
{
public:
    BattleStanceDanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, "battle stance dance") {}

    std::string const GetTargetName() override { return "current target"; }
    bool IsActive() override;
};

class InBattleStanceTrigger : public Trigger
{
public:
    InBattleStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, "in battle stance") {}

    bool IsActive() override { return bot->GetShapeshiftForm() == FORM_BATTLESTANCE; }
};

// DPS warriors are the raid's Sunder providers when no protection warrior is around, and a
// DEBUFF_TRIGGER only fires while the debuff is entirely absent, so it cannot drive the 1->5 stack
// ramp. Mirrors the conditions in CastSunderArmorAction::isUseful.
class SunderArmorStackTrigger : public Trigger
{
public:
    SunderArmorStackTrigger(PlayerbotAI* botAI) : Trigger(botAI, "sunder armor stack") {}

    std::string const GetTargetName() override { return "current target"; }
    bool IsActive() override;
};

class DemoralizingShoutTrigger : public DebuffOnBossTrigger
{
public:
    DemoralizingShoutTrigger(PlayerbotAI* botAI) : DebuffOnBossTrigger(botAI, "demoralizing shout") {}

    bool IsActive() override
    {
        return DebuffOnBossTrigger::IsActive() && !botAI->HasAura("demoralizing roar", GetTarget(), false, false) &&
               !botAI->HasAura("curse of weakness", GetTarget(), false, false) &&
               !botAI->HasAura("vindication", GetTarget(), false, false);
    }
};

class VigilanceTrigger : public BuffTrigger
{
public:
    VigilanceTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "vigilance", 5 * IN_MILLISECONDS) {}

    bool IsActive() override;
};

class ShatteringThrowTrigger : public Trigger
{
public:
    ShatteringThrowTrigger(PlayerbotAI* botAI) : Trigger(botAI, "shattering throw trigger") {}

    bool IsActive() override;
};

// class SlamTrigger : public HasAuraTrigger
// {
// public:
//     SlamTrigger(PlayerbotAI* botAI) : HasAuraTrigger(botAI, "slam!") {}
// };

#endif
