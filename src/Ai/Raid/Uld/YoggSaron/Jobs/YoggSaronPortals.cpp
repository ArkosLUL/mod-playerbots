/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronPortals.h"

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
#include "YoggSaronState.h"

namespace UldYoggSaron
{
YoggSaronPortalWave YoggSaronPortalWaveState(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (YoggSaronPhase(botAI) != 2)
        return YoggSaronPortalWave();

    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    uint32 const now = getMSTime();

    YoggSaronPortalWave answer;
    answer.active = true;
    answer.ordinal = state ? state->waveOrdinal : 0;
    answer.portalsUp =
        bot->FindNearestCreature(NPC_DESCEND_INTO_MADNESS, ULDUAR_YOGG_SARON_PORTAL_SEARCH_RADIUS, true) != nullptr;

    int32 const remaining = static_cast<int32>((state ? state->nextWaveMs : 0) - now);
    answer.msToNextWave = remaining > 0 ? static_cast<uint32>(remaining) : 0;

    return answer;
}

namespace
{
YoggSaronPortalWave AdvanceYoggSaronPortalWave(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();

    if (YoggSaronPhase(botAI) != 2)
    {
        state.phase2StartMs = 0;
        state.lastWaveMs = 0;
        state.nextWaveMs = 0;
        return YoggSaronPortalWave();
    }

    state.phase3StartMs = 0;
    state.lastRoarMs = 0;
    state.tankSwap = YoggSaronEncounterState::TankSwap();
    state.tankLohClaims.clear();
    state.kickNudges.clear();

    bool const portalsUp =
        bot->FindNearestCreature(NPC_DESCEND_INTO_MADNESS, ULDUAR_YOGG_SARON_PORTAL_SEARCH_RADIUS, true) != nullptr;

    if (!state.phase2StartMs)
    {
        state.phase2StartMs = now;
        state.nextWaveMs = now + ULDUAR_YOGG_SARON_PORTAL_FIRST_WAVE_MS;
    }

    if (portalsUp &&
        (!state.lastWaveMs || getMSTimeDiff(state.lastWaveMs, now) > ULDUAR_YOGG_SARON_PORTAL_WAVE_DEBOUNCE_MS))
    {
        state.lastWaveMs = now;
        state.nextWaveMs = now + ULDUAR_YOGG_SARON_PORTAL_WAVE_PERIOD_MS;
        ++state.waveOrdinal;
        state.wave = state.waveOrdinal;
    }
    // Signed on purpose: getMSTimeDiff reads a wave still ahead as a timer wrap, ~4.29e9 ms late.
    else if (!portalsUp && state.nextWaveMs &&
             static_cast<int32>(now - state.nextWaveMs) > static_cast<int32>(ULDUAR_YOGG_SARON_PORTAL_WAVE_DEBOUNCE_MS))
    {
        state.nextWaveMs += ULDUAR_YOGG_SARON_PORTAL_WAVE_PERIOD_MS;
    }

    YoggSaronPortalWave answer;
    answer.active = true;
    answer.ordinal = state.waveOrdinal;
    answer.portalsUp = portalsUp;

    int32 const remaining = static_cast<int32>(state.nextWaveMs - now);
    answer.msToNextWave = remaining > 0 ? static_cast<uint32>(remaining) : 0;

    return answer;
}
}

std::vector<Player*> GetYoggSaronBrainTeam(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();

    Group* group = bot->GetGroup();
    if (!group)
        return {};

    uint32 size = IsRaid25Man(bot) ? ULDUAR_YOGG_SARON_PORTAL_SPOTS_25MAN
                                  : ULDUAR_YOGG_SARON_PORTAL_SPOTS_10MAN;

    Player* master = botAI->GetMaster();
    bool const masterTakesOne = master && master->GetGroup() == group && !PlayerbotAI::IsTank(master);
    if (masterTakesOne && size)
        --size;

    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);

