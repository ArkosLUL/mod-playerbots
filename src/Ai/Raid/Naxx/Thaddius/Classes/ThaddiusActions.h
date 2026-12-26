/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_THADDIUSACTIONS_H
#define PLAYERBOTS_THADDIUSACTIONS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "Player.h"
#include "RaidRedirectThreat.h"
#include "ThaddiusBossHelper.h"

class ThaddiusPrepullSplitAction : public MovementAction
{
public:
    static constexpr char const* Name = "thaddius prepull split";

    ThaddiusPrepullSplitAction(PlayerbotAI* botAI) : MovementAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);
    virtual bool isUseful();

private:
    ThaddiusBossHelper helper;
};

class ThaddiusAttackNearestPetAction : public AttackAction
{
public:
    static constexpr char const* Name = "thaddius attack nearest pet";

    ThaddiusAttackNearestPetAction(PlayerbotAI* botAI) : AttackAction(botAI, Name), helper(botAI) {}
    virtual bool Execute(Event event);
    virtual bool isUseful();

private:
    ThaddiusBossHelper helper;
};

class ThaddiusRedirectThreatAction : public RaidRedirectThreatAction
{
public:
    static constexpr char const* Name = "thaddius redirect threat";

    ThaddiusRedirectThreatAction(PlayerbotAI* botAI) : RaidRedirectThreatAction(botAI, Name), helper(botAI) {}

protected:
    Player* GetRedirectTank() override;
    Unit* GetThreatDumpTarget() override;

private:
    ThaddiusBossHelper helper;
};

class ThaddiusMoveToPlatformAction : public MovementAction
{
public:
    static constexpr char const* Name = "thaddius move to platform";

    ThaddiusMoveToPlatformAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    virtual bool Execute(Event event);
    virtual bool isUseful();
};

class ThaddiusMovePolarityAction : public MovementAction
{
public:
    static constexpr char const* Name = "thaddius move polarity";

    ThaddiusMovePolarityAction(PlayerbotAI* botAI) : MovementAction(botAI, Name) {}
    virtual bool Execute(Event event);
    virtual bool isUseful();
};

#endif
