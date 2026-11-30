/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "YoggSaronSaveTurn.h"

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
using YoggSaronSaveTurn::ButtonsHeld;
using YoggSaronSaveTurn::Cover;
using YoggSaronSaveTurn::ExternalDue;
using YoggSaronSaveTurn::Need;
using YoggSaronSaveTurn::NeedOf;
using YoggSaronSaveTurn::OwnDue;
using YoggSaronSaveTurn::Pile;

void NothingIsSpentBeforeTheLineOutOfDanger()
{
    Pile const heavy = {60.0f, 5, 4, 1, false, 449};
    CHECK(NeedOf(heavy) == Need::None);
    CHECK(ButtonsHeld(heavy, Cover{0, 0, true, 0}));
    CHECK(!OwnDue(NeedOf(heavy), Cover{0, 0, true, 0}));
    CHECK(!ExternalDue(NeedOf(heavy), Cover{0, 0, false, 9000}, heavy.healthPct));
}

void ADangerousPileBeforeTheLineGetsOneSaveOwnFirst()
{
    Pile const danger = {95.0f, 4, 2, 0, false, 450};
    CHECK(NeedOf(danger) == Need::Danger);
    CHECK(NeedOf(Pile{95.0f, 6, 1, 0, false, 700}) == Need::None);
    CHECK(NeedOf(Pile{95.0f, 4, 2, 2, false, 450}) == Need::Danger);
    CHECK(NeedOf(Pile{24.0f, 4, 2, 0, false, 450}) == Need::Low);
    CHECK(NeedOf(Pile{95.0f, 4, 2, 0, true, 450}) == Need::Line);
    CHECK(OwnDue(Need::Danger, Cover{0, 0, true, 0}));
    CHECK(!OwnDue(Need::Danger, Cover{8000, 0, true, 0}));
    CHECK(!OwnDue(Need::Danger, Cover{0, 8000, true, 0}));
    CHECK(!ExternalDue(Need::Danger, Cover{0, 0, true, 0}, 95.0f));
    CHECK(!ExternalDue(Need::Danger, Cover{8000, 0, false, 0}, 95.0f));
    CHECK(ExternalDue(Need::Danger, Cover{0, 0, false, 0}, 95.0f));
    CHECK(ExternalDue(Need::Danger, Cover{0, 0, true, 2000}, 95.0f));
}

void ClassRulesStayHeldInDanger()
{
    Pile const danger = {95.0f, 4, 2, 0, false, 450};
    CHECK(ButtonsHeld(danger, Cover{0, 0, true, 0}));
    CHECK(ButtonsHeld(danger, Cover{8000, 0, true, 0}));
}

void AFailedDragLiftsTheHold()
{
    Pile const healed = {80.0f, 5, 1, 2, false};
    CHECK(NeedOf(healed) == Need::Healed);
    CHECK(!ButtonsHeld(healed, Cover{0, 0, true, 0}));
    CHECK(!ExternalDue(Need::Healed, Cover{0, 0, false, 0}, 50.0f));
    CHECK(ExternalDue(Need::Healed, Cover{0, 0, false, 0}, 49.0f));
    CHECK(!ExternalDue(Need::Healed, Cover{0, 0, true, 0}, 49.0f));
    CHECK(!ExternalDue(Need::Healed, Cover{6000, 0, false, 0}, 49.0f));
}

void ALowTankTakesBothKinds()
{
    Pile const low = {24.0f, 1, 0, 0, false};
    CHECK(NeedOf(low) == Need::Low);
    CHECK(!ButtonsHeld(low, Cover{8000, 0, true, 0}));
    CHECK(OwnDue(Need::Low, Cover{0, 8000, true, 0}));
    CHECK(!OwnDue(Need::Low, Cover{8000, 0, true, 0}));
    CHECK(ExternalDue(Need::Low, Cover{8000, 0, true, 0}, low.healthPct));
    CHECK(!ExternalDue(Need::Low, Cover{0, 8000, true, 0}, low.healthPct));
    CHECK(NeedOf(Pile{24.0f, 0, 0, 0, false}) == Need::None);
}

void UnderTheLineOneRunsAtATimeOwnFirst()
{
    Pile const heavy = {90.0f, 4, 2, 0, true};
    CHECK(NeedOf(heavy) == Need::Line);
    CHECK(OwnDue(Need::Line, Cover{0, 0, true, 0}));
    CHECK(OwnDue(Need::Line, Cover{500, 0, true, 0}));
    CHECK(!OwnDue(Need::Line, Cover{0, 3000, true, 0}));
    CHECK(!ExternalDue(Need::Line, Cover{0, 0, true, 0}, 90.0f));
    CHECK(!ExternalDue(Need::Line, Cover{4000, 0, false, 0}, 90.0f));
    CHECK(ExternalDue(Need::Line, Cover{1500, 0, false, 0}, 90.0f));
    CHECK(ExternalDue(Need::Line, Cover{0, 1500, false, 0}, 90.0f));
}

void AnUnpressedOwnButtonDoesNotHoldTheRaidsBack()
{
    CHECK(!ExternalDue(Need::Line, Cover{0, 0, true, 1900}, 90.0f));
    CHECK(ExternalDue(Need::Line, Cover{0, 0, true, 2000}, 90.0f));
}

void UnderTheLineClassRulesOnlyWaitForARunningOne()
{
    Pile const light = {60.0f, 3, 1, 0, true};
    CHECK(NeedOf(light) == Need::None);
    CHECK(!ButtonsHeld(light, Cover{0, 0, true, 0}));
    CHECK(ButtonsHeld(light, Cover{0, 2000, true, 0}));
}
}

int main()
{
    NothingIsSpentBeforeTheLineOutOfDanger();
    ADangerousPileBeforeTheLineGetsOneSaveOwnFirst();
    ClassRulesStayHeldInDanger();
    AFailedDragLiftsTheHold();
    ALowTankTakesBothKinds();
    UnderTheLineOneRunsAtATimeOwnFirst();
    AnUnpressedOwnButtonDoesNotHoldTheRaidsBack();
    UnderTheLineClassRulesOnlyWaitForARunningOne();
    std::printf("yogg_save_turn_test: ok\n");
    return 0;
}
