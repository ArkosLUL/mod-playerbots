/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ICCDEATHWHISPERSTATE_H
#define PLAYERBOTS_ICCDEATHWHISPERSTATE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "DeathwhisperCommon.h"
#include "ObjectGuid.h"
#include "RaidObs.h"

namespace IccDeathwhisper
{
struct LdwCleaveStand
{
    Position spot;
    Position anchor;
    ObjectGuid target;
    bool parked = false;
    bool reached = false;
};

struct LdwHealerStand
{
    Position spot;
    size_t covers = 0;
};

struct LdwState
{
    RaidObs::ObsGuidMap<ObjectGuid> ccDuty{"ldw.cc"};
    std::unordered_map<ObjectGuid, uint32> ccSince;
    std::unordered_set<ObjectGuid> ccSeen;
    uint32 ccUpdatedMs = 0;

    RaidObs::ObsGuidSet braked{"ldw.brake"};
    uint32 humanCallMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> entranceTank{"ldw.entrance"};
    std::unordered_set<ObjectGuid> entranceHeld;
    RaidObs::ObsGuidMap<ObjectGuid> mdDuty{"ldw.md"};
    ObjectGuid mdAdd;
    uint32 mdSince = 0;
    uint32 mdUpdatedMs = 0;
    RaidObs::ObsGuidMap<ObjectGuid> mdSide{"ldw.mdside"};
    std::unordered_map<ObjectGuid, ObjectGuid> mdSideAdd;
    std::unordered_map<ObjectGuid, uint32> mdSideSince;

    RaidObs::ObsGuidMap<ObjectGuid> fanaticTank{"ldw.share"};

    RaidObs::ObsGuidMap<ObjectGuid> stunDuty{"ldw.stun"};
    std::unordered_map<ObjectGuid, uint32> stunSince;
    uint32 stunUpdatedMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> salvationDuty{"ldw.salv"};
    std::unordered_map<ObjectGuid, uint32> salvationSince;
    uint32 salvationUpdatedMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> snareDuty{"ldw.snare"};
    std::unordered_map<ObjectGuid, uint32> snareSince;
    uint32 snareUpdatedMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> freeDuty{"ldw.free"};
    std::unordered_map<ObjectGuid, uint32> freeSince;
    uint32 freeUpdatedMs = 0;
    std::unordered_set<ObjectGuid> iceBlocked;

    RaidObs::ObsValue<ObjectGuid> pickup{"ldw.pickup"};

    RaidObs::ObsGuidMap<ObjectGuid> kickDuty{"ldw.kick"};
    RaidObs::ObsGuidMap<ObjectGuid> shroudKick{"ldw.shroudkick"};
    uint32 kickUpdatedMs = 0;
    RaidObs::ObsGuidMap<uint8> spotKick{"ldw.spot"};
    RaidObs::ObsGuidMap<uint8> boltRota{"ldw.rota"};
    uint32 kickPlanMs = 0;
    uint32 bolts = 0;
    bool boltCasting = false;

    ObjectGuid herTank;
    uint32 herTankMs = 0;
    bool settling = false;
    bool tankUp = false;
    bool addTankUp = false;
    RaidObs::ObsValue<bool> open{"ldw.open"};
    std::unordered_map<ObjectGuid, ObjectGuid> redirectTank;

    RaidObs::ObsGuidMap<ObjectGuid> purgeDuty{"ldw.purge"};
    std::unordered_map<ObjectGuid, uint32> purgeSince;
    uint32 purgeUpdatedMs = 0;

    uint32 pullMs = 0;
    uint32 breakMs = 0;
    uint32 dominateMs = 0;
    RaidObs::ObsValue<bool> dominateDue{"ldw.dmdue"};
    uint32 volleyMs = 0;
    bool volleyUp = false;
    uint32 waves = 0;
    uint32 waveMs = 0;
    std::unordered_map<ObjectGuid, uint32> addsSeen;
    std::unordered_set<ObjectGuid> addsHeld;
    uint32 pushSince = 0;
    float pushDrain = 0.0f;
    bool pushDone = false;
    RaidObs::ObsValue<bool> push{"ldw.push"};
    RaidObs::ObsValue<bool> rush{"ldw.rush"};

    ObjectGuid addTank;
    RaidObs::ObsGuidSet waveGroup{"ldw.wavegroup"};
    RaidObs::ObsValue<bool> waveHelp{"ldw.wavehelp"};
    RaidObs::ObsValue<bool> packed{"ldw.pack"};
    uint32 groupWave = 0;
    uint32 wavesUpdatedMs = 0;
    Position addTankSpot;
    std::string addTankStand;

    std::unordered_map<ObjectGuid, LdwCleaveStand> cleaveStands;
    std::unordered_map<ObjectGuid, uint32> cleaveSearchMs;
    std::unordered_map<ObjectGuid, uint32> cleaveMs;

    std::unordered_map<ObjectGuid, LdwHealerStand> healerStands;
    std::unordered_map<ObjectGuid, uint32> healerSearchMs;

    uint32 scanMs = 0;
    uint32 castBreakMs = 0;
    std::vector<ObjectGuid> adds;
    std::vector<ObjectGuid> shades;
    std::vector<Position> deathAndDecay;
    std::vector<ObjectGuid> tanks;
};

LdwState const* LiveState(PlayerbotAI* botAI);
void LdwNoteIceBlock(Player* bot);
void LdwNoteShadowCleave(Creature* fanatic);
void LdwNoteRedirect(Player* caster, Unit* tank);
void LdwTick(PlayerbotAI* botAI);
void LdwReset(PlayerbotAI* botAI);
}

#endif
