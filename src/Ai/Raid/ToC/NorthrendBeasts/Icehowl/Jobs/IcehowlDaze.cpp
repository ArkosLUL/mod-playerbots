/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "IcehowlDaze.h"

#include "IcehowlCommon.h"
#include "NorthrendBeastsState.h"
#include "SpellAuras.h"

namespace ToCNorthrendBeasts
{
namespace
{
constexpr uint32 SPELL_LUST_EXHAUSTION = 57723;
constexpr uint32 SPELL_LUST_SATED = 57724;
constexpr float ICEHOWL_DAZE_NITRO_FROM = 10.0f;
constexpr int32 ICEHOWL_DAZE_NITRO_MIN_LEFT_MS = 3000;
constexpr uint32 DAZE_NITRO_RETRY_MS = 15000;
constexpr uint32 DAZE_BURST_RETRY_MS = 15000;

std::vector<char const*> CooldownsOf(Player* bot)
{
    static std::unordered_map<uint8, std::vector<char const*>> const byClass = {
        {CLASS_WARRIOR, {"death wish", "recklessness"}},
        {CLASS_PALADIN, {"avenging wrath"}},
        {CLASS_HUNTER, {"rapid fire", "bestial wrath"}},
        {CLASS_ROGUE, {"blade flurry", "adrenaline rush", "killing spree"}},
        {CLASS_PRIEST, {"shadowfiend"}},
        {CLASS_DEATH_KNIGHT, {"summon gargoyle"}},
        {CLASS_SHAMAN, {"elemental mastery"}},
        // Presence of Mind first, it can't be cast while Arcane Power is up
        {CLASS_MAGE, {"presence of mind", "arcane power", "icy veins", "combustion", "mirror image"}},
        {CLASS_WARLOCK, {"metamorphosis"}},
        {CLASS_DRUID, {"force of nature", "berserk"}},
    };
    std::vector<char const*> cooldowns = byClass.at(bot->getClass());
    cooldowns.insert(cooldowns.end(), {"berserking", "blood fury", "use trinket", "use tinker"});
    return cooldowns;
}

bool BurstWith(Player* bot, char const* cooldown)
{
    if (RaidObs::Active())
        RaidObs::Note(bot, "nb.burst", cooldown);

    return true;
}
}

bool DazeNitroDue(Player* bot)
{
    std::optional<uint32> const& tried = MineOf(bot).nitroMs;
    if ((tried && MsSince(*tried) < DAZE_NITRO_RETRY_MS) || !bot->IsAlive() || !PlayerbotAI::IsMelee(bot) ||
        !AiOf(bot)->CanMove() || bot->IsNonMeleeSpellCast(false, true, true) ||
        !EncounterHelpers::NitroBoostsReady(bot))
        return false;

    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    Aura* daze = icehowl ? icehowl->GetAura(SPELL_STAGGERED_DAZE) : nullptr;
    return daze && daze->GetDuration() >= ICEHOWL_DAZE_NITRO_MIN_LEFT_MS &&
           bot->GetExactDist2d(icehowl) - ICEHOWL_MELEE_RANGE >= ICEHOWL_DAZE_NITRO_FROM;
}

bool RunDazeNitro(Player* bot)
{
    if (!DazeNitroDue(bot))
        return false;

    MineOf(bot).nitroMs = getMSTime();
    if (!EncounterHelpers::UseNitroBoosts(bot))
        return false;

    if (RaidObs::Active())
        RaidObs::Note(bot, "nb.nitro",
                      "daze " + Yards(bot->GetExactDist2d(EngagedBeast(bot, ICEHOWL)) - ICEHOWL_MELEE_RANGE));

    return true;
}

char const* DazeLust(Player* bot)
{
    if (bot->getClass() == CLASS_SHAMAN && bot->IsAlive() && !bot->HasAura(SPELL_LUST_SATED) &&
        !bot->HasAura(SPELL_LUST_EXHAUSTION) && IsIcehowlStaggered(EngagedBeast(bot, ICEHOWL)))
        for (char const* lust : {"heroism", "bloodlust"})
            if (AiOf(bot)->CanCastSpell(lust, bot))
                return lust;

    return nullptr;
}

bool CastDazeLust(Player* bot)
{
    char const* lust = DazeLust(bot);
    return lust && AiOf(bot)->CastSpell(lust, bot) && BurstWith(bot, lust);
}

bool DazeBurstOpen(Player* bot)
{
    if (!bot->IsAlive() || !IsRaidDpsBot(bot))
        return false;

    Creature* icehowl = EngagedBeast(bot, ICEHOWL);
    if (!IsIcehowlStaggered(icehowl) || CurrentTargetOf(bot) != icehowl)
        return false;

    return ViewOf(bot).ranged ? bot->IsWithinCombatRange(icehowl, AiOf(bot)->GetRange("spell"))
                              : bot->IsWithinMeleeRange(icehowl);
}

bool PressDazeBurst(Player* bot)
{
    if (!DazeBurstOpen(bot))
        return false;

    std::unordered_map<char const*, uint32>& pressed = MineOf(bot).burstMs;
    for (char const* cooldown : CooldownsOf(bot))
    {
        auto const last = pressed.find(cooldown);
        if ((last != pressed.end() && MsSince(last->second) < DAZE_BURST_RETRY_MS) ||
            !AiOf(bot)->DoSpecificAction(cooldown, Event(), true))
            continue;

        pressed[cooldown] = getMSTime();
        return BurstWith(bot, cooldown);
    }
    return false;
}
}
