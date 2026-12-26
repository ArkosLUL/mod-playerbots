#include "ToCDefinitions.h"

#include "FactionChampionsBallKite.h"
#include "FactionChampionsChain.h"
#include "FactionChampionsCounterspell.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsDefenceTotems.h"
#include "FactionChampionsDefenceWalls.h"
#include "FactionChampionsDots.h"
#include "FactionChampionsIce.h"
#include "FactionChampionsMultipliers.h"
#include "FactionChampionsState.h"
#include "FactionChampionsTargets.h"
#include "Map.h"
#include "RaidAntiFear.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "ToCEncounterGate.h"

using namespace ToCFactionChampionsFight;

namespace Family = RaidEncounterRules::Family;
namespace Role = RaidEncounterRules::Role;

namespace
{
constexpr uint32 PLAYER_DIVINE_SHIELD = 642;
constexpr uint32 FORBEARANCE = 25771;
constexpr float ICED_SWARM = 17.9f;
constexpr RaidEncounterRules::FamilyMask OWN_LEGS =
    Family::SetBehind | Family::RearFlank | Family::CombatFormationMove | Family::Follow | Family::Flee |
    Family::RunAway | Family::MoveRandom | Family::Charge | Family::Blink | Family::Disengage;

class FactionChampionsAntiFearTrigger : public RaidAntiFearTrigger
{
public:
    using RaidAntiFearTrigger::RaidAntiFearTrigger;

protected:
    bool FearWindowActive() override { return FearCasterUp(bot); }
};

class FactionChampionsAntiFearAction : public RaidAntiFearAction
{
public:
    using RaidAntiFearAction::RaidAntiFearAction;

protected:
    bool FearWindowActive() override { return FearCasterUp(bot); }
};

class FactionChampionsTotemGuard : public RaidAntiFearTotemGuardMultiplier
{
public:
    using RaidAntiFearTotemGuardMultiplier::RaidAntiFearTotemGuardMultiplier;

protected:
    bool FearWindowActive() override { return FearCasterUp(bot); }
};

class FactionChampionsIcedSwarmTrigger : public RaidRowTrigger
{
public:
    static constexpr char const* Name = "faction champions iced swarm";

