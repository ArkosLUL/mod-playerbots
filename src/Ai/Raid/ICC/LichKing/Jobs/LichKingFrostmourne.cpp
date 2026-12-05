/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingFrostmourne.h"

#include <string>
#include <vector>

#include "Creature.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

using namespace EncounterHelpers;

namespace IccLichKing
{
namespace
{
constexpr float FM_SPOT_RANGE = 20.0f;
constexpr float FOLLOW_UNPARK = 3.0f;
constexpr float BOMB_KEEP = 13.0f;
constexpr float BOMB_SOON = 14.0f;
constexpr float LEADER_RELATCH = 2.0f;
constexpr uint8 WARDEN_KICK_SCANS = 2;
constexpr float TERENAS_HEAL_PCT = 80.0f;
char const* const KICKS[] = {"kick", "pummel", "shield bash", "mind freeze", "counterspell", "wind shear"};

float FmZ() { return LK_FROSTMOURNE.GetPositionZ(); }

char const* ReadyKick(PlayerbotAI* botAI, Unit* target)
{
    Player* bot = botAI->GetBot();
    if (bot->HasUnitState(UNIT_STATE_CASTING))
        return nullptr;

    for (char const* kick : KICKS)
    {
        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", kick)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (!info || bot->GetSpellHistory()->HasCooldown(spellId) || !CanPayFor(bot, info) ||
            info->CheckShapeshift(bot->GetShapeshiftForm()) != SPELL_CAST_OK)
            continue;

        if (botAI->CanCastSpell(spellId, target))
            return kick;
    }

    return nullptr;
}

char const* DispelName(Player* bot)
{
    switch (bot->getClass())
    {
        case CLASS_PRIEST:
            return "dispel magic";
        case CLASS_PALADIN:
            return "cleanse";
        default:
            return nullptr;
    }
}

bool BombNear(LateState const& st, Position const& p, bool soonOnly)
{
    for (LateSpiritInfo const& bomb : st.bombs)
        if ((!soonOnly || bomb.pos.GetPositionZ() - FmZ() < BOMB_SOON) && bomb.pos.GetExactDist2d(p) < BOMB_KEEP)
            return true;

    return false;
}

bool FindBombExit(LateState const& st, Player* leader, bool soonOnly, Position& out)
{
    std::vector<HazardCircle> circles;
    for (LateSpiritInfo const& bomb : st.bombs)
        if (!soonOnly || bomb.pos.GetPositionZ() - FmZ() < BOMB_SOON)
            circles.emplace_back(bomb.pos, BOMB_KEEP + PARK);

    if (circles.empty())
        return false;

    Accept const accept = [leader](Position const& p)
    {
        return p.GetExactDist2d(LK_FROSTMOURNE) <= FM_SPOT_RANGE &&
               LkFloorAccepts(leader, p.GetPositionX(), p.GetPositionY());
    };
    return Sweep(leader->GetPosition(), circles, 2.0f * FM_SPOT_RANGE, SWEEP_STEP, accept, nullptr, FmZ(), out);
}

void LeaderDodge(LateState& st, Player* leader, std::string& note)
{
    if (st.dodging)
    {
        if (BombNear(st, st.dodgeSpot, st.dodgeSoonOnly))
            st.dodging = false;
        else if (leader->GetExactDist2d(st.dodgeSpot) <= PARK && !BombNear(st, leader->GetPosition(), false))
        {
            st.dodging = false;
            note = "safe";
            return;
        }
        else
        {
            note = "dodge";
            return;
        }
    }

    if (!BombNear(st, leader->GetPosition(), false))
    {
        note = "safe";
        return;
    }

    for (bool const soonOnly : {false, true})
        if (FindBombExit(st, leader, soonOnly, st.dodgeSpot))
        {
            st.dodging = true;
            st.dodgeSoonOnly = soonOnly;
            note = "dodge";
            return;
        }

    note = "stuck";
}
}

void FrostmourneWalk(LateState& st, Player* bot, LateWalkKind& kind, Position& spot, float& unpark, std::string& bombNote)
{
    if (bot->GetGUID() == st.leader)
    {
        LeaderDodge(st, bot, bombNote);
        if (st.dodging)
        {
            kind = LateWalkKind::FrostmourneLead;
            spot = st.dodgeSpot;
        }

        if (!st.leaderLatched || bot->GetExactDist2d(st.leaderPos) > LEADER_RELATCH)
        {
            st.leaderPos = Position(bot->GetPositionX(), bot->GetPositionY(), FmZ());
            st.leaderLatched = true;
        }

        return;
    }

    if (!st.leader || !st.leaderLatched)
        return;

    kind = LateWalkKind::FrostmourneFollow;
    spot = st.dodging ? st.dodgeSpot : st.leaderPos;
    unpark = FOLLOW_UNPARK;
}

void HarvestDuty(LateState const& st, LateBot& bs, PlayerbotAI* botAI, std::string& note)
{
    Player* bot = botAI->GetBot();
    Creature* warden = CreatureOf(bot, st.warden);
    if (!IsLkHealer(bot))
    {
        if (warden && st.ripScans >= WARDEN_KICK_SCANS && warden->FindCurrentSpellBySpellId(LATE_SPELL_SOUL_RIP))
            if (char const* kick = ReadyKick(botAI, warden))
            {
                bs.harvest = LkHarvestDuty::Kick;
                bs.harvestTarget = warden->GetGUID();
                bs.harvestSpell = kick;
                note = "kick";
                return;
            }

        if (warden)
        {
            bs.harvest = LkHarvestDuty::Warden;
            note = "warden";
        }

        return;
    }

    Creature* terenas = CreatureOf(bot, st.terenas);
    Unit* ripped = nullptr;
    if (terenas && terenas->HasAura(LATE_SPELL_SOUL_RIP))
        ripped = terenas;
    else if (bot->HasAura(LATE_SPELL_SOUL_RIP))
        ripped = bot;

    if (ripped)
        if (char const* dispel = DispelName(bot))
            if (botAI->CanCastSpell(dispel, ripped))
            {
                bs.harvest = LkHarvestDuty::Dispel;
                bs.harvestTarget = ripped->GetGUID();
                bs.harvestSpell = dispel;
                note = "dispel";
                return;
            }

    if (terenas && terenas->GetHealthPct() < TERENAS_HEAL_PCT)
    {
        bs.harvest = LkHarvestDuty::Heal;
        bs.harvestTarget = terenas->GetGUID();
        note = "heal";
    }
}

LkHarvestDuty GetLkHarvestDuty(PlayerbotAI* botAI, Unit*& target, std::string& spell)
{
    target = nullptr;
    spell.clear();
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || bs->harvest == LkHarvestDuty::None)
        return LkHarvestDuty::None;

    if (bs->harvestTarget == bot->GetGUID())
        target = bot;
    else
        target = CreatureOf(bot, bs->harvestTarget);

    spell = bs->harvestSpell;
    return bs->harvest;
}
}
