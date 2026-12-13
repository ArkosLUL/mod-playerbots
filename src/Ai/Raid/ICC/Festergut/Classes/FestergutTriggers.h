/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_FESTERGUT_H
#define PLAYERBOTS_ICCTRIGGERS_FESTERGUT_H

#include "FestergutTargets.h"
#include "ICCRaidWideTriggers.h"
#include "Trigger.h"

class IccFestergutGooTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut goo";

    IccFestergutGooTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutPungentDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut pungent defensive";

    IccFestergutPungentDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutPungentCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut pungent cover";

    IccFestergutPungentCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut tank defensive";

    IccFestergutTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutTankExternalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut tank external";

    IccFestergutTankExternalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutSacrificeHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut sacrifice heal";

    IccFestergutSacrificeHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutHolderHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut holder heal";

    IccFestergutHolderHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutTankStanceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut tank stance";

    IccFestergutTankStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutPetHoldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut pet hold";

    IccFestergutPetHoldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutBloatSwapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut bloat swap";

    IccFestergutBloatSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutBloatClearTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut bloat clear";

    IccFestergutBloatClearTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut redirect";

    IccFestergutRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut brake";

    IccFestergutBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccFestergutTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc festergut target";

    IccFestergutTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccFestergut::GetFgTarget) {}
};

class IccFestergutStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc festergut stand";

    IccFestergutStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
