/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsState.h"

#include "GormokBombs.h"
#include "GormokTanks.h"
#include "IcehowlBreath.h"
#include "IcehowlCharge.h"
#include "InstanceScript.h"
#include "JormungarsMoves.h"
#include "JormungarsThreat.h"
#include "JormungarsToxin.h"
#include "NorthrendBeastsStateWrite.h"
#include "NorthrendBeastsTanks.h"
#include "ToCEncounterGate.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr float ICEHOWL_SEARCH_RADIUS = 200.0f;
constexpr uint32 ICEHOWL_SEARCH_INTERVAL_MS = 1000;

constexpr float MELEE_ACIDMAW_MARGIN = 5.0f;

void FindIcehowl(Player* bot, BeastsState& state)
{
    ObjectGuid& guid = state.beasts[ICEHOWL];
    if (bot->GetMap()->GetCreature(guid) ||
        (state.icehowlSearchMs && getMSTimeDiff(*state.icehowlSearchMs, state.readMs) < ICEHOWL_SEARCH_INTERVAL_MS))
        return;

    state.icehowlSearchMs = state.readMs;
    GuidVector const found = EncounterHelpers::FindCreatureGuidsAround(bot, *bot, ICEHOWL_SEARCH_RADIUS,
                                                                       {static_cast<uint32>(ToCNpcs::NPC_ICEHOWL)});
    guid = found.empty() ? ObjectGuid::Empty : found.front();
}

void RefreshBeasts(Player* bot, InstanceScript* instance, BeastsState& state)
{
    state.beasts[GORMOK] = instance->GetGuidData(TOC_DATA_GORMOK);
    state.beasts[ACIDMAW] = instance->GetGuidData(TOC_DATA_ACIDMAW);
    state.beasts[DREADSCALE] = instance->GetGuidData(TOC_DATA_DREADSCALE);
    FindIcehowl(bot, state);

    Creature* gormok = EngagedCreature(bot, state.beasts[GORMOK]);
    Creature* acidmaw = EngagedCreature(bot, state.beasts[ACIDMAW]);
    Creature* dreadscale = EngagedCreature(bot, state.beasts[DREADSCALE]);
    Creature* icehowl = EngagedCreature(bot, state.beasts[ICEHOWL]);
    bool const bothWorms = acidmaw && dreadscale;

    state.stage = (gormok ? BEASTS_STAGE_GORMOK : 0) | (acidmaw || dreadscale ? BEASTS_STAGE_WORMS : 0) |
                  (icehowl ? BEASTS_STAGE_ICEHOWL : 0);

    float const gap = bothWorms ? dreadscale->GetHealthPct() - acidmaw->GetHealthPct() : 0.0f;
    if (!bothWorms || gap >= MELEE_ACIDMAW_MARGIN)
        state.meleeOnAcidmaw = false;
    else if (gap <= -MELEE_ACIDMAW_MARGIN)
        state.meleeOnAcidmaw = true;

    bool const dreadscaleMobile = !acidmaw || (dreadscale && IsWormMobile(dreadscale) && !IsWormMobile(acidmaw));
    std::array<Creature*, DUTY_COUNT> beasts{};
    beasts[HOLD_GORMOK] = beasts[SWAP_GORMOK] = gormok;
    beasts[HOLD_ICEHOWL] = icehowl;
    beasts[HOLD_MOBILE_WORM] = dreadscaleMobile ? dreadscale : acidmaw;
    beasts[HOLD_STATIONARY_WORM] = !bothWorms ? nullptr : dreadscaleMobile ? acidmaw : dreadscale;
    for (std::size_t duty = 0; duty < DUTY_COUNT; ++duty)
        state.dutyBeast[duty] = beasts[duty] ? beasts[duty]->GetGUID() : ObjectGuid::Empty;

    DealDuties(bot, state, beasts);
}
}

void TickNorthrendBeasts(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!bot->FindMap() || bot->GetMapId() != TRIAL_OF_THE_CRUSADER_MAP_ID || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    BeastsFight& fight = beastsFights.For(bot->GetInstanceId());
    if (InstanceScript* instance = bot->GetInstanceScript(); instance && fight.beasts.Claim())
        RefreshBeasts(bot, instance, fight.beasts);

    if (fight.charge.Claim())
        RefreshCharge(bot, fight.charge);

    if (fight.worms.Claim())
        RefreshWorms(bot, fight.worms);

    UpdateWormBrake(bot, fight.worms);
    PlanWormMove(bot, fight.worms);

    if (bot->IsAlive() && fight.breath.Claim())
        RefreshBreath(bot, fight.breath);

    if (bot->IsAlive() && fight.bombs.Claim())
        ScanFireBombs(bot, fight.bombs);

    if (fight.impaleReset.Claim())
        RefreshImpaleReset(bot, fight.impaleReset);

    if (bot->IsAlive() && (ViewOf(bot).heal || !ViewOf(bot).tank) && fight.toxinHeals.Claim())
        RefreshToxinHeals(bot, fight.toxinHeals);
}
}