    std::vector<Player*> melee, healers, ranged;
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || PlayerbotAI::IsTank(member))
            continue;

        if (masterTakesOne && member == master)
            continue;

        if (state && state->benched.count(member->GetGUID()))
            continue;

        if (PlayerbotAI::IsHeal(member))
            healers.push_back(member);
        else if (PlayerbotAI::IsMelee(member))
            melee.push_back(member);
        else
            ranged.push_back(member);
    }

    auto const byGuid = [](Player* left, Player* right) { return left->GetGUID() < right->GetGUID(); };
    std::sort(melee.begin(), melee.end(), byGuid);
    std::sort(ranged.begin(), ranged.end(), byGuid);

    auto const wieldsValanyr = [](Player* healer)
    {
        Item* mainHand = healer->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
        return mainHand && mainHand->GetEntry() == ITEM_VALANYR;
    };
    auto const mobileRank = [](Player* healer)
    {
        switch (healer->getClass())
        {
            case CLASS_PRIEST:
                return 0;
            case CLASS_DRUID:
                return 1;
            case CLASS_SHAMAN:
                return 2;
            case CLASS_PALADIN:
                return 3;
            default:
                return 4;
        }
    };
    std::sort(healers.begin(), healers.end(),
              [&](Player* left, Player* right)
              {
                  bool const leftValanyr = wieldsValanyr(left);
                  if (leftValanyr != wieldsValanyr(right))
                      return leftValanyr;

                  int const leftRank = mobileRank(left);
                  int const rightRank = mobileRank(right);
                  return leftRank != rightRank ? leftRank < rightRank : left->GetGUID() < right->GetGUID();
              });

    bool const botHealerGoes = !healers.empty() && !(masterTakesOne && PlayerbotAI::IsHeal(master));
    if (botHealerGoes && size && melee.size() >= size)
        melee.resize(size - 1);

    std::vector<Player*> team = melee;
    auto otherHealers = healers.begin();
    if (botHealerGoes)
        team.push_back(*otherHealers++);
    team.insert(team.end(), ranged.begin(), ranged.end());
    team.insert(team.end(), otherHealers, healers.end());

    if (team.size() > size)
        team.resize(size);

    return team;
}

namespace
{
bool YoggSaronPortalOpen(Creature const* portal)
{
    return portal && portal->IsAlive() && portal->HasNpcFlag(UNIT_NPC_FLAG_SPELLCLICK);
}

bool YoggSaronPortalClaimedByOther(Player* bot, YoggSaronEncounterState const& state, Creature const* portal,
                                   uint32 spotCount)
{
    for (auto const& [guid, slot] : state.portalSlot)
    {
        if (guid == bot->GetGUID() || slot >= spotCount ||
            portal->GetExactDist2d(ULDUAR_YOGG_SARON_PORTAL_SPOTS[slot]) > ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS)
            continue;

        Player* owner = ObjectAccessor::GetPlayer(*bot, guid);
        return owner && owner->IsAlive() && !YoggSaronOnBrainLevel(owner);
    }

    return false;
}

void YoggSaronBenchLowSanity(Player* bot, YoggSaronEncounterState& state)
{
    std::unordered_set<ObjectGuid> low;
    if (Group* group = bot->GetGroup())
    {
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
        {
            Player* member = ref->GetSource();
            if (member && member->IsAlive() && YoggSaronSanityOf(member) < ULDUAR_YOGG_SARON_BRAIN_TEAM_MIN_SANITY)
                low.insert(member->GetGUID());
        }
    }

    std::vector<ObjectGuid> const was(state.benched.begin(), state.benched.end());
    for (ObjectGuid const& guid : was)
        if (!low.count(guid))
            state.benched.erase(guid);

    for (ObjectGuid const& guid : low)
        state.benched.insert(guid);
}
}

