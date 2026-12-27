/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "LichKingFrostmourne.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include "Creature.h"
#include "LichKingControl.h"
#include "Pet.h"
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
constexpr float TERENAS_HEAL_PCT = 60.0f;
constexpr float TERENAS_NUKE_PCT = 75.0f;
constexpr float TERENAS_FULL_PCT = 98.0f;
constexpr float OWN_HEAL_PCT = 50.0f;
constexpr float WARDEN_STAND = 2.5f;
constexpr uint32 BEAR_BASH_RAGE = 100;
char const* const KICKS[] = {"kick",       "pummel",      "shield bash", "mind freeze",     "counterspell",
                             "wind shear", "strangulate", "silence",     "silencing shot", "spell lock",
                             "wyvern sting"};

struct WardenNuke
{
    uint8 cls;
    char const* spell;
    bool dot;
    float around = 0.0f;
};

constexpr WardenNuke WARDEN_NUKES[] = {
    {CLASS_PRIEST, "shadow word: pain", true},
    {CLASS_PRIEST, "devouring plague", true},
    {CLASS_PRIEST, "holy fire", false},
    {CLASS_PRIEST, "mind blast", false},
    {CLASS_PRIEST, "smite", false},
    {CLASS_PALADIN, "hammer of wrath", false},
    {CLASS_PALADIN, "judgement of light", false},
    {CLASS_PALADIN, "exorcism", false},
    {CLASS_PALADIN, "shield of righteousness", false},
    {CLASS_PALADIN, "consecration", false, 8.0f},
    {CLASS_PALADIN, "holy wrath", false, 10.0f},
    {CLASS_PALADIN, "holy shock", false},
    {CLASS_SHAMAN, "flame shock", true},
    {CLASS_SHAMAN, "lava burst", false},
    {CLASS_SHAMAN, "lightning bolt", false},
    {CLASS_DRUID, "insect swarm", true},
    {CLASS_DRUID, "moonfire", true},
    {CLASS_DRUID, "wrath", false},
};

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

bool Ripping(Creature* warden) { return warden && warden->FindCurrentSpellBySpellId(LATE_SPELL_SOUL_RIP); }

bool InSpellRange(Player* bot, Unit* target, uint32 spellId)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    return info && bot->IsWithinCombatRange(target, bot->GetSpellMaxRangeForTarget(target, info));
}

bool IsBear(Player* bot)
{
    ShapeshiftForm const form = bot->GetShapeshiftForm();
    return form == FORM_BEAR || form == FORM_DIREBEAR;
}

char const* BearFormName(PlayerbotAI* botAI)
{
    return SpellIdOf(botAI, "dire bear form") ? "dire bear form" : "bear form";
}

bool BashReady(PlayerbotAI* botAI, Unit* warden)
{
    Player* bot = botAI->GetBot();
    uint32 const bash = bot->getClass() == CLASS_DRUID ? SpellIdOf(botAI, "bash") : 0;
    if (!bash || bot->GetSpellHistory()->HasCooldown(bash) || !bot->IsWithinMeleeRange(warden))
        return false;

    SpellInfo const* bear = IsBear(bot) ? nullptr : sSpellMgr->GetSpellInfo(SpellIdOf(botAI, BearFormName(botAI)));
    return IsBear(bot) || (bear && CanPayFor(bot, bear));
}

bool MaimReady(PlayerbotAI* botAI, Unit* warden)
{
    Player* bot = botAI->GetBot();
    return bot->GetShapeshiftForm() == FORM_CAT && bot->GetComboPoints(warden) && bot->IsWithinMeleeRange(warden) &&
           KnownReady(bot, SpellIdOf(botAI, "maim"));
}

bool NukeReady(PlayerbotAI* botAI, Unit* warden, WardenNuke const& nuke)
{
    Player* bot = botAI->GetBot();
    uint32 const spellId = nuke.cls == bot->getClass() ? SpellIdOf(botAI, nuke.spell) : 0;
    SpellInfo const* info = spellId ? KnownReady(bot, spellId) : nullptr;
    if (!info || !bot->HasItemFitToSpellRequirements(info) ||
        warden->IsImmunedToSpell(info) || (nuke.dot && warden->HasAura(spellId, bot->GetGUID())) ||
        (info->TargetAuraState &&
         !warden->HasAuraState(static_cast<AuraStateType>(info->TargetAuraState), info, bot)))
        return false;

    return nuke.around > 0.0f ? bot->IsWithinDist(warden, nuke.around) : InSpellRange(bot, warden, spellId);
}

bool AnyNukeReady(PlayerbotAI* botAI, Unit* warden)
{
    return std::any_of(std::begin(WARDEN_NUKES), std::end(WARDEN_NUKES),
                       [&](WardenNuke const& nuke) { return NukeReady(botAI, warden, nuke); });
}

uint32 CycloneReady(PlayerbotAI* botAI, Unit* warden)
{
    Player* bot = botAI->GetBot();
    uint32 const cyclone = bot->getClass() == CLASS_DRUID ? SpellIdOf(botAI, "cyclone") : 0;
    return KnownReady(bot, cyclone) && InSpellRange(bot, warden, cyclone) ? cyclone : 0;
}

