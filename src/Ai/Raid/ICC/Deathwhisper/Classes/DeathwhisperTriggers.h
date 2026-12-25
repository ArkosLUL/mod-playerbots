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

class IccLadyDeathwhisperKiteTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper kite";

    IccLadyDeathwhisperKiteTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperPlatformTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper platform";

    IccLadyDeathwhisperPlatformTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperFrostTrapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper frost trap";

    IccLadyDeathwhisperFrostTrapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperBlastCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper blast cover";

    IccLadyDeathwhisperBlastCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperTakeoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper takeover";

    IccLadyDeathwhisperTakeoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperPickupNitroTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper pickup nitro";

    IccLadyDeathwhisperPickupNitroTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper target";

    IccLadyDeathwhisperTargetTrigger(PlayerbotAI* botAI)
        : IccDirectTargetTrigger(botAI, Name, &IccDeathwhisper::LdwTarget) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperCapSwapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper cap swap";

    IccLadyDeathwhisperCapSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperThreatDropTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper threat drop";

    IccLadyDeathwhisperThreatDropTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperSecondTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper second taunt";

    IccLadyDeathwhisperSecondTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperStunTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper stun";

    IccLadyDeathwhisperStunTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperSalvationTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper salvation";

    IccLadyDeathwhisperSalvationTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperHealFirstTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper heal first";

    IccLadyDeathwhisperHealFirstTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperSnareTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper snare";

    IccLadyDeathwhisperSnareTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperShadeFreeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper shade free";

    IccLadyDeathwhisperShadeFreeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperShadeEscapeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper shade escape";

    IccLadyDeathwhisperShadeEscapeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperPushStopTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper push stop";

    IccLadyDeathwhisperPushStopTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLadyDeathwhisperSplashStopTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lady deathwhisper splash stop";

    IccLadyDeathwhisperSplashStopTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
