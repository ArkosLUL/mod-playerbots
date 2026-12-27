/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_ULDTHORIMSTATE_H
#define PLAYERBOTS_ULDTHORIMSTATE_H

#include <array>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "ObjectGuid.h"
#include "Position.h"
#include "RaidObs.h"
#include "RaidPredictiveHealing.h"
#include "ThorimCommon.h"

class Player;
class PlayerbotAI;
class Unit;

namespace UldThorim
{
inline constexpr uint32 ULDUAR_THORIM_STATE_STALE_MS = 2000;

struct ThorimRangedShelter
{
    ObjectGuid orb;
    uint8 orbIndex = 0;
    bool sheltered = false;
    uint32 stepSoughtMs = 0;
    bool stepped = false;
    bool exited = false;
    bool chainChecked = false;
    bool chainWait = false;
    Position step;
};

struct ThorimRingChainHold
{
    uint32 litMs = 0;
    bool waiting = false;
    bool released = false;
};

struct ThorimNovaStep
{
    uint32 landedMs = 0;
    uint32 soughtMs = 0;
    bool stepped = false;
    bool walkBackDone = false;
    bool walkHeld = false;
    Position step;
};

struct ThorimMine
{
    ThorimRangedShelter shelter;
    ThorimRingChainHold chainHold;
    ThorimNovaStep novaStep;
    uint32 castBreakLitMs = 0;
    uint32 novaBreakLandedMs = 0;
    uint32 slowDispelLitMs = 0;
    uint32 smashBreakMs = 0;
    uint32 lateHoldOpened = 0;
};

struct ThorimEncounterState
{
    uint32 refreshMs = 0;

    RaidObs::ObsGuidMap<uint8> meleeSlots{"thorim.slot"};

    RaidObs::ObsGuidMap<uint8> rangedSlots{"thorim.rangedslot"};

    RaidObs::ObsGuidMap<uint8> openingSlots{"thorim.openingslot"};
    RaidObs::ObsGuidMap<uint8> balconyHoldSlots{"thorim.balconyhold"};

    RaidObs::ObsGuidSet openingReleased{"thorim.openingreleased"};

    RaidObs::ObsValue<uint32> phase2StartMs{"thorim.p2start"};

    ObjectGuid humanCallHolder;
    bool humanCallTurnDone = false;
    uint32 humanCallTurnMs = 0;
    bool humanCallTurnLate = false;
    uint32 humanCallScanMs = 0;

    struct RingSlot
    {
        float latched = 0.0f;
        float composed = 0.0f;
    };

    std::array<RingSlot, ULDUAR_THORIM_MELEE_SLOTS> ringSlots;
    float ringAnchor = 0.0f;
    bool ringLatched = false;
    ObjectGuid ringOrb;
    uint32 ringSolveMs = 0;

    struct CampSpot
    {
        Position spot;
        ObjectGuid orb;
    };

    std::array<CampSpot, ULDUAR_THORIM_RANGED_SLOTS> campSpots;
    bool campLatched = false;
    ObjectGuid campOrb;
    uint32 campLandedMs = 0;
    uint32 campSolveMs = 0;

    std::unordered_map<ObjectGuid, ThorimMine> mine;
    uint32 chainLightningEndMs = 0;
    uint32 chainLightningStartMs = 0;

    RaidObs::ObsValue<uint32> runicSmashSide{"thorim.smashside"};
    uint32 runicSmashSeenMs = 0;
    uint32 smashScanMs = 0;

    RaidObs::ObsValue<ObjectGuid> chargedOrbGuid{"thorim.chargedorb"};
    uint32 orbScanMs = 0;

    RaidObs::ObsValue<ObjectGuid> lightningOrbGuid{"thorim.lightningorb"};
    uint32 lightningOrbScanMs = 0;
    uint32 lightningOrbLitMs = 0;
    uint32 lightningOrbLastLitMs = 0;

    std::vector<Position> blizzardSpots;
    std::vector<Position> blizzardBunnies;
    uint32 blizzardScanMs = 0;

    RaidObs::ObsGuidMap<Position> orbEscapes{"thorim.orbescape"};

    ObjectGuid bossGuid;

    ObjectGuid colossusGuid;
    uint32 colossusScanMs = 0;

    ObjectGuid runeGiantGuid;
    uint32 runeGiantScanMs = 0;
    RaidObs::ObsValue<bool> giantClimb{"thorim.giantclimb"};
    uint32 giantClimbScanMs = 0;

    ObjectGuid colossusDoorsGuid;
    ObjectGuid giantDoorsGuid;

    RaidObs::ObsGuidSet barrierBailing{"thorim.barrierbail"};

    RaidObs::ObsValue<ObjectGuid> frostAuraPaladin{"thorim.frostaura"};
    uint32 frostAuraScanMs = 0;

    RaidObs::ObsValue<ObjectGuid> anchorTank{"thorim.anchortank"};
    uint32 anchorTankScanMs = 0;

    RaidObs::ObsValue<ObjectGuid> unreachable{"thorim.unreach"};
    uint32 unreachableSinceMs = 0;

    RaidObs::ObsGuidMap<ObjectGuid> gauntletUnreachable{"thorim.gauntletunreach"};
    std::unordered_map<ObjectGuid, uint32> gauntletUnreachableSinceMs;

