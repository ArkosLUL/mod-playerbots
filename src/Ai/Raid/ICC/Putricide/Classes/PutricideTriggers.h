/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_PUTRICIDE_H
#define PLAYERBOTS_ICCTRIGGERS_PUTRICIDE_H

#include "ICCRaidWideTriggers.h"
#include "PutricideTargets.h"
#include "Trigger.h"

class IccPutricideDodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide dodge";

    IccPutricideDodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideSwapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide swap";

    IccPutricideSwapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideFeignTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide feign";

    IccPutricideFeignTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideVictimBlinkTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide victim blink";

    IccPutricideVictimBlinkTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideHandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide hand";

    IccPutricideHandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricidePainSuppressionTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide pain suppression";

    IccPutricidePainSuppressionTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide tank defensive";

    IccPutricideTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideKiteTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide kite";

    IccPutricideKiteTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricidePlagueTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide plague";

    IccPutricidePlagueTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideStackTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide stack";

    IccPutricideStackTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideAbominationTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide abomination";

    IccPutricideAbominationTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide brake";

    IccPutricideBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc putricide target";

    IccPutricideTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccPutricide::GetPpTarget) {}
    bool IsActive() override;
};

class IccPutricideCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide cover";

    IccPutricideCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideHolderHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide holder heal";

    IccPutricideHolderHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideSpikeHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide spike heal";

    IccPutricideSpikeHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideHealAheadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide heal ahead";

    IccPutricideHealAheadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideSoulstoneTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide soulstone";

    IccPutricideSoulstoneTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide stand";

    IccPutricideStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideKiteBoostTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide kite boost";

    IccPutricideKiteBoostTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideRejuvTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide rejuvenation";

    IccPutricideRejuvTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideCircleTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide circle";

    IccPutricideCircleTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideCirclePrepullTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide circle prepull";

    IccPutricideCirclePrepullTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricideOpeningTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide opening";

    IccPutricideOpeningTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccPutricidePetHoldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc putricide pet hold";

    IccPutricidePetHoldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
