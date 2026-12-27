/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxHold.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "GenericSpellActions.h"
#include "NaxxFight.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidSplash.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ThreatManager.h"
#include <set>
#include <string>

namespace Naxxramas
{
namespace
{
constexpr float SPLASH_REACH = 14.0f;
constexpr float LOW_ALLY_PCT = 50.0f;
constexpr float THREAT_CAP = 0.9f;
constexpr float THREAT_RELEASE = 0.8f;
}

SpellInfo const* SpellOf(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    return spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
}

void StopDamage(Player* bot, Unit* held)
{
    EncounterHelpers::StopAttackingTarget(bot, held);
    for (Unit* controlled : bot->m_Controlled)
        if (controlled->GetVictim() == held)
            controlled->AttackStop();
}

bool DamagesHeld(Player* bot, Action* action, RaidSplashCache& splash, Unit* held)
{
    static std::set<std::string> const harmless = {"horn of winter", "soulshatter"};
    if (dynamic_cast<CastHealingSpellAction*>(action) || harmless.contains(action->getName()))
        return false;

    Unit* aimed = action->GetTarget();
    if (aimed == held)
        return true;

    bool const inReach =
        bot->GetExactDist2d(held) <= SPLASH_REACH || (aimed && aimed->GetExactDist2d(held) <= SPLASH_REACH);
    return inReach && IsRaidAreaDamage(AiOf(bot), action, splash);
}

bool HelpsLowAlly(Player* bot, Unit* patient)
{
    return patient && bot->IsFriendlyTo(patient) && patient->GetHealthPct() < LOW_ALLY_PCT;
}

bool OverThreat(Player* bot, Unit* target, Player* rival, bool braked)
{
    float const top = target->GetThreatMgr().GetThreat(rival);
    float const own = target->GetThreatMgr().GetThreat(bot);
    return own > 0.0f && own >= (braked ? THREAT_RELEASE : THREAT_CAP) * top;
}

void UpdateBraked(RaidObs::ObsGuidSet& braked, Player* bot, Unit* held, Player* rival,
                  std::function<bool(Player*)> const& brakes)
{
    for (Player* member : LivingRaiders(bot))
    {
        ObjectGuid const guid = member->GetGUID();
        if (rival && member != rival && brakes(member) && OverThreat(member, held, rival, braked.count(guid)))
            braked.insert(guid);
        else
            braked.erase(guid);
    }
}
}