    uint32 unbalancingStrikeMs = 0;
    uint32 strikeScanMs = 0;

    PredictiveHealing::Prediction prediction{"thorim.ahead", "thorim.spike"};

    ObjectGuid holdTank;
    uint32 holdSerial = 0;
    uint32 holdSinceMs = 0;
    uint32 holdStacks = 0;
    bool holdCovered = false;
    bool holdPair = false;
    uint32 holdScanMs = 0;
    RaidObs::ObsValue<ObjectGuid> holdExternalCaster{"thorim.external"};
    uint8 holdExternal = 0;
    uint32 holdExternalDone = 0;

    RaidObs::ObsValue<ObjectGuid> handCaster{"thorim.hand"};
    uint32 handElectedMs = 0;
    RaidObs::ObsValue<ObjectGuid> handReserve{"thorim.handreserve"};
    RaidObs::ObsValue<ObjectGuid> handReserveNext{"thorim.handreserve2"};
    uint32 handDone = 0;
    uint32 handAgainDone = 0;
    uint32 handScanMs = 0;

    RaidObs::ObsValue<bool> sifJoined{"thorim.sifjoined"};

    Position sifSpot;
    uint32 sifLandedMs = 0;
    uint32 sifNovaMs = 0;
    uint32 sifScanMs = 0;

    RaidObs::ObsGuidMap<uint8> squads{"thorim.squad"};
    RaidObs::ObsValue<bool> squadsAssigned{"thorim.squadsassigned"};

    uint32 humanSquadScanMs = 0;

    bool squadsNoted = false;

    RaidObs::ObsGuidMap<ObjectGuid> dpsTargets{"thorim.dpstarget"};

    RaidObs::ObsGuidSet followMasterStripped{"thorim.followstripped"};

    RaidObs::ObsGuidMap<uint8> balconyStep{"thorim.balcony"};
    RaidObs::ObsValue<ThorimBalconyRelease> balconyRelease{"thorim.balconyrelease"};

    RaidObs::ObsGuidMap<ObjectGuid> petRecalls{"thorim.petrecall"};

    std::unordered_map<ObjectGuid, uint32> petRecallMs;
    std::unordered_map<ObjectGuid, uint32> petUnreachSinceMs;

    RaidObs::ObsGuidSet arenaAnchorArrived{"thorim.arenaarrived"};

    RaidObs::ObsGuidSet ringArrived{"thorim.ringarrived"};

    RaidObs::ObsGuidSet ringStepped{"thorim.ringstep"};

    bool gauntletTraced = false;

    std::unordered_map<ObjectGuid, uint32> packHealth;
    uint32 packHurtMs = 0;
    uint32 packScanMs = 0;
    RaidObs::ObsValue<ObjectGuid> packSeekMob{"thorim.packseek"};

    RaidObs::ObsValue<bool> leverPulled{"thorim.leverpulled"};
    uint8 leadNext = 0;
    uint32 leadStepMs = 0;

    RaidObs::ObsValue<bool> marksCleared{"thorim.markscleared"};

    std::unordered_set<ObjectGuid> resetDone;
};

ThorimEncounterState const* ThorimStateOf(Player const* bot);
ThorimMine& Mine(Player* self);
ThorimMine const* MineOf(Player const* self);
ThorimSquad SquadOf(ThorimEncounterState const& state, Player const* member);

void ThorimNoteOrbEscape(Player* bot, Position const& spot);
void ThorimNoteFollowMasterStripped(Player* bot);
void ThorimNoteFollowMasterRestored(Player* bot);
void ThorimNoteArenaArrived(Player* bot, bool arrived);
void ThorimRingMarkArrived(Player* bot);
void ThorimRingClearArrived(Player* bot);
void ThorimNoteRingCovered(Player* bot, bool covered);
void ThorimNoteOpeningReleased(Player* bot);
void ThorimNoteBalconyStep(Player* bot, uint8 step);
void ThorimNoteDpsTarget(Player* bot, ObjectGuid target);
void ThorimNoteMarksCleared(Player* bot);
void ThorimNotePetRecall(Player* bot, Unit* pet);
void ThorimNotePetOrder(Player* bot, Unit* pet);
uint32 ThorimTrackPetUnreachable(Player* bot, Unit* pet, bool flagged);
void ThorimNotePetUnreachRecall(Player* bot, Unit* mob);
void ThorimNoteSlowDispel(Player* healer, Player* walker);
void ThorimNoteLateHoldOpened(Player* tank);
void ThorimNoteLateHoldExternal(Player* healer);
void ThorimNoteHandGiven(Player* paladin);
void ThorimNoteHealAhead(Player* healer, PredictiveHealing::HealAhead const& plan);
void ThorimNoteSpikeHeal(Player* healer, PredictiveHealing::SpikeAnswer const& answer);

bool ThorimFollowMasterStripped(Player const* bot);
bool ThorimFollowMasterRestoreDue(Player* bot);
void TrackThorimEngagement(ThorimEncounterState& state, Unit* boss);
void ResetThorimEncounterState(PlayerbotAI* botAI);
void TickThorim(PlayerbotAI* botAI);
}

#endif
