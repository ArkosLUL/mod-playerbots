/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthTriggers.h"

#include "GluthProbes.h"
#include "GluthSpellIds.h"
#include "NaxxRedirectThreat.h"
#include "NaxxSpellIds.h"
#include "Playerbots.h"
#include "SpellAuras.h"

bool GluthTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
        return false;

    NaxxGluth::NoteBoss(helper);
    return true;
}

bool GluthLowHealthZombieAoeTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }

    Unit* target = AI_VALUE(Unit*, "current target");
    return target && helper.IsZombieChow(target) && target->GetHealthPct() <= helper.decimatedZombiePct;
}

bool GluthMainTankMortalWoundTrigger::IsActive()
{
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    if (!PlayerbotAI::IsAssistTankOfIndex(bot, 0, true))
    {
        return false;
    }
    Unit* mt = AI_VALUE(Unit*, "main tank");
    if (!mt)
    {
        return false;
    }
    Aura* aura = NaxxSpellIds::GetAnyAura(mt, {NaxxSpellIds::MortalWound10, NaxxSpellIds::MortalWound25});
    if (!aura)
    {
        aura = botAI->GetAura("mortal wound", mt, false, true);
    }
    if (!aura || aura->GetStackAmount() < 5)
    {
        return false;
    }
    return true;
}

bool GluthFrenzyTrigger::IsActive()
{
    if (bot->getClass() != CLASS_HUNTER)
    {
        return false;
    }
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    Unit* boss = AI_VALUE2(Unit*, "find target", "gluth");
    if (!boss || !boss->IsInCombat())
    {
        return false;
    }
    if (!NaxxSpellIds::HasAnyAura(boss, {NaxxSpellIds::GluthFrenzy10, NaxxSpellIds::GluthFrenzy25}) &&
        !botAI->GetAura("frenzy", boss))
    {
        return false;
    }
    return botAI->CanCastSpell("tranquilizing shot", boss);
}

bool GluthRedirectThreatTrigger::IsActive()
{
    if (!NaxxCanRedirectThreat(bot))
    {
        return false;
    }
    if (!helper.UpdateBossAI())
    {
        return false;
    }
    // The pull, and every Decimate, which hands a fresh zombie wave to the off tank.
    return helper.JustStartCombat() || helper.InDecimateWindow();
}
