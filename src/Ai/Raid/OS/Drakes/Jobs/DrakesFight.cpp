/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "DrakesFight.h"

#include "Creature.h"
#include "EncounterHelpers.h"
#include "GameObject.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidHumanTankCall.h"
#include "RaidTankDefensive.h"
#include "SharedDefines.h"

#include <vector>

namespace OsDrakes
{
namespace
{
constexpr float FIGHT_RADIUS = 80.0f;
constexpr float FISSURE_CLEAR_RADIUS = 8.0f;
constexpr float FISSURE_SWEEP_RADIUS = 25.0f;
constexpr float PORTAL_SEARCH_RANGE = 60.0f;
constexpr float TANK_COOLDOWN_PCT = 40.0f;
constexpr float WHELP_REACH = 40.0f;
constexpr float BREATH_STAND_OFF = 2.0f;
constexpr uint32 SPELL_GIFT_OF_TWILIGHT_SHADOW = 57835;

Creature* DrakeOf(Player* bot, SoloDrake const& drake) { return OsBossNear(bot, drake.dataId, FIGHT_RADIUS); }

Unit* NearestSelectable(Player* bot, uint32 entry, float range)
{
    return NearestTo(bot, OsCreaturesNear(bot, {entry}, range), [](Creature* unit) { return Selectable(unit); });
}

bool DiscipleAlive(Player* bot, SoloDrake const& drake)
{
    return drake.disciple && NearestSelectable(bot, drake.disciple, FIGHT_RADIUS);
}

bool RealmWorthEntering(Player* bot, SoloDrake const& drake)
{
    if (drake.entry == NpcId::Vesperon)
        return bot->HasAura(SpellId::TwilightTormentVesperon);

    Creature* shadron = drake.entry == NpcId::Shadron ? DrakeOf(bot, drake) : nullptr;
    return shadron && shadron->HasAura(SPELL_GIFT_OF_TWILIGHT_SHADOW);
}

bool TankWindowOpen(Player* tank, SoloDrake const& drake)
{
    Creature* unit = DrakeOf(tank, drake);
    return !HasTwilightShift(tank) && tank->GetHealthPct() < TANK_COOLDOWN_PCT && unit && unit->GetVictim() == tank;
}

bool IsFightUnit(Unit* unit)
{
    uint32 const entry = unit ? unit->GetEntry() : 0;
    return entry == NpcId::Tenebron || entry == NpcId::Shadron || entry == NpcId::Vesperon ||
           entry == NpcId::TwilightWhelp || entry == NpcId::DiscipleOfShadron || entry == NpcId::DiscipleOfVesperon;
}
}

bool DrakeLive(Player* bot, SoloDrake const& drake) { return OsFightInProgress(bot, drake.dataId); }

bool OnFissure(Player* bot, SoloDrake const& drake)
{
    return DrakeLive(bot, drake) && !HasTwilightShift(bot) &&
           !OsCreaturesNear(bot, {NpcId::TwilightFissure}, FISSURE_CLEAR_RADIUS).empty();
}

std::optional<Stand> FissureEscape(Player* bot, SoloDrake const& /*drake*/)
{
    std::vector<Position> fissures;
    for (Creature* fissure : OsCreaturesNear(bot, {NpcId::TwilightFissure}, FISSURE_SWEEP_RADIUS))
        fissures.push_back(fissure->GetPosition());

    Position const escape = EncounterHelpers::FindNearestPositionClearOfHazards(bot, fissures, FISSURE_CLEAR_RADIUS,
                                                                                FISSURE_SWEEP_RADIUS);
    if (escape.GetPositionX() == 0.0f && escape.GetPositionY() == 0.0f)
        return std::nullopt;

    return Stand{{escape.GetPositionX(), escape.GetPositionY()}, 0.0f, true, escape.GetPositionZ()};
}

bool TankOffDrake(Player* bot, SoloDrake const& drake)
{
    Creature* unit = PlayerbotAI::IsMainTank(bot) && !HasTwilightShift(bot) ? DrakeOf(bot, drake) : nullptr;
    return unit && (unit->GetVictim() != bot || bot->GetVictim() != unit);
}

bool TankDrake(OsTankAction& act, Player* bot, SoloDrake const& drake)
{
    Creature* unit = DrakeOf(bot, drake);
    if (!unit)
        return false;

    if (unit->GetVictim() != bot && unit->GetDiminishing(DIMINISHING_TAUNT) < DIMINISHING_LEVEL_3 &&
        OsTaunt(bot, unit))
        return true;

    return bot->GetVictim() != unit && act.Attack(unit);
}

uint32 DrakeTankButton(Player* bot, char const* note, SoloDrake const& drake)
{
    return PlayerbotAI::IsTank(bot) && TankWindowOpen(bot, drake) ? NextTankDefensive(AiOf(bot), bot, note) : 0;
}

void CallHumanDrakeTanks(Player* sender, SoloDrake const& drake)
{
    for (Player* tank : {EncounterHelpers::GetGroupMainTank(sender), EncounterHelpers::GetGroupAssistTank(sender, 0)})
    {
        if (!tank || !tank->IsAlive() || IsOsDutyBot(tank) || !TankWindowOpen(tank, drake))
            continue;

        if (uint32 const spellId = ReadyTankDefensiveSpell(tank, false, 0, 0))
            CallHumanTankDefensive(sender, tank, spellId, 0, "you are low", drake.defensiveKey);
    }
}

bool VetoDrakeTank(Player* bot, Action* action, SoloDrake const& drake)
{
    Unit* target = action->GetTarget();
    if (!target)
        return false;

    bool const onDrake = target->GetEntry() == drake.entry;
    if (PlayerbotAI::IsMainTank(bot))
        return !onDrake;

    return onDrake && PlayerbotAI::IsAssistTank(bot) &&
           (ClassifyAction(action) & RaidEncounterRules::Family::Taunt);
}

GameObject* DrakeEntryPortal(Player* bot, SoloDrake const& drake)
{
    if (HasTwilightShift(bot) || !InDrakeSquad(bot, drake))
        return nullptr;

    bool const worth = RealmWorthEntering(bot, drake);
    GameObject* portal = worth ? bot->FindNearestGameObject(GoId::TwilightPortal, PORTAL_SEARCH_RANGE) : nullptr;
    OsNote(bot, drake.realmKey, !worth ? "notworth" : portal ? "enter" : "noportal");
    return portal;
}

GameObject* DrakeExitPortal(Player* bot, SoloDrake const& drake)
{
    bool const leaves = HasTwilightShift(bot) && !DiscipleAlive(bot, drake);
    return leaves ? bot->FindNearestGameObject(GoId::NormalPortal, PORTAL_SEARCH_RANGE) : nullptr;
}

bool DrakePortalInReach(Player* bot, GameObject* portal) { return portal->IsAtInteractDistance(bot); }

Unit* DrakeTarget(Player* bot, SoloDrake const& drake)
{
    if (!IsRaidDpsBot(bot) || !DrakeLive(bot, drake))
        return nullptr;

    char const* why = "skull ";
    Unit* pick = GetRaidHumanSkull(AiOf(bot), &IsFightUnit);
    if (!pick && HasTwilightShift(bot))
    {
        why = "disciple ";
        pick = drake.disciple ? NearestSelectable(bot, drake.disciple, FIGHT_RADIUS) : nullptr;
    }
    else if (!pick)
    {
        why = "whelp ";
        pick = drake.entry == NpcId::Tenebron ? NearestSelectable(bot, NpcId::TwilightWhelp, WHELP_REACH) : nullptr;
        if (!pick)
        {
            why = "drake ";
            pick = DrakeOf(bot, drake);
        }
    }

    if (pick)
        OsNoteUnit(bot, drake.targetKey, why, pick);

    return pick;
}

bool HasDrakeTarget(Player* bot, SoloDrake const& drake) { return DrakeTarget(bot, drake); }

bool InDrakesFront(Player* bot, SoloDrake const& drake)
{
    if (!PlayerbotAI::IsMelee(bot) || PlayerbotAI::IsTank(bot) || HasTwilightShift(bot))
        return false;

    Creature* unit = DrakeOf(bot, drake);
    return unit && bot->GetVictim() == unit && unit->GetVictim() != bot &&
           Distance(At(unit), At(bot)) <= DRAKE_BREATH_RANGE + BREATH_STAND_OFF &&
           InArc(StanceOf(unit), At(bot), DRAKE_BREATH_DEGREES + DRAKE_BREATH_MARGIN_DEGREES);
}

RaidBurstWindow ShadronBurstWindow(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    Creature* shadron = OsBoss(bot, OS_DATA_SHADRON);
    bool const immune = shadron && shadron->HasAura(SPELL_GIFT_OF_TWILIGHT_SHADOW);
    OsNote(bot, "shadron.burst", immune ? "held" : "open");
    return immune ? RaidBurstWindow{false, false} : RaidBurstWindow();
}
}
