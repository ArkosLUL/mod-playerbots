/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutDefensives.h"

#include <algorithm>
#include <iterator>
#include <tuple>

#include "Creature.h"
#include "Festergut.h"
#include "ICCSeams.h"
#include "ICCSharedHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidResistAura.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccFestergut
{
namespace
{
constexpr float INOCULATED_CUT = 0.25f;
constexpr uint32 INOCULATED_MAX = 3;
constexpr uint32 SPELL_FG_PAIN_SUPPRESSION = 33206;
constexpr uint32 SPELL_FG_GUARDIAN_SPIRIT = 47788;
constexpr uint32 SPELL_FG_HAND_OF_SACRIFICE = 6940;
constexpr char const* TANK_EXTERNALS[] = {"pain suppression", "guardian spirit"};
constexpr size_t NO_EXTERNAL = std::size(TANK_EXTERNALS);

using IcecrownHelpers::CanPayFor;

bool BlightWindow(FgState const& state, Player* tank, uint32 stacks)
{
    if (stacks >= FG_BLIGHT_MAJOR)
        return true;

    auto const spent = state.minorSpent.find(tank->GetGUID());
    return stacks >= FG_BLIGHT_MINOR && (spent == state.minorSpent.end() || spent->second != state.blightCycle);
}

Player* ExternalHolder(Creature* boss)
{
    Unit* victim = boss->GetVictim();
    Player* holder = victim ? victim->ToPlayer() : nullptr;
    if (!holder || !holder->IsAlive() || !IsTankPlayer(holder) || BlightStacks(boss) < FG_BLIGHT_MAJOR ||
        holder->HasAura(SPELL_FG_PAIN_SUPPRESSION) || holder->HasAura(SPELL_FG_GUARDIAN_SPIRIT) ||
        holder->HasAura(SPELL_FG_HAND_OF_SACRIFICE))
        return nullptr;

    return holder;
}

size_t ReadyExternal(Player* healer, Player* holder, bool castNow)
{
    PlayerbotAI* healerAI = GET_PLAYERBOT_AI(healer);
    if (!healerAI || healer->getClass() != CLASS_PRIEST || !healer->IsWithinLOSInMap(holder))
        return NO_EXTERNAL;

    for (size_t i = 0; i < NO_EXTERNAL; ++i)
    {
        uint32 const spellId =
            healerAI->GetAiObjectContext()->GetValue<uint32>("spell id", TANK_EXTERNALS[i])->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || healer->GetSpellHistory()->HasCooldown(spellId) || !CanPayFor(healer, info) ||
            !healer->IsWithinCombatRange(holder, healer->GetSpellMaxRangeForTarget(holder, info)))
            continue;

        if (!castNow || healerAI->CanCastSpell(spellId, holder))
            return i;
    }

    return NO_EXTERNAL;
}
}

bool KeepsLastButton(Player* tank, uint32 stacks)
{
    return ReadyTankDefensiveCount(tank, true) == 1 &&
           (stacks < FG_BLIGHT_MAJOR || tank->GetHealthPct() >= FG_TANK_LAST_BUTTON_PCT);
}

void UpdateBlight(FgState& state, Creature* boss)
{
    uint32 const stacks = BlightStacks(boss);
    if (stacks < state.blightLast)
        ++state.blightCycle;

    state.blightLast = stacks;
}

void UpdateExternal(FgState& state, Creature* boss, std::vector<Player*> const& members)
{
    state.externalBy = ObjectGuid::Empty;
    Player* holder = ExternalHolder(boss);
    if (!holder)
        return;

    Player* pick = nullptr;
    std::tuple<size_t, float, ObjectGuid> pickRank;
    for (Player* member : members)
    {
        if (!IsDutyBot(member) || !IsHealer(member))
            continue;

        size_t const external = ReadyExternal(member, holder, false);
        if (external == NO_EXTERNAL)
            continue;

        auto const rank = std::make_tuple(external, member->GetExactDist2d(holder), member->GetGUID());
        if (!pick || rank < pickRank)
        {
            pick = member;
            pickRank = rank;
        }
    }

    if (pick)
        state.externalBy = pick->GetGUID();
}

uint32 GetFgTankDefensive(PlayerbotAI* botAI, char const* noteKind)
{
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    Player* bot = botAI->GetBot();
    if (!boss || !IsDutyBot(bot) || !IsTankPlayer(bot))
        return 0;

    uint32 const stacks = BlightStacks(boss);
    bool const window = bot->GetHealthPct() < FG_TANK_DEFENSIVE_PCT ||
                        (boss->GetVictim() == bot && BlightWindow(*state, bot, stacks));
    char const* held = !window ? "idle" : (KeepsLastButton(bot, stacks) ? "kept" : nullptr);
    if (held)
    {
        if (noteKind)
            NoteDerived(bot, noteKind, held);

        return 0;
    }

    return NextTankDefensive(botAI, bot, noteKind, true);
}

bool IsFgTankDefensiveHeld(PlayerbotAI* botAI)
{
    return IsFgFight(botAI) && botAI->GetBot()->GetHealthPct() >= FG_TANK_LAST_RESORT_PCT;
}

Unit* GetFgTankExternal(PlayerbotAI* botAI, std::string& spell)
{
    Player* bot = botAI->GetBot();
    FgState const* state = LiveState(botAI);
    Creature* boss = state ? GetFgBoss(botAI) : nullptr;
    if (!boss || !IsDutyBot(bot) || !IsHealer(bot))
        return nullptr;

    Player* holder = state->externalBy == bot->GetGUID() ? ExternalHolder(boss) : nullptr;
    size_t const external = holder ? ReadyExternal(bot, holder, true) : NO_EXTERNAL;
    bool const due = external != NO_EXTERNAL;
    NoteDerived(bot, "fg.external", due ? TANK_EXTERNALS[external] : "none");
    if (!due)
        return nullptr;

    spell = TANK_EXTERNALS[external];
    return holder;
}

bool GetFgPungentHit(PlayerbotAI* botAI, RaidPredictedHit& hit, bool own)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    Spell* spell = boss ? boss->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    SpellInfo const* info = spell ? spell->GetSpellInfo() : nullptr;
    if (!info || info->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_PUNGENT_BLIGHT, boss))
        return false;

    uint32 const inoculated =
        own ? Stacks(bot, sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_INOCULATED, boss)) : 0;
    SpellEffectInfo const& effect = info->Effects[EFFECT_0];
    float const base = static_cast<float>(std::max(effect.BasePoints + (effect.DieSides + 1) / 2, 0));
    float const cut = 1.0f - INOCULATED_CUT * static_cast<float>(std::min(inoculated, INOCULATED_MAX));

    hit = RaidPredictedHit();
    hit.startMs = getMSTime() + static_cast<uint32>(std::max(spell->GetCastTimeRemaining(), 0));
    hit.damage = static_cast<uint32>(base * cut);
    hit.school = SPELL_SCHOOL_MASK_SHADOW;
    return true;
}

RaidCover GetFgPungentCover(PlayerbotAI* botAI)
{
    if (!IsFgFight(botAI))
        return RaidCover::None;

    RaidPredictedHit hit;
    return GetRaidCover(botAI, ICC_DEFENSIVE_SCOPE, GetFgPungentHit(botAI, hit, false) ? &hit : nullptr);
}

uint8 IccFestergutResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_SHADOW; }

bool IccFestergutShadowWantsMastery(PlayerbotAI* /*botAI*/) { return true; }
}
