#include "AnubarakMultipliers.h"

#include <algorithm>
#include <initializer_list>
#include <string>

#include "AnubarakBurrowers.h"
#include "AnubarakHealing.h"
#include "AnubarakPhases.h"
#include "AnubarakSends.h"
#include "AnubarakSideTanks.h"
#include "AnubarakSpheres.h"
#include "AnubarakTargets.h"
#include "AnubarakThreat.h"
#include "AnubarakWalks.h"
#include "Creature.h"
#include "GenericSpellActions.h"
#include "HunterActions.h"
#include "MageActions.h"
#include "MovementActions.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidSplash.h"
#include "ReachTargetActions.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ToCData.h"

using namespace TrialOfTheCrusaderHelpers;

namespace ToCAnubarak
{
namespace
{
constexpr float ANUBARAK_AREA_THREAT_REACH = 30.0f;
constexpr float ANUBARAK_BURROWER_AREA_REACH = 10.0f;
constexpr float ANUBARAK_BLADESTORM_BURROWER_REACH = 25.0f;
constexpr float ANUBARAK_BLADESTORM_RADIUS = 8.0f;
constexpr float ANUBARAK_BLADESTORM_S = 6.0f;
constexpr float ANUBARAK_UNDER_STUN_REACH = 10.0f;

char const* const SPHERE_CROWD_CONTROL[] = {
    "polymorph",        "hex",     "repentance", "freezing trap", "shackle undead", "fear", "banish", "hibernate",
    "entangling roots", "cyclone", "sap",        "blind",         "seduction",
};
char const* const BURROWER_MOVERS[] = {"death grip", "dark command", "taunt", "growl", "hand of reckoning"};

bool IsSphereCrowdControl(std::string const& name)
{
    return std::any_of(std::begin(SPHERE_CROWD_CONTROL), std::end(SPHERE_CROWD_CONTROL),
                       [&name](std::string const& word)
                       {
                           return name.compare(0, word.size(), word) == 0 &&
                                  (name.size() == word.size() || name[word.size()] == ' ');
                       });
}

SpellInfo const* SpellOf(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

bool AnyEffect(SpellInfo const* info, std::initializer_list<uint32> effects, std::initializer_list<AuraType> auras)
{
    auto const listed = [](auto const& list, auto value)
    { return std::find(list.begin(), list.end(), value) != list.end(); };
    return std::any_of(info->Effects.begin(), info->Effects.end(),
                       [&](SpellEffectInfo const& effect)
                       {
                           return listed(effects, effect.Effect) ||
                                  (effect.Effect == SPELL_EFFECT_APPLY_AURA && listed(auras, effect.ApplyAuraName));
                       });
}

bool SlowOrSpreadOnSphere(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (IsRaidAreaDamage(AiOf(bot), action, splash))
        return true;

    SpellInfo const* info = SpellOf(bot, action, splash);
    return info &&
           (info->IsChanneled() || info->IsAffectingArea() ||
            AnyEffect(info, {},
                      {SPELL_AURA_PERIODIC_DAMAGE, SPELL_AURA_PERIODIC_LEECH, SPELL_AURA_PERIODIC_DAMAGE_PERCENT}));
}

bool PinsUp(Player* bot, Action* action, RaidSplashCache& splash, AnubarakState const& state, Creature* burrower,
            Unit* target)
{
    SpellInfo const* info = SpellOf(bot, action, splash);
    if (!info || !AnyEffect(info, {SPELL_EFFECT_KNOCK_BACK, SPELL_EFFECT_KNOCK_BACK_DEST}, {SPELL_AURA_MOD_STUN}))
        return false;

    if (burrower && AnubarakGoingUnder(bot, state, burrower))
        return true;

    return info->IsAffectingArea() && (AnubarakGoingUnderNear(bot, *bot, ANUBARAK_UNDER_STUN_REACH) ||
                                       (target && AnubarakGoingUnderNear(bot, *target, ANUBARAK_UNDER_STUN_REACH)));
}

bool StopsCast(Player* bot, Action* action, RaidSplashCache& splash)
{
    SpellInfo const* info = SpellOf(bot, action, splash);
    return info && AnyEffect(info, {SPELL_EFFECT_INTERRUPT_CAST}, {SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_SILENCE});
}
}

bool VetoTankMovement(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    if (!dynamic_cast<CombatFormationMoveAction*>(action) || !PlayerbotAI::IsTank(bot) || !AnubarakEngaged(bot))
        return false;

    Unit* victim = bot->GetVictim();
    return IsNpc(victim, ToCNpcs::NPC_ANUBARAK) || IsNpc(victim, ToCNpcs::NPC_NERUBIAN_BURROWER);
}

bool VetoMarkedWalk(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    if (!bot->HasAura(SPELL_MARK))
        return false;

    std::string const name = action->getName();
    bool held = name == "feign death" || dynamic_cast<CastReachTargetSpellAction*>(action) ||
                dynamic_cast<CastBlinkBackAction*>(action) || dynamic_cast<CastDisengageAction*>(action);
    if (!held && dynamic_cast<MovementAction*>(action) && name != "anubarak kite spike to permafrost")
        held = !dynamic_cast<AttackAction*>(action) ||
               (dynamic_cast<AnubarakHoldAction*>(action) && name != "anubarak destroy frost sphere");

    return held && AnubarakEngaged(bot);
}

bool VetoThreatOnAnubarak(Player* bot, Action* action, RaidSplashCache& splash)
{
    Creature* boss = !splash.Of(action).heal && AnubarakThreatCapped(bot) ? GetAnubarak(bot) : nullptr;
    if (!boss)
        return false;

    Unit* target = action->GetTarget();
    return target == boss || (!target && CurrentTargetOf(bot) == boss) ||
           (IsRaidAreaDamage(AiOf(bot), action, splash) && bot->GetExactDist2d(boss) <= ANUBARAK_AREA_THREAT_REACH);
}

bool VetoThreatOnBurrowers(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!IsRaidDpsBot(bot) || splash.Of(action).heal || !AnubarakEngaged(bot))
        return false;

