/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_BLOODQUEEN_H
#define PLAYERBOTS_ICCTRIGGERS_BLOODQUEEN_H

#include "BloodQueenTargets.h"
#include "ICCRaidWideTriggers.h"
#include "RaidAntiFear.h"
#include "Trigger.h"

class IccBqlDodgeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql dodge";

    IccBqlDodgeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlBiteTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql vampiric bite";

    IccBqlBiteTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlBiteMeetTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql bite meet";

    IccBqlBiteMeetTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlShadowsTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql swarming shadows";

    IccBqlShadowsTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlPactTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql pact of darkfallen";

    IccBqlPactTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlWhirlDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql whirl defensive";

    IccBqlWhirlDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlWhirlCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql whirl cover";

    IccBqlWhirlCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlPactCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql pact cover";

    IccBqlPactCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql tank defensive";

    IccBqlTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlAntiFearTrigger : public RaidAntiFearTrigger
{
public:
    static constexpr char const* Name = "icc bql anti fear";

    IccBqlAntiFearTrigger(PlayerbotAI* botAI) : RaidAntiFearTrigger(botAI, Name) {}
    bool IsActive() override;

protected:
    bool FearWindowActive() override;
};

class IccBqlCarrierFearGuardTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql carrier fear guard";

    IccBqlCarrierFearGuardTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlKeeperWardTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql keeper ward";

    IccBqlKeeperWardTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlTremorTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql tremor totem";

    IccBqlTremorTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlMassDispelTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql mass dispel";

    IccBqlMassDispelTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlFrenzyCcTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql frenzy cc";

    IccBqlFrenzyCcTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlTankStanceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql tank stance";

    IccBqlTankStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlInnervateTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql innervate";

    IccBqlInnervateTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlHealSpreadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql heal spread";

    IccBqlHealSpreadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlMirrorHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql mirror heal";

    IccBqlMirrorHealTrigger(PlayerbotAI* botAI, char const* name = Name, bool urgent = false)
        : Trigger(botAI, name), urgent(urgent)
    {
    }
    bool IsActive() override;

private:
    bool const urgent;
};

class IccBqlMirrorHealUrgentTrigger : public IccBqlMirrorHealTrigger
{
public:
    static constexpr char const* Name = "icc bql mirror heal urgent";

    IccBqlMirrorHealUrgentTrigger(PlayerbotAI* botAI) : IccBqlMirrorHealTrigger(botAI, Name, true) {}
};

class IccBqlRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql redirect";

    IccBqlRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql taunt";

    IccBqlTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql brake";

    IccBqlBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccBqlTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc bql target";

    IccBqlTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccBloodQueen::GetBqlTarget) {}
};

class IccBqlStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc bql stand";

    IccBqlStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

#endif