bool CastingStop(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    uint32 const cyclone = bot->getClass() == CLASS_DRUID ? SpellIdOf(botAI, "cyclone") : 0;
    return (cyclone && bot->FindCurrentSpellBySpellId(cyclone)) || bot->FindCurrentSpellBySpellId(SPELL_LK_INFERNO);
}

bool PetKickReady(Player* bot, uint32 spellId)
{
    Pet* pet = bot->GetPet();
    return pet && pet->IsAlive() && pet->HasSpell(spellId) && !bot->GetSpellHistory()->HasCooldown(spellId);
}

bool StopKnown(PlayerbotAI* botAI, Unit* warden)
{
    Player* bot = botAI->GetBot();
    if (char const* dispel = IsLkHealer(bot) ? DispelName(bot) : nullptr)
        return KnownReady(bot, SpellIdOf(botAI, dispel)) != nullptr;

    for (char const* kick : KICKS)
        if (uint32 const spellId = SpellIdOf(botAI, kick);
            (KnownReady(bot, spellId) || PetKickReady(bot, spellId)) && InSpellRange(bot, warden, spellId))
            return true;

    return LkReadyStun(bot, warden, false) || BashReady(botAI, warden) || CycloneReady(botAI, warden) ||
           LkReadyInferno(bot, warden) ||
           (bot->getClass() == CLASS_PRIEST && KnownReady(bot, SpellIdOf(botAI, DispelName(bot))));
}

void Give(LateBot& bs, std::string& note, LkHarvestDuty duty, char const* text, Unit* target, char const* spell = "")
{
    bs.harvest = duty;
    bs.harvestTarget = target->GetGUID();
    bs.harvestSpell = spell;
    note = text;
}

bool StopRip(LateState const& st, LateBot& bs, PlayerbotAI* botAI, Creature* warden, std::string& note)
{
    Player* bot = botAI->GetBot();
    if (st.ripScans < WARDEN_KICK_SCANS || !Ripping(warden) || bot->HasUnitState(UNIT_STATE_CASTING))
        return false;

    if (char const* kick = ReadyKick(botAI, warden))
    {
        Give(bs, note, LkHarvestDuty::Kick, "kick", warden, kick);
        return true;
    }

    if (MaimReady(botAI, warden))
    {
        Give(bs, note, LkHarvestDuty::Kick, "maim", warden, "maim");
        return true;
    }

    if (uint32 const stun = LkReadyStun(bot, warden))
    {
        Give(bs, note, LkHarvestDuty::Stun, "stun", warden);
        bs.harvestStun = stun;
        return true;
    }

    if (uint32 const inferno = LkReadyInferno(bot, warden))
    {
        Give(bs, note, LkHarvestDuty::Stun, "inferno", warden);
        bs.harvestStun = inferno;
        return true;
    }

    if (!BashReady(botAI, warden))
    {
        uint32 const cyclone = CycloneReady(botAI, warden);
        if (!cyclone || !botAI->CanCastSpell(cyclone, warden))
            return false;

        Give(bs, note, LkHarvestDuty::Kick, "cyclone", warden, "cyclone");
        return true;
    }

    if (!IsBear(bot))
    {
        Give(bs, note, LkHarvestDuty::Form, "bear", bot, BearFormName(botAI));
        return true;
    }

    if (bot->GetPower(POWER_RAGE) >= BEAR_BASH_RAGE || !botAI->CanCastSpell("enrage", bot))
        return false;

    Give(bs, note, LkHarvestDuty::Form, "rage", bot, "enrage");
    return true;
}

bool DispelRip(LateState const& st, LateBot& bs, PlayerbotAI* botAI, std::string& note)
{
    Player* bot = botAI->GetBot();
    char const* dispel = DispelName(bot);
    Creature* terenas = CreatureOf(bot, st.terenas);
    Unit* ripped = nullptr;
    if (terenas && terenas->HasAura(LATE_SPELL_SOUL_RIP))
        ripped = terenas;
    else if (bot->HasAura(LATE_SPELL_SOUL_RIP))
        ripped = bot;

    if (!dispel || !ripped || !botAI->CanCastSpell(dispel, ripped))
        return false;

    Give(bs, note, LkHarvestDuty::Dispel, "dispel", ripped, dispel);
    return true;
}

bool FightsBesideWarden(Player* bot)
{
    bool const healer = IsLkHealer(bot);
    if (bot->getClass() == CLASS_PALADIN)
        return healer;

    return bot->getClass() == CLASS_DRUID && (healer || PlayerbotAI::IsRanged(bot));
}

bool NeedsBerserker(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    return bot->getClass() == CLASS_WARRIOR && !IsLkTankPlayer(bot) &&
           bot->GetShapeshiftForm() != FORM_BERSERKERSTANCE && SpellIdOf(botAI, "pummel") &&
           botAI->CanCastSpell("berserker stance", bot);
}

