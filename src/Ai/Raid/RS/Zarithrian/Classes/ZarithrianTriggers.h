/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSZARITHRIANTRIGGERS_H
#define PLAYERBOTS_RSZARITHRIANTRIGGERS_H

#include "RSMinibossRows.h"
#include "ZarithrianApproach.h"
#include "ZarithrianDefensives.h"
#include "ZarithrianPlaces.h"
#include "ZarithrianTanks.h"
#include "ZarithrianTargets.h"

class RsZarithrianPullTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian pull";

    RsZarithrianPullTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsZarithrian::GetZarithrianPull) {}
};

class RsZarithrianTauntTrigger : public RsTauntTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian taunt";

    RsZarithrianTauntTrigger(PlayerbotAI* botAI) : RsTauntTrigger(botAI, Name, &RsZarithrian::GetZarithrianTaunt) {}
};

class RsZarithrianFearAnswerTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian fear answer";

    RsZarithrianFearAnswerTrigger(PlayerbotAI* botAI)
        : RsCastTrigger(botAI, Name, &RsZarithrian::GetZarithrianFearAnswer) {}
};

class RsZarithrianDefensiveTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian tank defensive";

    RsZarithrianDefensiveTrigger(PlayerbotAI* botAI)
        : RsCastTrigger(botAI, Name, &RsZarithrian::GetZarithrianDefensive) {}
};

class RsZarithrianRedirectTrigger : public RsRedirectTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian redirect";

    RsZarithrianRedirectTrigger(PlayerbotAI* botAI)
        : RsRedirectTrigger(botAI, Name, &RsZarithrian::GetZarithrianRedirect) {}
};

class RsZarithrianApproachTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian approach";

    RsZarithrianApproachTrigger(PlayerbotAI* botAI)
        : RsWalkTrigger(botAI, Name, &RsZarithrian::GetZarithrianApproach) {}
};

class RsZarithrianStandTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian stand";

    RsZarithrianStandTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsZarithrian::GetZarithrianStand) {}
};

class RsZarithrianYieldTrigger : public RsYieldTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian yield";

    RsZarithrianYieldTrigger(PlayerbotAI* botAI) : RsYieldTrigger(botAI, Name, &RsZarithrian::GetZarithrianYield) {}
};

class RsZarithrianTargetTrigger : public RsTargetTrigger
{
public:
    static constexpr char const* Name = "rs zarithrian target";

    RsZarithrianTargetTrigger(PlayerbotAI* botAI) : RsTargetTrigger(botAI, Name, &RsZarithrian::GetZarithrianTarget) {}
};

class RsZarithrianShieldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs zarithrian shield";

    RsZarithrianShieldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override { return RsZarithrian::IsZarithrianShieldDue(botAI); }
};

#endif
