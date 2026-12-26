/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MaexxnaSpray.h"

#include "Creature.h"
#include "MaexxnaState.h"
#include "NaxxSupport.h"
#include "Player.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"

namespace NaxxMaexxna
{
namespace
{
constexpr uint32 COVER_LEAD_MS = 2000;
constexpr uint32 SPRAY_LASTS_MS = 6000;
constexpr uint32 HEAL_LEAD_MS = 5000;
constexpr float TANK_FULL_PCT = 95.0f;
constexpr float KEEP_BUTTONS_PCT = 35.0f;

struct LastingHeal
{
    uint8 healerClass;
    char const* name;
    bool oneForAll;
};

constexpr LastingHeal LASTING_HEALS[] = {{CLASS_PRIEST, "power word: shield", true},
                                         {CLASS_PRIEST, "renew", false},
                                         {CLASS_DRUID, "rejuvenation", false},
                                         {CLASS_DRUID, "lifebloom", false},
                                         {CLASS_DRUID, "regrowth", false},
                                         {CLASS_SHAMAN, "riptide", false},
                                         {CLASS_PALADIN, "sacred shield", true}};

uint32 MissingHeal(Player* bot, Player* tank)
{
    PlayerbotAI* botAI = AiOf(bot);
    AiObjectContext* context = botAI->GetAiObjectContext();
    for (LastingHeal const& heal : LASTING_HEALS)
    {
        uint32 const spellId = heal.healerClass == bot->getClass() ? AI_VALUE2(uint32, "spell id", heal.name) : 0;
        if (spellId && !tank->HasAura(spellId, heal.oneForAll ? ObjectGuid::Empty : bot->GetGUID()) &&
            botAI->CanCastSpell(spellId, tank))
            return spellId;
    }
    return 0;
}

bool CoversHimself(Player* tank, uint32 coverMs)
{
    return RunningTankDefensive(tank, true, coverMs) || ReadyTankDefensiveSpell(tank, true, 0, coverMs);
}
}

bool SprayWithin(Player* bot, uint32 ms)
{
    std::optional<uint32> const sprayIn = SprayInMs(bot);
    return sprayIn && *sprayIn <= ms;
}

uint32 TankButton(Player* bot, char const* note)
{
    if (!SprayWithin(bot, COVER_LEAD_MS) || HoldingTank(bot) != bot)
        return 0;

    uint32 const coverMs = *SprayInMs(bot) + SPRAY_LASTS_MS;
    return RunningTankDefensive(bot, true, coverMs) ? 0 : NextPhysicalDefensive(AiOf(bot), bot, note, coverMs);
}

bool SavesTankButtons(Player* bot) { return HoldingTank(bot) == bot && bot->GetHealthPct() > KEEP_BUTTONS_PCT; }

void CallHumanTank(Player* bot)
{
    Player* tank = SprayWithin(bot, COVER_LEAD_MS) ? HoldingTank(bot) : nullptr;
    if (tank && !IsDutyBot(tank))
        CallHumanTankDefensive(bot, tank, ReadyTankDefensiveSpell(tank, true, 0, SPRAY_LASTS_MS), *SprayInMs(bot),
                               "Web Spray", "maexxna.humancall");
}

uint32 TankSaveDue(Player* bot)
{
    std::optional<uint32> const sprayIn = SprayInMs(bot);
    Player* tank = sprayIn && *sprayIn <= COVER_LEAD_MS ? HoldingTank(bot) : nullptr;
    bool const wanted = tank && (MaexxnaStateOf(bot).phase.Get() == MaexxnaPhase::Frenzy ||
                                 !CoversHimself(tank, *sprayIn + SPRAY_LASTS_MS));
    return wanted ? TankSaveBy(bot, tank) : 0;
}

bool SaveTank(Player* bot)
{
    uint32 const save = TankSaveDue(bot);
    return save && AiOf(bot)->CastSpell(save, HoldingTank(bot));
}

bool TankHealDue(Player* bot)
{
    Player* tank = PlayerbotAI::IsHeal(bot) && SprayWithin(bot, HEAL_LEAD_MS) ? HoldingTank(bot) : nullptr;
    return tank && (tank->GetHealthPct() < TANK_FULL_PCT || MissingHeal(bot, tank));
}

bool HealTank(Player* bot)
{
    Player* tank = HoldingTank(bot);
    if (!tank)
        return false;

    uint32 const heal = MissingHeal(bot, tank);
    return heal ? AiOf(bot)->CastSpell(heal, tank) : CastRaidThroughputHeal(AiOf(bot), tank);
}
}
