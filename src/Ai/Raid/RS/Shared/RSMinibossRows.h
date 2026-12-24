/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSMINIBOSSROWS_H
#define PLAYERBOTS_RSMINIBOSSROWS_H

#include <string>

#include "Action.h"
#include "MovementActions.h"
#include "Multiplier.h"
#include "Position.h"
#include "RSMiniboss.h"
#include "RaidDefensive.h"
#include "RaidDirectTargeting.h"
#include "RaidEncounterRules.h"
#include "RaidRedirectThreat.h"
#include "RaidSplash.h"
#include "Trigger.h"

class Creature;
class Player;
class PlayerbotAI;
class Unit;

struct RsCast
{
    Unit* target = nullptr;
    std::string spell;
    uint32 spellId = 0;
    bool cutsCast = false;
};

struct RsRedirect
{
    Player* tank = nullptr;
    Unit* dump = nullptr;
};

struct RsYield
{
    Creature* unit = nullptr;
    bool area = false;
};

using RsWalkFn = bool (*)(PlayerbotAI*, RsMiniboss::Walk&);
using RsResolver = Unit* (*)(PlayerbotAI*);
using RsTauntFn = Creature* (*)(PlayerbotAI*);
using RsCastFn = bool (*)(PlayerbotAI*, RsCast&);
using RsCoverFn = RaidCover (*)(PlayerbotAI*);
using RsRedirectFn = bool (*)(PlayerbotAI*, RsRedirect&);
using RsYieldFn = bool (*)(PlayerbotAI*, RsYield&);

constexpr RaidEncounterRules::FamilyMask RS_TARGET_PICKERS =
    RaidEncounterRules::Family::DpsAssist | RaidEncounterRules::Family::TankAssist |
    RaidEncounterRules::Family::DpsAoe | RaidEncounterRules::Family::AggressiveTarget |
    RaidEncounterRules::Family::AttackAnything | RaidEncounterRules::Family::AttackLeastHp |
    RaidEncounterRules::Family::AttackRti;

template <RsResolver Resolve>
bool RsResolverPicks(PlayerbotAI* botAI)
{
    return Resolve(botAI) != nullptr;
}

class RsWalkTrigger : public Trigger
{
public:
    RsWalkTrigger(PlayerbotAI* botAI, std::string const name, RsWalkFn walk) : Trigger(botAI, name), _walk(walk) {}
    bool IsActive() override;

private:
    RsWalkFn _walk;
};

class RsWalkAction : public MovementAction
{
public:
    RsWalkAction(PlayerbotAI* botAI, std::string const name, RsWalkFn walk)
        : MovementAction(botAI, name), _walk(walk) {}
    bool Execute(Event event) override;

private:
    bool Booked();

    RsWalkFn _walk;
    Position _spot;
    uint32 _issuedMs = 0;
    bool _walking = false;
};

class RsTargetTrigger : public Trigger
{
public:
    RsTargetTrigger(PlayerbotAI* botAI, std::string const name, RsResolver resolve)
        : Trigger(botAI, name), _resolve(resolve) {}
    bool IsActive() override;

private:
    RsResolver _resolve;
};

class RsTargetAction : public RaidDirectAttackAction
{
public:
    RsTargetAction(PlayerbotAI* botAI, std::string const name, RsResolver resolve)
        : RaidDirectAttackAction(botAI, name), _resolve(resolve) {}
    bool Execute(Event event) override;

private:
    RsResolver _resolve;
};

class RsTauntTrigger : public Trigger
{
public:
    RsTauntTrigger(PlayerbotAI* botAI, std::string const name, RsTauntFn taunt) : Trigger(botAI, name), _taunt(taunt) {}
    bool IsActive() override;

private:
    RsTauntFn _taunt;
};

class RsTauntAction : public RaidDirectAttackAction
{
public:
    RsTauntAction(PlayerbotAI* botAI, std::string const name, RsTauntFn taunt)
        : RaidDirectAttackAction(botAI, name), _taunt(taunt) {}
    bool Execute(Event event) override;

private:
    RsTauntFn _taunt;
};

class RsCastTrigger : public Trigger
{
public:
    RsCastTrigger(PlayerbotAI* botAI, std::string const name, RsCastFn cast) : Trigger(botAI, name), _cast(cast) {}
    bool IsActive() override;

private:
    RsCastFn _cast;
};

class RsCastAction : public Action
{
public:
    RsCastAction(PlayerbotAI* botAI, std::string const name, RsCastFn cast) : Action(botAI, name), _cast(cast) {}
    bool Execute(Event event) override;

private:
    RsCastFn _cast;
};

class RsCoverTrigger : public Trigger
{
public:
    RsCoverTrigger(PlayerbotAI* botAI, std::string const name, RsCoverFn cover) : Trigger(botAI, name), _cover(cover) {}
    bool IsActive() override;

private:
    RsCoverFn _cover;
};

class RsCoverAction : public Action
{
public:
    RsCoverAction(PlayerbotAI* botAI, std::string const name, RsCoverFn cover) : Action(botAI, name), _cover(cover) {}
    bool Execute(Event event) override;

private:
    RsCoverFn _cover;
};

class RsRedirectTrigger : public Trigger
{
public:
    RsRedirectTrigger(PlayerbotAI* botAI, std::string const name, RsRedirectFn redirect)
        : Trigger(botAI, name), _redirect(redirect) {}
    bool IsActive() override;

private:
    RsRedirectFn _redirect;
};

class RsRedirectAction : public RaidRedirectThreatAction
{
public:
    RsRedirectAction(PlayerbotAI* botAI, std::string const name, RsRedirectFn redirect)
        : RaidRedirectThreatAction(botAI, name), _redirect(redirect) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;

private:
    RsRedirectFn _redirect;
};

class RsYieldTrigger : public Trigger
{
public:
    RsYieldTrigger(PlayerbotAI* botAI, std::string const name, RsYieldFn yield) : Trigger(botAI, name), _yield(yield) {}
    bool IsActive() override;

private:
    RsYieldFn _yield;
};

class RsYieldAction : public Action
{
public:
    RsYieldAction(PlayerbotAI* botAI, std::string const name, RsYieldFn yield) : Action(botAI, name), _yield(yield) {}
    bool Execute(Event event) override;

private:
    RsYieldFn _yield;
};

class RsYieldMultiplier : public Multiplier
{
public:
    RsYieldMultiplier(PlayerbotAI* botAI, std::string const name, RsYieldFn yield)
        : Multiplier(botAI, name), _yield(yield) {}
    float GetValue(Action* action) override;

private:
    RsYieldFn _yield;
    RaidSplashCache _splash;
};

#endif
