/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FestergutDefensives.h"

#include <algorithm>

#include "Creature.h"
#include "Festergut.h"
#include "ICCSeams.h"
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

bool BlightWindow(FgState const& state, Player* tank, uint32 stacks)
{
    if (stacks >= FG_BLIGHT_MAJOR)
        return true;

    auto const spent = state.minorSpent.find(tank->GetGUID());
    return stacks >= FG_BLIGHT_MINOR && (spent == state.minorSpent.end() || spent->second != state.blightCycle);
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

bool GetFgPungentHit(PlayerbotAI* botAI, RaidPredictedHit& hit, bool own)
{
    Player* bot = botAI->GetBot();
    Creature* boss = GetFgBoss(botAI);
    Spell* spell = boss ? boss->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    SpellInfo const* info = spell ? spell->GetSpellInfo() : nullptr;
    if (!info || info->Id != sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_PUNGENT_BLIGHT, boss))
        return false;

    uint32 const inoculatedId = sSpellMgr->GetSpellIdForDifficulty(SPELL_FG_INOCULATED, boss);
    uint32 inoculated = Stacks(bot, inoculatedId);
    if (!own)
        for (Player* member : MembersOnMap(bot))
            inoculated = std::min(inoculated, Stacks(member, inoculatedId));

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

bool IsFgPungentCoverHeld(PlayerbotAI* botAI)
{
    RaidPredictedHit hit;
    return GetFgPungentHit(botAI, hit, false) && RaidHitLeadIn(hit);
}

uint8 IccFestergutResistSchools(PlayerbotAI* /*botAI*/, uint8 /*previous*/) { return RAID_RESIST_SHADOW; }
}
