/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "ThorimLightning.h"

#include <algorithm>
#include <list>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "ThorimBlizzard.h"
#include "Timer.h"

namespace UldThorim
{
namespace
{
bool ThorimChainLightningCasting(Unit* boss, int32& remainingMs)
{
    Spell* spell = boss ? boss->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    if (!spell || !spell->GetSpellInfo())
        return false;

    uint32 const id = spell->GetSpellInfo()->Id;
    if (id != SPELL_THORIM_CHAIN_LIGHTNING_10 && id != SPELL_THORIM_CHAIN_LIGHTNING_25)
        return false;

    remainingMs = std::max(0, spell->GetCastTimeRemaining());
    return true;
}

bool ThorimChainLightningLanded(ThorimEncounterState const& state)
{
    if (!state.chainLightningEndMs || !state.lightningOrbLitMs)
        return false;

    return GetMSTimeDiffToNow(state.chainLightningEndMs) <=
           GetMSTimeDiffToNow(state.lightningOrbLitMs) + ULDUAR_THORIM_CHAIN_WAIT_LEAD_MS;
}
}

float ThorimConeReach(Player* bot, uint32 setOffMs)
{
    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->lightningOrbLitMs)
        return 0.0f;

    uint32 const warningMs = ULDUAR_THORIM_LIGHTNING_CHARGE_WARNING_MS - ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS;
    uint32 const elapsedMs = getMSTimeDiff(state->lightningOrbLitMs, setOffMs);
    if (elapsedMs >= warningMs)
        return 0.0f;

    return bot->GetSpeed(MOVE_RUN) * static_cast<float>(warningMs - elapsedMs) / 1000.0f;
}

bool ThorimWalkBeatsCone(Player* bot, Position const& spot, uint32 setOffMs)
{
    float reach = ThorimConeReach(bot, setOffMs);
    if (!bot->HasAura(SPELL_SIF_BLIZZARD_ZONE_10) && !bot->HasAura(SPELL_SIF_BLIZZARD_ZONE_25) &&
        ThorimWalkUnderBlizzard(bot, *bot, spot))
        reach *= ULDUAR_THORIM_BLIZZARD_SPEED_FACTOR;

    return bot->GetExactDist2d(&spot) <= reach;
}

bool ThorimNoteChainLightning(ThorimEncounterState& state, Unit* boss)
{
    int32 remainingMs = 0;
    if (!ThorimChainLightningCasting(boss, remainingMs))
        return false;

    state.chainLightningEndMs = getMSTime() + static_cast<uint32>(remainingMs);
    return true;
}

bool ThorimChainWaitDue(ThorimEncounterState const& state, Unit* boss)
{
    int32 remainingMs = 0;
    if (ThorimChainLightningCasting(boss, remainingMs))
        return true;

    return state.lightningOrbLitMs && !ThorimChainLightningLanded(state) &&
           GetMSTimeDiffToNow(state.lightningOrbLitMs) < ULDUAR_THORIM_CHAIN_WAIT_CAP_MS;
}

uint32 ThorimChainWaitSetOff(ThorimEncounterState const& state, Unit* boss)
{
    int32 remainingMs = 0;
    return ThorimChainLightningCasting(boss, remainingMs) ? state.chainLightningEndMs
                                                          : state.lightningOrbLitMs + ULDUAR_THORIM_CHAIN_WAIT_CAP_MS;
}

bool GetThorimLightningChargeHit(PlayerbotAI* botAI, RaidPredictedHit& hit)
{
    Player* bot = botAI ? botAI->GetBot() : nullptr;
    if (!bot || !bot->IsAlive() || PlayerbotAI::IsTank(bot))
        return false;

    ThorimEncounterState const* state = ThorimStateOf(bot);
    if (!state || !state->lightningOrbLitMs)
        return false;

    uint32 const startMs = state->lightningOrbLitMs + ULDUAR_THORIM_LIGHTNING_CHARGE_WARNING_MS -
                           ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS;

    // A start already past wraps getMSTimeDiff to a huge value, so a stale latch fails closed here.
    if (getMSTimeDiff(getMSTime(), startMs) > RAID_PERSONAL_LEAD_MS)
        return false;

    if (!ThorimPhase2Active(botAI))
        return false;

    Unit* boss = GetThorim(botAI);
    Unit* orb = ThorimChargedThunderOrb(botAI, SPELL_THORIM_LIGHTNING_ORB_VISUAL);
    if (!boss || !orb)
        return false;

    float const coneBearing = BearingFromBoss(boss, orb->GetPositionX(), orb->GetPositionY());
    if (!InLightningChargeConeRanged(BearingFromBoss(boss, bot->GetPositionX(), bot->GetPositionY()),
                                     coneBearing))
        return false;

    hit.startMs = startMs;
    hit.damage = ULDUAR_THORIM_LIGHTNING_CHARGE_DAMAGE;
    hit.school = SPELL_SCHOOL_MASK_NATURE;
    return true;
}

Unit* ThorimChargedThunderOrb(PlayerbotAI* botAI, uint32 markerSpell)
{
    ThorimEncounterState const* state = ThorimStateOf(botAI ? botAI->GetBot() : nullptr);
    if (!state)
        return nullptr;

    bool const lightning = markerSpell == SPELL_THORIM_LIGHTNING_ORB_VISUAL;
    Unit* cached = botAI->GetUnit(lightning ? state->lightningOrbGuid.Get() : state->chargedOrbGuid.Get());
    return cached && cached->HasAura(markerSpell) ? cached : nullptr;
}

void ScanThorimOrb(ThorimEncounterState& state, Player* bot, uint32 markerSpell)
{
    bool const lightning = markerSpell == SPELL_THORIM_LIGHTNING_ORB_VISUAL;
    RaidObs::ObsValue<ObjectGuid>& cachedGuid = lightning ? state.lightningOrbGuid : state.chargedOrbGuid;
    uint32& scanMs = lightning ? state.lightningOrbScanMs : state.orbScanMs;

    if (scanMs && GetMSTimeDiffToNow(scanMs) < ULDUAR_THORIM_ENCOUNTER_SCAN_INTERVAL_MS)
        return;

    scanMs = getMSTime();

    Unit* found = nullptr;
    std::list<Creature*> orbs;
    bot->GetCreatureListWithEntryInGrid(orbs, NPC_THORIM_THUNDER_ORB, ULDUAR_THORIM_LIGHTNING_CHARGE_RANGE);
    for (Creature* orb : orbs)
    {
        if (orb && orb->HasAura(markerSpell))
        {
            found = orb;
            break;
        }
    }

    if (lightning)
    {
        if (found && cachedGuid.Get().IsEmpty())
        {
            state.lightningOrbLitMs = getMSTime();
            state.lightningOrbLastLitMs = state.lightningOrbLitMs;
        }
        else if (!found)
            state.lightningOrbLitMs = 0;
    }

    cachedGuid = found ? found->GetGUID() : ObjectGuid::Empty;
}
}
