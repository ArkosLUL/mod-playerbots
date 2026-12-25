/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NOTHBOSSHELPER_H
#define PLAYERBOTS_NOTHBOSSHELPER_H

#include <utility>
#include <vector>

#include "AiObject.h"
#include "Map.h"
#include "NothSpellIds.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "Playerbots.h"

namespace NaxxNoth
{
// Curse of the Plaguebringer is the only curse in the encounter, and the two classes that can strip
// it are the two that can also be told apart cheaply here.
bool CanDispelCurse(PlayerbotAI* botAI, Player* bot);

// Whether a group member is one of the decursers at all. Deliberately asks what the member knows
// rather than what it could cast this instant: decursers split the cursed list by index, so a
// cooldown or an empty mana bar must not renumber everyone mid-fight.
bool IsCurseDispeller(Player* member);
}  // namespace NaxxNoth

class NothBossHelper : public AiObject
{
public:
    const std::pair<float, float> center = {2684.94f, -3502.53f};

    // The encounter's RectangleBoundary, pulled in a few yards, plus a radius well short of the 80 yd
    // at which boss_noth.cpp IsInRoom() forces an evade.
    static constexpr float ROOM_MIN_X = 2623.0f;
    static constexpr float ROOM_MAX_X = 2749.0f;
    static constexpr float ROOM_MIN_Y = -3552.0f;
    static constexpr float ROOM_MAX_Y = -3455.0f;
    static constexpr float ROOM_MAX_RADIUS = 60.0f;

    NothBossHelper(PlayerbotAI* botAI) : AiObject(botAI) {}

    bool UpdateBossAI();

    Unit* GetBoss() const { return _unit; }

    bool IsBalconyPhase() const { return _unit && _unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE); }

    bool Is25Man() const { return _unit && _unit->GetMap() && _unit->GetMap()->Is25ManRaid(); }

    // EVENT_BLINK is 25-man only. It runs DoResetThreatList() on everyone, hard-casts Cripple and
    // then Blinks, so for a moment the boss belongs to whoever topped the (now empty) table.
    bool IsBlinkWindow() const;

    bool IsWarrior(Unit* unit) const { return IsAddOfEntry(unit, NaxxSpellIds::NothPlaguedWarriorEntry, "plagued warrior"); }
    bool IsChampion(Unit* unit) const { return IsAddOfEntry(unit, NaxxSpellIds::NothPlaguedChampionEntry, "plagued champion"); }
    bool IsGuardian(Unit* unit) const { return IsAddOfEntry(unit, NaxxSpellIds::NothPlaguedGuardianEntry, "plagued guardian"); }

    bool IsAdd(Unit* unit) const { return IsWarrior(unit) || IsChampion(unit) || IsGuardian(unit); }

    bool HasCurse(Unit* member) const;

    // Ordered tanks -> healers -> everyone else, so decursers splitting the list by index all agree
    // on who comes first.
    std::vector<Player*> GetCursedMembers() const;

    Player* GetAliveAssistTank() const;

    // Who add duty falls to - the same rule "noth choose target" uses: the assist tank, or the main
    // tank when no assist tank is alive.
    Player* GetAliveAddTank() const;

    void ClampToRoom(float& x, float& y) const;

private:
    // Ground phase: EVENT_BLINK at 26s, repeating every 30s.
    static constexpr uint32 FirstBlinkMs = 26000;
    static constexpr uint32 BlinkPeriodMs = 30000;
    // How long the raid holds off after the reset while the tank re-establishes.
    static constexpr uint32 BlinkWindowMs = 4000;
    // EventMap only runs one event per boss tick, so the schedule drifts; start suppressing early.
    static constexpr uint32 BlinkLeadMs = 1500;
    static constexpr uint32 StaleStateMs = 10000;

    struct PhaseState
    {
        ObjectGuid bossGuid;
        bool phaseKnown = false;
        bool balcony = false;
        bool synced = false;
        uint32 phaseStartMs = 0;
        uint32 lastSeenMs = 0;
        uint32 crippleMs = 0;
    };

    // One clock per Noth, shared by every bot and by every trigger/action/multiplier holding a
    // helper, so a bot that battle-rezzed or arrived after the pull inherits an anchor instead of
    // running blind, and a bot's own actions cannot disagree about the phase.
    static PhaseState& PhaseStateFor(Unit* boss);

    bool IsAddOfEntry(Unit* unit, uint32 entry, char const* name) const;

    // Cripple is the one part of the blink sequence that is hard-cast, so it is the only piece of it
    // bots can actually see.
    bool IsCastingCripple() const;

    void Reset();

    Unit* _unit = nullptr;
    ObjectGuid _unitGuid;
    PhaseState* _state = nullptr;
};

#endif
