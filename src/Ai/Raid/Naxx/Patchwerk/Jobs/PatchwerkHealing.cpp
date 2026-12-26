/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkHealing.h"
#include "Creature.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "PatchwerkSoakers.h"
#include "PatchwerkState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <array>
#include <tuple>

namespace NaxxPatchwerk
{
namespace
{
constexpr uint32 SPELL_HATEFUL_STRIKE_10 = 28308;
constexpr uint32 SPELL_HATEFUL_STRIKE_25 = 59192;
constexpr uint32 STRIKE_EVERY_MS = 1000;
constexpr uint32 STRIKE_FIRST_MS = 500;
constexpr std::size_t STRIKES_AHEAD = 3;
constexpr float LATER_SWING_SHARE = 0.6f;

constexpr float DUTY_HEAL_PCT = 90.0f;
constexpr int32 BEACON_REFRESH_MS = 15000;

constexpr uint32 SPELL_PENANCE = 47540;
constexpr uint32 SPELL_WEAKENED_SOUL = 6788;

bool HoldsBeaconSpell(Player* member)
{
    return member->getClass() == CLASS_PALADIN && PlayerbotAI::IsHeal(member) && member->HasSpell(SPELL_BEACON_OF_LIGHT);
}

std::vector<Player*> Healers(Player* bot)
{
    std::vector<Player*> healers = LivingRaiders(bot);
    std::erase_if(healers, [](Player* member) { return !PlayerbotAI::IsHeal(member) || PlayerbotAI::IsTank(member); });
    std::sort(healers.begin(), healers.end(),
              [](Player* lhs, Player* rhs)
              {
                  return std::make_tuple(!HoldsBeaconSpell(lhs), lhs->GetGUID()) <
                         std::make_tuple(!HoldsBeaconSpell(rhs), rhs->GetGUID());
              });
    return healers;
}

std::vector<Player*> Posts(Player* bot, std::size_t healers)
{
    std::vector<Player*> const soakers = Soakers(bot);
    std::vector<Player*> posts = soakers;
    if (healers > 2 * soakers.size())
        posts.insert(posts.end(), soakers.begin(), soakers.end());
    if (Player* mainTank = MainTank(bot))
        posts.push_back(mainTank);

    return posts;
}

Player* TankIfThere(Player* bot, ObjectGuid guid)
{
    Player* tank = ObjectAccessor::GetPlayer(*bot, guid);
    return tank && tank->IsAlive() && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

PredictiveHealing::HealAhead const* AheadFor(Player* bot, bool& hold)
{
    PredictiveHealing::HealAhead const* plan =
        Fighting(bot) && !bot->isMoving() ? PredictiveHealing::DueAhead(PatchwerkStateOf(bot).prediction, bot, hold)
                                          : nullptr;
    return plan && TankIfThere(bot, plan->target) ? plan : nullptr;
}

PredictiveHealing::SpikeAnswer const* SpikeFor(Player* bot)
{
    PredictiveHealing::SpikeAnswer const* answer =
        Fighting(bot) ? PredictiveHealing::DueSpike(PatchwerkStateOf(bot).prediction, bot) : nullptr;
    return answer && TankIfThere(bot, answer->tank) ? answer : nullptr;
}

void AddStrikes(PredictiveHealing::Fight& fight, Player* bot)
{
    bool const big = bot->GetMap()->Is25ManRaid();
    SpellInfo const* strike = sSpellMgr->AssertSpellInfo(big ? SPELL_HATEFUL_STRIKE_25 : SPELL_HATEFUL_STRIKE_10);
    std::vector<Player*> const soakers = Soakers(bot);
    std::vector<std::pair<int64, Player*>> health;
    for (Player* soaker : soakers)
        health.emplace_back(soaker->GetHealth(), soaker);

    for (std::size_t blow = 0; blow < STRIKES_AHEAD && !health.empty(); ++blow)
    {
        auto const hit = big ? std::max_element(health.begin(), health.end()) : health.begin();
        hit->first -= PredictiveHealing::AddCast(fight, ViewOf(bot).boss, hit->second, strike,
                                                 STRIKE_FIRST_MS + static_cast<uint32>(blow) * STRIKE_EVERY_MS);
    }
}
}

Player* TankOnDuty(Player* healer)
{
    std::vector<Player*> const healers = Healers(healer);
    std::vector<Player*> const posts = Posts(healer, healers.size());
    std::size_t const index = std::find(healers.begin(), healers.end(), healer) - healers.begin();
    return index < healers.size() && !posts.empty() ? posts[index % posts.size()] : nullptr;
}

Player* LowTankOnDuty(Player* bot)
{
    Player* tank = Fighting(bot) && PlayerbotAI::IsHeal(bot) ? TankOnDuty(bot) : nullptr;
    return tank && tank->GetHealthPct() < DUTY_HEAL_PCT && PredictiveHealing::InHealReach(bot, tank) ? tank : nullptr;
}

bool HealTankOnDuty(Player* bot)
{
    Player* tank = LowTankOnDuty(bot);
    return tank && CastRaidThroughputHeal(AiOf(bot), tank);
}

bool KeepsBeacon(Player* bot) { return Fighting(bot) && HoldsBeaconSpell(bot); }

Player* BeaconDue(Player* bot)
{
    Player* own = KeepsBeacon(bot) ? TankOnDuty(bot) : nullptr;
    if (!own)
        return nullptr;

    std::vector<Player*> kept = Soakers(bot);
    kept.push_back(MainTank(bot));
    auto const other = std::find_if(kept.begin(), kept.end(), [own](Player* tank) { return tank && tank != own; });
    if (other == kept.end())
        return nullptr;

    Aura const* beacon = (*other)->GetAura(SPELL_BEACON_OF_LIGHT, bot->GetGUID());
    bool const due = !beacon || beacon->GetDuration() < BEACON_REFRESH_MS;
    return due && AiOf(bot)->CanCastSpell(SPELL_BEACON_OF_LIGHT, *other) ? *other : nullptr;
}

Player* ShieldDue(Player* bot)
{
    if (!Fighting(bot) || !PlayerbotAI::IsHeal(bot) || !bot->HasSpell(SPELL_PENANCE))
        return nullptr;

    std::vector<Player*> tanks = Soakers(bot);
    tanks.push_back(MainTank(bot));
    auto const bare = std::find_if(tanks.begin(), tanks.end(),
                                   [bot](Player* tank)
                                   {
                                       return tank && !tank->HasAura(SPELL_WEAKENED_SOUL) &&
                                              PredictiveHealing::InHealReach(bot, tank) &&
                                              AiOf(bot)->CanCastSpell("power word: shield", tank);
                                   });
    return bare == tanks.end() ? nullptr : *bare;
}

bool SpikeHealDue(Player* bot) { return SpikeFor(bot); }

bool CastSpikeHeal(Player* bot)
{
    PredictiveHealing::SpikeAnswer const* due = SpikeFor(bot);
    if (!due)
        return false;

    PredictiveHealing::SpikeAnswer const answer = *due;
    if (!PredictiveHealing::CastSpike(AiOf(bot), answer, TankIfThere(bot, answer.tank), false))
        return false;

    PatchwerkNoteSpikeHeal(bot, answer);
    return true;
}

bool HealAheadDue(Player* bot)
{
    bool hold = false;
    return AheadFor(bot, hold);
}

bool CastHealAhead(Player* bot)
{
    bool hold = false;
    PredictiveHealing::HealAhead const* due = AheadFor(bot, hold);
    if (!due || hold)
        return due;

    PredictiveHealing::HealAhead const plan = *due;
    if (!PredictiveHealing::CastAhead(AiOf(bot), plan, TankIfThere(bot, plan.target)))
        return false;

    PatchwerkNoteHealAhead(bot, plan);
    return true;
}

void UpdatePrediction(PatchwerkEncounterState& state, Player* bot)
{
    uint32 const now = getMSTime();
    if (!PredictiveHealing::BeginRun(state.prediction, now))
        return;

    PredictiveHealing::Fight fight;
    fight.members = LivingRaiders(bot);
    fight.tanks = Soakers(bot);
    if (Player* mainTank = MainTank(bot))
        fight.tanks.push_back(mainTank);

    fight.attackers.push_back({ViewOf(bot).boss, LATER_SWING_SHARE});
    AddStrikes(fight, bot);
    for (Player* healer : Healers(bot))
        if (IsDutyBot(healer))
            fight.healers.push_back({healer, true});

    PredictiveHealing::Run(state.prediction, bot, fight, now);
}
}
