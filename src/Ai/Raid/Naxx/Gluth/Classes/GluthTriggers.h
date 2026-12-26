/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_GLUTHTRIGGERS_H
#define PLAYERBOTS_GLUTHTRIGGERS_H

#include "GluthBossHelper.h"
#include "Trigger.h"

class GluthTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gluth";

    GluthTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GluthBossHelper helper;
};

class GluthLowHealthZombieAoeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gluth low health zombie aoe";

    GluthLowHealthZombieAoeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GluthBossHelper helper;
};

class GluthMainTankMortalWoundTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gluth main tank mortal wound";

    GluthMainTankMortalWoundTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GluthBossHelper helper;
};

class GluthFrenzyTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gluth frenzy";

    GluthFrenzyTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GluthBossHelper helper;
};

class GluthRedirectThreatTrigger : public Trigger
{
public:
    static constexpr char const* Name = "gluth redirect threat";

    GluthRedirectThreatTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name), helper(botAI) {}
    bool IsActive() override;

private:
    GluthBossHelper helper;
};

#endif
