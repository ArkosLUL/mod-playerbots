/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_SINDRAGOSA_H
#define PLAYERBOTS_ICCTRIGGERS_SINDRAGOSA_H

#include "SindragosaTargets.h"
#include "ICCRaidWideTriggers.h"
#include "Trigger.h"

class IccSindragosaColdTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa blistering cold";

    IccSindragosaColdTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaSplashTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa splash";

    IccSindragosaSplashTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaBombHideTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa bomb hide";

    IccSindragosaBombHideTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaBeaconTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa frost beacon";

    IccSindragosaBeaconTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa tank defensive";

    IccSindragosaTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa taunt";

    IccSindragosaTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaTankStanceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa tank stance";

    IccSindragosaTankStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaBuffetHideTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa buffet hide";

    IccSindragosaBuffetHideTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaUnchainedTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa unchained magic";

    IccSindragosaUnchainedTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaPurgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa purge";

    IccSindragosaPurgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaFreedomTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa hand of freedom";

    IccSindragosaFreedomTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa holder cover";

    IccSindragosaCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaRaidCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa raid cover";

    IccSindragosaRaidCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaBeaconHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa beacon heal";

    IccSindragosaBeaconHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaLightBeaconTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa light beacon";

    IccSindragosaLightBeaconTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaLightJudgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa light judge";

    IccSindragosaLightJudgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaFlyInShieldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa fly-in shield";

    IccSindragosaFlyInShieldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaCircleSummonTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa circle summon";

    IccSindragosaCircleSummonTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaCircleTeleportTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa circle teleport";

    IccSindragosaCircleTeleportTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaColdLeapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa cold leap";

    IccSindragosaColdLeapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaSpikeHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa spike heal";

    IccSindragosaSpikeHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaHealAheadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa heal ahead";

    IccSindragosaHealAheadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa heal split";

    IccSindragosaHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaHoldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa hold";

    IccSindragosaHoldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaTombAoeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa tomb aoe";

    IccSindragosaTombAoeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccSindragosaTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc sindragosa target";

    IccSindragosaTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccSindragosa::GetSgTarget) {}
};

class IccSindragosaStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc sindragosa stand";

    IccSindragosaStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
