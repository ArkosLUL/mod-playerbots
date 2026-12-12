/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SaurfangMarks.h"

#include <algorithm>
#include <iterator>
#include <unordered_map>
#include <vector>

#include "AiFactory.h"
#include "ICCSharedHelpers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"
#include "SaurfangState.h"
#include "SpellAuras.h"

namespace IccSaurfang
{
namespace
{
constexpr float MARK_HEAL_BELOW = 75.0f;
constexpr float TANK_EMERGENCY_BELOW = 35.0f;
constexpr int32 BEACON_REFRESH_MS = 5000;
constexpr size_t MARK_PLAN[] = {0, 1, 0};
constexpr float MARK_HEAL_REACH = 40.0f;
constexpr float MARK_BEACON_REACH = 60.0f;

size_t MarkIndex(DbsState const& state, ObjectGuid guid)
{
    auto const found = std::find(state.markOrder.begin(), state.markOrder.end(), guid);
    return static_cast<size_t>(std::distance(state.markOrder.begin(), found));
}

uint8 MarkHealerRank(Player* member)
{
    switch (member->getClass())
    {
        case CLASS_PALADIN:
            return 0;
        case CLASS_PRIEST:
            return AiFactory::GetPlayerSpecTab(member) == PRIEST_TAB_HOLY ? 1 : 4;
        case CLASS_SHAMAN:
            return 2;
        case CLASS_DRUID:
            return 3;
        default:
            return 5;
    }
}

bool Reaches(Player* healer, Player* mark, size_t carried)
{
    float const reach = healer->getClass() == CLASS_PALADIN && !carried ? MARK_BEACON_REACH : MARK_HEAL_REACH;
    return healer->GetExactDist2d(mark) <= reach && healer->IsWithinLOSInMap(mark);
}

Player* PlannedHealer(DbsState const& state, Player* mark, std::vector<Player*> const& healers,
                      std::unordered_map<ObjectGuid, size_t>& load)
{
    size_t const index = MarkIndex(state, mark->GetGUID());
    Player* healer =
        index < std::size(MARK_PLAN) && MARK_PLAN[index] < healers.size() ? healers[MARK_PLAN[index]] : nullptr;
    return healer && healer != mark && Reaches(healer, mark, load[healer->GetGUID()]) ? healer : nullptr;
}

Player* LeastLoadedHealer(Player* mark, std::vector<Player*> const& healers,
                          std::unordered_map<ObjectGuid, size_t>& load)
{
    Player* best = nullptr;
    bool bestNear = false;
    size_t bestLoad = 0;
    for (Player* healer : healers)
    {
        if (healer == mark)
            continue;

        size_t const carried = load[healer->GetGUID()];
        bool const inReach = Reaches(healer, mark, carried);
        if (!best || (inReach && !bestNear) || (inReach == bestNear && carried < bestLoad))
        {
            best = healer;
            bestNear = inReach;
            bestLoad = carried;
        }
    }

    return best;
}
}

void UpdateMarks(DbsState& state, std::vector<Player*> const& members)
{
    std::vector<Player*> marks;
    std::vector<Player*> healers;
    for (Player* member : members)
    {
        if (member->HasAura(SPELL_DBS_MARK))
            marks.push_back(member);
        if (IsDutyBot(member) && PlayerbotAI::IsHeal(member) && !IsTankPlayer(member))
            healers.push_back(member);
    }
    std::sort(marks.begin(), marks.end(), IccGuidLess());
    for (Player* mark : marks)
        if (MarkIndex(state, mark->GetGUID()) == state.markOrder.size())
            state.markOrder.push_back(mark->GetGUID());

    std::sort(healers.begin(), healers.end(),
              [](Player* a, Player* b)
              {
                  uint8 const rankA = MarkHealerRank(a);
                  uint8 const rankB = MarkHealerRank(b);
                  return rankA != rankB ? rankA < rankB : a->GetGUID() < b->GetGUID();
              });

    auto const listed = [](std::vector<Player*> const& list, ObjectGuid guid)
    { return std::any_of(list.begin(), list.end(), [guid](Player* p) { return p->GetGUID() == guid; }); };

    std::vector<ObjectGuid> released;
    std::unordered_map<ObjectGuid, size_t> load;
    for (auto const& [mark, healer] : state.markHealer.Raw())
    {
        if (!listed(marks, mark) || !listed(healers, healer))
            released.push_back(mark);
        else
            ++load[healer];
    }
    for (ObjectGuid const& mark : released)
        state.markHealer.erase(mark);

    for (Player* mark : marks)
    {
        if (state.markHealer.count(mark->GetGUID()))
            continue;

        Player* best = PlannedHealer(state, mark, healers, load);
        if (!best)
            best = LeastLoadedHealer(mark, healers, load);

        if (best)
        {
            state.markHealer.Set(mark->GetGUID(), best->GetGUID());
            ++load[best->GetGUID()];
        }
    }
}

Player* GetDbsMarkWork(PlayerbotAI* botAI, bool& beacon)
{
    beacon = false;
    Player* bot = botAI->GetBot();
    DbsState const* state = LiveState(botAI);
    if (!state || !bot->IsAlive())
        return nullptr;

    std::vector<Player*> marks;
    for (auto const& [markGuid, healer] : state->markHealer.Raw())
    {
        if (healer != bot->GetGUID())
            continue;

        Player* mark = ObjectAccessor::GetPlayer(*bot, markGuid);
        if (mark && mark->IsAlive() && IccSameInstance(bot, mark))
            marks.push_back(mark);
    }
    if (marks.empty())
        return nullptr;

    std::sort(marks.begin(), marks.end(),
              [state](Player* a, Player* b)
              { return MarkIndex(*state, a->GetGUID()) < MarkIndex(*state, b->GetGUID()); });
    if (bot->getClass() == CLASS_PALADIN)
    {
        Aura* held = marks.front()->GetAura(SPELL_DBS_BEACON_OF_LIGHT, bot->GetGUID());
        if ((!held || held->GetDuration() < BEACON_REFRESH_MS) && botAI->CanCastSpell("beacon of light", marks.front()))
        {
            beacon = true;
            return marks.front();
        }
    }

    float const healDistance = sPlayerbotAIConfig.HealDistance;
    for (Player* member : MembersOnMap(bot))
        if (IsTankPlayer(member) && member->GetHealthPct() < TANK_EMERGENCY_BELOW &&
            bot->GetExactDist2d(member) <= healDistance)
            return nullptr;

    Player* low = nullptr;
    for (Player* mark : marks)
    {
        if (mark->GetHealthPct() >= MARK_HEAL_BELOW || bot->GetExactDist2d(mark) > MARK_HEAL_REACH ||
            !bot->IsWithinLOSInMap(mark))
            continue;

        if (!low || mark->GetHealthPct() < low->GetHealthPct())
            low = mark;
    }

    return low;
}

bool IsDbsBeaconDutyHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_PALADIN)
        return false;

    DbsState const* state = LiveState(botAI);
    if (!state)
        return false;

    for (auto const& [mark, healer] : state->markHealer.Raw())
        if (healer == bot->GetGUID())
            return true;

    return false;
}
}
