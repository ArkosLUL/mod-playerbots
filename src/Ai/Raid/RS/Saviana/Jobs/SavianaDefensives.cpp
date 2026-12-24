/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SavianaDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSMinibossRows.h"
#include "RaidDifficulty.h"
#include "RaidTankDefensive.h"
#include "SavianaCommon.h"
#include "Timer.h"

using namespace RsMiniboss;

namespace RsSaviana
{
namespace
{
constexpr uint32 RESERVE_MS = 1500;
constexpr uint32 FIRST_NOVA_MS = 2000;
constexpr uint32 NOVAS_MS = 8000;
constexpr uint32 NOVA_DAMAGE_10 = 38000;
constexpr uint32 NOVA_DAMAGE_25 = 50000;

constexpr RaidDefensiveScope SAV_DEFENSIVE_SCOPE{MAP_THE_RUBY_SANCTUM, "sav.cover", "sav.personal"};

bool IsTranquilizer(Player* member)
{
    PlayerbotAI* memberAI = member->getClass() == CLASS_HUNTER && IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
    return memberAI && memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", "tranquilizing shot")->Get();
}

bool RaidHasTranquilizer(Player* bot)
{
    std::vector<Player*> const members = MembersOnMap(bot);
    return std::any_of(members.begin(), members.end(), &IsTranquilizer);
}

uint32 EnragedFor(SavianaState const& state)
{
    return state.enrage.Get() ? getMSTimeDiff(state.enrageMs, getMSTime()) : 0;
}

char const* DefensiveNeed(SavianaState const& state, Player* tank, Creature* boss)
{
    if (boss->GetVictim() == tank && Casting(boss, {SPELL_SAV_FLAME_BREATH_10, SPELL_SAV_FLAME_BREATH_25}))
        return "Flame Breath";

    if (boss->GetVictim() == tank && EnragedFor(state) >= RESERVE_MS)
        return "Enrage is still up";

    return tank->GetHealthPct() < RS_TANK_DEFENSIVE_PCT ? "you are low" : nullptr;
}

uint8 WantedSchools(PlayerbotAI* botAI, uint8 /*previous*/) { return IsSavianaLive(botAI) ? RAID_RESIST_FIRE : 0; }
}

RaidResistAuraConfig const SAV_RESIST_AURA{MAP_THE_RUBY_SANCTUM, "sav.resist", &WantedSchools, nullptr};

void CallSavianaHumanTank(SavianaState const& state, Player* sender, Creature* boss)
{
    Player* holder = TankHolding(boss);
    char const* why = holder && !IsDutyBot(holder) ? DefensiveNeed(state, holder, boss) : nullptr;
    if (why)
        CallHumanTank(sender, holder, ReadyTankDefensiveSpell(holder, false, 0, 0), why, "sav.humancall");
}

bool GetSavianaDefensive(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    Creature* boss = bot->IsAlive() && IsDutyTank(bot) ? GetSaviana(botAI) : nullptr;
    SavianaState const* state = boss ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    if (!DefensiveNeed(*state, bot, boss))
    {
        NoteDerived(bot, "sav.defensive", "idle");
        return false;
    }

    cast.spellId = NextTankDefensive(botAI, bot, "sav.defensive");
    cast.target = bot;
    return cast.spellId != 0;
}

bool IsSavianaDefensiveHeld(PlayerbotAI* botAI)
{
    return IsSavianaLive(botAI) && botAI->GetBot()->GetHealthPct() >= RS_TANK_LAST_RESORT_PCT;
}

bool GetSavianaTranquilize(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    SavianaState const* state = bot->getClass() == CLASS_HUNTER && bot->IsAlive() ? StateOf(bot) : nullptr;
    if (!state || !IsTranquilizer(bot))
        return false;

    if (!state->enrage.Get())
    {
        NoteDerived(bot, "sav.tranq", "none");
        return false;
    }

    std::vector<Player*> ready;
    for (Player* member : MembersOnMap(bot))
        if (IsTranquilizer(member) && SpellUsable(member, "tranquilizing shot"))
            ready.push_back(member);

    auto const at = std::find(ready.begin(), ready.end(), bot);
    bool const reserve = at != ready.end() && at != ready.begin();
    if (at == ready.end() || (reserve && EnragedFor(*state) < RESERVE_MS))
        return false;

    NoteDerived(bot, "sav.tranq", reserve ? "reserve" : "first");
    cast.target = GetSaviana(botAI);
    cast.spell = "tranquilizing shot";
    cast.cutsCast = true;
    return cast.target != nullptr;
}

RaidCover GetSavianaCover(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SavianaState const* state = StateOf(bot);
    if (!state)
        return RaidCover::None;

    RaidPredictedHit hit;
    bool const novas = state->enrage.Get() && !RaidHasTranquilizer(bot);
    if (novas)
    {
        hit.startMs = state->enrageMs + FIRST_NOVA_MS;
        hit.durationMs = NOVAS_MS;
        hit.damage = IsRaid25Man(bot) ? NOVA_DAMAGE_25 : NOVA_DAMAGE_10;
        hit.school = SPELL_SCHOOL_MASK_FIRE;
    }

    return GetRaidCover(botAI, SAV_DEFENSIVE_SCOPE, novas ? &hit : nullptr);
}

bool HoldsSavianaResistAura(PlayerbotAI* botAI) { return IsRaidResistPaladinHolding(botAI, SAV_RESIST_AURA); }

RaidBurstWindow SavianaBurst(PlayerbotAI* botAI)
{
    RaidBurstWindow window;
    window.allowAll = !IsSavianaAirborne(botAI);
    window.allowLust = false;
    return window;
}
}
