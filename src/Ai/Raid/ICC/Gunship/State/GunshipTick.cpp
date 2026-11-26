/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GunshipState.h"

#include <algorithm>
#include <string>
#include <vector>

#include "GunshipBoarding.h"
#include "GunshipDefensives.h"
#include "GunshipHazards.h"
#include "GunshipStands.h"
#include "GunshipStateWrite.h"
#include "Group.h"
#include "ICCEncounterGate.h"
#include "InstanceScript.h"
#include "Playerbots.h"
#include "RaidDifficulty.h"
#include "RaidObs.h"
#include "SpellAuras.h"
#include "Timer.h"
#include "Transport.h"

namespace IccGunship
{
namespace
{
constexpr uint32 GSB_UNIT_SCAN_MS = 200;
constexpr uint32 GSB_ROSTER_MS = 1000;

constexpr float SKYBREAKER_EDGE_ROWS[] = {-20.5f, -16.0f};
constexpr float SKYBREAKER_EDGE_X0 = -29.0f;
constexpr uint32 SKYBREAKER_EDGE_COUNT = 7;
constexpr float SKYBREAKER_DECK_Z = 21.0f;
constexpr float ORGRIMS_HAMMER_EDGE_ROWS[] = {26.5f, 22.0f};
constexpr float ORGRIMS_HAMMER_EDGE_X0 = -12.0f;
constexpr uint32 ORGRIMS_HAMMER_EDGE_COUNT = 8;
constexpr float EDGE_SPACING = 5.0f;

float OrgrimsHammerDeckZ(float x) { return 34.35f + 0.068f * x; }

template <class Fn>
void ForEachPassenger(Transport* ship, Fn&& fn)
{
    if (!ship)
        return;

    for (WorldObject* passenger : ship->GetPassengers())
        if (Creature* creature = passenger ? passenger->ToCreature() : nullptr)
            fn(creature);

    if (MotionTransport* motion = ship->ToMotionTransport())
        for (WorldObject* passenger : motion->GetStaticPassengers())
            if (Creature* creature = passenger ? passenger->ToCreature() : nullptr)
                fn(creature);
}

void BuildEdgeSlots(GsbState& state, Transport* home, GsbSide const& side)
{
    state.edgeSlots.clear();
    bool const sky = IsSkybreaker(home->GetEntry());
    float const* rows = sky ? SKYBREAKER_EDGE_ROWS : ORGRIMS_HAMMER_EDGE_ROWS;
    float const x0 = sky ? SKYBREAKER_EDGE_X0 : ORGRIMS_HAMMER_EDGE_X0;
    uint32 const count = sky ? SKYBREAKER_EDGE_COUNT : ORGRIMS_HAMMER_EDGE_COUNT;
    for (uint32 row = 0; row < 2; ++row)
    {
        std::vector<Position> slots;
        for (uint32 k = 0; k < count; ++k)
        {
            float x = x0 + EDGE_SPACING * k;
            float y = rows[row];
            float z = sky ? SKYBREAKER_DECK_Z : OrgrimsHammerDeckZ(x);
            home->CalculatePassengerPosition(x, y, z);
            slots.emplace_back(x, y, z);
        }

        std::sort(slots.begin(), slots.end(), [&side](Position const& a, Position const& b)
                  { return a.GetExactDist2d(side.landing) < b.GetExactDist2d(side.landing); });
        state.edgeSlots.insert(state.edgeSlots.end(), slots.begin(), slots.end());
    }
}

void RefreshUnits(GsbState& state, Player* bot, GsbSide const& side, uint32 now, bool live)
{
    if (state.unitsMs && getMSTimeDiff(state.unitsMs, now) < GSB_UNIT_SCAN_MS)
        return;

    state.unitsMs = now;
    InstanceScript* instance = bot->GetInstanceScript();
    if (!instance)
        return;

    state.homeShip = instance->GetGuidData(ICC_BOSS_GUNSHIP_BATTLE);
    state.enemyShip = instance->GetGuidData(GSB_DATA_ENEMY_GUNSHIP);
    state.captain.Clear();
    state.mage.Clear();
    state.cannons.clear();
    state.gunners.clear();
    state.mortars.clear();
    state.boarders.clear();

    Transport* home = Ship(bot, state.homeShip);
    if (home && live)
        BuildEdgeSlots(state, home, side);

    ObjectGuid mageFallback;
    auto const sort = [&state, &side, &mageFallback, bot](Creature* creature)
    {
        if (!creature->IsAlive())
            return;

        uint32 const entry = creature->GetEntry();
        if (entry == side.cannon)
        {
            if (creature->IsFriendlyTo(bot))
                state.cannons.push_back(creature->GetGUID());
        }
        else if (!creature->IsHostileTo(bot))
            return;
        else if (entry == side.captain)
        {
            if (!state.captain || creature->IsInCombat())
                state.captain = creature->GetGUID();
        }
        else if (entry == side.mage)
        {
            if (creature->FindCurrentSpellBySpellId(SPELL_BELOW_ZERO))
                state.mage = creature->GetGUID();
            else if (!creature->FindCurrentSpellBySpellId(SPELL_GSB_SHADOW_CHANNELING))
                mageFallback = creature->GetGUID();
        }
        else if (entry == side.gunner)
            state.gunners.push_back(creature->GetGUID());
        else if (entry == side.mortar)
            state.mortars.push_back(creature->GetGUID());
        else if (entry == side.marine || entry == side.sergeant)
            state.boarders.push_back(creature->GetGUID());
    };
    ForEachPassenger(home, sort);
    ForEachPassenger(Ship(bot, state.enemyShip), sort);
    if (!state.mage)
        state.mage = mageFallback;
}

void RefreshRoster(GsbState& state, Player* bot, uint32 now)
{
    if (state.rosterMs && getMSTimeDiff(state.rosterMs, now) < GSB_ROSTER_MS)
        return;

    state.rosterMs = now;
    std::vector<Player*> tanks;
    std::vector<Player*> healers;
    std::vector<Player*> ranged;
    std::vector<Player*> melee;
    auto const add = [&](Player* member)
    {
        if (!member || !member->IsAlive() || !member->IsInWorld() || member->GetMapId() != bot->GetMapId() ||
            member->GetInstanceId() != bot->GetInstanceId() || !IsDutyBot(member))
            return;

        if (IsTankPlayer(member))
            tanks.push_back(member);
        else if (IsHealPlayer(member))
            healers.push_back(member);
        else if (IsRangedDpsPlayer(member))
            ranged.push_back(member);
        else
            melee.push_back(member);
    };

    if (Group* group = bot->GetGroup())
        for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
            add(ref->GetSource());
    else
        add(bot);

    auto const byGuid = [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); };
    std::sort(healers.begin(), healers.end(), byGuid);
    std::sort(ranged.begin(), ranged.end(), byGuid);
    std::sort(melee.begin(), melee.end(), byGuid);
    std::sort(tanks.begin(), tanks.end(), [](Player* a, Player* b)
              {
                  bool const mainA = PlayerbotAI::IsMainTank(a);
                  bool const mainB = PlayerbotAI::IsMainTank(b);
                  return mainA != mainB ? mainA : a->GetGUID() < b->GetGUID();
              });

