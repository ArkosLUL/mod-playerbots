/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GothikSupport.h"
#include "Action.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "NaxxInterrupts.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidSplash.h"
#include "RaidTankDefensive.h"
#include "ShamanActions.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"
#include <algorithm>
#include <tuple>

namespace NaxxGothik
{
namespace
{
std::vector<uint32> const DEATH_PLAGUES = {55604, 55645};
constexpr uint32 SPELL_SHADOW_BOLT_10 = 29317;
constexpr uint32 SPELL_SHADOW_BOLT_25 = 56405;

constexpr uint32 NEXT_IN_LINE_MS = 400;
constexpr std::ptrdiff_t BUTTON_ADDS = 3;
constexpr uint32 DOWN_MS = 274000;

bool CastsShadowBolt(Creature* boss)
{
    return boss->FindCurrentSpellBySpellId(SPELL_SHADOW_BOLT_10) || boss->FindCurrentSpellBySpellId(SPELL_SHADOW_BOLT_25);
}

uint32 KickOf(Player* member, Creature* boss)
{
    return IsDutyBot(member) && !member->IsNonMeleeSpellCast(false, false, true) ? ReadyKick(member, boss) : 0;
}

bool ReadyAgainForHim(Player* bot, Action* action, RaidSplashCache& splash)
{
    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    bool const isHeroism = dynamic_cast<CastBloodlustAction*>(action) || dynamic_cast<CastHeroismAction*>(action);
    SpellInfo const* spell = spellId && !isHeroism ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return spell && FightMs(bot) + spell->GetRecoveryTime() <= DOWN_MS;
}
}

Player* PlaguedPatient(Player* bot) { return Fighting(bot) ? DiseasedFor(bot, DEATH_PLAGUES) : nullptr; }

uint32 KickDue(Player* bot)
{
    return IsDown(bot) && GothikStateOf(bot).kicker.Get() == bot->GetGUID() ? KickOf(bot, ViewOf(bot).boss) : 0;
}

bool Kick(Player* bot)
{
    uint32 const spellId = KickDue(bot);
    return spellId && AiOf(bot)->CastSpell(spellId, ViewOf(bot).boss);
}

uint32 TankButton(Player* bot, char const* note)
{
    GothikState const& state = GothikStateOf(bot);
    if (!PlayerbotAI::IsTank(bot) || !state.pile || !state.gateOpen)
        return 0;

    std::vector<Creature*> const& adds = ViewOf(bot).adds;
    auto const onHim = std::count_if(adds.begin(), adds.end(), [bot](Creature* add) { return add->GetVictim() == bot; });
    return onHim >= BUTTON_ADDS ? NextTankDefensive(AiOf(bot), bot, note, true) : 0;
}

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!InWaves(bot) || !EncounterHelpers::IsDpsCooldownAction(bot, action))
        return false;

    GothikState const& state = GothikStateOf(bot);
    return !state.pile || !state.gateOpen || !ReadyAgainForHim(bot, action, splash);
}

bool ReleaseThreat(Player* bot, Action* /*action*/, RaidSplashCache& /*splash*/)
{
    if (Fighting(bot))
        AiOf(bot)->GetAiObjectContext()->GetValue<bool>("neglect threat")->Set(true);

    return false;
}

void UpdateKicker(GothikState& state, Player* bot, uint32 now)
{
    Creature* boss = ViewOf(bot).boss;
    if (!IsDown(bot) || !CastsShadowBolt(boss))
    {
        state.kicker = ObjectGuid::Empty;
        state.asked.clear();
        return;
    }

    if (state.kicker.Get() && getMSTimeDiff(state.askedMs, now) < NEXT_IN_LINE_MS)
        return;

    Player* next = Lowest(LivingRaiders(bot),
                          [&](Player* member) { return !state.asked.count(member->GetGUID()) && KickOf(member, boss); },
                          [boss](Player* member) {
                              return std::make_tuple(PlayerbotAI::IsTank(member), StandsOff(member),
                                                     KickCooldown(KickOf(member, boss)), member->GetGUID());
                          });
    state.kicker = next ? next->GetGUID() : ObjectGuid::Empty;
    if (!next)
        return;

    state.asked.insert(next->GetGUID());
    state.askedMs = now;
}
}