    Unit* target = action->GetTarget();
    Unit* aimed = target ? target : CurrentTargetOf(bot);
    if (aimed && AnubarakBurrowerThreatCapped(bot, aimed))
        return true;

    return IsRaidAreaDamage(AiOf(bot), action, splash) &&
           (AnubarakBurrowerThreatCappedNear(bot, *bot, ANUBARAK_BURROWER_AREA_REACH) ||
            (aimed && AnubarakBurrowerThreatCappedNear(bot, *aimed, ANUBARAK_BURROWER_AREA_REACH)));
}

bool VetoOnSpheres(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!AnubarakEngaged(bot))
        return false;

    if (bot->getClass() == CLASS_DRUID && AnubarakHeroic(bot) && action->getName() == "starfall")
        return true;

    Unit* target = action->GetTarget();
    return IsNpc(target, ToCNpcs::NPC_FROST_SPHERE) &&
           (target != GetAnubarakDutySphere(bot) || IsSphereCrowdControl(action->getName()) ||
            SlowOrSpreadOnSphere(bot, action, splash));
}

bool VetoOnBurrowers(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts const& facts = splash.Of(action);
    if (facts.heal || !AnubarakEngaged(bot))
        return false;

    if (facts.multiTarget && action->getName() == "bladestorm" &&
        (AnubarakBurrowerNear(bot, *bot, ANUBARAK_BLADESTORM_BURROWER_REACH, false) ||
         AnubarakLooseBurrowerReaches(bot, *bot, ANUBARAK_BLADESTORM_RADIUS, ANUBARAK_BLADESTORM_S)))
        return true;

    Unit* target = action->GetTarget();
    Creature* burrower = IsNpc(target, ToCNpcs::NPC_NERUBIAN_BURROWER) ? target->ToCreature() : nullptr;
    if (burrower && AnubarakStrikeStopInMs(burrower) && StopsCast(bot, action, splash))
        return true;

    AnubarakState const* state = StateOf(bot);
    if (state && state->sending.Get() && PinsUp(bot, action, splash, *state, burrower, target))
        return true;

    if (IsAnubarakTankPlayer(bot))
        return GetAnubarakBurrowerTankSide(bot) < 0 && IsRaidAreaDamage(AiOf(bot), action, splash) &&
               AnubarakBurrowerNear(bot, *bot, ANUBARAK_BURROWER_AREA_REACH, false);

    if (IsRaidAreaDamage(AiOf(bot), action, splash))
    {
        Unit* aimed = target ? target : CurrentTargetOf(bot);
        bool const melee = PlayerbotAI::IsMelee(bot);
        auto const pulls = [&](Position const& at)
        {
            return AnubarakBurrowerNear(bot, at, ANUBARAK_BURROWER_AREA_REACH, true) ||
                   (melee && AnubarakBurrowerAreaCappedNear(bot, at, ANUBARAK_BURROWER_AREA_REACH));
        };

        if (pulls(*bot) || (aimed && pulls(*aimed)))
            return true;
    }

    if (!burrower)
        return false;

    if (std::find(std::begin(BURROWER_MOVERS), std::end(BURROWER_MOVERS), action->getName()) !=
        std::end(BURROWER_MOVERS))
        return true;

    return !(burrower->HasUnitState(UNIT_STATE_CASTING) && StopsCast(bot, action, splash)) &&
           burrower != GetAnubarakDpsTarget(bot);
}

bool VetoSideTankArea(Player* bot, Action* action, RaidSplashCache& splash)
{
    return GetAnubarakBurrowerTankSide(bot) >= 0 && !splash.Of(action).heal &&
           !AnubarakSideTankAreaAllowed(bot, action->getName(), action->GetTarget(),
                                        IsRaidAreaDamage(AiOf(bot), action, splash));
}

bool VetoSwarmHeal(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts const& facts = splash.Of(action);
    bool const heal = facts.heal || (!facts.cast && dynamic_cast<ReachPartyMemberToHealAction*>(action));
    if (!heal || !SwarmHealing(bot))
        return false;

    if (dynamic_cast<CastAoeHealSpellAction*>(action))
        return true;

    Unit* target = action->GetTarget();
    return target && AnubarakSwarmHealWasted(target->ToPlayer());
}

bool VetoHeldMana(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    Unit* target = facts.heal && AnubarakManaHeld(bot) ? action->GetTarget() : nullptr;
    Player* member = target ? target->ToPlayer() : nullptr;
    return member && AnubarakHealWaits(member, facts.spellId.Get(AiOf(bot), facts.cast));
}
}

RaidBurstWindow ToCAnubarakBurstWindow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return {!ToCAnubarak::AnubarakBurstHeld(bot), ToCAnubarak::AnubarakLustOpen(bot)};
}
