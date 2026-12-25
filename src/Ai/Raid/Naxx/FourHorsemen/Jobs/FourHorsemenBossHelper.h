/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_FOURHORSEMENBOSSHELPER_H
#define PLAYERBOTS_FOURHORSEMENBOSSHELPER_H

#include <utility>
#include <vector>

#include "AiObject.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Playerbots.h"
#include "Timer.h"

class FourhorsemanBossHelper : public AiObject
{
public:
    const float posZ = 241.27f;
    const std::pair<float, float> attractPos[2] = {{2502.03f, -2910.90f},
                                                   {2484.61f, -2947.07f}};  // left (sir zeliek), right (lady blaumeux)
    FourhorsemanBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}
    bool UpdateBossAI();
    Unit* GetZeliek() const { return _sir; }
    Unit* GetBlaumeux() const { return _lady; }
    void Reset();
    // UpdateBossAI needs Zeliek, and "find target" only sees creatures that already have this bot on
    // their threat list - a melee bot parked on Thane never resolves him. Anything that only needs
    // "the encounter is running" takes any of the four instead.
    bool IsEncounterUp();
    bool JustStartCombat() const { return _combat_start_ms != 0 && getMSTime() - _combat_start_ms < PullWindowMs; }
    bool IsAttracter(Player* bot);
    void CalculatePosToGo(Player* bot);
    std::pair<float, float> CurrentAttractPos();
    Unit* CurrentAttackTarget();

    // Blaumeux drops a Void Zone (Consumption ticks until it despawns) on whoever she is shooting,
    // and the attract corners are fixed points - the attractor and its healer would otherwise keep
    // standing in the puddle that just landed on them. Nudges the corner to the nearest clear spot
    // rather than giving it up.
    std::pair<float, float> DodgeVoidZones(float posX, float posY);

protected:
    // Consumption's radius plus a step of slack, so the bot does not park on the rim.
    static constexpr float VoidZoneHazardRadius = 6.0f;
    static constexpr float VoidZoneScanRadius = 40.0f;
    // Past this the bot is out of its corner and the split stops working, so eating the puddle is
    // the lesser evil.
    static constexpr float VoidZoneMaxCornerOffset = 14.0f;

    bool IsClearOfVoidZones(float x, float y, std::vector<Unit*> const& zones) const;

    // How long a pull lasts for anything that only makes sense before the attractor rotation
    // starts moving the horsemen around.
    static constexpr uint32 PullWindowMs = 10000;

    Unit* _sir = nullptr;
    ObjectGuid _sirGuid;
    Unit* _lady = nullptr;
    uint32 _combat_start_ms = 0;
    int posToGo = 0;
};

#endif
