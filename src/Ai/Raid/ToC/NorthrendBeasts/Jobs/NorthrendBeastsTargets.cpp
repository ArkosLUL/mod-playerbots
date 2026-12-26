/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NorthrendBeastsTargets.h"

#include "GormokSnobolds.h"
#include "JormungarsCommon.h"
#include "NorthrendBeastsState.h"
#include "NorthrendBeastsTanks.h"

namespace ToCNorthrendBeasts
{
namespace
{
BeastsDpsPick PickTarget(Player* bot)
{
    if (Unit* skull = GetRaidHumanSkull(AiOf(bot), [](Unit* unit) { return StageOf(unit) != 0; }))
    {
        if (RaidObs::Active())
            SnoboldPick(bot);
        return {skull, "skull "};
    }

    if (Unit* snobold = SnoboldPick(bot))
        return {snobold, "snobold "};

    if (Unit* gormok = EngagedBeast(bot, GORMOK))
        return {gormok, "gormok "};

    Unit* worm = BeastOf(bot, HOLD_MOBILE_WORM);
    Unit* acidmaw = EngagedBeast(bot, ACIDMAW);
    BeastsState const* state = FreshPart(bot, &BeastsFight::beasts);
    if (acidmaw && !IsWormSubmerged(acidmaw) &&
        (ViewOf(bot).ranged || acidmaw == worm || !EngagedBeast(bot, DREADSCALE) || (state && state->meleeOnAcidmaw)))
        return {acidmaw, "acidmaw "};

    if (worm && !IsWormSubmerged(worm))
        return {worm, "mobile "};

    if (Unit* icehowl = EngagedBeast(bot, ICEHOWL))
        return {icehowl, "icehowl "};

    return {};
}
}

uint32 StageOf(Unit* unit)
{
    switch (static_cast<ToCNpcs>(unit->GetEntry()))
    {
        case ToCNpcs::NPC_GORMOK:
        case ToCNpcs::NPC_SNOBOLD_VASSAL:
            return BEASTS_STAGE_GORMOK;
        case ToCNpcs::NPC_ACIDMAW:
        case ToCNpcs::NPC_DREADSCALE:
            return BEASTS_STAGE_WORMS;
        case ToCNpcs::NPC_ICEHOWL:
            return BEASTS_STAGE_ICEHOWL;
        default:
            return 0;
    }
}

Unit* DpsPick(Player* bot)
{
    auto const pick = [bot]
    {
        if (!IsRaidDpsBot(bot))
            return BeastsDpsPick();

        BeastsDpsPick const picked = PickTarget(bot);
        NoteDerivedUnit(bot, "nb.dps", picked.why, picked.unit);
        return picked;
    };
    return Once(ViewOf(bot).pick, pick).unit;
}
}
