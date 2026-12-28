/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCTRIGGERS_LICHKING_H
#define PLAYERBOTS_ICCTRIGGERS_LICHKING_H

#include "ICCRaidWideTriggers.h"
#include "LichKingTargets.h"
#include "Trigger.h"

class IccLichKingQuakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king quake";

    IccLichKingQuakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingShadowTrapTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king shadow trap";

    IccLichKingShadowTrapTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTankDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king tank defensive";

    IccLichKingTankDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTankStanceTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king tank stance";

    IccLichKingTankStanceTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king taunt";

    IccLichKingTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingVileTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king vile taunt";

    IccLichKingVileTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingGhoulPickupTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king ghoul pickup";

    IccLichKingGhoulPickupTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSpiritThrowTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king spirit throw";

    IccLichKingSpiritThrowTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingReaperTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king reaper taunt";

    IccLichKingReaperTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingAsideTauntTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king aside taunt";

    IccLichKingAsideTauntTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingAsideDefensiveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king aside defensive";

    IccLichKingAsideDefensiveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingMomentSaveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king moment save";

    IccLichKingMomentSaveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingMomentExternalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king moment external";

    IccLichKingMomentExternalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingPlagueCureTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king plague cure";

    IccLichKingPlagueCureTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingPlagueWalkTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king plague walk";

    IccLichKingPlagueWalkTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingReaperExternalTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king reaper external";

    IccLichKingReaperExternalTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingInfestCoverTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king infest cover";

    IccLichKingInfestCoverTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSpiritRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king spirit redirect";

    IccLichKingSpiritRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingShamblingRedirectTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king shambling redirect";

    IccLichKingShamblingRedirectTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingInfestShieldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king infest shield";

    IccLichKingInfestShieldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingInfestLiftTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king infest lift";

    IccLichKingInfestLiftTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingInfestHotTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king infest hot";

    IccLichKingInfestHotTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingInfestWardTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king infest ward";

    IccLichKingInfestWardTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTranquilizeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king tranquilize";

    IccLichKingTranquilizeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingStunTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king stun";

    IccLichKingStunTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingShockwaveTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king shockwave";

    IccLichKingShockwaveTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSilenceDispelTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king silence dispel";

    IccLichKingSilenceDispelTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTotemTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king totem";

    IccLichKingTotemTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingTargetTrigger : public IccDirectTargetTrigger
{
public:
    static constexpr char const* Name = "icc lich king target";

    IccLichKingTargetTrigger(PlayerbotAI* botAI) : IccDirectTargetTrigger(botAI, Name, &IccLichKing::GetLkTarget) {}
};

class IccLichKingPetHoldTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king pet hold";

    IccLichKingPetHoldTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingBrakeTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king brake";

    IccLichKingBrakeTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSplashStopTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king splash stop";

    IccLichKingSplashStopTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingStandTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king stand";

    IccLichKingStandTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSplitHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king split heal";

    IccLichKingSplitHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSpikeHealTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king spike heal";

    IccLichKingSpikeHealTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingHealAheadTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king heal ahead";

    IccLichKingHealAheadTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingBeaconTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king beacon";

    IccLichKingBeaconTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name) {}
    bool IsActive() override;
};

class IccLichKingSoulstoneTrigger : public Trigger
{
public:
    static constexpr char const* Name = "icc lich king soulstone";

    IccLichKingSoulstoneTrigger(PlayerbotAI* botAI) : Trigger(botAI, Name, 2000) {}
    bool IsActive() override;
};

#endif