void UpdateYoggSaronPortals(YoggSaronEncounterState& state, PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();

    YoggSaronPortalWave const wave = AdvanceYoggSaronPortalWave(state, botAI);
    if (!wave.active)
        return;

    uint32 const spotCount = IsRaid25Man(bot) ? ULDUAR_YOGG_SARON_PORTAL_SPOTS_25MAN
                                             : ULDUAR_YOGG_SARON_PORTAL_SPOTS_10MAN;

    uint32 const assignmentWave = wave.ordinal + (wave.portalsUp ? 0 : 1);

    bool teamBack = false;
    if (!wave.portalsUp && wave.ordinal && state.returnPlanWave != assignmentWave)
    {
        Creature* brain = YoggSaronNearestCreature(botAI, NPC_BRAIN);
        teamBack = brain && brain->IsAlive() && !brain->FindCurrentSpellBySpellId(SPELL_INDUCE_MADNESS);
    }

    bool const newWave = state.slotWave != assignmentWave;

    if (newWave || teamBack || (wave.portalsUp && !state.slotPortalsUp))
    {
        if (teamBack)
            state.returnPlanWave = assignmentWave;

        if (newWave || teamBack)
            YoggSaronBenchLowSanity(bot, state);

        std::unordered_map<ObjectGuid, uint8> const previous = newWave || teamBack
                                                                    ? std::unordered_map<ObjectGuid, uint8>()
                                                                    : state.portalSlot.Raw();

        state.slotWave = assignmentWave;
        state.slotPortalsUp = wave.portalsUp;
        state.portalSlot.clear();
        state.brainTeam.clear();

        std::vector<Player*> const team = GetYoggSaronBrainTeam(botAI);
        std::vector<bool> taken(spotCount, false);
        for (Player* member : team)
        {
            auto const held = previous.find(member->GetGUID());
            if (held == previous.end() || held->second >= spotCount || taken[held->second] ||
                member->GetExactDist2d(ULDUAR_YOGG_SARON_PORTAL_SPOTS[held->second]) >
                    ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS)
                continue;

            taken[held->second] = true;
            state.portalSlot[member->GetGUID()] = held->second;
        }

        for (Player* member : team)
            state.brainTeam.insert(member->GetGUID());

        while (true)
        {
            Player* pick = nullptr;
            uint32 pickSlot = spotCount;
            float pickDistance = 0.0f;
            for (Player* member : team)
            {
                if (state.portalSlot.count(member->GetGUID()))
                    continue;

                for (uint32 candidate = 0; candidate < spotCount; ++candidate)
                {
                    if (taken[candidate])
                        continue;

                    float const distance = member->GetExactDist2d(ULDUAR_YOGG_SARON_PORTAL_SPOTS[candidate]);
                    if (!pick || distance < pickDistance)
                    {
                        pick = member;
                        pickSlot = candidate;
                        pickDistance = distance;
                    }
                }
            }

            if (!pick)
                break;

            taken[pickSlot] = true;
            state.portalSlot[pick->GetGUID()] = static_cast<uint8>(pickSlot);
        }
    }
}

YoggSaronPortalIntent YoggSaronPortalPlan(PlayerbotAI* botAI, Position& spot)
{
    Player* bot = botAI->GetBot();

    YoggSaronPortalWave const wave = YoggSaronPortalWaveState(botAI);
    if (!wave.active)
        return YOGG_SARON_PORTAL_NOT_TEAM;

    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);

    uint32 const spotCount = IsRaid25Man(bot) ? ULDUAR_YOGG_SARON_PORTAL_SPOTS_25MAN
                                             : ULDUAR_YOGG_SARON_PORTAL_SPOTS_10MAN;

    uint8 slot = 0;
    bool assigned = false;
    if (state)
    {
        auto const assignment = state->portalSlot.find(bot->GetGUID());
        if (assignment != state->portalSlot.end())
        {
            slot = assignment->second;
            assigned = true;
        }
    }

    YoggSaronPortalIntent intent = YOGG_SARON_PORTAL_NOT_TEAM;
    if (assigned)
    {
        spot = ULDUAR_YOGG_SARON_PORTAL_SPOTS[slot];

        if (wave.portalsUp)
        {
            std::list<Creature*> portals;
            bot->GetCreatureListWithEntryInGrid(portals, NPC_DESCEND_INTO_MADNESS,
                                                ULDUAR_YOGG_SARON_PORTAL_SEARCH_RADIUS);

            portals.remove_if([](Creature* portal) { return !YoggSaronPortalOpen(portal); });

            auto const atSpot = [&spot](Creature* portal)
            { return portal->GetExactDist2d(spot) <= ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS; };
            if (std::none_of(portals.begin(), portals.end(), atSpot))
            {
                Creature* nearest = nullptr;
                for (Creature* portal : portals)
                    if (!YoggSaronPortalClaimedByOther(bot, *state, portal, spotCount) &&
                        (!nearest || bot->GetExactDist2d(portal) < bot->GetExactDist2d(nearest)))
                        nearest = portal;

                if (nearest)
                    spot = nearest->GetPosition();
            }
        }

        float const distance = bot->GetExactDist2d(spot);
        if (distance <= ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS)
            intent = YOGG_SARON_PORTAL_HOLDING;
        else if (wave.portalsUp)
            intent = YOGG_SARON_PORTAL_LATE;
        else
        {
            float const speed = bot->GetSpeed(MOVE_RUN);
            uint32 lead = ULDUAR_YOGG_SARON_PORTAL_SPREAD_LEAD_FLOOR_MS;
            if (speed > 0.0f)
                lead = std::max(lead, static_cast<uint32>(distance / speed *
                                                          ULDUAR_YOGG_SARON_PORTAL_SPREAD_LEAD_SAFETY *
                                                          IN_MILLISECONDS));

            intent = wave.msToNextWave > lead ? YOGG_SARON_PORTAL_WAITING : YOGG_SARON_PORTAL_SPREADING;
        }
    }

    if (RaidObs::Active())
    {
        char const* names[] = {"notteam", "waiting", "spreading", "holding", "late"};
        RaidObs::NoteDerived(bot, "yogg.portal", names[intent]);
    }

    return intent;
}