void HealerDuty(LateState const& st, LateBot& bs, PlayerbotAI* botAI, Creature* warden, std::string& note)
{
    Player* bot = botAI->GetBot();
    if (DispelName(bot) ? DispelRip(st, bs, botAI, note) : StopRip(st, bs, botAI, warden, note))
        return;

    bool const bashNext = IsBear(bot) && Ripping(warden) && BashReady(botAI, warden);
    if (warden && !bashNext && (IsBear(bot) || bot->HasAura(SPELL_LK_TREE_OF_LIFE)))
    {
        Give(bs, note, LkHarvestDuty::Form, "caster", bot);
        return;
    }

    if (bot->GetHealthPct() < OWN_HEAL_PCT)
    {
        Give(bs, note, LkHarvestDuty::Heal, "self", bot);
        return;
    }

    Creature* terenas = CreatureOf(bot, st.terenas);
    if (terenas)
        bs.terenasLow = terenas->GetHealthPct() < (bs.terenasLow ? TERENAS_NUKE_PCT : TERENAS_HEAL_PCT);

    bool const nuke =
        warden && warden->IsInCombat() && bot->IsValidAttackTarget(warden) && AnyNukeReady(botAI, warden);
    if (terenas && (bs.terenasLow || (!nuke && terenas->GetHealthPct() < TERENAS_FULL_PCT)))
        Give(bs, note, LkHarvestDuty::Heal, "heal", terenas);
    else if (nuke)
        Give(bs, note, LkHarvestDuty::Nuke, "nuke", warden);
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
    if (IsLkHealer(bot))
    {
        HealerDuty(st, bs, botAI, warden, note);
        return;
    }

    if (!warden)
        return;

    if (NeedsBerserker(botAI))
        Give(bs, note, LkHarvestDuty::Form, "stance", bot, "berserker stance");
    else if (!StopRip(st, bs, botAI, warden, note) &&
             (bot->getClass() != CLASS_PRIEST || st.ripScans < WARDEN_KICK_SCANS || !DispelRip(st, bs, botAI, note)))
    {
        bs.harvest = LkHarvestDuty::Warden;
        note = "warden";
    }
}

void WardenWalk(LateState const& st, Player* bot, LateWalkKind& kind, Position& spot)
{
    Creature* warden = CreatureOf(bot, st.warden);
    if (!warden || !FightsBesideWarden(bot) || bot->IsWithinMeleeRange(warden))
        return;

    Position beside = Toward(warden->GetPosition(), bot->GetPosition(), WARDEN_STAND);
    beside.m_positionZ = FmZ();
    if (!LkFloorAccepts(bot, beside.GetPositionX(), beside.GetPositionY()))
        return;

    kind = LateWalkKind::FrostmourneFollow;
    spot = beside;
}

void BreakForRip(LateState const& st, Player* bot, std::vector<Player*> const& members)
{
    Creature* warden = IsHeroic(bot) ? nullptr : CreatureOf(bot, st.warden);
    if (!Ripping(warden))
        return;

    for (Player* member : members)
        if (IsLkDutyBot(member) && InFrostmourne(member) && member->HasUnitState(UNIT_STATE_CASTING))
            if (PlayerbotAI* ai = GET_PLAYERBOT_AI(member); !CastingStop(ai) && StopKnown(ai, warden))
                ai->RequestSpellInterrupt();
}

LateBot const* GetLkHarvestDuty(PlayerbotAI* botAI, Unit*& target)
{
    target = nullptr;
    LateState const* st = LiveLateStateOf(botAI);
    Player* bot = botAI->GetBot();
    LateBot const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || bs->harvest == LkHarvestDuty::None)
        return nullptr;

    if (bs->harvestTarget == bot->GetGUID())
        target = bot;
    else
        target = CreatureOf(bot, bs->harvestTarget);

    return bs;
}

bool CastLkWardenNuke(PlayerbotAI* botAI, Unit* warden)
{
    Player* bot = botAI->GetBot();
    if (uint32 const hammer = LkReadyHammer(bot, warden, true); hammer && botAI->CastSpell(hammer, warden))
        return true;

    for (WardenNuke const& nuke : WARDEN_NUKES)
    {
        if (!NukeReady(botAI, warden, nuke))
            continue;

        uint32 const spellId = SpellIdOf(botAI, nuke.spell);
        Unit* target =
            nuke.around > 0.0f && sSpellMgr->GetSpellInfo(spellId)->CheckTargetCreatureType(bot) ? bot : warden;
        if (botAI->CanCastSpell(spellId, target) && botAI->CastSpell(spellId, target))
            return true;
    }

    return false;
}

bool IsLkFormHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!InFrostmourne(bot) || IsHeroic(bot))
        return false;

    LateState const* st = LiveLateStateOf(botAI);
    return st && CreatureOf(bot, st->warden);
}

bool IsLkBearHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsBear(bot) || !IsLkFormHeld(botAI))
        return false;

    LateState const* st = LiveLateStateOf(botAI);
    return Ripping(CreatureOf(bot, st->warden));
}
}
