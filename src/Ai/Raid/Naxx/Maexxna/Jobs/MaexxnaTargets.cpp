/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaTargets.h"

#include "Action.h"
#include "Creature.h"
#include "MaexxnaCocoons.h"
#include "MaexxnaState.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDirectTargeting.h"
#include "RaidSplash.h"

namespace NaxxMaexxna
{
namespace
{
constexpr uint32 SPIDERLINGS_BEFORE_SPRAY_MS = 10000;
constexpr uint32 WAVE_LEAD_MS = 3000;

bool WaveComing(Player* bot)
{
    std::optional<uint32> const sprayIn = SprayInMs(bot);
    return sprayIn && *sprayIn >= SPIDERLINGS_BEFORE_SPRAY_MS && *sprayIn <= SPIDERLINGS_BEFORE_SPRAY_MS + WAVE_LEAD_MS;
}

bool HoldsFire(Player* bot)
{
    MaexxnaEncounterState const& state = MaexxnaStateOf(bot);
    return Fighting(bot) && IsRaidDpsBot(bot) && state.fightStartMs && !state.opened;
}

Unit* TankTarget(Player* bot)
{
    FightView const& view = ViewOf(bot);
    if (!IsSpiderTank(bot) || view.spiderlings.empty())
        return view.boss;

    Unit* loose = LooseSpiderling(bot);
    return loose ? loose : NearestOrCurrent(bot, view.spiderlings, [](Creature*) { return true; });
}

Unit* DealerTarget(Player* bot)
{
    if (Creature* cocoon = CrewCocoon(bot))
        return cocoon;

    Creature* spiderling = NearestOrCurrent(
        bot, ViewOf(bot).spiderlings, [bot](Creature* add)
        { return PlayerbotAI::IsRanged(bot) ? InSpellRange(bot, add) : bot->IsWithinMeleeRange(add); });
    return spiderling ? spiderling : ViewOf(bot).boss;
}

Unit* PickTarget(Player* bot)
{
    if (PlayerbotAI::IsTank(bot))
        return TankTarget(bot);

    if (HoldsFire(bot))
        return nullptr;

    Unit* skull = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    return skull ? skull : DealerTarget(bot);
}
}

Unit* MaexxnaTarget(Player* bot)
{
    if (!PicksTarget(bot))
        return nullptr;

    Unit* target = Once(ViewOf(bot).pick, [bot] { return PickTarget(bot); });
    NoteDerivedUnit(bot, "maexxna.target", "", target);
    return target;
}

bool PicksTarget(Player* bot) { return Fighting(bot) && (PlayerbotAI::IsTank(bot) || IsRaidDpsBot(bot)); }

bool SpiderlingsDue(Player* bot) { return !ViewOf(bot).spiderlings.empty() || WaveComing(bot); }

Unit* LooseSpiderling(Player* bot)
{
    if (!IsSpiderTank(bot))
        return nullptr;

    return NearestOrCurrent(bot, ViewOf(bot).spiderlings,
                            [](Creature* add)
                            {
                                Player* holder = HeldBy(add);
                                return !holder || !PlayerbotAI::IsTank(holder) || IsBossTank(holder);
                            });
}

Unit* SpiderlingToNova(Player* bot) { return NovaTarget(bot, ViewOf(bot).spiderlings); }

bool FrostTrapDue(Player* bot)
{
    if (bot->getClass() != CLASS_HUNTER || !WaveComing(bot))
        return false;

    return bot == Lowest(LivingRaiders(bot),
                         [](Player* member)
                         {
                             return member->getClass() == CLASS_HUNTER && IsDutyBot(member) && !IsCrew(member) &&
                                    !Wrapped(member) && AiOf(member)->CanCastSpell(SPELL_FROST_TRAP, member);
                         },
                         [](Player* member) { return member->GetGUID(); });
}

bool VetoOpener(Player* bot, Action* action, RaidSplashCache& /*splash*/)
{
    Unit* target = HoldsFire(bot) ? action->GetTarget() : nullptr;
    return target && bot->IsHostileTo(target);
}
}
