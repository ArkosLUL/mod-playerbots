#include "ToCPrePullHelpers.h"

#include <array>

#include "Anubarak.h"
#include "Creature.h"
#include "EncounterHelpers.h"
#include "FactionChampions.h"
#include "InstanceScript.h"
#include "Jaraxxus.h"
#include "Map.h"
#include "NorthrendBeasts.h"
#include "Player.h"
#include "PlayerbotTextMgr.h"
#include "Playerbots.h"
#include "RaidInstanceState.h"
#include "Timer.h"
#include "ToCEncounterGate.h"
#include "ToCStagingHelpers.h"
#include "TwinValkyr.h"

namespace TrialOfTheCrusaderHelpers
{
namespace
{
using RaidPrePullSchedule::Step;
using RaidPrePullSchedule::StepBit;

struct ScriptStart
{
    uint32 creature;
    uint32 releaseMs;
};

constexpr ScriptStart GORMOK_START{TOC_DATA_GORMOK, 11350};
constexpr ScriptStart WORMS_START{TOC_DATA_DREADSCALE, 14800};
constexpr ScriptStart ICEHOWL_START{TOC_DATA_ICEHOWL, 11300};
constexpr ScriptStart JARAXXUS_START{TOC_DATA_JARAXXUS, 29800};

constexpr uint8 GORMOK_OFF = StepBit(Step::Potion) | StepBit(Step::LongCast);
constexpr uint8 LATER_BEASTS_OFF = GORMOK_OFF | StepBit(Step::Army) | StepBit(Step::MirrorImage);
constexpr uint8 JARAXXUS_OFF = StepBit(Step::LongCast);
constexpr uint8 CHAMPIONS_OFF = StepBit(Step::Army) | StepBit(Step::Totems) | StepBit(Step::MirrorImage) |
                                StepBit(Step::Redirect) | StepBit(Step::LongCast);
constexpr uint8 TWINS_OFF = StepBit(Step::Totems);
constexpr uint8 ANUBARAK_OFF = StepBit(Step::Army) | StepBit(Step::Totems) | StepBit(Step::MirrorImage);

constexpr std::array<ScriptStart const*, 4> SCRIPT_STARTS = {&GORMOK_START, &WORMS_START, &ICEHOWL_START,
                                                             &JARAXXUS_START};

struct SeenSpawn
{
    ObjectGuid guid;
    uint32 seenMs = 0;
};

using SeenSpawns = std::array<SeenSpawn, SCRIPT_STARTS.size()>;

RaidInstanceState<SeenSpawns> seenSpawns;

ScriptStart const* ScriptStartOf(ToCStagingBoss boss, uint32 stage)
{
    switch (boss)
    {
        case ToCStagingBoss::Gormok:
            return &GORMOK_START;
        case ToCStagingBoss::Worms:
            return &WORMS_START;
        case ToCStagingBoss::Icehowl:
            return &ICEHOWL_START;
        case ToCStagingBoss::Jaraxxus:
            return stage == TOC_PROGRESS_BEASTS_DEAD ? &JARAXXUS_START : nullptr;
        default:
            return nullptr;
    }
}

ObjectGuid GuidOf(Player* bot, uint32 creature)
{
    InstanceScript* instance = bot->GetInstanceScript();
    return instance ? instance->GetGuidData(creature) : ObjectGuid::Empty;
}

SeenSpawns const& UpdateSeenSpawns(Player* bot)
{
    SeenSpawns& spawns = seenSpawns.For(bot->GetInstanceId());
    for (size_t i = 0; i < SCRIPT_STARTS.size(); ++i)
    {
        ObjectGuid const guid = GuidOf(bot, SCRIPT_STARTS[i]->creature);
        if (!guid.IsEmpty() && guid != spawns[i].guid)
            spawns[i] = {guid, getMSTime()};
    }

    return spawns;
}

void TakeBoss(RaidPrePullJob& job, Player* bot, Player* tank, ObjectGuid boss)
{
    job.boss = boss;
    job.tank = tank ? tank->GetGUID() : ObjectGuid::Empty;
    job.takesBoss = tank == bot;
}

void BeastsJob(RaidPrePullJob& job, Player* bot, ToCStagingBoss boss)
{
    std::vector<Player*> const roster = GetBeastsTankRoster(bot);
    Player* tank = roster.empty() ? nullptr : roster[0];
    if (boss == ToCStagingBoss::Gormok)
    {
        TakeBoss(job, bot, tank, GuidOf(bot, TOC_DATA_GORMOK));
        job.stepsOff = GORMOK_OFF;
        return;
    }

    job.stepsOff = LATER_BEASTS_OFF;
    if (boss == ToCStagingBoss::Icehowl)
        TakeBoss(job, bot, tank, GuidOf(bot, TOC_DATA_ICEHOWL));
    else if (roster.size() > 1 && roster[1] == bot)
        TakeBoss(job, bot, bot, GuidOf(bot, TOC_DATA_ACIDMAW));
    else
        TakeBoss(job, bot, tank, GuidOf(bot, TOC_DATA_DREADSCALE));
}

std::string Text(char const* name, char const* defaultText)
{
    return PlayerbotTextMgr::instance().GetBotTextOrDefault(name, defaultText, {});
}
}

RaidPrePullArrival ToCPrePullArrival(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SeenSpawns const& spawns = UpdateSeenSpawns(bot);
    ToCStagingBoss const boss = GetToCStagedArrival(botAI);
    InstanceScript* instance = bot->GetInstanceScript();
    if (boss == ToCStagingBoss::None || !instance)
        return {};

    RaidPrePullArrival arrival;
    arrival.id = static_cast<uint32>(boss);
    ScriptStart const* start = ScriptStartOf(boss, instance->GetData(TOC_DATA_INSTANCE_PROGRESS));
    if (!start)
        return arrival;

    arrival.scriptStarts = true;
    ObjectGuid const guid = GuidOf(bot, start->creature);
    for (SeenSpawn const& spawn : spawns)
        if (!guid.IsEmpty() && spawn.guid == guid)
            arrival.scriptZeroMs = spawn.seenMs + start->releaseMs;

    return arrival;
}

RaidPrePullJob ToCPrePullJob(PlayerbotAI* botAI, uint32 arrival, ObjectGuid selected)
{
    Player* bot = botAI->GetBot();
    ToCStagingBoss const boss = static_cast<ToCStagingBoss>(arrival);

    RaidPrePullJob job;
    job.ready = GetToCStagingBoss(botAI) == boss;
    switch (boss)
    {
        case ToCStagingBoss::Gormok:
        case ToCStagingBoss::Worms:
        case ToCStagingBoss::Icehowl:
            BeastsJob(job, bot, boss);
            break;
        case ToCStagingBoss::Jaraxxus:
            TakeBoss(job, bot, EncounterHelpers::GetGroupMainTank(bot), GuidOf(bot, TOC_DATA_JARAXXUS));
            job.stepsOff = JARAXXUS_OFF;
            break;
        case ToCStagingBoss::Champions:
            TakeBoss(job, bot, EncounterHelpers::GetGroupMainTank(bot), selected);
            job.takesBoss = job.takesBoss && !FactionChampionsChainReady(bot);
            job.leavesAtZero = true;
            job.stepsOff = CHAMPIONS_OFF;
            break;
        case ToCStagingBoss::Twins:
        {
            Unit* twin = GetTwinDpsTarget(botAI);
            Player* tank = twin ? GetTwinTank(bot, twin) : nullptr;
            job.boss = twin ? twin->GetGUID() : ObjectGuid::Empty;
            job.tank = tank ? tank->GetGUID() : ObjectGuid::Empty;
            job.stepsOff = TWINS_OFF;
            break;
        }
        case ToCStagingBoss::Anubarak:
            job.tank = GetAnubarakPrepullTanks(bot).pickup;
            job.boss = GuidOf(bot, TOC_DATA_ANUBARAK);
            job.takesBoss = job.tank == bot->GetGUID();
            job.stepsOff = ANUBARAK_OFF;
            break;
        default:
            break;
    }

    if ((boss == ToCStagingBoss::Gormok || boss == ToCStagingBoss::Jaraxxus) && PlayerbotAI::IsTank(bot))
        job.stepsOff |= StepBit(Step::Army);

    return job;
}

std::string ToCPrePullMissing(PlayerbotAI* botAI, uint32 arrival, Unit* selected)
{
    switch (static_cast<ToCStagingBoss>(arrival))
    {
        case ToCStagingBoss::Champions:
            if (!selected || !selected->IsAlive() || !selected->IsCreature() ||
                !IsFactionChampion(selected->GetEntry()) || selected->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE))
                return Text("toc_prepull_select_champion", "Select the champion to pull first, then say it again");
            break;
        case ToCStagingBoss::Twins:
            if (!IsTwinAttackable(GetFjola(botAI)) || !IsTwinAttackable(GetEydis(botAI)))
                return Text("toc_prepull_twins_away", "The Twin Val'kyr can't be attacked yet");
            break;
        default:
            break;
    }

    return {};
}

}
