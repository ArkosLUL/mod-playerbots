/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_VALITHRIA_H
#define PLAYERBOTS_ICCTRIGGERS_VALITHRIA_H

#include "ValithriaTargets.h"
#include "ICCRaidWideTriggers.h"
#include "Trigger.h"

class IccValithriaDodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria dodge";

    IccValithriaDodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaKiteTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria kite";

    IccValithriaKiteTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaDreamTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria dream";

    IccValithriaDreamTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaDreamHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria dream heal";

    IccValithriaDreamHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaPortalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria portal";

    IccValithriaPortalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria taunt";

    IccValithriaTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaSnareTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria snare";

    IccValithriaSnareTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaVoidTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria void";

    IccValithriaVoidTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc valithria target";

    IccValithriaTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccValithria::GetVdTarget) {}
};

class IccValithriaHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria heal";

    IccValithriaHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaInnervateTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria innervate";

    IccValithriaInnervateTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaInterruptTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria interrupt";

    IccValithriaInterruptTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaBurstKickTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria burst kick";

    IccValithriaBurstKickTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaFreedomTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria freedom";

    IccValithriaFreedomTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria tank defensive";

    IccValithriaTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaLustTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria lust";

    IccValithriaLustTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaGuardianSpiritTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria guardian spirit";

    IccValithriaGuardianSpiritTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaBeaconTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria beacon";

    IccValithriaBeaconTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaDistractTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria distract";

    IccValithriaDistractTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaAmplifyTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria amplify";

    IccValithriaAmplifyTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaDreamAuraTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria dream aura";

    IccValithriaDreamAuraTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaDreamMasteryTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria dream mastery";

    IccValithriaDreamMasteryTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaNovaTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria nova";

    IccValithriaNovaTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaTrapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria trap";

    IccValithriaTrapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaKiteSlowTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria kite slow";

    IccValithriaKiteSlowTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaPetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria pet";

    IccValithriaPetTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaTankStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria tank stand";

    IccValithriaTankStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaRaidStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria raid stand";

    IccValithriaRaidStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccValithriaRangedStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc valithria ranged stand";

    IccValithriaRangedStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
