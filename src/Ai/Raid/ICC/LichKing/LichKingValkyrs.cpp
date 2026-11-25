/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingValkyrs.h"

#include <algorithm>
#include <string>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSharedHelpers.h"
#include "LichKingControl.h"
#include "LichKingDefile.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidObs.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr uint32 CONTROL_LEAD_MS = 500;
constexpr uint32 CONTROL_FLIGHT_MS = 1000;

uint32 AuraLeft(Unit* unit, AuraType type)
{
    int32 left = 0;
    for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
    {
        Aura const* aura = effect->GetBase();
        if (aura && effect->GetCasterGUID() != unit->GetGUID())
            left = std::max(left, aura->GetDuration());
    }

    return left > 0 ? static_cast<uint32>(left) : 0;
}

char const* ClassTauntName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_WARRIOR:
            return "taunt";
        case CLASS_PALADIN:
            return "hand of reckoning";
        case CLASS_DEATH_KNIGHT:
            return "dark command";
        case CLASS_DRUID:
            return "growl";
        default:
            return nullptr;
    }
}

bool TauntedBy(Unit* unit, Player* bot)
{
    for (AuraEffect const* effect : unit->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT))
        if (effect->GetCasterGUID() == bot->GetGUID())
            return true;

    return false;
}

bool HoldsRagingSpirit(Player* tank)
{
    for (Unit* attacker : tank->getAttackers())
        if (attacker && attacker->IsAlive() && attacker->GetEntry() == NPC_LK_RAGING_SPIRIT)
            return true;

    return false;
}

void DealBuckets(LateState& st, std::vector<Player*> const& pool, std::vector<ValkyrInfo const*> const& carriers)
{
    st.bucket.clear();
    std::vector<size_t> left = IccBalancedGroupSizes(pool.size(), carriers.size());
    std::vector<Player*> melee;
    std::vector<Player*> ranged;
    for (Player* member : pool)
        (PlayerbotAI::IsRanged(member) ? ranged : melee).push_back(member);

    std::sort(melee.begin(), melee.end(), IccGuidLess());
    std::sort(ranged.begin(), ranged.end(), IccGuidLess());

    for (Player* member : melee)
    {
        size_t best = carriers.size();
        float bestDistance = 0.0f;
        for (size_t i = 0; i < carriers.size(); ++i)
        {
            float const distance = member->GetExactDist2d(carriers[i]->pos);
            if (left[i] && (best == carriers.size() || distance < bestDistance))
            {
                best = i;
                bestDistance = distance;
            }
        }

        if (best == carriers.size())
            continue;

        --left[best];
        st.bucket[member->GetGUID()] = carriers[best]->guid;
    }

    size_t index = 0;
    for (Player* member : ranged)
    {
        while (index < carriers.size() && !left[index])
            ++index;

        if (index == carriers.size())
            break;

        --left[index];
        st.bucket[member->GetGUID()] = carriers[index]->guid;
    }
}

void Elect(LateState& st, bool stun, ObjectGuid const& guid, Creature* valkyr, std::vector<Player*> const& duty,
           std::unordered_set<ObjectGuid>& busy, uint32 now)
{
    ControlCast const& last = (stun ? st.stunCast : st.slowCast)[guid];
    uint32 const left = AuraLeft(valkyr, stun ? SPELL_AURA_MOD_STUN : SPELL_AURA_MOD_DECREASE_SPEED);
    if (left > CONTROL_LEAD_MS || (last.castMs && getMSTimeDiff(last.castMs, now) < CONTROL_FLIGHT_MS))
        return;

    for (Player* member : duty)
    {
        if (busy.count(member->GetGUID()) || member->GetGUID() == st.holder)
            continue;

        uint32 const spellId = stun ? LkReadyStun(member, valkyr) : LkReadySlow(member, valkyr);
        if (!spellId)
            continue;

        (stun ? st.stunner : st.slower)[member->GetGUID()] = guid;
        busy.insert(member->GetGUID());
        return;
    }
}
}

Creature* CarrierOf(LateState const& st, Player* bot, ObjectGuid const& guid)
{
    bool const carrier = std::any_of(st.valkyrs.begin(), st.valkyrs.end(), [&](ValkyrInfo const& valkyr)
                                     { return valkyr.guid == guid && valkyr.carrier; });
    return carrier ? CreatureOf(bot, guid) : nullptr;
}

