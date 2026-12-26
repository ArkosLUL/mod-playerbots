/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "PatchwerkSoakers.h"
#include "Creature.h"
#include "Event.h"
#include "Map.h"
#include "NaxxSupport.h"
#include "NaxxTanks.h"
#include "ObjectAccessor.h"
#include "PatchwerkState.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDefensive.h"
#include "RaidTankDefensive.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>

namespace NaxxPatchwerk
{
namespace
{
constexpr std::size_t SOAKERS = 2;
constexpr std::size_t SOAKERS_10 = 1;

constexpr uint32 BUTTONS_FROM_MS = 20000;
constexpr float SAVE_BUTTONS_BELOW_PCT = 25.0f;
constexpr uint32 SHORT_COOLDOWN_MS = 60000;
constexpr float KEEP_BUTTONS_PCT = 35.0f;
constexpr float HEALTHSTONE_PCT = 40.0f;

bool TenPlayers(Player* bot) { return bot->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL; }

bool SavesForFrenzy(Player* bot)
{
    return !InFrenzy(bot) && ViewOf(bot).boss->GetHealthPct() <= SAVE_BUTTONS_BELOW_PCT;
}

uint32 CooldownMs(uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->AssertSpellInfo(spellId);
    return std::max(info->RecoveryTime, info->CategoryRecoveryTime);
}

bool OthersTurn(Player* bot)
{
    uint8 const own = ReadyTankDefensiveCount(bot, true);
    std::vector<Player*> const soakers = Soakers(bot);
    return std::any_of(soakers.begin(), soakers.end(),
                       [=](Player* soaker) {
                           return soaker != bot && (RunningTankDefensive(soaker, true, 0) ||
                                                    (IsDutyBot(soaker) && ReadyTankDefensiveCount(soaker, true) > own));
                       });
}

void AddStandIns(std::vector<Player*>& soakers, PatchwerkEncounterState const& state, Player* bot, Player* mainTank)
{
    std::vector<Player*> raid = LivingRaiders(bot);
    std::erase_if(raid, [mainTank](Player* member) { return member == mainTank || PlayerbotAI::IsTank(member); });
    auto const soaksNow = [&state](Player* member)
    { return std::find(state.soakers.begin(), state.soakers.end(), member->GetGUID()) != state.soakers.end(); };
    while (soakers.size() < SOAKERS)
    {
        auto const known = std::find_if(raid.begin(), raid.end(), soaksNow);
        Player* standIn = known == raid.end() ? StandInTank(raid) : *known;
        if (!standIn)
            return;

        soakers.push_back(standIn);
        std::erase(raid, standIn);
    }
}
}

Player* MainTank(Player* bot) { return ObjectAccessor::GetPlayer(*bot, PatchwerkStateOf(bot).mainTank); }

std::vector<Player*> Soakers(Player* bot)
{
    std::vector<Player*> soakers;
    for (ObjectGuid const guid : PatchwerkStateOf(bot).soakers)
        if (Player* soaker = ObjectAccessor::GetPlayer(*bot, guid); soaker && soaker->IsAlive())
            soakers.push_back(soaker);

    return soakers;
}

bool IsSoaker(Player* bot)
{
    std::vector<ObjectGuid> const& soakers = PatchwerkStateOf(bot).soakers;
    return std::find(soakers.begin(), soakers.end(), bot->GetGUID()) != soakers.end();
}

uint32 SoakerButton(Player* bot, char const* note)
{
    if (!Fighting(bot) || !IsSoaker(bot) || FightMs(bot) < BUTTONS_FROM_MS || (!InFrenzy(bot) && OthersTurn(bot)))
        return 0;

    uint32 const button = NextPhysicalDefensive(AiOf(bot), bot, nullptr, 0);
    if (!button || (SavesForFrenzy(bot) && CooldownMs(button) > SHORT_COOLDOWN_MS))
        return 0;

    return note ? NextPhysicalDefensive(AiOf(bot), bot, note, 0) : button;
}

bool SavesButtons(Player* bot)
{
    return Fighting(bot) && IsSoaker(bot) && SavesForFrenzy(bot) && bot->GetHealthPct() > KEEP_BUTTONS_PCT;
}

bool HealthstoneDue(Player* bot)
{
    return Fighting(bot) && IsSoaker(bot) && bot->GetHealthPct() < HEALTHSTONE_PCT && ShouldSpendHealthstone(AiOf(bot));
}

bool UseHealthstone(Player* bot) { return AiOf(bot)->DoSpecificAction("healthstone", Event(), true); }

Player* FrenzySave(Player* bot)
{
    if (!InFrenzy(bot))
        return nullptr;

    std::vector<Player*> const soakers = Soakers(bot);
    auto const saved = std::find_if(soakers.begin(), soakers.end(), [](Player* soaker) { return !HasOutsideSave(soaker); });
    return saved != soakers.end() && TankSaveBy(bot, *saved) ? *saved : nullptr;
}

bool CastFrenzySave(Player* bot)
{
    Player* soaker = FrenzySave(bot);
    return soaker && AiOf(bot)->CastSpell(TankSaveBy(bot, soaker), soaker);
}

void UpdateSoakers(PatchwerkEncounterState& state, Player* bot)
{
    Creature* boss = ViewOf(bot).boss;
    std::vector<Player*> soakers = TanksOf(bot, boss);
    Player* holder = HeldBy(boss);
    Player* mainTank = holder && PlayerbotAI::IsTank(holder) ? holder : TankAt(soakers, 0);
    std::erase(soakers, mainTank);

    std::size_t const wanted = TenPlayers(bot) ? SOAKERS_10 : SOAKERS;
    soakers.resize(std::min(soakers.size(), wanted));
    if (wanted == SOAKERS)
        AddStandIns(soakers, state, bot, mainTank);

    state.mainTank = mainTank ? mainTank->GetGUID() : ObjectGuid::Empty;
    state.soakers.clear();
    for (Player* soaker : soakers)
        state.soakers.push_back(soaker->GetGUID());
}
}
