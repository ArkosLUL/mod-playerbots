/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousTargets.h"
#include "AiObjectContext.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"
#include "RazuviousControl.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include <algorithm>

namespace NaxxRazuvious
{
namespace
{
constexpr float TAUNT_YARDS = 30.0f;
constexpr float SPLASH_YARDS = 10.0f;

bool HeldByOtherTank(Creature* study, Player* bot)
{
    Player* holder = HeldBy(study);
    return holder && holder != bot && PlayerbotAI::IsTank(holder);
}

Creature* StudyToHold(Player* bot)
{
    FightView const& view = ViewOf(bot);
    RazuviousState const& state = RazuviousStateOf(bot);
    auto const open = [bot](Creature* study) { return IsFree(study) && !HeldByOtherTank(study, bot); };
    if (!ControlsStudies(bot))
        return NearestOrCurrent(bot, view.studies, open);

    auto const pick = [&](bool spares)
    {
        auto const wanted = [&](Creature* study)
        {
            bool const paired =
                study->GetGUID() == state.firstStudy.Get() || study->GetGUID() == state.secondStudy.Get();
            return open(study) && (spares ? !paired : paired && state.opened);
        };
        Creature* loose = NearestTo(bot, view.studies, [&](Creature* study)
                                    { return wanted(study) && study->GetVictim() != bot; });
        return loose ? loose : NearestOrCurrent(bot, view.studies, wanted);
    };
    bool const isMain = TankAt(view.tanks, 0) == bot;
    Creature* first = pick(isMain);
    return first ? first : pick(!isMain);
}

Unit* PickTarget(Player* bot)
{
    bool const isTank = PlayerbotAI::IsTank(bot);
    if (IsController(bot) || (!isTank && HoldsDamage(bot)))
        return nullptr;

    if (Creature* study = isTank ? StudyToHold(bot) : nullptr)
        return study;

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    return skull ? skull : ViewOf(bot).boss;
}
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

Unit* RazuviousTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "razuvious.target", "", target);
    return target;
}

Unit* StudyToTaunt(Player* bot)
{
    if (!PlayerbotAI::IsTank(bot) || !ControlsStudies(bot))
        return nullptr;

    Unit* study = RazuviousTarget(bot);
    bool const loose = study && study != ViewOf(bot).boss && study->GetVictim() && study->GetVictim() != bot;
    return loose && Distance(At(bot), At(study)) <= TAUNT_YARDS && EncounterHelpers::ClassTauntReady(AiOf(bot))
               ? study
               : nullptr;
}

bool HoldsSpares(Player* bot)
{
    std::vector<Creature*> const& studies = ViewOf(bot).studies;
    return PlayerbotAI::IsTank(bot) && std::any_of(studies.begin(), studies.end(), [bot](Creature* study)
                                                   { return IsFree(study) && study->GetVictim() == bot; });
}

void StopDamage(Player* bot)
{
    FightView const& view = ViewOf(bot);
    EncounterHelpers::StopAttackingTarget(bot, view.boss);
    for (Creature* study : view.studies)
        if (IsFree(study))
            EncounterHelpers::StopAttackingTarget(bot, study);

    for (Unit* controlled : bot->m_Controlled)
        if (controlled != bot->GetCharm() && controlled->GetVictim())
            controlled->AttackStop();
}

bool VetoEarlyDamage(Player* bot, Action* action, RaidSplashCache& splash)
{
    if (!HoldsDamage(bot) || PlayerbotAI::IsTank(bot))
        return false;

    RaidSplashCache::Facts& facts = splash.Of(action);
    uint32 const spellId = facts.cast && !facts.heal ? facts.spellId.Get(AiOf(bot), facts.cast) : 0;
    SpellInfo const* spell = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return (spell && !spell->IsPositive()) || IsRaidAreaDamage(AiOf(bot), action, splash);
}

bool VetoSplash(Player* bot, Action* action, RaidSplashCache& splash)
{
    FightView const& view = ViewOf(bot);
    if (!view.boss || !ControlsStudies(bot) || PlayerbotAI::IsTank(bot))
        return false;

    bool const studyNear =
        std::any_of(view.studies.begin(), view.studies.end(), [&view](Creature* study)
                    { return IsFree(study) && Distance(At(study), At(view.boss)) <= SPLASH_YARDS; });
    return studyNear && IsRaidAreaDamage(AiOf(bot), action, splash);
}

bool VetoEarlyBurst(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    return HoldsDamage(bot) && EncounterHelpers::IsDpsCooldownAction(bot, action);
}

bool ReleaseThreat(Player* bot, Action* /*action*/, RaidSplashCache& /*splash*/)
{
    if (Fighting(bot))
        AiOf(bot)->GetAiObjectContext()->GetValue<bool>("neglect threat")->Set(true);

    return false;
}
}
