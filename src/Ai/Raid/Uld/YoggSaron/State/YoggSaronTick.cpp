/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronState.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <iterator>
#include <limits>
#include <list>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "AiObjectContext.h"
#include "CellImpl.h"
#include "Creature.h"
#include "DBCEnums.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Group.h"
#include "InstanceScript.h"
#include "Item.h"
#include "LastMovementValue.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidHumanTankCall.h"
#include "RaidInstanceState.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include "Timer.h"
#include "UldEncounterGate.h"
#include "UldHardMode.h"
#include "Unit.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include "YoggSaronCommon.h"
#include "YoggSaronSara.h"
#include "YoggSaronNova.h"
#include "YoggSaronIllusions.h"
#include "YoggSaronBrain.h"
#include "YoggSaronTentacles.h"
#include "YoggSaronBeacon.h"
#include "YoggSaronTanks.h"
#include "YoggSaronTankSaves.h"
#include "YoggSaronAreaTaunt.h"
#include "YoggSaronInterrupts.h"
#include "YoggSaronRoar.h"
#include "YoggSaronPortals.h"
#include "YoggSaronPhase3.h"
#include "YoggSaronPredict.h"
#include "YoggSaronBrainLink.h"
#include "YoggSaronStateWrite.h"

namespace UldYoggSaron
{
namespace
{
void YoggSaronTickRtiMark(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (YoggSaronRoomOf(bot) != YOGG_SARON_ROOM_ARENA)
        return;

    std::string const mark = botAI->GetAiObjectContext()->GetValue<std::string>("rti")->Get();
    if (mark == "skull" || mark == "diamond")
        return;

    botAI->GetAiObjectContext()->GetValue<std::string>("rti")->Set("skull");
}

void YoggSaronDropWalkBookedOnOtherLevel(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    LastMovement& last = botAI->GetAiObjectContext()->GetValue<LastMovement&>("last movement")->Get();
    if (!last.msTime || last.lastMoveShort.GetMapId() != bot->GetMapId() || (!bot->isMoving() && !last.IsHoldActive()))
        return;

    float const axis = ULDUAR_YOGG_SARON_BOSS_ROOM_AXIS_Z_PATHING_ISSUE_DETECT;
    if ((last.lastMoveShort.GetPositionZ() < axis) == (bot->GetPositionZ() < axis))
        return;

    uint32 const phase = YoggSaronPhase(botAI);
    if (phase != 2 && phase != 3)
        return;

    last.clear();
    if (RaidObs::Active())
        RaidObs::Note(bot, "yogg.levelwalk", "dropped");
}

std::string DescribeCloudReach(Player* bot)
{
    float const fromMiddle =
        bot->GetDistance2d(ULDUAR_YOGG_SARON_MIDDLE.GetPositionX(), ULDUAR_YOGG_SARON_MIDDLE.GetPositionY());

    constexpr size_t orbits = sizeof(ULDUAR_YOGG_SARON_CLOUD_ORBITS) / sizeof(ULDUAR_YOGG_SARON_CLOUD_ORBITS[0]);

    std::string reach;
    for (size_t orbit = 0; orbit < orbits; ++orbit)
    {
        if (std::abs(fromMiddle - ULDUAR_YOGG_SARON_CLOUD_ORBITS[orbit]) > ULDUAR_YOGG_SARON_CLOUD_SUMMON_REACH)
            continue;

        if (!reach.empty())
            reach += "+";

        reach += "orbit" + std::to_string(orbit + 1);
    }

    return reach.empty() ? "clear" : reach;
}

void NoteYoggSaronHazards(Player* bot, uint32 phase)
{
    if (phase == 2 || phase == 3)
        RaidObs::NoteHazardCircle(bot->GetMap(), SPELL_KNOCK_BACK_TRIGGERED, ULDUAR_YOGG_SARON_MIDDLE,
                                  ULDUAR_YOGG_SARON_BODY_KNOCKBACK_RADIUS, ULDUAR_YOGG_SARON_OBS_SCAN_INTERVAL_MS);

    std::list<Creature*> crushers;
    bot->GetCreatureListWithEntryInGrid(crushers, NPC_CRUSHER_TENTACLE, ULDUAR_YOGG_SARON_P2_SPACING_MAX_FROM_MIDDLE);
    for (Creature* crusher : crushers)
    {
        if (!crusher->IsAlive())
            continue;

        char params[80];
        snprintf(params, sizeof(params), "\"facing\":%.2f,\"arc\":%.1f,\"range\":%.1f", crusher->GetOrientation(),
                 ULDUAR_YOGG_SARON_CRUSH_TRIGGER_ARC, ULDUAR_YOGG_SARON_CRUSH_RANGE);

        RaidObs::NoteHazard(bot->GetMap(), SPELL_CRUSH_CONE, crusher->GetPosition(), "wedge", params,
                            ULDUAR_YOGG_SARON_OBS_SCAN_INTERVAL_MS);
    }
}

void TickYoggSaronObs(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    if (!RaidObs::Active())
        return;

    Player* bot = botAI->GetBot();

    YoggSaronHandover const handover = YoggSaronHandoverState(botAI);
    char const* handoverNote = "clear";
    if (handover.clearing)
        handoverNote = PlayerbotAI::IsTank(bot) ? "clearing" : YoggSaronHandoverChased(bot) ? "lead" : "away";
    else if (handover.active || state.handoverRingMs)
        handoverNote = "holding";

    RaidObs::NoteDerived(bot, "yogg.handover", handoverNote);

    uint32 const now = getMSTime();
    uint32& last = state.obsScanMs[bot->GetGUID()];
    if (last && getMSTimeDiff(last, now) < ULDUAR_YOGG_SARON_OBS_SCAN_INTERVAL_MS)
        return;

    last = now;
    uint32 const phase = YoggSaronPhase(botAI);
    state.phase = phase;

    bool noteHazards = false;
    if (phase &&
        (!state.hazardNoteMs || getMSTimeDiff(state.hazardNoteMs, now) >= ULDUAR_YOGG_SARON_OBS_SCAN_INTERVAL_MS))
    {
        state.hazardNoteMs = now;
        noteHazards = true;
    }

    RaidObs::NoteDerived(bot, "yogg.engaged", phase ? "engaged" : "idle");

    if (!phase)
        return;

    char const* roomNames[] = {"none", "arena", "stormwind", "icecrown", "chamber", "brain"};
    YoggSaronRoom const room = YoggSaronRoomOf(bot);
    RaidObs::NoteDerived(bot, "yogg.room", roomNames[room]);

    if (room == YOGG_SARON_ROOM_ARENA)
    {
        RaidObs::NoteDerived(bot, "yogg.cloudreach", DescribeCloudReach(bot));

        bool const handover = phase == 1 && YoggSaronHandoverState(botAI).active;

        if (phase != 1 || handover)
            RaidObs::NoteDerived(bot, "yogg.knockback", YoggSaronInBodyKnockback(bot) ? "inside" : "clear");

        if (phase == 2 || phase == 3)
        {
            std::vector<Position> const wedges = GetYoggSaronCrushWedges(botAI, ULDUAR_YOGG_SARON_CRUSH_RANGE);
            char const* crush = "clear";
            if (YoggSaronInCrusherReach(botAI, ULDUAR_YOGG_SARON_CRUSHER_REACH_TRIGGER_RADIUS))
                crush = "reach";
            else if (InYoggSaronCrushWedge(wedges, bot->GetPositionX(), bot->GetPositionY(),
                                           ULDUAR_YOGG_SARON_CRUSH_TRIGGER_ARC))
                crush = "wedge";
            else if (!wedges.empty())
                crush = "range";

            RaidObs::NoteDerived(bot, "yogg.crush", crush);

            if (phase == 2 && PlayerbotAI::IsMelee(bot))
            {
                Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
                bool const engaged = target && target->GetEntry() == NPC_CRUSHER_TENTACLE &&
                                     YoggSaronCrusherStunHolds(botAI, target);
                RaidObs::NoteDerived(bot, "yogg.stunned", engaged ? "engage" : "clear");
            }

            RaidObs::NoteDerived(
                bot, "yogg.deathray",
                bot->FindNearestCreature(NPC_DEATH_RAY, ULDUAR_YOGG_SARON_DEATH_RAY_TRIGGER_RADIUS, true) ? "inside"
                                                                                                          : "clear");
        }

        if (noteHazards)
            NoteYoggSaronHazards(bot, phase);

        return;
    }

    if (room == YOGG_SARON_ROOM_NONE)
        return;

    YoggSaronRoomStateOf(botAI);

    size_t const skulls = GetYoggSaronSkullsInArc(botAI).size();
    RaidObs::NoteDerived(bot, "yogg.skull", skulls ? std::to_string(skulls) + " in arc" : "clear");

    Unit* tentacle = YoggSaronLiveIllusionMob(botAI, ULDUAR_YOGG_SARON_SEARCH_RANGE);
    if (!tentacle)
    {
        RaidObs::NoteDerived(bot, "yogg.tentacle", "none");
        return;
    }

    float const reach = bot->GetExactDist2d(tentacle);
    RaidObs::NoteDerived(bot, "yogg.tentacle",
                         reach <= sPlayerbotAIConfig.MeleeDistance   ? "melee"
                         : reach <= sPlayerbotAIConfig.SpellDistance ? "spell"
                                                                     : "far");
}

void NoteYoggSaronFlips(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!RaidObs::Active() || !group || YoggSaronRoomOf(bot) != YOGG_SARON_ROOM_ARENA)
        return;

