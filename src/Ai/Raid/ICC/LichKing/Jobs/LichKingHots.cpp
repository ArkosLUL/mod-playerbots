/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingHots.h"
#include "LichKingHealers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace IccLichKing
{
namespace
{
constexpr uint32 HOTS_FIRST_RANK[] = {774, 8936, 33763, 48438, 139, 61295};
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;
constexpr uint8 INFEST_WINDOW = 1;
constexpr float HOT_MIN_MANA_PCT = 25.0f;
constexpr float HURT_PCT = 50.0f;
constexpr int32 HOT_TICK_MS = 3000;
constexpr int32 GROUP_HEAL_WAIT_MS = 6000;
constexpr int32 CHAIN_HEAL_WAIT_MS = 2000;
constexpr int32 CHAIN_HEAL_AFTER_MS = 300;

bool Lasts(Aura const* aura, int32 ms) { return aura->GetDuration() < 0 || aura->GetDuration() >= ms; }

bool IsCovered(Player* member, int32 landInMs)
{
    for (AuraEffect const* shield : member->GetAuraEffectsByType(SPELL_AURA_SCHOOL_ABSORB))
        if (shield->GetAmount() > 0 && (shield->GetMiscValue() & SPELL_SCHOOL_MASK_SHADOW) &&
            Lasts(shield->GetBase(), landInMs))
            return true;

    for (AuraEffect const* heal : member->GetAuraEffectsByType(SPELL_AURA_PERIODIC_HEAL))
        if (Lasts(heal->GetBase(), landInMs + HOT_TICK_MS) &&
            std::find(std::begin(HOTS_FIRST_RANK), std::end(HOTS_FIRST_RANK),
                      heal->GetSpellInfo()->GetFirstRankSpell()->Id) != std::end(HOTS_FIRST_RANK))
            return true;

    return false;
}

uint32 HotSpellOf(Player* healer)
{
    PlayerbotAI* ai = GET_PLAYERBOT_AI(healer);
    char const* name = healer->getClass() == CLASS_DRUID    ? "rejuvenation"
                       : healer->getClass() == CLASS_PRIEST ? "renew"
                       : healer->getClass() == CLASS_SHAMAN ? "riptide"
                                                            : nullptr;
    return ai && name ? SpellIdOf(ai, name) : 0;
}

bool IsHurtInReach(Player* healer, std::vector<Player*> const& members)
{
    return std::any_of(members.begin(), members.end(),
                       [healer](Player* member)
                       {
                           return member->GetHealthPct() < HURT_PCT && !IsTakenAway(member) &&
                                  InHealReach(healer, member);
                       });
}

std::vector<Player*> HotHealers(LkState const& st, std::vector<Player*> const& members)
{
    std::vector<Player*> healers = LkHealerOrder(members);
    healers.erase(std::remove_if(healers.begin(), healers.end(), [](Player* healer) { return !HotSpellOf(healer); }),
                  healers.end());
    bool const spare = std::any_of(healers.begin(), healers.end(),
                                   [&st](Player* healer) { return !HealsLkTanksOnly(st, healer); });
    healers.erase(std::remove_if(healers.begin(), healers.end(),
                                 [&](Player* healer)
                                 {
                                     ObjectGuid const guid = healer->GetGUID();
                                     bool const tanksOnly = HealsLkTanksOnly(st, healer);
                                     return (spare && tanksOnly) || UnableToAct(healer) || st.cover.count(guid) ||
                                            st.drainHealers.count(guid) || guid == st.harvestVictim ||
                                            st.infestLift.count(guid) ||
                                            healer->GetPowerPct(POWER_MANA) < HOT_MIN_MANA_PCT ||
                                            !KnownReady(healer, HotSpellOf(healer)) ||
                                            ((tanksOnly || st.healsAhead.count(guid)) &&
                                             !AreLkTanksFull(healer, members)) ||
                                            IsHurtInReach(healer, members);
                                 }),
                  healers.end());
    return healers;
}

std::vector<Player*> OpenMembers(std::vector<Player*> const& members, int32 landInMs)
{
    std::vector<Player*> open;
    for (Player* member : members)
        if (!IsLkTankPlayer(member) && !IsTakenAway(member) && !IsCovered(member, landInMs))
            open.push_back(member);

    auto const rank = [landInMs](Player* member)
    {
        Aura const* weakened = member->GetAura(SPELL_WEAKENED_SOUL);
        return std::make_tuple(!weakened || !Lasts(weakened, landInMs), -static_cast<int64>(member->GetHealth()),
                               member->GetGUID());
    };
    std::sort(open.begin(), open.end(), [&rank](Player* a, Player* b) { return rank(a) < rank(b); });
    return open;
}
}

int32 LkInfestLandsInMs(LkState const& st, uint32 now)
{
    return st.infest.Get() == INFEST_WINDOW ? static_cast<int32>(st.infestLandMs - now) : 0;
}

bool AreLkTanksFull(Player* healer, std::vector<Player*> const& members)
{
    return std::none_of(members.begin(), members.end(),
                        [healer](Player* member)
                        {
                            return IsLkTankPlayer(member) &&
                                   member->GetHealthPct() <= sPlayerbotAIConfig.AlmostFullHealth &&
                                   InHealReach(healer, member);
                        });
}

bool HealsLkTanksOnly(LkState const& st, Player* healer)
{
    auto const role = st.healer.find(healer->GetGUID());
    return role == st.healer.end() || static_cast<LkHealerRole>(role->second) == LkHealerRole::Tanks;
}

void AssignInfestHots(LkState& st, std::vector<Player*> const& members, uint32 now)
{
    std::unordered_map<ObjectGuid, ObjectGuid> dealt;
    if (st.infest.Get() == INFEST_WINDOW)
    {
        std::vector<Player*> open = OpenMembers(members, std::max(LkInfestLandsInMs(st, now), 0));
        std::vector<Player*> const healers = open.empty() ? std::vector<Player*>() : HotHealers(st, members);
        for (Player* healer : healers)
        {
            auto const pick = std::find_if(open.begin(), open.end(),
                                           [healer](Player* member) { return InHealReach(healer, member); });
            if (pick == open.end())
                continue;

            dealt[healer->GetGUID()] = (*pick)->GetGUID();
            open.erase(pick);
        }
    }

    std::vector<ObjectGuid> gone;
    for (auto const& entry : st.infestHot)
        if (!dealt.count(entry.first))
            gone.push_back(entry.first);

    for (ObjectGuid const& guid : gone)
        st.infestHot.erase(guid);

    for (auto const& entry : dealt)
        st.infestHot.Set(entry.first, entry.second);
}

Player* GetLkInfestHotTarget(PlayerbotAI* botAI, uint32& spellId)
{
    spellId = 0;
    LkState const* st = LiveStateOf(botAI);
    Player* bot = botAI->GetBot();
    if (!st || UnableToAct(bot))
        return nullptr;

    auto const duty = st->infestHot.find(bot->GetGUID());
    Player* member = duty != st->infestHot.end() ? PlayerOf(bot, duty->second) : nullptr;
    if (!member || !member->IsAlive() || IsCovered(member, std::max(LkInfestLandsInMs(*st, getMSTime()), 0)))
        return nullptr;

    uint32 const hot = HotSpellOf(bot);
    if (!KnownReady(bot, hot) || !botAI->CanCastSpell(hot, member))
        return nullptr;

    spellId = hot;
    return member;
}

bool IsLkGroupHealHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    int32 const landInMs = st ? LkInfestLandsInMs(*st, getMSTime()) : 0;
    Player* bot = botAI->GetBot();
    return landInMs > 0 && landInMs <= GROUP_HEAL_WAIT_MS && !IsHurtInReach(bot, LkMembersOnMap(bot));
}

bool IsLkChainHealHeld(PlayerbotAI* botAI)
{
    LkState const* st = LiveStateOf(botAI);
    int32 const landInMs = st ? LkInfestLandsInMs(*st, getMSTime()) : 0;
    SpellInfo const* chain = landInMs > 0 ? sSpellMgr->GetSpellInfo(SpellIdOf(botAI, "chain heal")) : nullptr;
    if (!chain)
        return false;

    Player* bot = botAI->GetBot();
    int32 const castMs = static_cast<int32>(chain->CalcCastTime(bot));
    return landInMs + CHAIN_HEAL_AFTER_MS > castMs && landInMs <= castMs + CHAIN_HEAL_WAIT_MS &&
           !IsHurtInReach(bot, LkMembersOnMap(bot));
}
}
