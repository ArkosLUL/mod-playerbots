/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSBALTHARUSACTIONS_H
#define PLAYERBOTS_RSBALTHARUSACTIONS_H

#include "BaltharusDefensives.h"
#include "BaltharusPlaces.h"
#include "BaltharusTanks.h"
#include "BaltharusTargets.h"
#include "RSMinibossRows.h"

class RsBaltharusTauntAction : public RsTauntAction
{
public:
    static constexpr char const* Name = "rs baltharus taunt";

    RsBaltharusTauntAction(PlayerbotAI* botAI) : RsTauntAction(botAI, Name, &RsBaltharus::GetBaltharusTaunt) {}
};

class RsBaltharusDefensiveAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs baltharus tank defensive";

    RsBaltharusDefensiveAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsBaltharus::GetBaltharusDefensive) {}
};

class RsBaltharusRunAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs baltharus brand run";

    RsBaltharusRunAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsBaltharus::GetBaltharusRun) {}
};

class RsBaltharusStandAction : public RsWalkAction
{
public:
    static constexpr char const* Name = "rs baltharus stand";

    RsBaltharusStandAction(PlayerbotAI* botAI) : RsWalkAction(botAI, Name, &RsBaltharus::GetBaltharusStand) {}
};

class RsBaltharusYieldAction : public RsYieldAction
{
public:
    static constexpr char const* Name = "rs baltharus yield";

    RsBaltharusYieldAction(PlayerbotAI* botAI) : RsYieldAction(botAI, Name, &RsBaltharus::GetBaltharusYield) {}
};

class RsBaltharusTankHotAction : public RsCastAction
{
public:
    static constexpr char const* Name = "rs baltharus tank hot";

    RsBaltharusTankHotAction(PlayerbotAI* botAI) : RsCastAction(botAI, Name, &RsBaltharus::GetBaltharusTankHot) {}
};

class RsBaltharusTargetAction : public RsTargetAction
{
public:
    static constexpr char const* Name = "rs baltharus target";

    RsBaltharusTargetAction(PlayerbotAI* botAI) : RsTargetAction(botAI, Name, &RsBaltharus::GetBaltharusTarget) {}
};

#endif
