/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousSupport.h"
#include "AiFactory.h"
#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidTankDefensive.h"
#include <algorithm>
#include <tuple>

namespace NaxxRazuvious
{
namespace
{
constexpr uint32 SPELL_JAGGED_KNIFE = 55550;

constexpr float HEAL_YARDS = 40.0f;
constexpr float STUDY_TOP_PCT = 95.0f;
constexpr float STUDY_LOW_PCT = 50.0f;
constexpr float KNIFE_TOP_PCT = 85.0f;

uint32 StudyHealerRank(Player* healer)
{
    if (healer->getClass() == CLASS_PRIEST)
        return AiFactory::GetPlayerSpecTab(healer) == PRIEST_TAB_DISCIPLINE ? 0 : 2;

    return healer->getClass() == CLASS_DRUID ? 1 : 3;
}

bool InHealReach(Player* bot, Unit* patient)
{
    return bot->IsWithinDistInMap(patient, HEAL_YARDS) && bot->IsWithinLOSInMap(patient);
}

std::size_t StudyHealersWanted(RazuviousState const& state, FightView const& view, std::size_t healers)
{
    if (!view.guard)
        return 0;

    std::size_t const seats =
        state.playerSeats.Get() + (state.first.Get() ? 1 : 0) + (state.second.Get() ? 1 : 0);
    return seats < SEATS ? healers : view.guard->GetHealthPct() < STUDY_LOW_PCT ? 2 : 1;
}
}

Unit* DutyPatient(Player* bot)
{
    if (!Fighting(bot))
        return nullptr;

    RazuviousState const& state = RazuviousStateOf(bot);
    Creature* guard = ViewOf(bot).guard;
    if (guard && state.studyHealers.count(bot->GetGUID()) && guard->GetHealthPct() < STUDY_TOP_PCT &&
        InHealReach(bot, guard))
        return guard;

    if (state.knifeHealer.Get() != bot->GetGUID())
        return nullptr;

    return Lowest(LivingRaiders(bot),
                  [bot](Player* member)
                  {
                      return member->HasAura(SPELL_JAGGED_KNIFE) && member->GetHealthPct() < KNIFE_TOP_PCT &&
                             InHealReach(bot, member);
                  },
                  [](Player* member) { return member->GetHealthPct(); });
}

bool HealPatient(Player* bot)
{
    Unit* patient = DutyPatient(bot);
    return patient && CastRaidThroughputHeal(AiOf(bot), patient, nullptr);
}

uint32 DefensiveButton(Player* bot, char const* note)
{
    Creature* boss = ViewOf(bot).boss;
    if (!boss || boss->GetVictim() != bot || !ControlsStudies(bot))
        return 0;

    return PlayerbotAI::IsTank(bot) ? NextTankDefensive(AiOf(bot), bot, note, true)
                                    : NextPhysicalDefensive(AiOf(bot), bot, note, 0);
}

void UpdateHealers(RazuviousState& state, Player* bot)
{
    std::vector<Player*> healers = LivingRaiders(bot);
    std::erase_if(healers,
                  [&state](Player* member)
                  {
                      ObjectGuid const guid = member->GetGUID();
                      return !IsDutyBot(member) || !PlayerbotAI::IsHeal(member) || guid == state.first.Get() ||
                             guid == state.second.Get();
                  });
    std::sort(healers.begin(), healers.end(),
              [](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(StudyHealerRank(lhs), lhs->GetGUID()) <
                         std::make_tuple(StudyHealerRank(rhs), rhs->GetGUID());
              });

    std::size_t const wanted = std::min(StudyHealersWanted(state, ViewOf(bot), healers.size()), healers.size());
    std::vector<ObjectGuid> const known(state.studyHealers.begin(), state.studyHealers.end());
    for (ObjectGuid const guid : known)
        if (std::none_of(healers.begin(), healers.begin() + wanted,
                         [guid](Player* healer) { return healer->GetGUID() == guid; }))
            state.studyHealers.erase(guid);

    for (std::size_t index = 0; index < wanted; ++index)
        state.studyHealers.insert(healers[index]->GetGUID());

    state.knifeHealer = healers.size() > 1 ? healers.back()->GetGUID() : ObjectGuid::Empty;
}
}
