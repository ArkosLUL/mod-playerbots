/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideState.h"

#include <algorithm>
#include <tuple>
#include <vector>

#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PutricideStateWrite.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccPutricide
{
namespace
{
constexpr uint8 CLOUD_REPICK_STACKS = 2;
constexpr uint8 CLOUD_BLOAT_STACKS = 10;
constexpr int32 CLOUD_BLOAT_TICK_MS = 2000;
constexpr uint32 STATE_STALE_MS = 1000;
constexpr uint32 PHASE3_CROSS_MS = 3000;
constexpr uint32 WADE_HELD_MS = 1500;

PpState* LiveFind(PlayerbotAI* botAI)
{
    return GetPpBoss(botAI) ? ppStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}

RaidInstanceState<PpState> ppStates;
RaidInstanceState<PpOpening> ppOpenings;

PpState const* LiveState(PlayerbotAI* botAI, Creature** boss)
{
    Creature* putricide = GetPpBoss(botAI);
    if (boss)
        *boss = putricide;

    PpState const* st = putricide ? ppStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

PpOpening const* OpeningState(PlayerbotAI* botAI)
{
    return IdlePutricide(botAI) ? ppOpenings.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}

void CommitPpKiteRoute(PlayerbotAI* botAI, KiteRoute const& route)
{
    if (PpState* st = LiveFind(botAI))
        st->kiteRoutes[botAI->GetBot()->GetGUID()] = route;
}

void NotePpWade(PlayerbotAI* botAI, bool wading)
{
    Player* bot = botAI->GetBot();
    PpState* st = LiveFind(botAI);
    if (!st || (!wading && !st->wadeMs.erase(bot->GetGUID())))
        return;

    if (wading)
        st->wadeMs[bot->GetGUID()] = getMSTime();

    NoteDerived(bot, "pp.wade", wading ? "1" : "0");
}

bool IsPpWading(PpState const& st, Player* bot)
{
    auto const since = st.wadeMs.find(bot->GetGUID());
    return since != st.wadeMs.end() && getMSTimeDiff(since->second, getMSTime()) < WADE_HELD_MS;
}

void NotePpSpit(Unit* abo, Unit* cloud, SpellInfo const* spit)
{
    if (PpState* st = ppStates.Find(abo->GetInstanceId()))
        st->spitLandsMs[cloud->GetGUID()] = getMSTime() + PpSpitFlightMs(abo, cloud, spit);
}

void NotePpAheadCast(PlayerbotAI* botAI, PredictiveHealing::HealAhead const& plan)
{
    if (PpState* st = LiveFind(botAI))
        PredictiveHealing::NoteAheadCast(st->prediction, botAI->GetBot(), plan);
}

void NotePpSpikeCast(PlayerbotAI* botAI, PredictiveHealing::SpikeAnswer const& answer)
{
    if (PpState* st = LiveFind(botAI))
        PredictiveHealing::NoteSpikeCast(st->prediction, botAI->GetBot(), answer);
}

std::vector<Creature*> Resolve(Player* bot, std::vector<Add> const& adds)
{
    std::vector<Creature*> out;
    for (Add const& add : adds)
        if (Creature* unit = bot->GetMap()->GetCreature(add.guid))
            if (unit->IsAlive() && unit->IsInCombat())
                out.push_back(unit);

    return out;
}

Creature* KillPick(Player* bot, std::vector<Add> const& adds)
{
    Creature* pick = nullptr;
    for (Creature* unit : Resolve(bot, adds))
        if (!pick || std::make_tuple(unit->GetHealthPct(), unit->GetGUID()) <
                         std::make_tuple(pick->GetHealthPct(), pick->GetGUID()))
            pick = unit;

    return pick;
}

bool IsVictimOf(std::vector<Add> const& adds, ObjectGuid guid)
{
    return std::any_of(adds.begin(), adds.end(), [guid](Add const& add) { return add.victim == guid; });
}

bool IsHolder(Player* bot, PpState const& st) { return !st.holder.IsEmpty() && st.holder == bot->GetGUID(); }

bool IsTankHolder(Player* bot, PpState const& st) { return IsHolder(bot, st) && IsTankPlayer(bot); }

bool CloudRepicking(Add const& cloud) { return cloud.victim.IsEmpty() || cloud.stacks <= CLOUD_REPICK_STACKS; }

bool CloudFresh(PpState const& st, Add const& cloud)
{
    return InHeroicTransition(st) && cloud.victim.IsEmpty() && cloud.hitLeftMs > 0;
}

bool CloudHittable(PpState const& st, Add const& cloud) { return !CloudRepicking(cloud) || CloudFresh(st, cloud); }

Creature* FreshCloud(PpState const& st, Player* bot)
{
    if (PlayerbotAI::IsRanged(bot) || bot->HasAura(sSpellMgr->GetSpellIdForDifficulty(SPELL_PP_OOZE_VARIABLE, bot)))
        return nullptr;

    for (Add const& add : st.clouds)
    {
        Creature* cloud = CloudFresh(st, add) ? bot->GetMap()->GetCreature(add.guid) : nullptr;
        if (!cloud || !cloud->IsAlive())
            continue;

        float const run = bot->GetSpeed(MOVE_RUN) * add.hitLeftMs / 1000.0f;
        if (bot->GetExactDist2d(cloud) <= bot->GetMeleeRange(cloud) + run)
            return cloud;
    }

    return nullptr;
}

bool CloudSlowCovers(Add const& cloud, Aura const* slow)
{
    uint8 const stacks = CloudRepicking(cloud) ? CLOUD_BLOAT_STACKS : cloud.stacks;
    return slow && slow->GetDuration() >= (stacks - CLOUD_REPICK_STACKS) * CLOUD_BLOAT_TICK_MS;
}

Creature* KiteCloud(PpState const& st, Player* bot)
{
    for (Add const& cloud : st.clouds)
        if (cloud.victim == bot->GetGUID())
            if (Creature* unit = bot->GetMap()->GetCreature(cloud.guid))
                if (unit->IsAlive())
                    return unit;

    return nullptr;
}

bool IsCarrier(PpState const& st, Player* bot)
{
    return std::find(st.carriers.begin(), st.carriers.end(), bot->GetGUID()) != st.carriers.end();
}

bool PuddlesEaten(PpState const& st)
{
    return !st.abomination.IsEmpty() && !st.driver.Get().IsEmpty();
}

bool InHeroicTransition(PpState const& st) { return st.heroic && st.passive && st.phase >= 2; }

bool AtPpTable(PpState const& st)
{
    bool const crossed = st.phase3Ms && getMSTimeDiff(st.phase3Ms, getMSTime()) >= PHASE3_CROSS_MS;
    return st.phase == 3 && (st.drank || (!st.passive && crossed));
}

bool NoAdd(PpState const& st) { return st.oozes.empty() && st.clouds.empty(); }

Puddle const* PuddleOf(PpState const& st, ObjectGuid guid)
{
    for (Puddle const& puddle : st.puddles)
        if (puddle.guid == guid)
            return &puddle;

    return nullptr;
}
}