    FactionChampionsIcedSwarmTrigger(PlayerbotAI* botAI) : RaidRowTrigger(botAI, Name, &SwarmDue) {}
};

bool TargetOwned(Player* bot) { return FocusPick(bot) || IceTarget(bot); }

bool OnIce(Player* bot) { return IceTarget(bot); }

bool KillSquadWaits(Player* bot)
{
    return PlayerbotAI::IsMelee(bot) && !IceTarget(bot) && (ChainTarget(bot) || GripPending(bot));
}

bool TotemHeld(Player* bot) { return TotemTarget(bot); }

bool WrathHeld(Player* bot)
{
    return bot->getClass() == CLASS_PALADIN && (PlayerbotAI::IsTank(bot) || PlayerbotAI::IsHeal(bot)) && IsLive(bot);
}

bool BubbleReady(Player* bot)
{
    if (bot->getClass() != CLASS_PALADIN || !IsLive(bot) || !bot->HasSpell(PLAYER_DIVINE_SHIELD) ||
        bot->GetSpellHistory()->HasCooldown(PLAYER_DIVINE_SHIELD) || bot->HasAura(FORBEARANCE))
        return false;

    SpellInfo const* info = sSpellMgr->GetSpellInfo(PLAYER_DIVINE_SHIELD);
    return info && !(info->ExcludeCasterAuraSpell && bot->HasAura(info->ExcludeCasterAuraSpell));
}

bool HeroicAndLive(Player* bot)
{
    Map* map = bot->FindMap();
    return map && map->IsHeroic() && IsLive(bot);
}

void DefineFactionChampions(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node(
        "faction champions anti fear",
        [](PlayerbotAI* botAI, std::string const& name) { return new FactionChampionsAntiFearTrigger(botAI, name); },
        "faction champions anti fear",
        [](PlayerbotAI* botAI, std::string const& name) { return new FactionChampionsAntiFearAction(botAI, name); },
        ACTION_RAID + 3);
    rows.Node("faction champions should focus", WhenOffPick(&FocusPick), "faction champions focus priority",
              AttackPick(&FocusPick), ACTION_RAID + 2);
    rows.Node("faction champions kill target healing", When(&CounterspellOrder),
              "faction champions counterspell kill target", Do(&CastFound<&CounterspellOrder>), ACTION_INTERRUPT + 3);
    rows.Node("faction champions pet autocast", When(&PetAutocastSwitch), "faction champions pet autocast",
              Do(&TogglePetAutocast), ACTION_RAID + 6);
    e.Node<FactionChampionsIcedSwarmTrigger>("insect swarm on attacker", ICED_SWARM);

    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions late interrupt multiplier",
                                           &InterruptKind, &KicksEarly);
    e.LiveMultiplier<FactionChampionsVeto>(Family::AnyAction, "faction champions suppress aoe multiplier", &AreaKind,
                                           &HitsAnArea);
    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions threat redirect veto multiplier",
                                           &RedirectKind, &RedirectsToMainTank);
    e.LiveMultiplier<FactionChampionsTotemGuard>(Family::Spell,
                                                 "faction champions anti fear totem guard multiplier");
    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions cc guard multiplier", &ClassCcKind,
                                           &CrossesCcPlan);

    e.OwnTargeting("faction champions target guard multiplier", Role::Any, &Rule<&TargetOwned>,
                   Family::DpsAssist | Family::TankAssist);
    e.OwnTargeting("faction champions healer target guard multiplier", Role::Heal, &Rule<&IsLive>, Family::DpsAssist);
    e.Block("faction champions totem guard multiplier", Role::Any, &Rule<&TotemHeld>, 0,
            {"faction champions focus priority", "faction champions physical switch"});
    e.Block("faction champions grip hold", Role::Any, &Rule<&GripHeld>, OWN_LEGS, {"reach melee", "reach spell"});
    e.Block("faction champions wall grip hold", Role::Any, &Rule<&WallGripHeld>, OWN_LEGS,
            {"reach melee", "reach spell"});
    e.Block("faction champions ice hold", Role::Any, &Rule<&OnIce>,
            Family::CombatFormationMove | Family::Follow | Family::Flee | Family::RunAway | Family::MoveRandom);
    e.Block("faction champions ice rune reserve", Role::Any, &Rule<&OnIce>, 0,
            {"icy touch", "icy touch on attacker", "obliterate", "howling blast", "death strike", "scourge strike",
             "death and decay", "unbreakable armor", "army of the dead", "chains of ice"});
    e.Block("faction champions stay put", Role::Any, &Rule<&StaysPut>, OWN_LEGS);
    e.Block("faction champions kite hold", Role::Any, &Rule<&KiteHeld>, Family::Charge,
            {"reach spell", "reach melee", "reach party member to heal"});
    e.Block("faction champions kill squad wait", Role::Any, &Rule<&KillSquadWaits>, Family::Charge, {"reach melee"});
    e.Block("faction champions battle res guard", Role::Any, &Rule<&IsLive>, 0, {"rebirth"});
    e.Block("faction champions lay on hands guard", Role::Any, &Rule<&IsLive>, 0, {"lay on hands on party"});
    e.Block("faction champions hand of protection guard", Role::Any, &Rule<&IsLive>, 0,
            {"hand of protection on party"});
    e.Block("faction champions self lay on hands hold", Role::Any, &Rule<&BubbleReady>, 0, {"lay on hands"});
    e.Block("faction champions avenging wrath hold", Role::Any, &Rule<&WrathHeld>, 0, {"avenging wrath"});
    e.Block("faction champions divine sacrifice hold", Role::Any, &Rule<&IsLive>, 0, {"divine sacrifice"});
    e.Block("faction champions freedom guard", Role::Any, &Rule<&IsLive>, 0, {"hand of freedom on party"});
    e.Block("faction champions speed boost guard", Role::Any, &Rule<&IsLive>, 0, {"sprint", "dash"});
    e.Block("faction champions concussive guard", Role::Any, &Rule<&IsLive>, 0, {"concussive shot on snare target"});
    e.Block("faction champions personal reserve", Role::Any, &Rule<&IsLive>, 0, {"shamanistic rage"});
    e.Block("faction champions heroic taunt guard", Role::Any, &Rule<&HeroicAndLive>, Family::Taunt);
    e.Block("faction champions chain grip reserve", Role::Any, &Rule<&HasChainLink>, 0, {"death grip"});

    e.Tick(&TickFactionChampions);
}
}

EncounterDefinition const& ToCFactionChampionsDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::FactionChampions), ToCGate,
                                                "faction-champions", &DefineFactionChampions);
    return definition;
}
