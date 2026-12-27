/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ROGUETRIGGERS_H
#define PLAYERBOTS_ROGUETRIGGERS_H

#include "GenericTriggers.h"

class PlayerbotAI;

class KickInterruptSpellTrigger : public InterruptSpellTrigger
{
public:
    KickInterruptSpellTrigger(PlayerbotAI* botAI) : InterruptSpellTrigger(botAI, "kick") {}
};

class SliceAndDiceTrigger : public BuffTrigger
{
public:
    SliceAndDiceTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "slice and dice", 1, false, false, 2000) {}

    bool IsActive() override;
};

constexpr int32 HFB_REFRESH_EARLY_MS = 5 * IN_MILLISECONDS;

class HungerForBloodTrigger : public BuffTrigger
{
public:
    HungerForBloodTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "hunger for blood", 1, false, false, 2000) {}

    bool IsActive() override;
};

class RuptureForHungerTrigger : public Trigger
{
public:
    RuptureForHungerTrigger(PlayerbotAI* botAI) : Trigger(botAI, "rupture for hunger", 1) {}
    bool IsActive() override;
};

class AdrenalineRushTrigger : public BoostTrigger
{
public:
    AdrenalineRushTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "adrenaline rush") {}

    bool IsActive() override;
    // bool isPossible();
};

class BladeFlurryTrigger : public BoostTrigger
{
public:
    BladeFlurryTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "blade flurry") {}
};

class RiposteAvailableTrigger : public SpellCanBeCastTrigger
{
public:
    RiposteAvailableTrigger(PlayerbotAI* botAI) : SpellCanBeCastTrigger(botAI, "riposte") {}
};

class KillingSpreeTrigger : public BoostTrigger
{
public:
    KillingSpreeTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "killing spree") {}

    bool IsActive() override;
};

class RuptureTrigger : public DebuffTrigger
{
public:
    static constexpr float NEED_LIFE_TIME = 12.0f;

    RuptureTrigger(PlayerbotAI* botAI, uint8 minComboPoints = 4)
        : DebuffTrigger(botAI, "rupture", 1, true, NEED_LIFE_TIME, 2000), _minComboPoints(minComboPoints)
    {
    }

    bool IsActive() override;

private:
    uint8 _minComboPoints;
};

// 5 points: the full Rupture runs longer and ticks harder.
class CombatRuptureTrigger : public RuptureTrigger
{
public:
    CombatRuptureTrigger(PlayerbotAI* botAI) : RuptureTrigger(botAI, 5) {}
};

class CombatEviscerateTrigger : public ComboPointsAvailableTrigger
{
public:
    CombatEviscerateTrigger(PlayerbotAI* botAI) : ComboPointsAvailableTrigger(botAI, 5) {}

    bool IsActive() override;
};

class SliceAndDiceBeforeRuptureTrigger : public Trigger
{
public:
    SliceAndDiceBeforeRuptureTrigger(PlayerbotAI* botAI) : Trigger(botAI, "slice and dice before rupture") {}

    bool IsActive() override;
};

class AssassinationRuptureTrigger : public RuptureTrigger
{
public:
    AssassinationRuptureTrigger(PlayerbotAI* botAI) : RuptureTrigger(botAI) {}

    bool IsActive() override;
};

class EnvenomTrigger : public Trigger
{
public:
    EnvenomTrigger(PlayerbotAI* botAI) : Trigger(botAI, "envenom") {}

    bool IsActive() override;
};

class ExposeArmorTrigger : public DebuffTrigger
{
public:
    ExposeArmorTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "expose armor", 5) {}
    virtual bool IsActive() override;
};

class KickInterruptEnemyHealerSpellTrigger : public InterruptEnemyHealerTrigger
{
public:
    KickInterruptEnemyHealerSpellTrigger(PlayerbotAI* botAI) : InterruptEnemyHealerTrigger(botAI, "kick") {}
};

class InStealthTrigger : public HasAuraTrigger
{
public:
    InStealthTrigger(PlayerbotAI* botAI) : HasAuraTrigger(botAI, "stealth") {}
};

class NoStealthTrigger : public HasNoAuraTrigger
{
public:
    NoStealthTrigger(PlayerbotAI* botAI) : HasNoAuraTrigger(botAI, "stealth") {}
};

class UnstealthTrigger : public BuffTrigger
{
public:
    UnstealthTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "stealth", 3) {}

    bool IsActive() override;
};

class StealthTrigger : public Trigger
{
public:
    StealthTrigger(PlayerbotAI* botAI) : Trigger(botAI, "stealth") {}

    bool IsActive() override;
};

class SapTrigger : public HasCcTargetTrigger
{
public:
    SapTrigger(PlayerbotAI* botAI) : HasCcTargetTrigger(botAI, "sap") {}

    bool IsPossible();
};

class SprintTrigger : public BuffTrigger
{
public:
    SprintTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "sprint", 3) {}

    bool IsPossible();
    bool IsActive() override;
};

class WeaponPoisonTrigger : public BuffTrigger
{
public:
    WeaponPoisonTrigger(PlayerbotAI* botAI, std::string const name, uint8 slot)
        : BuffTrigger(botAI, name, 1), _slot(slot)
    {
    }
    bool IsActive() override;

private:
    bool RunsOutSoon(Item* weapon);

    uint8 _slot;
    uint32 _readMs = 0;
};

class MainHandWeaponNoEnchantTrigger : public WeaponPoisonTrigger
{
public:
    MainHandWeaponNoEnchantTrigger(PlayerbotAI* botAI)
        : WeaponPoisonTrigger(botAI, "main hand", EQUIPMENT_SLOT_MAINHAND)
    {
    }
};

class OffHandWeaponNoEnchantTrigger : public WeaponPoisonTrigger
{
public:
    OffHandWeaponNoEnchantTrigger(PlayerbotAI* botAI)
        : WeaponPoisonTrigger(botAI, "off hand", EQUIPMENT_SLOT_OFFHAND)
    {
    }
};

class TricksOfTheTradeOnMainTankTrigger : public BuffOnMainTankTrigger
{
public:
    TricksOfTheTradeOnMainTankTrigger(PlayerbotAI* botAI) : BuffOnMainTankTrigger(botAI, "tricks of the trade", true) {}
};

class TricksOfTheTradeTrigger : public BuffTrigger
{
public:
    TricksOfTheTradeTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "tricks of the trade", 1, true) {}

    std::string const GetTargetName() override { return "tricks of the trade target"; }
};

#endif