    constexpr uint32 scanIntervalMs = 250;
    uint32 const now = getMSTime();
    if (getMSTimeDiff(state.obsFlipScanMs, now) < scanIntervalMs)
        return;

    state.obsFlipScanMs = now;
    if (!YoggSaronInPhase3(botAI))
    {
        state.obsTankHolds.clear();
        return;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || member->GetMap() != bot->GetMap())
            continue;

        for (Unit* attacker : member->getAttackers())
        {
            if (attacker->GetVictim() != member)
                continue;

            ObjectGuid const guardian = attacker->GetGUID();
            if (!IsYoggSaronHoldableGuardian(attacker))
            {
                state.obsTankHolds.erase(guardian);
                continue;
            }

            auto const held = state.obsTankHolds.find(guardian);
            if (PlayerbotAI::IsTank(member))
            {
                if (held == state.obsTankHolds.end() || held->second.tank != member->GetGUID())
                    state.obsTankHolds[guardian] = {member->GetGUID(), now};

                continue;
            }

            if (held == state.obsTankHolds.end())
                continue;

            Player* tank = ObjectAccessor::GetPlayer(*bot, held->second.tank);
            if (tank && tank->IsAlive())
            {
                ThreatManager& threat = attacker->GetThreatMgr();
                RaidObs::Note(member, "yogg.flip",
                              RaidObs::DescribeAssignment(guardian) + " " +
                                  std::to_string(static_cast<int32>(threat.GetThreat(tank))) + " " +
                                  std::to_string(static_cast<int32>(threat.GetThreat(member))) + " " +
                                  std::to_string(getMSTimeDiff(held->second.sinceMs, now)));
            }

            state.obsTankHolds.erase(held);
        }
    }
}