void UpdateValkyrs(LateState& st, Player* bot, std::vector<Player*> const& members, IccLichKingPhaseId phase,
                   uint32 now)
{
    st.stunner.clear();
    st.slower.clear();

    std::unordered_set<ObjectGuid> present;
    for (ValkyrInfo const& info : st.valkyrs)
        present.insert(info.guid);

    for (auto* casts : {&st.stunCast, &st.slowCast})
        for (auto itr = casts->begin(); itr != casts->end();)
            itr = present.count(itr->first) ? std::next(itr) : casts->erase(itr);

    for (auto itr = st.siphonTaunted.begin(); itr != st.siphonTaunted.end();)
        itr = present.count(itr->first) ? std::next(itr) : st.siphonTaunted.erase(itr);

    std::vector<ValkyrInfo const*> carriers;
    if (phase == IccLichKingPhaseId::Two)
        for (ValkyrInfo const& info : st.valkyrs)
            if (info.carrier)
                carriers.push_back(&info);

    std::sort(carriers.begin(), carriers.end(),
              [](ValkyrInfo const* a, ValkyrInfo const* b) { return a->guid < b->guid; });

    if (carriers.empty())
    {
        st.carriers.clear();
        st.bucket.clear();
        return;
    }

    std::vector<Player*> duty;
    for (Player* member : members)
        if (IsLkDutyBot(member) && member->IsAlive() && OnPlatform(member))
            duty.push_back(member);

    std::sort(duty.begin(), duty.end(), IccGuidLess());

    std::vector<ObjectGuid> set;
    for (ValkyrInfo const* info : carriers)
        set.push_back(info->guid);

    if (set != st.carriers)
    {
        st.carriers = set;
        std::vector<Player*> pool;
        for (Player* member : duty)
        {
            if (member->GetGUID() == st.holder)
                continue;

            bool const freeTank = member->GetGUID() == st.freeTank && !HoldsRagingSpirit(member);
            if (IsRaidDpsBot(member) || freeTank)
                pool.push_back(member);
        }

        DealBuckets(st, pool, carriers);
    }

    std::unordered_set<ObjectGuid> busy;
    for (bool const stun : {true, false})
        for (ValkyrInfo const* info : carriers)
            if (Creature* valkyr = CreatureOf(bot, info->guid))
                Elect(st, stun, info->guid, valkyr, duty, busy, now);

    if (!sPlayerbotAIConfig.EnableICCBuffs || !IsHeroic(bot))
        return;

    for (ValkyrInfo const* info : carriers)
    {
        Creature* valkyr = CreatureOf(bot, info->guid);
        if (!valkyr || st.hammered.count(info->guid) || valkyr->HasAura(SPELL_HAMMER_OF_JUSTICE))
            continue;

        bot->AddAura(SPELL_HAMMER_OF_JUSTICE, valkyr);
        IccNoteCheat(bot, "lk.valkyrstun", valkyr);
        st.hammered.insert(info->guid);
    }
}

void UpdateChase(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase)
{
    Creature* valkyr = nullptr;
    auto const bucket = st.bucket.find(bot->GetGUID());
    if (phase == IccLichKingPhaseId::Two && bucket != st.bucket.end())
        valkyr = CarrierOf(st, bot, bucket->second);

    Position const from = bot->GetPosition();
    if (!valkyr || PlayerbotAI::IsRanged(bot) || SegmentClear(st.puddles, from, valkyr->GetPosition()))
        bs.roundValid = false;

    if (!valkyr)
    {
        bs.chase.Clear();
        return;
    }

    if (SegmentClear(st.puddles, from, valkyr->GetPosition()))
    {
        if (bs.chase != valkyr->GetGUID() && !InReach(bot, valkyr))
            bs.chase = valkyr->GetGUID();

        return;
    }

    bool const kept = bs.roundValid && bot->GetExactDist2d(bs.roundStep) > PARK &&
                      SegmentClear(st.puddles, from, bs.roundStep) && !PuddleTrips(st, bs.roundStep);
    if (!kept && !PlayerbotAI::IsRanged(bot))
    {
        Position const dest(valkyr->GetPositionX(), valkyr->GetPositionY(), FloorZ());
        Position step;
        bs.roundValid = PlanStep(st, bot, dest, step) && step.GetExactDist2d(dest) > SPOT_MOVED;
        if (bs.roundValid)
            bs.roundStep = step;
    }

    if (bs.roundValid)
        bs.chase = valkyr->GetGUID();
    else
        bs.chase.Clear();
}

