/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RazuviousFight.h"
#include "Creature.h"
#include "Map.h"
#include "Player.h"
#include "SpellAuras.h"
#include <algorithm>
#include <cmath>
#include <tuple>

namespace NaxxRazuvious
{
namespace
{
constexpr uint32 NPC_RAZUVIOUS = 16061;
constexpr uint32 NPC_RAZUVIOUS_40 = 351036;
constexpr uint32 NPC_UNDERSTUDY = 16803;
constexpr uint32 NPC_UNDERSTUDY_40 = 351084;
constexpr uint32 NPC_OBEDIENCE_CRYSTAL = 29912;
std::vector<uint32> const EVERYONE = {NPC_RAZUVIOUS, NPC_RAZUVIOUS_40, NPC_UNDERSTUDY, NPC_UNDERSTUDY_40,
                                      NPC_OBEDIENCE_CRYSTAL};

constexpr uint32 SPELL_MIND_CONTROL = 605;
constexpr uint32 SPELL_FORCE_OBEDIENCE = 55479;
constexpr uint32 SPELL_UNDERSTUDY_TAUNT = 29060;

constexpr Point ROOM = {2770.0f, -3099.4f};
constexpr float LIST_YARDS = 90.0f;
constexpr Point ENTRANCE = {2725.0f, -3099.3f};
constexpr float ENTRANCE_YARDS = 35.0f;
constexpr float ENTRANCE_HEIGHT = 10.0f;

RaidCreatureList creatures({ROOM.x, ROOM.y, FLOOR_Z, 0.0f}, LIST_YARDS, EVERYONE);
RaidTickViews<FightView> tickViews;

bool IsStudy(Unit const* unit) { return unit->GetEntry() == NPC_UNDERSTUDY || unit->GetEntry() == NPC_UNDERSTUDY_40; }

uint32 LeftMs(Unit const* unit, uint32 spellId, ObjectGuid caster)
{
    Aura const* aura = unit->GetAura(spellId, caster);
    return aura ? static_cast<uint32>(std::max(aura->GetDuration(), 0)) : 0;
}

Control ReadControl(Creature* study)
{
    Unit* charmer = study->GetCharmer();
    Player* holder = charmer ? charmer->ToPlayer() : nullptr;
    if (!holder)
        return {};

    ObjectGuid const guid = holder->GetGUID();
    return {holder, study, std::max(LeftMs(study, SPELL_MIND_CONTROL, guid), LeftMs(study, SPELL_FORCE_OBEDIENCE, guid))};
}

FightView Look(Player* bot)
{
    FightView view;
    for (Creature* creature : creatures.All(bot, EVERYONE))
    {
        if (creature->GetEntry() == NPC_OBEDIENCE_CRYSTAL)
            view.crystals.push_back(creature);
        else if (IsStudy(creature))
            view.studies.push_back(creature);
        else if (creature->IsInCombat())
            view.boss = creature;
    }
    std::sort(view.crystals.begin(), view.crystals.end(),
              [](Creature* lhs, Creature* rhs) { return lhs->GetPositionY() < rhs->GetPositionY(); });
    std::sort(view.studies.begin(), view.studies.end(),
              [](Creature* lhs, Creature* rhs) { return lhs->GetGUID() < rhs->GetGUID(); });

    view.tanks = TanksOf(bot, nullptr);
    for (Creature* study : view.studies)
    {
        Control const control = ReadControl(study);
        if (!control.holder)
            continue;

        view.controls.push_back(control);
        if (view.boss)
        {
            view.tauntLeftMs =
                std::max(view.tauntLeftMs, LeftMs(view.boss, SPELL_UNDERSTUDY_TAUNT, study->GetGUID()));
            view.guard = view.boss->GetVictim() == study ? study : view.guard;
        }
    }
    return view;
}
}

FightView& ViewOf(Player* bot) { return tickViews.Of(bot, &Look); }

void ForgetView(Player* bot) { tickViews.Forget(bot); }

bool Fighting(Player* bot) { return ViewOf(bot).boss != nullptr; }

bool ControlsStudies(Player* bot) { return bot->GetMap()->GetDifficulty() != RAID_DIFFICULTY_10MAN_HEROIC; }

bool IsFightUnit(Unit* unit)
{
    return unit->GetEntry() == NPC_RAZUVIOUS || unit->GetEntry() == NPC_RAZUVIOUS_40 || IsStudy(unit);
}

bool IsAtEntrance(Player* player)
{
    return Distance(ENTRANCE, At(player)) <= ENTRANCE_YARDS &&
           std::abs(player->GetPositionZ() - FLOOR_Z) <= ENTRANCE_HEIGHT;
}

bool IsFree(Creature* study) { return !study->IsCharmed(); }

Control const* ControlOf(Player* player)
{
    std::vector<Control> const& controls = ViewOf(player).controls;
    auto const own =
        std::find_if(controls.begin(), controls.end(), [player](Control const& each) { return each.holder == player; });
    return own == controls.end() ? nullptr : &*own;
}

Creature* StudyOf(Player* bot, ObjectGuid guid)
{
    std::vector<Creature*> const& studies = ViewOf(bot).studies;
    auto const known =
        std::find_if(studies.begin(), studies.end(), [guid](Creature* study) { return study->GetGUID() == guid; });
    return known == studies.end() ? nullptr : *known;
}

bool HoldsDamage(Player* bot) { return Fighting(bot) && !RazuviousStateOf(bot).opened; }

Stand OnFloor(Point at, float tolerance, bool forced) { return Stand{at, tolerance, forced, FLOOR_Z}; }
}