bool YoggSaronHoldsPhase1Guardian(Player* human)
{
    for (Unit* attacker : human->getAttackers())
        if (attacker->GetVictim() == human && attacker->GetEntry() == NPC_GUARDIAN_OF_YS && attacker->IsAlive())
            return true;

    return false;
}

void YoggSaronCallHumanNova(Player* sender, Player* human)
{
    if (!YoggSaronInPhase1Room(human) || !YoggSaronHoldsPhase1Guardian(human))
        return;

    uint32 const weakest = ReadyTankDefensiveSpell(human, false, 0, 0);
    uint32 const needMs = YoggSaronNovaNeedMs(human, weakest && IsMagicOnlyTankDefensive(weakest));
    if (!needMs)
        return;

    CallHumanTankDefensive(sender, human, ReadyTankDefensiveSpell(human, false, 0, needMs), 0,
                           "a Guardian next to you is about to explode", "yogg.humancall");
}

void YoggSaronCallHumanPile(PlayerbotAI* botAI, Player* human)
{
    if (human->getAttackers().empty() || YoggSaronOnBrainLevel(human))
        return;

    Player* sender = botAI->GetBot();
    if (uint32 const saveButton = YoggSaronHumanSaveButton(botAI, human))
    {
        CallHumanTankDefensive(sender, human, saveButton, 0, "Yogg is low and strong Guardians are on you",
                               "yogg.humancall");
        return;
    }

    uint32 const spellId = ReadyTankDefensiveSpell(human, true, 0, 0);
    if (!spellId || YoggSaronHoldsTankButton(botAI, human, spellId))
        return;

    uint32 const healed = YoggSaronPileHealedOn(human);
    if (healed >= ULDUAR_YOGG_SARON_BEACON_PILE_RESET_GUARDIANS)
    {
        CallHumanTankDefensive(sender, human, spellId, 0,
                               "the beacon healed " + std::to_string(healed) + " Guardians on you", "yogg.humancall");
        return;
    }

    uint32 const pile = YoggSaronGuardiansOn(human);
    if (pile >= ULDUAR_YOGG_SARON_TANK_SWAP_MIN_GUARDIANS && human->GetHealthPct() < ULDUAR_YOGG_SARON_TANK_SWAP_PCT)
        CallHumanTankDefensive(sender, human, spellId, 0, std::to_string(pile) + " Guardians on you and you are low",
                               "yogg.humancall");
}

