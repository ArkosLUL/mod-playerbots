/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RaidPrePullSchedule.h"

#include <cstdio>
#include <cstdlib>

// Not assert: these have to fail under NDEBUG too.
#define CHECK(cond)                                                                \
    do                                                                             \
    {                                                                              \
        if (!(cond))                                                               \
        {                                                                          \
            std::fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
            std::exit(1);                                                          \
        }                                                                          \
    } while (0)

namespace
{
using namespace RaidPrePullSchedule;

void APullWithoutANumberIsNotOurs()
{
    for (char const* text : {"", "pull", "pull abc", "pull back", "pull rti", "pulls 10", "10", "pull -5", "pull 10s"})
        CHECK(ParseCommand(text).kind == CommandKind::None);
}

void ANumberStartsTheCount()
{
    Command const plain = ParseCommand("pull 10");
    CHECK(plain.kind == CommandKind::Start);
    CHECK(plain.seconds == 10);
    CHECK(!plain.force);

    Command const forced = ParseCommand("  PULL  15   Force ");
    CHECK(forced.kind == CommandKind::Start);
    CHECK(forced.seconds == 15);
    CHECK(forced.force);

    CHECK(ParseCommand("pull 3").kind == CommandKind::Start);
    CHECK(ParseCommand("pull 30").kind == CommandKind::Start);
}

void ZeroCancels() { CHECK(ParseCommand("pull 0").kind == CommandKind::Cancel); }

void ANumberWeCantUseNeverReachesTheBots()
{
    for (char const* text : {"pull 1", "pull 2", "pull 31", "pull 99999999999999999999", "pull 10 now",
                             "pull 10 force now"})
        CHECK(ParseCommand(text).kind == CommandKind::Malformed);
}

void TheTimeToZeroSurvivesTheTimerWrap()
{
    CHECK(UntilZeroMs(1000, 11000) == 10000);
    CHECK(UntilZeroMs(11200, 11000) == -200);
    CHECK(UntilZeroMs(0xFFFFFF00u, 0x00000100u) == 512);
    CHECK(UntilZeroMs(0x00000100u, 0xFFFFFF00u) == -512);
}

void StepsRunInTheirOwnWindow()
{
    CHECK(!WindowOf(Step::Army).Holds(10001));
    CHECK(WindowOf(Step::Army).Holds(10000));
    CHECK(WindowOf(Step::Army).Holds(6000));
    CHECK(!WindowOf(Step::Army).Holds(5999));

    CHECK(WindowOf(Step::Potion).Holds(1500));
    CHECK(!WindowOf(Step::Potion).Holds(1501));
    CHECK(!WindowOf(Step::Potion).Holds(199));
}

void ALongCastLandsJustAfterZero()
{
    Window const cast = WindowOf(Step::LongCast, 2500);
    CHECK(!cast.Holds(1501));
    CHECK(cast.Holds(1500));
    CHECK(cast.Holds(0));
    CHECK(!cast.Holds(-1));
}

void AShortCastStillGetsTimeToStart()
{
    for (std::uint32_t castMs : {500u, 1000u, 1299u})
    {
        Window const cast = WindowOf(Step::LongCast, castMs);
        CHECK(!cast.Holds(301));
        CHECK(cast.Holds(300));
        CHECK(cast.Holds(0));
    }
}

void ACastIsStoppedJustBeforeItLaunches()
{
    CHECK(!StopDue(10700, 11000));
    CHECK(StopDue(10800, 11000));
    CHECK(StopDue(11050, 11000));
    CHECK(!StopDue(0xFFFFFF00u, 0x00000100u));
    CHECK(StopDue(0xFFFFFFF0u, 0x00000010u));
}

void ALongCastWaitsForABossThatEngagesLate()
{
    constexpr std::uint32_t zero = 20000;
    constexpr std::uint32_t latestUsualEngageMs = 700;
    for (std::uint32_t castMs : {1500u, 2500u, 4000u})
    {
        std::uint32_t const start = zero - static_cast<std::uint32_t>(WindowOf(Step::LongCast, castMs).openMs);
        CHECK(!StopDue(zero + latestUsualEngageMs, start + castMs));
    }
}

void WithoutALongCastTheStepNeverOpens()
{
    for (std::int32_t until = -1000; until <= 10000; until += 1)
        CHECK(!WindowOf(Step::LongCast).Holds(until));
}

void ImagesAndPotionGoBeforeTheCast()
{
    for (std::uint32_t castMs : {600u, 1500u, 2500u, 4000u, 6000u})
    {
        std::int32_t const castStart = WindowOf(Step::LongCast, castMs).openMs;
        CHECK(WindowOf(Step::Potion, castMs).openMs > castStart);
        CHECK(WindowOf(Step::MirrorImage, castMs).openMs > WindowOf(Step::MirrorImage, castMs).closeMs);
        CHECK(WindowOf(Step::MirrorImage, castMs).closeMs >= castStart + GLOBAL_COOLDOWN_MS);
    }
}

void AnOwnBuffLeavesRoomForTheCast()
{
    constexpr Window lifeTap = {5000, 1000};
    CHECK(BeforeCast(lifeTap, 0).openMs == lifeTap.openMs);
    CHECK(BeforeCast(lifeTap, 0).closeMs == lifeTap.closeMs);

    for (std::uint32_t castMs : {600u, 1500u, 2500u, 4000u, 6000u})
    {
        std::int32_t const castStart = WindowOf(Step::LongCast, castMs).openMs;
        Window const window = BeforeCast(lifeTap, castMs);
        CHECK(window.closeMs >= castStart + GLOBAL_COOLDOWN_MS);
        CHECK(window.openMs >= window.closeMs + 500);
    }
}

void EveryNumberIsSaidOnce()
{
    std::uint32_t said = 12;
    std::vector<std::uint32_t> heard;
    for (std::int32_t until = 12000; until >= -3000; until -= 50)
    {
        if (std::optional<std::uint32_t> const number = DueNumber(until, said))
        {
            CHECK(until <= static_cast<std::int32_t>(*number) * 1000);
            heard.push_back(*number);
            said = *number;
        }
    }

    CHECK((heard == std::vector<std::uint32_t>{10, 5, 4, 3, 2, 1, 0}));
}

void ASlowTickSkipsNumbersInsteadOfSayingThemLate()
{
    CHECK(DueNumber(5900, 6) == std::nullopt);
    CHECK(DueNumber(2100, 10) == 3u);
    CHECK(DueNumber(-10, 3) == 0u);
    CHECK(DueNumber(-10, 0) == std::nullopt);
}

void ATankLeavesInTimeToArrive()
{
    CHECK(DepartMs(23.0f, 23.0f, 7.0f) == 0);
    CHECK(DepartMs(30.0f, 23.0f, 7.0f) == 1000);
    CHECK(DepartMs(10.0f, 23.0f, 7.0f) == 0);
    CHECK(DepartMs(30.0f, 23.0f, 0.0f) == 0);
}
}

int main()
{
    APullWithoutANumberIsNotOurs();
    ANumberStartsTheCount();
    ZeroCancels();
    ANumberWeCantUseNeverReachesTheBots();
    TheTimeToZeroSurvivesTheTimerWrap();
    StepsRunInTheirOwnWindow();
    ALongCastLandsJustAfterZero();
    AShortCastStillGetsTimeToStart();
    ACastIsStoppedJustBeforeItLaunches();
    ALongCastWaitsForABossThatEngagesLate();
    WithoutALongCastTheStepNeverOpens();
    ImagesAndPotionGoBeforeTheCast();
    AnOwnBuffLeavesRoomForTheCast();
    EveryNumberIsSaidOnce();
    ASlowTickSkipsNumbersInsteadOfSayingThemLate();
    ATankLeavesInTimeToArrive();
    std::puts("raid_prepull_schedule_test: ok");
    return 0;
}