Creature* YoggSaronPlannedPortal(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (YoggSaronRoomOf(bot) != YOGG_SARON_ROOM_ARENA)
        return nullptr;

    Position spot;
    if (YoggSaronPortalPlan(botAI, spot) != YOGG_SARON_PORTAL_HOLDING)
        return nullptr;

    std::list<Creature*> portals;
    bot->GetCreatureListWithEntryInGrid(portals, NPC_DESCEND_INTO_MADNESS,
                                        ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS * 2.0f);
    for (Creature* portal : portals)
        if (YoggSaronPortalOpen(portal) &&
            portal->GetExactDist2d(spot) <= ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS)
            return portal;

    return nullptr;
}

bool YoggSaronPortalWalkPending(PlayerbotAI* botAI)
{
    Position spot;
    YoggSaronPortalIntent const intent = YoggSaronPortalPlan(botAI, spot);

    return intent == YOGG_SARON_PORTAL_SPREADING || intent == YOGG_SARON_PORTAL_HOLDING ||
           intent == YOGG_SARON_PORTAL_LATE;
}

Player* YoggSaronHealerOnTheWayDown(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Group* group = bot->GetGroup();
    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    if (!group || !state)
        return nullptr;

    Player* const master = botAI->GetMaster();
    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive() || !PlayerbotAI::IsHeal(member) ||
            YoggSaronRoomOf(member) != YOGG_SARON_ROOM_ARENA ||
            (member != master && !state->portalSlot.count(member->GetGUID())))
            continue;

        std::list<Creature*> portals;
        member->GetCreatureListWithEntryInGrid(portals, NPC_DESCEND_INTO_MADNESS,
                                               ULDUAR_YOGG_SARON_PORTAL_SEARCH_RADIUS);
        if (std::any_of(portals.begin(), portals.end(), [](Creature* portal) { return YoggSaronPortalOpen(portal); }))
            return member;
    }

    return nullptr;
}

bool YoggSaronHoldingPortalSpot(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->GetPositionZ() < ULDUAR_YOGG_SARON_BOSS_ROOM_AXIS_Z_PATHING_ISSUE_DETECT)
        return false;

    YoggSaronEncounterState const* state = YoggSaronStateOf(bot);
    if (!state)
        return false;

    auto const assignment = state->portalSlot.find(bot->GetGUID());
    if (assignment == state->portalSlot.end() ||
        bot->GetExactDist2d(ULDUAR_YOGG_SARON_PORTAL_SPOTS[assignment->second]) > ULDUAR_YOGG_SARON_PORTAL_CLICK_RADIUS)
        return false;

    Position spot;
    return YoggSaronPortalPlan(botAI, spot) == YOGG_SARON_PORTAL_HOLDING;
}
}
