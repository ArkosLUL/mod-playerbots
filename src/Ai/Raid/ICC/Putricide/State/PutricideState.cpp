/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PutricideState.h"

#include <algorithm>
#include <cmath>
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
constexpr uint32 PAIR_HOLD_MS = 35000;

PpState* LiveFind(PlayerbotAI* botAI)
{
    return GetPpBoss(botAI) ? ppStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
}
}

RaidInstanceState<PpState> ppStates;

PpState const* LiveState(PlayerbotAI* botAI, Creature** boss)
{
    Creature* putricide = GetPpBoss(botAI);
    if (boss)
        *boss = putricide;

    PpState const* st = putricide ? ppStates.Find(botAI->GetBot()->GetInstanceId()) : nullptr;
    return st && st->scanned && getMSTimeDiff(st->scanMs, getMSTime()) <= STATE_STALE_MS ? st : nullptr;
}

void CommitPpKiteLeg(PlayerbotAI* botAI, Position const& to)
{
    PpState* st = LiveFind(botAI);
    Player* bot = botAI->GetBot();
    if (!st)
        return;

    float const dx = to.GetPositionX() - bot->GetPositionX();
    float const dy = to.GetPositionY() - bot->GetPositionY();
    float const length = std::sqrt(dx * dx + dy * dy);
    if (length > 0.01f)
        st->kiteDir[bot->GetGUID()] = Position(dx / length, dy / length, 0.0f);
}

void NotePpSpit(Unit* abo, Unit* cloud, SpellInfo const* spit)
{
    if (PpState* st = ppStates.Find(abo->GetInstanceId()))
        st->spitLandsMs[cloud->GetGUID()] = getMSTime() + PpSpitFlightMs(abo, cloud, spit);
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

PuddleRole RoleOf(PpState const& st, Puddle const& puddle, uint32 now)
{
    auto const born = st.puddleBornMs.find(puddle.guid);
    uint32 const at = born != st.puddleBornMs.end() ? born->second : 0;
    bool const held = st.pairMs && getMSTimeDiff(st.pairMs, now) < PAIR_HOLD_MS;
    if (st.pairMs && at && static_cast<int32>(at - st.pairMs) >= 0)
        return held ? PuddleRole::Held : PuddleRole::Store;

    if (held && st.prevPairMs && at && static_cast<int32>(at - st.prevPairMs) >= 0)
        return PuddleRole::Store;

    return PuddleRole::Old;
}

bool IsEatenPuddle(PpState const& st, Puddle const& puddle, uint32 now)
{
    return st.phase < 3 && !st.abomination.IsEmpty() && !st.driver.Get().IsEmpty() &&
           RoleOf(st, puddle, now) != PuddleRole::Held;
}

bool InHeroicTransition(PpState const& st) { return st.heroic && st.passive && st.phase >= 2; }

bool PlagueBounces(PpState const& st) { return st.heroic && st.phase == 3; }
}
