/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrTargets.h"

#include "RaidObs.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ToCEncounterGate.h"
#include "TwinValkyrCamp.h"
#include "TwinValkyrTanks.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr uint32 SPELL_AUTO_SHOT = 75;

bool InAutoShotRange(Player* bot, Unit* target)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_AUTO_SHOT);
    if (!info)
        return false;

    float range = bot->GetSpellMaxRangeForTarget(target, info);
    bot->ApplySpellMod(info->Id, SPELLMOD_RANGE, range);
    return bot->IsWithinCombatRange(target, range);
}

Unit* PickTwin(Player* bot)
{
    TwinView const& view = ViewOf(bot);
    TwinFight const& fight = *view.fight;
    if (!fight.valid)
        return nullptr;

    TwinStand const& stand = GetTwinCampStand(bot);
    Position const anchor = stand.role != TwinStandRole::None ? stand.spot : bot->GetPosition();
    bool const melee = !PlayerbotAI::IsRanged(bot);
    Unit* target = nullptr;
    char const* rule = "none";
    auto const offer = [&](Unit* twin, char const* why)
    {
        if (target || !twin || (melee && twin->GetExactDist2d(anchor) > TWIN_STACK_MELEE_REACH))
            return;

        target = twin;
        rule = why;
    };

    offer(GetToCHumanSkull(AiOf(bot), [](Unit* unit) { return TwinColourOf(unit) != TwinColour::None; }), "skull");
    if (fight.pact != fight.pull.raid || bot->GetMap()->IsHeroic())
        offer(TwinOf(bot, fight.pact), "pact");

    Unit* fjola = TwinOf(bot, TwinColour::Light);
    Unit* eydis = TwinOf(bot, TwinColour::Dark);
    if (!fjola || !eydis)
        offer(fjola ? fjola : eydis, ColourName(view.held));
    else if (fight.tanks.size() == 1)
        offer(fjola, "lone");
    else
    {
        bool const light = view.held == TwinColour::Light;
        offer(light ? eydis : fjola, ColourName(view.held));
        offer(light ? fjola : eydis, "reach");
    }

    if (RaidObs::Active())
    {
        std::string const name = TwinColourOf(target) == TwinColour::Light ? "fjola:" : "eydis:";
        RaidObs::NoteDerived(bot, "tv.target", target ? name + rule : "none");
    }

    return target;
}
}

Unit* DpsTargetOf(Player* bot)
{
    return Once(ViewOf(bot).dpsTarget, [bot] { return PickTwin(bot); });
}

Unit* DpsPick(Player* bot)
{
    return IsToCDpsBot(bot) && ToCEncounterIsLive(AiOf(bot), ToCEncounter::TwinValkyr) ? DpsTargetOf(bot) : nullptr;
}

Player* RedirectTank(Player* bot)
{
    Player* tank = GetTwinTank(bot, DpsTargetOf(bot));
    return tank && tank->IsAlive() ? tank : nullptr;
}

bool RedirectsThreat(Player* bot)
{
    bool const hunter = bot->getClass() == CLASS_HUNTER;
    if ((!hunter && bot->getClass() != CLASS_ROGUE) || !ToCEncounterIsLive(AiOf(bot), ToCEncounter::TwinValkyr))
        return false;

    Player* tank = RedirectTank(bot);
    return tank && tank != bot && (!hunter || InAutoShotRange(bot, DpsTargetOf(bot)));
}
}
