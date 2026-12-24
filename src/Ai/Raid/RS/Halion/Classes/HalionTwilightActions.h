/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTWILIGHTACTIONS_H
#define PLAYERBOTS_RSHALIONTWILIGHTACTIONS_H

#include "AttackAction.h"

class RsHalionCutterAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion cutter";

    RsHalionCutterAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionConsumptionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion consumption";

    RsHalionConsumptionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionHealConsumptionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion heal consumption";

    RsHalionHealConsumptionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionP2TankPositionAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion p2 tank position";

    RsHalionP2TankPositionAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

class RsHalionP2AvoidConesAction : public AttackAction
{
public:
    static constexpr char const* Name = "rs halion p2 avoid cones";

    RsHalionP2AvoidConesAction(PlayerbotAI* botAI) : AttackAction(botAI, Name) {}
    bool Execute(Event event) override;
};

#endif
