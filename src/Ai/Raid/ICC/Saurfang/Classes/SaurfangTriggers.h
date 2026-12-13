/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_SAURFANG_H
#define PLAYERBOTS_ICCTRIGGERS_SAURFANG_H

#include "ICCRaidWideTriggers.h"
#include "SaurfangTargets.h"
#include "Trigger.h"

class IccDbsRuneSwapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs rune swap";

    IccDbsRuneSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsRuneYieldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs rune yield";

    IccDbsRuneYieldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsBeastTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs beast taunt";

    IccDbsBeastTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsBeastControlTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs beast control";

    IccDbsBeastControlTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsTricksTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs tricks";

    IccDbsTricksTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsShadowfuryTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs shadowfury";

    IccDbsShadowfuryTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsRaidCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs raid cover";

    IccDbsRaidCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsRighteousFuryTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs righteous fury";

    IccDbsRighteousFuryTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsMarkHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs mark heal";

    IccDbsMarkHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsProtectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs protect";

    IccDbsProtectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs tank defensive";

    IccDbsTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsMarkDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs mark defensive";

    IccDbsMarkDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc dbs target";

    IccDbsTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccSaurfang::GetDbsTarget) {}
};

class IccDbsStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs stand";

    IccDbsStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsKiteEscapeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs kite escape";

    IccDbsKiteEscapeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsTyphoonTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs typhoon";

    IccDbsTyphoonTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsFrostTrapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs frost trap";

    IccDbsFrostTrapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsOpeningArmyTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs opening army";

    IccDbsOpeningArmyTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccDbsDemonicCircleTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc dbs demonic circle";

    IccDbsDemonicCircleTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
