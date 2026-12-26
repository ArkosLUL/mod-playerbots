/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "MimironState.h"

#include <cstdlib>

#include "Creature.h"
#include "MimironCore.h"
#include "MimironDodges.h"
#include "MimironHandover.h"
#include "MimironHazards.h"
#include "MimironSpread.h"
#include "MimironStateWrite.h"
#include "MimironTargets.h"
#include "Playerbots.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "StringFormat.h"

namespace UldMimiron
{
namespace
{
enum MimironTracedPhase : uint32
{
    MIMIRON_TRACE_NONE = 0,
    MIMIRON_TRACE_MKII = 1,
    MIMIRON_TRACE_VX001 = 2,
    MIMIRON_TRACE_ACU = 3,
    MIMIRON_TRACE_ALL = 4,
    MIMIRON_TRACE_HANDOVER = 5,
};

int32 BarrageLeftMs(Unit* vx001)
{
    float const spinning = SpinningUpSeconds(vx001);
    Aura* const barrage = vx001->GetAura(SPELL_P3WX2_LASER_BARRAGE_AURA_1);
    return spinning >= 0.0f
               ? static_cast<int32>((spinning + ULDUAR_MIMIRON_BARRAGE_FIRE_SECONDS) * IN_MILLISECONDS)
           : barrage ? barrage->GetDuration()
                     : 0;
}

void UpdateFirstBarrageEnd(MimironFightState& state, Unit* vx001)
{
    int32 const left = vx001 ? BarrageLeftMs(vx001) : 0;
    if (left <= 0)
        return;

    uint32 const endsMs = getMSTime() + left;
    if (!state.barrageEndsMs ||
        std::abs(static_cast<int32>(endsMs - state.barrageEndsMs)) <= ULDUAR_MIMIRON_SAME_BARRAGE_MS)
        state.barrageEndsMs = endsMs;
}

void NoteSweep(Player* bot, Unit* vx001)
{
    std::optional<MimironBarrageWindow> const& window = BarrageOf(bot);
    if (!window)
        return;

    std::string const params =
        Acore::StringFormat("\"lead\":{:.2f},\"sweep\":{:.2f},\"rate\":{:.2f},\"live\":{:.1f}", window->lead,
                            window->sweep, window->rate, window->untilLive);
    RaidObs::NoteHazard(bot->GetMap(),
                        window->untilLive > 0.0f ? SPELL_SPINNING_UP : SPELL_P3WX2_LASER_BARRAGE_AURA_1,
                        vx001->GetPosition(), "sweep", params.c_str(), ULDUAR_MIMIRON_OBS_SCAN_INTERVAL_MS);
}

void ScanEncounter(MimironState& state, Player* bot)
{
    MimironObsState& obs = state.obs;
    obs.scanMs = getMSTime();
    UpdateSeedClock(state.handover, bot);

    MimironView const& view = ViewOf(bot);
    if (!view.Focus())
    {
        obs.phase = StagingFocus(bot) ? MIMIRON_TRACE_HANDOVER : MIMIRON_TRACE_NONE;
        obs.acuGrounded = false;
        obs.coreCarrier = ObjectGuid::Empty;
        obs.unreachable = ObjectGuid::Empty;
        state.fight = MimironFightState();
        UpdateHandover(state.handover, bot);
        return;
    }

    ResetHandover(state.handover);

    obs.phase = view.mkII && view.vx001 && view.acu ? MIMIRON_TRACE_ALL
                : view.acu                          ? MIMIRON_TRACE_ACU
                : view.vx001                        ? MIMIRON_TRACE_VX001
                                                    : MIMIRON_TRACE_MKII;
    obs.acuGrounded = view.AcuGrounded();
    state.fight.acuLanded |= view.AcuGrounded();
    if (view.Phase3() && !state.fight.acuUpMs)
        state.fight.acuUpMs = obs.scanMs;

    Creature* const assaultBot = view.Phase3() && state.fight.firstAssaultBot.IsEmpty()
                                     ? StagedUnit(bot, NPC_ASSAULT_BOT)
                                     : nullptr;
    if (assaultBot)
        state.fight.firstAssaultBot = assaultBot->GetGUID();

    UpdateFirstBarrageEnd(state.fight, view.vx001);

    if (!RaidObs::Active())
        return;

    Player* carrier = CoreCarrier(bot);
    obs.coreCarrier = carrier ? carrier->GetGUID() : ObjectGuid::Empty;

    Creature* chaser = view.mkII ? view.mkII->ToCreature() : nullptr;
    obs.unreachable = chaser ? chaser->GetCannotReachTarget() : ObjectGuid::Empty;

    NoteSweep(bot, view.vx001);
}

void CutCastsInDanger(Player* bot)
{
    for (Player* member : LivingRaiders(bot))
    {
        PlayerbotAI* memberAI = IsRealPlayer(member) ? nullptr : AiOf(member);
        Spell* spell = memberAI ? member->GetCurrentSpell(CURRENT_GENERIC_SPELL) : nullptr;
        if (!spell || spell->getState() != SPELL_STATE_PREPARING ||
            spell->GetCastTimeRemaining() <= ULDUAR_MIMIRON_FIREBOT_SPRAY_CAST_FINISH_MS)
            continue;

        MimironFloor const floor = ReadFloor(member);
        bool const spray = InSpray(floor, At(member), ULDUAR_MIMIRON_FIREBOT_SPRAY_HALF_WIDTH);
        bool const shock = ShockMelee(member) && ShockDue(member) && !ShockSafe(FloorOf(member), At(member));
        if (!spray && !shock &&
            (spell->GetCastTimeRemaining() <= ULDUAR_MIMIRON_FLAMES_CAST_FINISH_MS ||
             !BurningAt(floor, At(member)) || !FlamesDodgeDue(member)))
            continue;

        memberAI->RequestSpellInterrupt();
        if (RaidObs::Active())
            RaidObs::Note(member, "mimiron.castcut",
                          std::to_string(spell->GetSpellInfo()->Id) + (spray ? " spray" : shock ? " shock" : ""));
    }
}
}

void TickMimironEncounter(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (bot->GetMapId() != ULDUAR_MAP_ID || !bot->GetInstanceId())
        return;

    ForgetView(bot);
    MimironState& state = mimironStates.For(bot->GetInstanceId());
    bool const scanned = ScanDue(state.obs.scanMs, ULDUAR_MIMIRON_OBS_SCAN_INTERVAL_MS);
    if (scanned)
        ScanEncounter(state, bot);

    LatchCoreCarrier(state.fight, bot);
    UpdateFireBots(state.fight, bot);
    UpdateSpread(state.fight, bot);

    if (scanned)
        CutCastsInDanger(bot);
}
}
