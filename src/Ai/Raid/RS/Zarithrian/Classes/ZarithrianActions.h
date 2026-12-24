/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANACTIONS_H
#define PLAYERBOTS_RSZARITHRIANACTIONS_H

#include "RSMinibossRows.h"
#include "ZarithrianApproach.h"
#include "ZarithrianDefensives.h"
#include "ZarithrianPlaces.h"
#include "ZarithrianTanks.h"
#include "ZarithrianTargets.h"

class RsZarithrianPullAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs zarithrian pull";

    RsZarithrianPullAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsZarithrian::GetZarithrianPull) {}
};

class RsZarithrianTauntAction : public RsTauntAction
{
public:
    static constexpr char const* Name = "rs zarithrian taunt";

    RsZarithrianTauntAction(PlayerbotAI* botAI) : RsTauntAction(botAI, Name, &RsZarithrian::GetZarithrianTaunt) {}
};

class RsZarithrianFearAnswerAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs zarithrian fear answer";

    RsZarithrianFearAnswerAction(PlayerbotAI* botAI)
        : RsCastAction(botAI, Name, &RsZarithrian::GetZarithrianFearAnswer) {}
};

class RsZarithrianDefensiveAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs zarithrian tank defensive";

    RsZarithrianDefensiveAction(PlayerbotAI* botAI)
        : RsCastAction(botAI, Name, &RsZarithrian::GetZarithrianDefensive) {}
};

class RsZarithrianRedirectAction : public RsRedirectAction
{
public:
    static constexpr char const* Name = "rs zarithrian redirect";

    RsZarithrianRedirectAction(PlayerbotAI* botAI)
        : RsRedirectAction(botAI, Name, &RsZarithrian::GetZarithrianRedirect) {}
};

class RsZarithrianApproachAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs zarithrian approach";

    RsZarithrianApproachAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsZarithrian::GetZarithrianApproach) {}
};

class RsZarithrianStandAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs zarithrian stand";

    RsZarithrianStandAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsZarithrian::GetZarithrianStand) {}
};

class RsZarithrianYieldAction : public RsYieldAction
{
public:
    static constexpr char const* Name = "rs zarithrian yield";

    RsZarithrianYieldAction(PlayerbotAI* botAI) : RsYieldAction(botAI, Name, &RsZarithrian::GetZarithrianYield) {}
};

class RsZarithrianTargetAction : public RsTargetAction
{
public:
    static constexpr char const* Name = "rs zarithrian target";

    RsZarithrianTargetAction(PlayerbotAI* botAI) : RsTargetAction(botAI, Name, &RsZarithrian::GetZarithrianTarget) {}
};

class RsZarithrianShieldAction : public Action
{
public:
    static constexpr char const* Name = "rs zarithrian shield";

    RsZarithrianShieldAction(PlayerbotAI* botAI) : Action(botAI, Name) {}
    bool Execute(Event /*event*/) override { return RsZarithrian::WorkZarithrianShield(botAI); }
};

#endif
