/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsMultipliers.h"

#include <algorithm>
#include <iterator>
#include <set>
#include <string>

#include "FactionChampionsCommon.h"
#include "FactionChampionsCounterspell.h"
#include "FactionChampionsDots.h"
#include "FactionChampionsTargets.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "Playerbots.h"
#include "RogueActions.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TotemsShamanStrategy.h"

namespace ToCFactionChampionsFight
{
namespace
{
enum InterruptKinds : uint8
{
    ANY_CAST = 1,
    HEALER_KICK
};

enum AreaKinds : uint8
{
    BY_SPELL = 1,
    OWN_AREA,
    CALL_OF_THE_ELEMENTS
};

enum RedirectKinds : uint8
{
    MAIN_TANK_REDIRECT = 1,
    TRICKS
};

enum ClassCcKinds : uint8
{
    CLASS_CC = 1,
    SPREAD_DOT,
    ICED_DOT
};

std::set<std::string> const ICED_DOTS = {"corruption on attacker", "unstable affliction on attacker",
                                         "curse of agony on attacker", "shadow word: pain on attacker",
                                         "vampiric touch on attacker", "insect swarm on attacker",
                                         "moonfire on attacker"};

bool FireSlotSplashes(Player* bot)
{
    ActionButton const* fire = bot->GetActionButton(TOTEM_BAR_SLOT_FIRE);
    if (!fire || fire->GetType() != ACTION_BUTTON_SPELL)
        return false;

    uint32 const spell = fire->GetAction();
    return std::ranges::find(MAGMA_TOTEM, spell) != std::end(MAGMA_TOTEM) ||
           std::ranges::find(SEARING_TOTEM, spell) != std::end(SEARING_TOTEM);
}

bool Interrupts(SpellInfo const* info)
{
    return info->HasEffect(SPELL_EFFECT_INTERRUPT_CAST) || info->HasAura(SPELL_AURA_MOD_SILENCE);
}
}

SpellInfo const* SpellOf(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

uint8 InterruptKind(Action* action)
{
    if (!dynamic_cast<CastSpellAction*>(action))
        return 0;

    return action->getName().ends_with(" on enemy healer") ? HEALER_KICK : ANY_CAST;
}

bool KicksEarly(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash)
{
    SpellInfo const* info = SpellOf(bot, action, splash);
    if (!info)
        return false;

    if (!Interrupts(info) && kind != HEALER_KICK)
        return CounterspellHold(bot) && info->CalcCastTime(bot) > 0;

    Unit* target = action->GetTarget();
    Spell* spell = IsChampion(target) ? target->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
    return spell && spell->GetCastTimeRemaining() > LATE_INTERRUPT_MS;
}

uint8 AreaKind(Action* action)
{
    static std::set<std::string> const ownAreas = {"death and decay", "pestilence", "hammer of the righteous",
                                                   "avenger's shield", "blood boil", "consecration", "swipe (bear)",
                                                   "fire elemental totem", "searing totem", "starfall"};

    std::string const name = action->getName();
    return ownAreas.contains(name) ? OWN_AREA : name == "call of the elements" ? CALL_OF_THE_ELEMENTS : BY_SPELL;
}

bool HitsAnArea(Player* bot, Action* action, uint8 kind, RaidSplashCache& splash)
{
    RaidSplashCache::Facts const& facts = splash.Of(action);
    if (facts.heal)
        return false;

    if (facts.aoeThreat || kind == OWN_AREA || facts.summon || facts.multiTarget)
        return true;

    if (kind == CALL_OF_THE_ELEMENTS)
        return FireSlotSplashes(bot);

    if (!SpellSplashes(AiOf(bot), action, splash))
        return false;

    SpellInfo const* info = SpellOf(bot, action, splash);
    return !info || !info->IsPositive();
}

uint8 RedirectKind(Action* action)
{
    if (dynamic_cast<CastMisdirectionOnMainTankAction*>(action) ||
        dynamic_cast<CastTricksOfTheTradeOnMainTankAction*>(action))
        return MAIN_TANK_REDIRECT;

    return dynamic_cast<CastTricksOfTheTradeAction*>(action) ? TRICKS : 0;
}

bool RedirectsToMainTank(Player* bot, Action* /*action*/, uint8 kind, RaidSplashCache& /*splash*/)
{
    if (kind == MAIN_TANK_REDIRECT)
        return true;

    AiObjectContext* context = AiOf(bot)->GetAiObjectContext();
    Unit* mainTank = AI_VALUE(Unit*, "main tank");
    return mainTank && AI_VALUE(Unit*, "tricks of the trade target") == mainTank;
}

uint8 ClassCcKind(Action* action)
{
    if (dynamic_cast<CastCrowdControlSpellAction*>(action))
        return CLASS_CC;

    if (!dynamic_cast<CastDebuffSpellOnAttackerAction*>(action) &&
        !dynamic_cast<CastDebuffSpellOnMeleeAttackerAction*>(action))
        return 0;

    return ICED_DOTS.contains(action->getName()) ? ICED_DOT : SPREAD_DOT;
}

bool CrossesCcPlan(Player* bot, Action* action, uint8 kind, RaidSplashCache& /*splash*/)
{
    if (kind == CLASS_CC)
        return true;

    Unit* target = action->GetTarget();
    return IsChampion(target) && target != KillTarget(bot) && !(kind == ICED_DOT && MayDot(bot, target));
}
}

RaidBurstWindow ToCFactionChampionsBurstWindow(PlayerbotAI* /*botAI*/)
{
    return {true, true};
}