    state.duty.clear();
    state.edgeSlot.clear();
    state.rangedBoard = melee.empty();

    for (size_t i = 0; i < tanks.size(); ++i)
        state.duty[tanks[i]->GetGUID()] = i == 0 ? GsbDuty::BoardTank : GsbDuty::HomeTank;

    size_t cannonsLeft = state.cannons.size();
    for (Player* member : ranged)
    {
        if (cannonsLeft)
        {
            --cannonsLeft;
            state.duty[member->GetGUID()] = GsbDuty::Cannon;
        }
        else
            state.duty[member->GetGUID()] = GsbDuty::HomeRanged;
    }

    for (Player* member : melee)
    {
        if (cannonsLeft)
        {
            --cannonsLeft;
            state.duty[member->GetGUID()] = GsbDuty::Cannon;
        }
        else
            state.duty[member->GetGUID()] = GsbDuty::Boarder;
    }

    size_t const homeHealers = IsRaid25Man(bot) ? 2 : 1;
    std::vector<Player*> homeHeal;
    std::vector<Player*> boardHeal;
    for (size_t i = 0; i < healers.size(); ++i)
    {
        bool const home = i < homeHealers;
        state.duty[healers[i]->GetGUID()] = home ? GsbDuty::HomeHeal : GsbDuty::BoardHeal;
        (home ? homeHeal : boardHeal).push_back(healers[i]);
    }

    uint32 slot = 0;
    for (std::vector<Player*> const* members : {&homeHeal, &boardHeal, &ranged})
        for (Player* member : *members)
            state.edgeSlot[member->GetGUID()] = slot++;
}

char const* DutyName(GsbDuty duty)
{
    switch (duty)
    {
        case GsbDuty::BoardTank:
            return "boardtank";
        case GsbDuty::HomeTank:
            return "hometank";
        case GsbDuty::Cannon:
            return "cannon";
        case GsbDuty::Boarder:
            return "boarder";
        case GsbDuty::BoardHeal:
            return "boardheal";
        case GsbDuty::HomeHeal:
            return "homeheal";
        case GsbDuty::HomeRanged:
            return "homeranged";
        default:
            return "none";
    }
}

void ResetLegacyRti(PlayerbotAI* botAI)
{
    Value<std::string>* rti = botAI->GetAiObjectContext()->GetValue<std::string>("rti");
    if (rti->Get() == "star")
        rti->Set("skull");
}
}

void GsbTick(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->GetMapId() != ICC_MAP_ID || !bot->GetInstanceId())
        return;

    ResetLegacyRti(botAI);
    GsbSide const* side = GsbSideOf(bot);
    if (!side)
        return;

    uint32 const instanceId = bot->GetInstanceId();
    bool const live = GsbLive(botAI);
    if (!live)
    {
        GsbState* state = sGsbState.Find(instanceId);
        if (state && state->wasLive)
            sGsbState.Reset(instanceId);

        if (!bot->GetTransport())
            return;
    }

    GsbState& state = sGsbState.For(instanceId);
    state.wasLive = state.wasLive || live;
    uint32 const now = getMSTime();
    RefreshUnits(state, bot, *side, now, live);
    RefreshRoster(state, bot, now);
    RaidObs::NoteDerived(bot, "gsb.duty", DutyName(DutyIn(state, bot)));
    if (!live)
        return;

    UpdateFreeze(botAI, state, now);
    GsbBotDeck(botAI);
    GsbBoardOf(botAI);
    UpdateStand(botAI, state, *side);
    UpdateDefensive(botAI, state, *side);
    CallHumanTank(botAI, state, now);
    if (RaidObs::Active())
        NoteArtilleryCasts(state, bot);
}
}
