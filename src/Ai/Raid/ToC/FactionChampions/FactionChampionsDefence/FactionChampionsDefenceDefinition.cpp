#include "ToCDefinitions.h"

#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDefenceActions.h"
#include "FactionChampionsDefenceBattleRes.h"
#include "FactionChampionsDefenceDispels.h"
#include "FactionChampionsDefenceFocus.h"
#include "FactionChampionsDefenceGrip.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsDefenceInterrupts.h"
#include "FactionChampionsDefenceMultipliers.h"
#include "FactionChampionsDefencePeel.h"
#include "FactionChampionsDefenceProtect.h"
#include "FactionChampionsDefenceSnares.h"
#include "FactionChampionsDefenceTargets.h"
#include "FactionChampionsDefenceTotems.h"
#include "FactionChampionsDefenceWalls.h"
#include "ToCEncounterGate.h"

using namespace ToCFactionChampionsFight;

namespace Family = RaidEncounterRules::Family;

namespace
{
bool SwitchToPhysicalPick(RaidTankAction& attack, Player* bot)
{
    return PhysicalSwitchDue(bot) && attack.Attack(PhysicalPick(bot));
}

void DefineFactionChampionsDefence(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("faction champions personal defensive", When(&PersonalPick), "faction champions personal defensive",
              Do(&UsePersonal), ACTION_EMERGENCY + 8.4f);
    rows.Node("faction champions avoid aoe", When(&InAoe), "faction champions avoid aoe",
              [](PlayerbotAI* botAI, std::string const& name)
              { return new FactionChampionsAvoidAoeAction(botAI, name); }, ACTION_EMERGENCY + 6);
    rows.Node("faction champions channel interrupt", When(&ChannelInterruptOrder),
              "faction champions channel interrupt", Do(&CastFound<&ChannelInterruptOrder>), ACTION_INTERRUPT + 4);
    rows.Node("faction champions protect", When(&ProtectOrder), "faction champions protect", Do(&CastProtect),
              ACTION_EMERGENCY + 4);
    rows.Node("faction champions freedom", When(&FreedomOrder), "faction champions freedom",
              Do(&CastFound<&FreedomOrder>), ACTION_EMERGENCY + 3);
    rows.Node("faction champions chain grip", When(&ChainGripOrder), "faction champions chain grip",
              Walks(&WalkToChainGrip), ACTION_RAID + 4.6f);
    rows.Node("faction champions death grip", When(&DeathGripOrder), "faction champions death grip",
              Walks(&WalkToDeathGrip), ACTION_RAID + 4.5f);
    rows.Node("faction champions battle res", When(&BattleResOrder), "faction champions battle res",
              [](PlayerbotAI* botAI, std::string const& name)
              { return new FactionChampionsBattleResAction(botAI, name); }, ACTION_RAID + 4.2f);
    rows.Node("faction champions mass dispel", When(&MassDispelOrder), "faction champions mass dispel",
              Do(&CastMassDispel), ACTION_RAID + 5);
    rows.Node("faction champions dispel cc", When(&CcDispelOrder), "faction champions dispel cc",
              Do(&CastFound<&CcDispelOrder>), ACTION_RAID + 3.5f);
    rows.Node("faction champions crowd control", When(&CcOrder), "faction champions crowd control",
              Walks(&WalkToCrowdControl), ACTION_RAID + 3.4f);
    rows.Node("faction champions peel", When(&PeelOrder), "faction champions peel", Do(&CastPeel),
              ACTION_RAID + 3.3f);
    rows.Node("faction champions snare", When(&SnareOrder), "faction champions snare", Do(&CastFound<&SnareOrder>),
              ACTION_RAID + 3.2f);
    rows.Node("faction champions kill totem", WhenOffPick(&TotemTarget), "faction champions kill totem",
              AttackPick(&TotemTarget), ACTION_RAID + 2.7f);
    rows.Node("faction champions physical switch", When(&PhysicalSwitchDue), "faction champions physical switch",
              Tank(&SwitchToPhysicalPick), ACTION_RAID + 2.5f);
    rows.Node("faction champions wall grip", When(&WallGripDue), "faction champions wall grip",
              Walks(&WalkToWallGrip), ACTION_RAID + 2.3f);
    rows.Node("faction champions purge kill target", When(&PurgeOrder), "faction champions purge kill target",
              Do(&CastFound<&PurgeOrder>), ACTION_RAID);

    e.LiveMultiplier<FactionChampionsVeto>(Family::AnyAction, "faction champions grip guard multiplier",
                                           &HoldingSpellKind, &BreaksTheGrip);
    e.LiveMultiplier<FactionChampionsVeto>(Family::AnyMovement, "faction champions aoe guard multiplier",
                                           &MeleeStepKind, &StepsIntoAoe);
    e.LiveMultiplier<FactionChampionsVeto>(Family::AnyMovement,
                                           "faction champions physical switch guard multiplier", &FocusSwitchKind,
                                           &LeavesPhysicalPick);
    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions dispel guard multiplier",
                                           &MagicDispelKind, &DispelBackfires);
    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions purge guard multiplier",
                                           &ClassPurgeKind, &PurgesChampion);
    e.LiveMultiplier<FactionChampionsVeto>(Family::Spell, "faction champions ice guard multiplier",
                                           &ClassHammerKind, &HammersIced);

    e.Tick(&TickFactionChampionsDefence);
    e.OnFightEnd(&ResetFactionChampionsDefence);
}
}

EncounterDefinition const& ToCFactionChampionsDefenceDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::FactionChampions), ToCGate,
                                                "faction-champions", &DefineFactionChampionsDefence);
    return definition;
}