void ValkyrDuty(LateState const& st, LateBot& bs, Player* bot, IccLichKingPhaseId phase, std::string& note)
{
    if (phase != IccLichKingPhaseId::Two)
        return;

    for (bool const stun : {true, false})
    {
        auto const& elected = stun ? st.stunner : st.slower;
        auto const itr = elected.find(bot->GetGUID());
        if (itr == elected.end())
            continue;

        note = std::string(stun ? "stun " : "slow ") + Counter(itr->second);
        if (Creature* valkyr = CreatureOf(bot, itr->second))
            if (uint32 const spellId = stun ? LkReadyStun(bot, valkyr) : LkReadySlow(bot, valkyr))
            {
                bs.controlSpell = spellId;
                bs.controlTarget = itr->second;
                bs.controlStun = stun;
            }

        return;
    }

    auto const bucket = st.bucket.find(bot->GetGUID());
    if (bucket != st.bucket.end())
        note = std::string(bs.roundValid ? "round " : "dps ") + Counter(bucket->second);
}

Unit* GetLkSiphonTauntTarget(PlayerbotAI* botAI)
{
    LateState* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || bs->phase != IccLichKingPhaseId::Two || st->freeTank != bot->GetGUID() || !IsLkDutyBot(bot) ||
        !IsHeroic(bot) || bot->GetVehicle() || !ClassTauntReady(botAI))
        return nullptr;

    char const* taunt = ClassTauntName(bot);
    uint32 const tauntId = taunt ? botAI->GetAiObjectContext()->GetValue<uint32>("spell id", taunt)->Get() : 0;
    SpellInfo const* tauntInfo = tauntId ? sSpellMgr->GetSpellInfo(tauntId) : nullptr;
    if (!tauntInfo)
        return nullptr;

    uint32 const now = getMSTime();
    Creature* best = nullptr;
    bool bestFresh = false;
    uint32 bestAge = 0;
    for (ValkyrInfo const& info : st->valkyrs)
    {
        if (!info.siphoner)
            continue;

        Creature* valkyr = CreatureOf(bot, info.guid);
        if (!valkyr || !valkyr->IsInCombat() || !bot->IsValidAttackTarget(valkyr) ||
            valkyr->IsImmunedToSpell(tauntInfo) || TauntedBy(valkyr, bot) || bot->GetExactDist(valkyr) > TAUNT_RANGE ||
            !bot->IsWithinLOSInMap(valkyr))
            continue;

        auto const last = st->siphonTaunted.find(info.guid);
        bool const fresh = last == st->siphonTaunted.end();
        uint32 const age = fresh ? 0 : getMSTimeDiff(last->second, now);
        bool better = !best;
        if (!better)
            better = fresh != bestFresh ? fresh : (fresh ? valkyr->GetGUID() < best->GetGUID() : age > bestAge);

        if (better)
        {
            best = valkyr;
            bestFresh = fresh;
            bestAge = age;
        }
    }

    return best;
}

void NoteLkSiphonTaunt(PlayerbotAI* botAI, Unit* valkyr)
{
    LateState* st = LiveLateStateOf(botAI);
    if (!st || !valkyr)
        return;

    st->siphonTaunted[valkyr->GetGUID()] = getMSTime();
    NoteDerived(botAI->GetBot(), "lk.siphon", Counter(valkyr->GetGUID()));
}

Unit* GetLkValkyrControl(PlayerbotAI* botAI, uint32& spellId, bool& stun)
{
    spellId = 0;
    stun = false;
    LateState* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bs->controlSpell)
        return nullptr;

    Creature* valkyr = CarrierOf(*st, bot, bs->controlTarget);
    if (!valkyr)
        return nullptr;

    spellId = bs->controlSpell;
    stun = bs->controlStun;
    return valkyr;
}

void NoteLkValkyrControl(PlayerbotAI* botAI, Unit* valkyr, bool stun)
{
    LateState* st = LiveLateStateOf(botAI);
    if (!st || !valkyr)
        return;

    Player* bot = botAI->GetBot();
    ControlCast& cast = (stun ? st->stunCast : st->slowCast)[valkyr->GetGUID()];
    cast.by = bot->GetGUID();
    cast.castMs = getMSTime();
    (stun ? st->stunner : st->slower).erase(bot->GetGUID());
    if (LateBot* bs = BotOf(*st, bot))
        bs->controlSpell = 0;
}
}
