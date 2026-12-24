/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "EoEMultipliers.h"
#include "Action.h"
#include "EncounterHelpers.h"
#include "EoEData.h"
#include "EoEEncounter_Malygos.h"
#include "EoEEncounter_SpeedKill.h"
#include "GenericSpellActions.h"
#include "Playerbots.h"
#include "RogueActions.h"
#include "SpellMgr.h"

#include <algorithm>
#include <array>
#include <string_view>

float MalygosScionTankAssistMultiplier::GetValue(Action* action)
{
    if (GetMalygosPhase(bot) != MalygosPhase::P2)
        return 1.0f;

    Unit* target = action->GetTarget();
    return target && target->GetEntry() == NPC_SCION_OF_ETERNITY ? 0.0f : 1.0f;
}

float MalygosThreatBrakeMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action) || !MalygosThreatBraked(bot))
        return 1.0f;

    Unit* boss = GetMalygos(bot);
    if (!boss)
        return 1.0f;

    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : AI_VALUE(Unit*, "current target");
    if (aimed == boss)
        return 0.0f;

    if (!IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    bool const nearBoss = bot->GetExactDist2d(boss) <= MALYGOS_AREA_THREAT_REACH ||
                          (aimed && aimed->GetExactDist2d(boss) <= MALYGOS_AREA_THREAT_REACH);
    return nearBoss ? 0.0f : 1.0f;
}

float MalygosTricksMultiplier::GetValue(Action* action)
{
    if (!action)
        return 1.0f;

    bool const tricks = _tricks.Get(action, [action]
    {
        return dynamic_cast<CastTricksOfTheTradeAction*>(action) != nullptr ||
               dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action) != nullptr;
    });
    if (!tricks)
        return 1.0f;

    MalygosPhase const phase = GetMalygosPhase(bot);
    if (phase != MalygosPhase::P1 && phase != MalygosPhase::Transition)
        return 1.0f;

    Player* tank = EncounterHelpers::GetGroupMainTank(bot);
    return tank && action->GetTarget() == tank ? 1.0f : 0.0f;
}

float MalygosSpeedKillCooldownMultiplier::GetValue(Action* action)
{
    if (!action || !MalygosSpeedKillRuns(bot))
        return 1.0f;

    static constexpr std::array<std::string_view, 4> others = {
        "power infusion", "dancing rune weapon", "unbreakable armor", "shattering throw"};
    static constexpr std::array<std::string_view, 5> summons = {
        "shadowfiend", "army of the dead", "force of nature", "feral spirit", "fire elemental totem"};
    Facts const& facts = _facts.Get(action, [this, action]
    {
        Facts result;
        result.name = action->getName();
        result.summon = std::find(summons.begin(), summons.end(), result.name) != summons.end();
        bool const listed = std::find(others.begin(), others.end(), result.name) != others.end();
        result.cooldown = EncounterHelpers::IsDpsCooldownAction(bot, action) ||
                          (listed && (result.name == "power infusion" || PlayerbotAI::IsDps(bot)));
        return result;
    });
    return facts.summon || (facts.cooldown && MalygosSpeedKillHoldsCooldown(botAI, facts.name)) ? 0.0f : 1.0f;
}

float MalygosSpeedKillFireMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<CastHealingSpellAction*>(action))
        return 1.0f;

    bool const holdsFire = MalygosSpeedKillHoldsFire(bot);
    bool const shields = MalygosSpeedKillShieldsSparks(bot);
    if (!holdsFire && !shields)
        return 1.0f;

    Unit* boss = GetMalygos(bot);
    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : AI_VALUE(Unit*, "current target");
    if (!boss)
        return 1.0f;
    if (holdsFire && aimed == boss)
        return EncounterHelpers::IsTauntAction(bot, action) ? 1.0f : 0.0f;
    if (aimed && aimed->GetEntry() == NPC_POWER_SPARK && IsMalygosSpeedKillSparkSpared(bot, aimed))
        return 0.0f;

    if (!IsRaidAreaDamage(botAI, action, _splash))
        return 1.0f;

    bool const nearBoss = bot->GetExactDist2d(boss) <= MALYGOS_AREA_THREAT_REACH ||
                          (aimed && aimed->GetExactDist2d(boss) <= MALYGOS_AREA_THREAT_REACH);
    if (holdsFire && nearBoss)
        return 0.0f;

    bool const nearPool = IsNearMalygosSpeedKillPool(bot, bot, SPEED_KILL_SPLASH_REACH) ||
                          IsNearMalygosSpeedKillPool(bot, aimed, SPEED_KILL_SPLASH_REACH);
    return shields && nearPool ? 0.0f : 1.0f;
}

float MalygosSpeedKillDutyMultiplier::GetValue(Action* action)
{
    if (!action || !MalygosSpeedKillRuns(bot))
        return 1.0f;

    static constexpr std::array<std::string_view, 5> controls = {
        "death grip", "chains of ice", "banish", "frost nova", "hammer of justice"};
    Facts& facts = _facts.Get(action, [action]
    {
        Facts result;
        result.cast = dynamic_cast<CastSpellAction*>(action);
        result.control = std::find(controls.begin(), controls.end(), action->getName()) != controls.end();
        return result;
    });
    if (!facts.cast)
        return 1.0f;
    if (facts.control)
        return 0.0f;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(facts.spellId.Get(botAI, facts.cast));
    return MalygosSpeedKillKeepsForDuty(bot, info) ? 0.0f : 1.0f;
}
