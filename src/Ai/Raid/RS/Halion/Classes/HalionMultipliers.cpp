/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "HalionMultipliers.h"
#include "Creature.h"
#include "DKActions.h"
#include "EncounterHelpers.h"
#include "HalionAdds.h"
#include "HalionCarriers.h"
#include "HalionCommon.h"
#include "HalionHeals.h"
#include "HalionTanks.h"
#include "HalionThreat.h"
#include "PaladinActions.h"
#include "Playerbots.h"
#include "PriestActions.h"
#include "RaidCombatHelpers.h"
#include "RaidRedirectThreat.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <set>
#include <string>

using namespace RsHalion;

namespace
{
constexpr float DRAGON_SPLASH_REACH = 30.0f;
constexpr float HEAL_ANYWAY_PCT = 80.0f;
constexpr float VOLLEY_SAVED = 6.5f;
constexpr float EXPLOSIVE_SAVED = 4.0f;

bool CastsExternal(Action* action)
{
    return dynamic_cast<CastPainSuppressionOnPartyAction*>(action) ||
           dynamic_cast<CastGuardianSpiritOnPartyAction*>(action) ||
           dynamic_cast<CastHandOfSacrificeOnPartyAction*>(action);
}

bool Cures(Action* action)
{
    return dynamic_cast<CurePartyMemberAction*>(action) || dynamic_cast<CastCureSpellAction*>(action);
}

bool HitsSeveral(PlayerbotAI* botAI, Action* action, RaidSplashCache& splash)
{
    static std::set<std::string> const harmless = {"horn of winter", "soulshatter"};
    if (IsRaidAreaDamage(botAI, action, splash))
        return !harmless.contains(action->getName());

    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast && !facts.heal ? facts.spellId.Get(botAI, facts.cast) : 0;
    SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    if (!info)
        return false;

    for (SpellEffectInfo const& effect : info->Effects)
    {
        uint32 targets = effect.ChainTarget;
        botAI->GetBot()->ApplySpellMod(spellId, SPELLMOD_JUMP_TARGETS, targets);
        if (effect.IsEffect() && targets > 1)
            return true;
    }

    return false;
}
}

float RsHalionHoldMultiplier::GetValue(Action* action)
{
    if (!action || dynamic_cast<RaidRedirectThreatAction*>(action))
        return 1.0f;

    Creature* dragon = GetHalionHeldDragon(botAI);
    if (!dragon || !EncounterHelpers::IsDpsHoldCandidate(bot, action))
        return 1.0f;

    if (IsHalionAiming(botAI))
        return EncounterHelpers::GetDpsHoldValue(bot, action);

    Unit* target = action->GetTarget();
    if (!target)
        target = AI_VALUE(Unit*, "current target");

    bool const atDragon = !target || target == dragon ||
                          (IsRaidAreaDamage(botAI, action, _splash) && target->GetExactDist2d(dragon) <= DRAGON_SPLASH_REACH);
    return atDragon ? EncounterHelpers::GetDpsHoldValue(bot, action) : 1.0f;
}

float RsHalionCollectMultiplier::GetValue(Action* action)
{
    return action && SparesHalionInferno(botAI) && HitsSeveral(botAI, action, _splash) ? 0.0f : 1.0f;
}

float RsHalionEmberMultiplier::GetValue(Action* action)
{
    static std::set<std::string> const atTarget = {"seed of corruption", "seed of corruption on attacker",
                                                   "rain of fire", "blizzard", "flamestrike", "hurricane",
                                                   "mind sear", "volley"};
    static std::set<std::string> const atSelf = {"fan of knives", "swipe (cat)"};
    HalionState const* state = LiveState(botAI);
    if (!action || !state || !state->embersLeft || dynamic_cast<RaidRedirectThreatAction*>(action) ||
        !EncounterHelpers::IsDpsHoldCandidate(bot, action))
        return 1.0f;

    bool const round = atSelf.contains(action->getName());
    return FeedsLeftEmbers(botAI, action->GetTarget(), round || atTarget.contains(action->getName()), round) ? 0.0f
                                                                                                             : 1.0f;
}

float RsHalionShotMultiplier::GetValue(Action* action)
{
    static std::set<std::string> const wasted = {"volley",         "hunter's mark",
                                                 "explosive trap", "trap launcher: explosive trap",
                                                 "immolation trap", "aspect of the viper"};
    if (!action || bot->getClass() != CLASS_HUNTER || dynamic_cast<RaidRedirectThreatAction*>(action) ||
        !EncounterHelpers::IsDpsHoldCandidate(bot, action))
        return 1.0f;

    std::string const name = action->getName();
    if (Creature* inferno = GetHalionMisdirected(botAI))
    {
        Unit* target = action->GetTarget();
        bool const elsewhere = target && target != inferno && bot->IsHostileTo(target);
        return elsewhere || wasted.contains(name) ? 0.0f : 1.0f;
    }

    bool const volley = name == "volley";
    if (!volley && !name.starts_with("explosive shot"))
        return 1.0f;

    return GetHalionShotSaving(botAI) <= (volley ? VOLLEY_SAVED : EXPLOSIVE_SAVED) ? 0.0f : 1.0f;
}

float RsHalionBurstMultiplier::GetValue(Action* action)
{
    Player* held = RaidBurstWindowMultiplier::GetValue(action) == 0.0f ? bot : nullptr;
    if (!held && dynamic_cast<CastHysteriaAction*>(action))
    {
        Unit* taker = action->GetTarget();
        held = taker && taker->ToPlayer() && IsHalionBurstHeld(taker->ToPlayer()) ? taker->ToPlayer() : nullptr;
    }

    return !held || HalionHoldCostsUse(botAI, held, action->getName()) ? 1.0f : 0.0f;
}

float RsHalionHelpMultiplier::GetValue(Action* action)
{
    if (!action)
        return 1.0f;

    if (IsHalionHealEarly(botAI))
    {
        Unit* healed = action->GetTarget();
        if (!healed || healed->GetHealthPct() >= HEAL_ANYWAY_PCT)
            return 0.0f;
    }

    if (Cures(action))
        return IsHalionCureEarly(botAI, action->GetTarget()) ? 0.0f : 1.0f;

    if (dynamic_cast<CastHandOfSacrificeOnPartyAction*>(action) && !CanSacrifice(bot))
        return 0.0f;

    Unit* target = CastsExternal(action) ? action->GetTarget() : nullptr;
    return target && target->ToPlayer() && HasExternal(target->ToPlayer()) ? 0.0f : 1.0f;
}