void YoggSaronTickHumanTankCalls(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group || !bot->IsAlive())
        return;

    constexpr uint32 scanIntervalMs = 250;
    uint32 const now = getMSTime();
    if (getMSTimeDiff(state.humanCallScanMs, now) < scanIntervalMs)
        return;

    state.humanCallScanMs = now;

    uint32 const phase = YoggSaronPhase(botAI);
    if (phase != 1 && phase != 3)
        return;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* human = ref->GetSource();
        if (!human || IsYoggSaronBot(human) || !human->IsAlive() || human->GetMap() != bot->GetMap())
            continue;

        if (phase == 1)
            YoggSaronCallHumanNova(bot, human);
        else
            YoggSaronCallHumanPile(botAI, human);
    }
}

void YoggSaronCutCastsInDeathRays(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    if (!group || !bot->IsAlive())
        return;

    uint32 const now = getMSTime();
    if (getMSTimeDiff(state.castCutScanMs, now) < ULDUAR_YOGG_SARON_DEATH_RAY_CAST_CUT_SCAN_MS)
        return;

    state.castCutScanMs = now;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!IsYoggSaronBot(member) || !member->IsAlive() || member->GetMap() != bot->GetMap() ||
            member->GetPositionZ() <= ULDUAR_YOGG_SARON_BOSS_ROOM_AXIS_Z_PATHING_ISSUE_DETECT)
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (!spell || spell->getState() != SPELL_STATE_PREPARING)
            spell = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);

        if (!spell ||
            (spell->getState() != SPELL_STATE_PREPARING && spell->getState() != SPELL_STATE_CASTING) ||
            spell->GetCastTimeRemaining() <= ULDUAR_YOGG_SARON_DEATH_RAY_CAST_FINISH_MS)
            continue;

        PlayerbotAI* memberAI = GET_PLAYERBOT_AI(member);
        if (!memberAI || !memberAI->CanMove() ||
            !member->FindNearestCreature(NPC_DEATH_RAY, ULDUAR_YOGG_SARON_DEATH_RAY_TRIGGER_RADIUS, true))
            continue;

        memberAI->RequestSpellInterrupt();
        if (RaidObs::Active())
            RaidObs::Note(member, "yogg.castcut", std::to_string(spell->GetSpellInfo()->Id));
    }
}
}

void YoggSaronTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    YoggSaronEncounterState& state = yoggSaronStates.For(bot->GetInstanceId());
    state.tickMs = getMSTime();

    if (YoggSaronInPhase1Room(bot))
        StampYoggSaronNovaGates(state, bot);

    YoggSaronTickHumanTankCalls(state, botAI);
    YoggSaronCutCastsInDeathRays(state, botAI);
    YoggSaronTickHandover(state, botAI);
    YoggSaronTickRtiMark(botAI);
    YoggSaronDropWalkBookedOnOtherLevel(botAI);
    YoggSaronTickReprisal(state, botAI);
    YoggSaronTickIllusionShare(state, botAI);
    YoggSaronTickBrainHold(state, botAI);
    YoggSaronTickRoar(state, botAI);
    YoggSaronTickBeacon(state, botAI);
    YoggSaronTickGazeClock(state, botAI);
    YoggSaronTickAreaTaunt(state, botAI);
    YoggSaronTickTankSaves(state, botAI);
    YoggSaronTickPrediction(state, botAI);
    YoggSaronNudgeDrainLifeKicker(state, botAI);
    TickYoggSaronObs(state, botAI);
    NoteYoggSaronFlips(state, botAI);

    if (YoggSaronRoomOf(bot) == YOGG_SARON_ROOM_ARENA)
        UpdateYoggSaronPortals(state, botAI);

    if (!PlayerbotAI::IsTank(bot) && !YoggSaronOnBrainLevel(bot) && YoggSaronInPhase1(botAI))
        ElectYoggSaronPhase1Focus(state, botAI);

    if (PlayerbotAI::IsTank(bot) && botAI->CanMove())
        UpdateYoggSaronPowerBreak(state, botAI);

    if (YoggSaronMayDrag(bot) && !YoggSaronOnBrainLevel(bot))
        UpdateYoggSaronBeaconDrags(state, botAI);

    if (PlayerbotAI::IsTank(bot))
        ReleaseYoggSaronTankSwap(state, bot);

    if (!state.phase3StartMs && YoggSaronPhase3LustWanted(botAI))
        state.phase3StartMs = getMSTime();

    if (YoggSaronOnBrainLevel(bot) && !(PlayerbotAI::IsMelee(bot) && !PlayerbotAI::IsHeal(bot)))
        ScanYoggSaronBrainSpotSight(state, bot);

    if (YoggSaronInPhase2(botAI) && bot->GetPositionZ() >= ULDUAR_YOGG_SARON_BOSS_ROOM_AXIS_Z_PATHING_ISSUE_DETECT)
        PruneYoggSaronBrainLinks(state);
}
}
