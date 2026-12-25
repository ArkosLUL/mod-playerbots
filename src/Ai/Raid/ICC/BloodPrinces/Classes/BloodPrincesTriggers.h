/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_BLOODPRINCES_H
#define PLAYERBOTS_ICCTRIGGERS_BLOODPRINCES_H

#include "Trigger.h"

class IccBpcDodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc dodge";

    IccBpcDodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc tank defensive";

    IccBpcTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcBallTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc ball";

    IccBpcBallTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcBallWaitTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc ball wait";

    IccBpcBallWaitTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcPrinceTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc prince taunt";

    IccBpcPrinceTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcNucleusTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc nucleus";

    IccBpcNucleusTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcSoakTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc soak";

    IccBpcSoakTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcLanceDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc lance defensive";

    IccBpcLanceDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcLanceExternalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc lance external";

    IccBpcLanceExternalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcRaidCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc raid cover";

    IccBpcRaidCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcPrisonDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc prison defensive";

    IccBpcPrisonDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcFlameDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc flame defensive";

    IccBpcFlameDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcDispelTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc dispel";

    IccBpcDispelTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc brake";

    IccBpcBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcHandsOffTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc hands off";

    IccBpcHandsOffTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcTargetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc target";

    IccBpcTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc stand";

    IccBpcStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcNitroTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc nitro";

    IccBpcNitroTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcKelesethHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc keleseth heal";

    IccBpcKelesethHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcFrostPresenceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc frost presence";

    IccBpcFrostPresenceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcMisdirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc misdirect";

    IccBpcMisdirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBpcHolderBuffTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bpc holder buff";

    IccBpcHolderBuffTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
