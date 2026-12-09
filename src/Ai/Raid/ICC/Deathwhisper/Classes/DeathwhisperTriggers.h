/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_DEATHWHISPER_H
#define PLAYERBOTS_ICCTRIGGERS_DEATHWHISPER_H

#include "DeathwhisperTargets.h"
#include "ICCRaidWideTriggers.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "Trigger.h"

class IccDarkReckoningTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dark reckoning";

    IccDarkReckoningTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperDodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper dodge";

    IccLadyDeathwhisperDodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperCleaveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper cleave";

    IccLadyDeathwhisperCleaveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperHealerTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper healer";

    IccLadyDeathwhisperHealerTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperDoorTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper door";

    IccLadyDeathwhisperDoorTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperCenterTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper center";

    IccLadyDeathwhisperCenterTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperPurgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper purge";

    IccLadyDeathwhisperPurgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperVolleyCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper volley cover";

    IccLadyDeathwhisperVolleyCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper defensive";

    IccLadyDeathwhisperDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperFrostboltTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper frostbolt";

    IccLadyDeathwhisperFrostboltTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperBoltKickTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper bolt kick";

    IccLadyDeathwhisperBoltKickTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperDominateMindTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper dominate mind";

    IccLadyDeathwhisperDominateMindTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper taunt";

    IccLadyDeathwhisperTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper redirect";

    IccLadyDeathwhisperRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper target";

    IccLadyDeathwhisperTargetTrigger(PlayerbotAI* botAI)
        : IccDirectTargetTrigger(botAI, Name, &IccDeathwhisper::LdwTarget) {}
};

#endif
