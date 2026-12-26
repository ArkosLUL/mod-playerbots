#include "ToCDefinitions.h"

#include "FactionChampionsBallCyclone.h"
#include "FactionChampionsBallEscape.h"
#include "FactionChampionsBallKite.h"
#include "FactionChampionsBallOpener.h"
#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDefenceHazards.h"
#include "FactionChampionsDefenceSnares.h"
#include "FactionChampionsIce.h"
#include "Pet.h"
#include "Playerbots.h"
#include "ToCEncounterGate.h"

using namespace ToCFactionChampionsFight;

namespace
{
class FactionChampionsIceTargetAction : public RaidDirectAttackAction
{
public:
    using RaidDirectAttackAction::RaidDirectAttackAction;

    bool Execute(Event /*event*/) override
    {
        Unit* champion = IceTarget(bot);
        if (!champion || !IsCcProtected(bot, champion))
            return champion && AttackDirect(champion);

        bot->AttackStop();
        bot->SetSelection(ObjectGuid::Empty);
        if (Pet* pet = bot->GetPet())
            pet->AttackStop();

        context->GetValue<Unit*>("current target")->Set(nullptr);
        return true;
    }
};

template <auto Find>
bool OnFreeLegs(Player* bot)
{
    return AiOf(bot)->CanMove() && Find(bot);
}

bool StepOffDue(Player* bot) { return AiOf(bot)->CanMove() && !InAoe(bot) && StepOffSpot(bot); }

void DefineFactionChampionsBall(EncounterBuilder& e)
{
    RaidRowBuilder rows(e);
    rows.Node("faction champions opener", When(&OpenerOrder), "faction champions opener", Do(&CastFound<&OpenerOrder>),
              ACTION_RAID + 4.4f);

    rows.Node("faction champions escape", When(&EscapeOrder), "faction champions escape", Do(&CastEscape),
              ACTION_RAID + 2.6f);
    rows.Node("faction champions chased", When(&OnFreeLegs<&NitroSpot>), "faction champions chased",
              Walks(&RunFromChasers), ACTION_RAID + 2.5f);

    rows.Node("faction champions speed boost", When(&OnFreeLegs<&SpeedBoostOrder>), "faction champions speed boost",
              Do(&CastFound<&SpeedBoostOrder>), ACTION_RAID + 2.48f);

    rows.Node("faction champions chains of ice", When(&IceChains), "faction champions chains of ice",
              Do(&CastFound<&IceChains>), ACTION_RAID + 2.47f);
    rows.Node("faction champions kite", When(&OnFreeLegs<&KiteSpot>), "faction champions kite", Walks(&WalkKite),
              ACTION_RAID + 2.45f);
    rows.Node("faction champions ice reach", When(&OnFreeLegs<&IceReach>), "faction champions ice reach",
              Walks(&WalkToIceReach), ACTION_RAID + 2.44f);
    rows.Node("faction champions step off", When(&StepOffDue), "faction champions step off", Walks(&WalkStepOff),
              ACTION_RAID + 2.4f);
    rows.Node("faction champions ice target", When(&IceTargetDue), "faction champions ice target",
              [](PlayerbotAI* botAI, std::string const& name)
              { return new FactionChampionsIceTargetAction(botAI, name); }, ACTION_RAID + 2);
    rows.Node("faction champions cyclone stand", When(&CycloneStandDue), "faction champions cyclone stand",
              Walks(&WalkToCycloneStand), ACTION_RAID + 1.9f);

    rows.Node("faction champions demonic circle", When(&CircleDue), "faction champions demonic circle",
              Do(&SummonCircle), ACTION_RAID + 1);

    e.Tick(&TickFactionChampionsBall);
    e.OnFightEnd(&ResetFactionChampionsBall);
}
}

EncounterDefinition const& ToCFactionChampionsBallDefinition()
{
    static EncounterDefinition const definition(static_cast<uint32>(ToCEncounter::FactionChampions), ToCGate,
                                                "faction-champions", &DefineFactionChampionsBall);
    return definition;
}
