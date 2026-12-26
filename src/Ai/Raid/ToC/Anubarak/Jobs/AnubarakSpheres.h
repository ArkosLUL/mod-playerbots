/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_TOCANUBARAKSPHERES_H
#define PLAYERBOTS_TOCANUBARAKSPHERES_H

#include "AnubarakWalks.h"

namespace ToCAnubarak
{
enum class AnubarakGripStep : uint8
{
    None,
    Walk,
    Hold,
    Cast,
    Kill
};

struct AnubarakGripDuty
{
    Creature* sphere = nullptr;
    Position spot;
    uint8 side = 0;
    AnubarakGripStep step = AnubarakGripStep::None;

    explicit operator bool() const { return step != AnubarakGripStep::None; }
};

Creature* GetAnubarakSphereToShoot(Player* bot);
AnubarakGripDuty GetAnubarakGripDuty(Player* bot);
void RefreshDuties(Player* bot, AnubarakState* state);
Creature* GetAnubarakDutySphere(Player* bot);
bool AnubarakSphereShooterHolds(Player* bot);
bool AnubarakShooterOnDutySphere(Player* bot);
bool AnubarakGripOwed(Player* bot);
bool AnubarakGripHolds(Player* bot);
bool AnubarakSphereInReach(Player* bot, Unit* sphere);
bool ShootAnubarakSphere(AnubarakHoldAction& act, Player* bot);
bool DoAnubarakGripDuty(AnubarakHoldAction& act, Player* bot);
}

#endif
