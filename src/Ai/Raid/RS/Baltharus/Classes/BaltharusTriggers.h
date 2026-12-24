/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSTRIGGERS_H
#define PLAYERBOTS_RSBALTHARUSTRIGGERS_H

#include "BaltharusDefensives.h"
#include "BaltharusPlaces.h"
#include "BaltharusTanks.h"
#include "BaltharusTargets.h"
#include "RSMinibossRows.h"

class RsBaltharusTauntTrigger : public RsTauntTrigger
{
public:
    static constexpr char const* Name = "rs baltharus taunt";

    RsBaltharusTauntTrigger(PlayerbotAI* botAI) : RsTauntTrigger(botAI, Name, &RsBaltharus::GetBaltharusTaunt) {}
};

class RsBaltharusDefensiveTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs baltharus tank defensive";

    RsBaltharusDefensiveTrigger(PlayerbotAI* botAI)
        : RsCastTrigger(botAI, Name, &RsBaltharus::GetBaltharusDefensive) {}
};

class RsBaltharusRunTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs baltharus brand run";

    RsBaltharusRunTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsBaltharus::GetBaltharusRun) {}
};

class RsBaltharusStandTrigger : public RsWalkTrigger
{
public:
    static constexpr char const* Name = "rs baltharus stand";

    RsBaltharusStandTrigger(PlayerbotAI* botAI) : RsWalkTrigger(botAI, Name, &RsBaltharus::GetBaltharusStand) {}
};

class RsBaltharusYieldTrigger : public RsYieldTrigger
{
public:
    static constexpr char const* Name = "rs baltharus yield";

    RsBaltharusYieldTrigger(PlayerbotAI* botAI) : RsYieldTrigger(botAI, Name, &RsBaltharus::GetBaltharusYield) {}
};

class RsBaltharusTankHotTrigger : public RsCastTrigger
{
public:
    static constexpr char const* Name = "rs baltharus tank hot";

    RsBaltharusTankHotTrigger(PlayerbotAI* botAI) : RsCastTrigger(botAI, Name, &RsBaltharus::GetBaltharusTankHot) {}
};

class RsBaltharusTargetTrigger : public RsTargetTrigger
{
public:
    static constexpr char const* Name = "rs baltharus target";

    RsBaltharusTargetTrigger(PlayerbotAI* botAI) : RsTargetTrigger(botAI, Name, &RsBaltharus::GetBaltharusTarget) {}
};

class RsBaltharusMeleeFlankTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs baltharus melee flank";

    RsBaltharusMeleeFlankTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override { return RsBaltharus::IsBaltharusFrontMelee(botAI); }
};

#endif
