/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "GluthSlows.h"
#include "Creature.h"
#include "GameObject.h"
#include "GluthKiter.h"
#include "GluthState.h"
#include "Map.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "SpellHistory.h"
#include "Timer.h"
#include <tuple>

namespace NaxxGluth
{
std::vector<std::string> const EARTHBIND_REPLACERS = {"strength of earth totem", "stoneskin totem", "tremor totem",
                                                       "stoneclaw totem", "earth elemental totem",
                                                       "call of the elements"};

namespace
{
constexpr uint32 SPELL_FROST_TRAP = 13809;
constexpr uint32 SPELL_EARTHBIND_TOTEM = 2484;
constexpr uint32 SLICK_MS = 30000;

constexpr Point CIRCLE_MIDDLE = {3282.0f, -3157.0f};
constexpr float CIRCLE_MIDDLE_Z = 297.715f;
constexpr float LAY_TOLERANCE = 3.0f;

constexpr uint32 FIRST_SLOW_MS = 3000;
constexpr uint32 ROUND_TRIP_MS = 10000;
constexpr uint32 AFTER_DECIMATE_MS = 15000;
constexpr float ON_THE_WAY_YARDS = 15.0f;

Player* Layer(Player* bot, uint8 playerClass, uint32 spellId)
{
    return Lowest(LivingRaiders(bot),
                  [=](Player* member)
                  {
                      return member->getClass() == playerClass && IsDutyBot(member) && StandsOff(member) &&
                             !IsKiter(member) && member->HasSpell(spellId);
                  },
                  [](Player* member)
                  { return std::make_tuple(PlayerbotAI::IsHeal(member), member->GetGUID()); });
}

bool EarthbindStands(Player* shaman)
{
    Creature* totem = shaman->GetMap()->GetCreature(shaman->m_SummonSlot[SUMMON_SLOT_TOTEM_EARTH]);
    return totem && totem->IsAlive() && totem->GetUInt32Value(UNIT_CREATED_BY_SPELL) == SPELL_EARTHBIND_TOTEM;
}

bool TrapDue(Player* bot)
{
    uint32 const seen = GluthStateOf(bot).trapSeenMs;
    return Layer(bot, CLASS_HUNTER, SPELL_FROST_TRAP) == bot && (!seen || getMSTimeDiff(seen, getMSTime()) >= SLICK_MS);
}

bool TimeToLay(Player* bot)
{
    bool const free = MsToEnrage(bot) > ROUND_TRIP_MS && MsToDecimate(bot) > ROUND_TRIP_MS;
    return FightMs(bot) >= FIRST_SLOW_MS && !AlmostDown(bot) && !DecimatedWithin(bot, 0, AFTER_DECIMATE_MS) &&
           (free || Distance(At(bot), CIRCLE_MIDDLE) <= ON_THE_WAY_YARDS);
}

uint32 SlowToLay(Player* bot)
{
    bool const lays = bot->getClass() == CLASS_HUNTER || bot->getClass() == CLASS_SHAMAN;
    if (!lays || !Fighting(bot) || !HasKiter(bot) || !TimeToLay(bot))
        return 0;

    uint32 const spellId = KeepsEarthbind(bot) && !EarthbindStands(bot) ? SPELL_EARTHBIND_TOTEM
                           : TrapDue(bot)                               ? SPELL_FROST_TRAP
                                                                        : 0;
    return spellId && !bot->GetSpellHistory()->HasCooldown(spellId) ? spellId : 0;
}

bool InTheMiddle(Player* bot) { return Distance(At(bot), CIRCLE_MIDDLE) <= LAY_TOLERANCE; }
}

std::optional<Stand> SlowPlace(Player* bot)
{
    return SlowToLay(bot) ? std::optional<Stand>({CIRCLE_MIDDLE, LAY_TOLERANCE, false, CIRCLE_MIDDLE_Z}) : std::nullopt;
}

bool SlowDue(Player* bot) { return SlowToLay(bot) && InTheMiddle(bot); }

bool LaySlow(Player* bot)
{
    uint32 const spellId = SlowToLay(bot);
    return spellId && AiOf(bot)->CastSpell(spellId, bot);
}

bool KeepsEarthbind(Player* bot)
{
    return Fighting(bot) && HasKiter(bot) && Layer(bot, CLASS_SHAMAN, SPELL_EARTHBIND_TOTEM) == bot;
}

void UpdateSlows(GluthEncounterState& state, Player* bot)
{
    Player* hunter = Layer(bot, CLASS_HUNTER, SPELL_FROST_TRAP);
    if (hunter && hunter->GetGameObject(SPELL_FROST_TRAP))
        state.trapSeenMs = getMSTime();
}
}
