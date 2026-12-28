/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingLift.h"
#include "LichKingHealers.h"
#include "LichKingHots.h"
#include "LichKingPredict.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "Timer.h"
#include <algorithm>
#include <cstring>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace IccLichKing
{
namespace
{
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr float WEAK_PCT = 60.0f;
constexpr char const* SHIELD = "power word: shield";

struct LiftSpell
{
    uint8 cls;
    char const* name;
};

constexpr LiftSpell LIFT_SPELLS[] = {
    {CLASS_PRIEST, SHIELD},           {CLASS_PRIEST, "greater heal"}, {CLASS_PRIEST, "penance"},
    {CLASS_PRIEST, "flash heal"},     {CLASS_PALADIN, "holy light"},  {CLASS_PALADIN, "holy shock"},
    {CLASS_PALADIN, "flash of light"}, {CLASS_DRUID, "swiftmend"},     {CLASS_DRUID, "nourish"},
    {CLASS_DRUID, "regrowth"},        {CLASS_SHAMAN, "healing wave"}, {CLASS_SHAMAN, "riptide"},
    {CLASS_SHAMAN, "lesser healing wave"}};

bool IsWeak(Player* member)
{
    return member->IsAlive() && member->GetHealthPct() < WEAK_PCT && !IsLkTankPlayer(member) && !IsTakenAway(member);
}

bool IsFreeToLift(LkState const& st, Player* healer, std::vector<Player*> const& members)
{
    ObjectGuid const guid = healer->GetGUID();
    if (UnableToAct(healer) || st.cover.count(guid) || st.drainHealers.count(guid) || guid == st.harvestVictim ||
        st.prediction.aheads.count(guid) || st.prediction.aheadCasts.count(guid) || st.prediction.spikes.count(guid))
        return false;

    return (!HealsLkTanksOnly(st, healer) && !st.healsAhead.count(guid)) || AreLkTanksFull(healer, members);
}

SpellInfo const* ReadyLift(LkState const& st, Player* healer, LiftSpell const& lift, Player* member)
{
    PlayerbotAI* ai = lift.cls == healer->getClass() ? GET_PLAYERBOT_AI(healer) : nullptr;
    if (!ai || (!std::strcmp(lift.name, SHIELD) && member->HasAura(SPELL_WEAKENED_SOUL)))
        return nullptr;

    SpellInfo const* info = KnownReady(healer, SpellIdOf(ai, lift.name));
    if (!info || (info->TargetAuraState &&
                  !member->HasAuraState(static_cast<AuraStateType>(info->TargetAuraState), info, healer)))
        return nullptr;

    bool const stands = info->CalcCastTime(healer) || info->IsChanneled();
    return stands && (healer->isMoving() || HealsWithInstantsOnly(st, healer)) ? nullptr : info;
}

bool CanLift(LkState const& st, Player* healer, Player* member)
{
    return InHealReach(healer, member) &&
           std::any_of(std::begin(LIFT_SPELLS), std::end(LIFT_SPELLS), [&](LiftSpell const& lift)
                       { return ReadyLift(st, healer, lift, member) != nullptr; });
}
}

void AssignInfestLift(LkState& st, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, ObjectGuid> dealt;
    if (LkInfestLandsInMs(st, now) > 0)
    {
        std::vector<Player*> weak;
        std::copy_if(members.begin(), members.end(), std::back_inserter(weak), &IsWeak);
        std::sort(weak.begin(), weak.end(),
                  [](Player* a, Player* b)
                  {
                      return std::make_tuple(a->GetHealthPct(), a->GetGUID()) <
                             std::make_tuple(b->GetHealthPct(), b->GetGUID());
                  });

        std::vector<Player*> healers = weak.empty() ? std::vector<Player*>() : LkHealerOrder(members);
        healers.erase(std::remove_if(healers.begin(), healers.end(),
                                     [&](Player* healer) { return !IsFreeToLift(st, healer, members); }),
                      healers.end());
        for (Player* member : weak)
        {
            auto const rank = [&st, member](Player* healer)
            {
                auto const kept = st.infestLift.find(healer->GetGUID());
                return std::make_tuple(!CanLift(st, healer, member),
                                       kept == st.infestLift.end() || kept->second != member->GetGUID(),
                                       healer->isMoving(), HealsLkTanksOnly(st, healer),
                                       healer->GetExactDist2d(member));
            };
            auto const best = std::min_element(healers.begin(), healers.end(),
                                               [&rank](Player* a, Player* b) { return rank(a) < rank(b); });
            if (best == healers.end() || !CanLift(st, *best, member))
                continue;

            dealt[(*best)->GetGUID()] = member->GetGUID();
            healers.erase(best);
        }
    }

    std::vector<ObjectGuid> gone;
    for (auto const& entry : st.infestLift)
        if (!dealt.count(entry.first))
            gone.push_back(entry.first);

    for (ObjectGuid const& guid : gone)
        st.infestLift.erase(guid);

    for (auto const& entry : dealt)
        st.infestLift.Set(entry.first, entry.second);
}

Player* GetLkInfestLiftTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || UnableToAct(bot))
        return nullptr;

    auto const duty = st->infestLift.find(bot->GetGUID());
    Player* member = duty != st->infestLift.end() ? PlayerOf(bot, duty->second) : nullptr;
    int32 const landInMs = LkInfestLandsInMs(*st, getMSTime());
    if (!member || !IsWeak(member) || landInMs <= 0)
        return nullptr;

    for (bool const inTime : {true, false})
        for (LiftSpell const& lift : LIFT_SPELLS)
        {
            SpellInfo const* info = ReadyLift(*st, bot, lift, member);
            if (!info || (inTime && static_cast<int32>(info->CalcCastTime(bot)) >= landInMs) ||
                !botAI->CanCastSpell(info->Id, member))
                continue;

            spellId = info->Id;
            return member;
        }

    return nullptr;
}

bool IsLkLiftedByOther(LkState const& st, Player* healer, Player* member)
{
    return std::any_of(st.infestLift.begin(), st.infestLift.end(),
                       [healer, member](auto const& entry)
                       { return entry.first != healer->GetGUID() && entry.second == member->GetGUID(); });
}
}
