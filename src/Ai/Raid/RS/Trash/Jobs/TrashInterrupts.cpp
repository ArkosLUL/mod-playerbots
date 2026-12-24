/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TrashInterrupts.h"

#include <algorithm>
#include <string_view>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RSMinibossRows.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TrashPack.h"

using namespace RsMiniboss;

namespace RsTrash
{
namespace
{
constexpr float KICK_REACH = 5.0f;
constexpr float TORRENT_RANGE = 8.0f;
constexpr std::string_view TORRENT = "arcane torrent";

constexpr char const* KICKS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};
constexpr char const* SILENCES[] = {"silence", "silencing shot", "strangulate", "arcane torrent"};
constexpr char const* DISARMS[] = {"dismantle", "disarm"};

template <size_t Count>
char const* ReadySpell(Player* member, Creature* mob, char const* const (&names)[Count])
{
    PlayerbotAI* memberAI = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI || member->HasUnitState(UNIT_STATE_STUNNED))
        return nullptr;

    for (char const* name : names)
    {
        if (!SpellUsable(member, name))
            continue;

        uint32 const spellId = memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        if (name == TORRENT)
        {
            if (member->GetExactDist2d(mob) <= TORRENT_RANGE && memberAI->CanCastSpell(spellId, member))
                return name;

            continue;
        }

        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        float const range = member->GetSpellMaxRangeForTarget(mob, info);
        bool const inReach =
            range <= KICK_REACH ? member->IsWithinMeleeRange(mob) : member->IsWithinCombatRange(mob, range);
        if (inReach && member->IsWithinLOSInMap(mob) && memberAI->CanCastSpell(spellId, mob))
            return name;
    }

    return nullptr;
}

template <size_t Count>
char const* ElectedSpell(Player* bot, Creature* mob, char const* const (&names)[Count])
{
    char const* own = ReadySpell(bot, mob, names);
    if (!own)
        return nullptr;

    for (Player* member : MembersOnMap(bot))
    {
        if (member == bot)
            return own;

        if (ReadySpell(member, mob, names))
            return nullptr;
    }

    return nullptr;
}

bool HasInvoker(TrashState const& state, Player* bot)
{
    std::vector<Creature*> const mobs = TrashMobs(state, bot);
    return std::any_of(mobs.begin(), mobs.end(), &IsInvoker);
}
}

void TrackFlameWaves(TrashState& state, Player* bot, uint32 now)
{
    for (Creature* mob : TrashMobs(state, bot))
    {
        if (!IsInvoker(mob))
            continue;

        if (!Casting(mob, {SPELL_TR_FLAME_WAVE}))
        {
            state.waves.erase(mob->GetGUID());
            continue;
        }

        auto const [wave, started] = state.waves.try_emplace(mob->GetGUID());
        if (!started)
            continue;

        std::vector<Player*> const members = MembersOnMap(bot);
        wave->second.startMs = now;
        wave->second.answered = std::any_of(members.begin(), members.end(), [mob](Player* member)
                                            { return ReadySpell(member, mob, SILENCES) != nullptr; });
    }
}

std::vector<std::string> TrashInterruptNodes()
{
    std::vector<std::string> nodes;
    for (char const* name : KICKS)
    {
        nodes.emplace_back(name);
        nodes.push_back(std::string(name) + " on enemy healer");
    }

    for (char const* name : SILENCES)
    {
        nodes.emplace_back(name);
        nodes.push_back(std::string(name) + " on enemy healer");
    }

    return nodes;
}

bool HoldsTrashInterrupts(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = StateOf(bot);
    return state && HasInvoker(*state, bot);
}

bool GetTrashInterrupt(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    TrashState const* state = bot->IsAlive() && IsDutyBot(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    for (Creature* mob : TrashMobs(*state, bot))
    {
        if (!IsInvoker(mob))
            continue;

        bool const wave = Casting(mob, {SPELL_TR_FLAME_WAVE});
        if (!wave && !Casting(mob, {SPELL_TR_SCORCH_10, SPELL_TR_SCORCH_25}))
            continue;

        char const* spell = wave ? ElectedSpell(bot, mob, SILENCES) : ElectedSpell(bot, mob, KICKS);
        if (!spell)
            continue;

        NoteDerived(bot, "rs.kick", wave ? "wave" : "scorch");
        cast.target = spell == TORRENT ? static_cast<Unit*>(bot) : mob;
        cast.spell = spell;
        cast.cutsCast = true;
        return true;
    }

    NoteDerived(bot, "rs.kick", "none");
    return false;
}

bool GetTrashDisarm(PlayerbotAI* botAI, RsCast& cast)
{
    Player* bot = botAI->GetBot();
    if (bot->getClass() != CLASS_WARRIOR && bot->getClass() != CLASS_ROGUE)
        return false;

    TrashState const* state = bot->IsAlive() && IsDutyBot(bot) ? StateOf(bot) : nullptr;
    if (!state)
        return false;

    for (Creature* mob : TrashMobs(*state, bot))
    {
        if (!IsElite(mob) || !TankHolding(mob) || mob->HasAuraType(SPELL_AURA_MOD_DISARM))
            continue;

        char const* spell = ElectedSpell(bot, mob, DISARMS);
        if (!spell)
            continue;

        NoteDerived(bot, "rs.disarm", mob->GetGUID() == state->second ? "second" : "first");
        cast.target = mob;
        cast.spell = spell;
        return true;
    }

    NoteDerived(bot, "rs.disarm", "none");
    return false;
}
}
