/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_MARROWGAR_H
#define PLAYERBOTS_ICCTRIGGERS_MARROWGAR_H

#include "MarrowgarTargets.h"
#include "ICCRaidWideTriggers.h"
#include "Trigger.h"

class IccLmTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc lm target";

    IccLmTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccMarrowgar::GetLmTarget) {}
};

class IccLmBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm brake";

    IccLmBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm stand";

    IccLmStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmColdflameTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm coldflame";

    IccLmColdflameTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmTankStanceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm tank stance";

    IccLmTankStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm tank defensive";

    IccLmTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmStormCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm storm cover";

    IccLmStormCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmStormDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm storm defensive";

    IccLmStormDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmStormWrathTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm storm wrath";

    IccLmStormWrathTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLmDeterrenceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lm deterrence";

    IccLmDeterrenceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
