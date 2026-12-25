/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IronAssemblyDefensives.h"

#include "IronAssemblyCommon.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDefensive.h"
#include "RaidObs.h"
#include "RaidTankDefensive.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "UldScripts.h"
#include "Unit.h"

#include <algorithm>
#include <cstdio>

namespace UldIronAssembly
{
Spell* IronAssemblyFusionPunchCast(Unit* steelbreaker)
{
    Spell* cast = steelbreaker ? steelbreaker->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    uint32 const id = cast ? cast->GetSpellInfo()->Id : 0;
    return id == SPELL_FUSION_PUNCH_10_MAN || id == SPELL_FUSION_PUNCH_25_MAN ? cast : nullptr;
}

float IronAssemblyFusionPunchLanding(Unit* steelbreaker, Player* tank, SpellInfo const* punch, float resisted)
{
    SpellEffectInfo const& hit = punch->Effects[EFFECT_0];
    float const raw = static_cast<float>(hit.BasePoints + std::max(hit.DieSides, 1));
    float const done =
        steelbreaker->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, SPELL_SCHOOL_MASK_NATURE);
    float const taken =
        tank->GetTotalAuraMultiplierByMiscMask(SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, SPELL_SCHOOL_MASK_NATURE);
    return raw * done * (1.0f - resisted) * taken;
}

uint32 IronAssemblyFusionPunchIncomingMs(PlayerbotAI* botAI, Player* bot)
{
    if (!botAI || !bot || !PlayerbotAI::IsTank(bot) || !IronAssemblyFormationActive(botAI))
        return 0;

    Unit* steelbreaker = GetIronAssemblyMember(botAI, NPC_STEELBREAKER);
    Spell* punch = IronAssemblyFusionPunchCast(steelbreaker);
    if (!punch || punch->m_targets.GetUnitTarget() != bot)
    {
        if (RaidObs::Active())
            RaidObs::NoteDerived(bot, "ironassembly.punch", "idle");

        return 0;
    }

    uint32 const remainingMs = static_cast<uint32>(std::max(punch->GetCastTimeRemaining(), 1));
    if (remainingMs > ULDUAR_IRON_ASSEMBLY_FUSION_PUNCH_DECIDE_MS)
        return 0;

    SpellInfo const* info = punch->GetSpellInfo();
    float const resist = Unit::GetEffectiveResistChance(steelbreaker, SPELL_SCHOOL_MASK_NATURE, bot, info);
    float const expected = IronAssemblyFusionPunchLanding(steelbreaker, bot, info, resist);
    float const floor = bot->GetMaxHealth() * RAID_DEFENSIVE_FLOOR_PCT / 100.0f;
    bool const under = static_cast<float>(bot->GetHealth()) - expected < floor;

    if (RaidObs::Active())
    {
        char text[24];
        snprintf(text, sizeof(text), "%s %.0fk", under ? "under" : "safe", expected / 1000.0f);
        RaidObs::NoteDerived(bot, "ironassembly.punch", text);
    }

    return under ? remainingMs : 0;
}

bool IsIronAssemblyFusionPunchDefensiveDue(PlayerbotAI* botAI, Player* bot)
{
    uint32 const needMs = IronAssemblyFusionPunchIncomingMs(botAI, bot);
    return needMs && NextMagicDefensive(botAI, bot, nullptr, needMs);
}
}
