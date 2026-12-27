/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSHALIONTRIGGERS_H
#define PLAYERBOTS_RSHALIONTRIGGERS_H

#include "GenericTriggers.h"
#include "Trigger.h"

class RsHalionPortalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion portal";

    RsHalionPortalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionEscapeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion escape";

    RsHalionEscapeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionLureTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion lure";

    RsHalionLureTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionCarryTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion carry";

    RsHalionCarryTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionCrossTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion cross";

    RsHalionCrossTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionBeamTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion beam";

    RsHalionBeamTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionHaltTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion halt";

    RsHalionHaltTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion stand";

    RsHalionStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTargetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion target";

    RsHalionTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion taunt";

    RsHalionTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionGripTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion grip";

    RsHalionGripTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion redirect";

    RsHalionRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionDispelTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion dispel";

    RsHalionDispelTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionLustTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion lust";

    RsHalionLustTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion tank defensive";

    RsHalionTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionExternalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion external";

    RsHalionExternalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionPreHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion pre heal";

    RsHalionPreHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionRaidCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion raid cover";

    RsHalionRaidCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionFreedomTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion freedom";

    RsHalionFreedomTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionShiftTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion shift";

    RsHalionShiftTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionAuraTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion aura";

    RsHalionAuraTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionHoldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion hold";

    RsHalionHoldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionSpikeHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion spike heal";

    RsHalionSpikeHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionSelfHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion self heal";

    RsHalionSelfHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionTankBuffTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion tank buff";

    RsHalionTankBuffTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionDemoralizeTrigger : public DebuffOnBossTrigger
{
public:
    static constexpr char const* Name = "rs halion demoralize";

    RsHalionDemoralizeTrigger(PlayerbotAI* botAI) : DebuffOnBossTrigger(botAI, "demoralizing shout") {}
    bool IsActive() override;
};

class RsHalionExposeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion expose";

    RsHalionExposeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionHealAheadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion heal ahead";

    RsHalionHealAheadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionGroupHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion group heal";

    RsHalionGroupHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionChainHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion chain heal";

    RsHalionChainHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionInnervateTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion innervate";

    RsHalionInnervateTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class RsHalionRealmHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "rs halion realm heal";

    RsHalionRealmHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
