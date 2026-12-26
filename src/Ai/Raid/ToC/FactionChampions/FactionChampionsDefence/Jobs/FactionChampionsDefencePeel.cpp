/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "FactionChampionsDefencePeel.h"

#include <array>
#include <cmath>
#include <tuple>

#include "FactionChampionsCrowdControl.h"
#include "FactionChampionsDots.h"
#include "FactionChampionsTargets.h"
#include "Pet.h"
#include "SpellInfo.h"
#include "SpellMgr.h"

namespace ToCFactionChampionsFight
{
namespace
{
constexpr float PEEL_VICTIM_MARGIN = 2.25f;
constexpr uint32 PEEL_BLADESTORM_UNITS = 2;
constexpr float FROST_NOVA_REACH = 9.0f;
constexpr float ROOT_AOE_CLEAR = 12.0f;
constexpr uint32 SPELL_DISARM = 676;
constexpr uint32 SPELL_BATTLE_STANCE = 2457;
constexpr uint32 SPELL_DEFENSIVE_STANCE = 71;
constexpr uint32 SPELL_BERSERKER_STANCE = 2458;
constexpr std::array<uint32, 4> STANCE_RAGE_SPELLS = {12678, 12295, 12676, 12677};
constexpr uint32 SPELL_DISMANTLE = 51722;
constexpr uint32 SPELL_PSYCHIC_HORROR = 64044;
constexpr uint32 SPELL_CHAMPION_DETERRENCE = 65871;
constexpr std::array<uint32, 6> FROST_NOVA_RANKS = {42917, 27088, 10230, 6131, 865, 122};
constexpr std::array<uint32, 8> ENTANGLING_ROOTS_RANKS = {53308, 26989, 9853, 9852, 5196, 5195, 1062, 339};
constexpr std::array<uint32, 4> HAMMER_OF_JUSTICE_RANKS = {10308, 5589, 5588, 853};
constexpr uint32 SPELL_RAID_REPENTANCE = 20066;
constexpr uint32 SPELL_BLIND = 2094;
constexpr uint32 SPELL_FREEZING_ARROW = 60192;
constexpr uint32 SPELL_FREEZING_ARROW_EFFECT = 60210;

struct Needy
{
    Unit* champion = nullptr;
    bool hunter = false;
    bool danger = false;
    bool iced = false;
    bool warrior = false;
    bool healerVictim = false;
    float victimHealth = 100.0f;
};

bool IsTauren(uint32 entry)
{
    return entry == static_cast<uint32>(ToCFactionChampions::NPC_HORDE_WARRIOR) ||
           entry == static_cast<uint32>(ToCFactionChampions::NPC_HORDE_SHAMAN_ENHANCEMENT);
}

SpellInfo const* PeelLanding(uint32 spellId)
{
    return sSpellMgr->GetSpellInfo(spellId == SPELL_FREEZING_ARROW ? SPELL_FREEZING_ARROW_EFFECT : spellId);
}

bool PeelBreaks(uint32 spellId)
{
    SpellInfo const* landing = PeelLanding(spellId);
    return landing && !landing->HasAura(SPELL_AURA_MOD_ROOT) && BreaksOnDamage(landing->Id);
}

uint32 ReadyInRange(Player* caster, Unit* target, uint32 spellId)
{
    SpellInfo const* info = SpellReady(caster, spellId) ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
    return info && caster->IsWithinCombatRange(target, info->GetMaxRange(false, caster)) ? spellId : 0;
}

DiminishingLevels DiminishedBy(SpellInfo const* landing, Unit* champion)
{
    DiminishingGroup const group = GetDiminishingReturnsGroupForSpell(landing, false);
    return group != DIMINISHING_NONE ? champion->GetDiminishing(group) : DIMINISHING_LEVEL_1;
}

bool ClearOfOurHits(std::vector<Member> const& members, Unit* champion)
{
    for (Member const& member : members)
    {
        if (member->GetVictim() == champion || member->GetTarget() == champion->GetGUID() ||
            CastAt(member.player, champion->GetGUID()))
            return false;

        for (Unit* controlled : member->m_Controlled)
            if (controlled->IsAlive() && controlled->GetVictim() == champion)
                return false;
    }

    return !CarriesGroupDot(champion);
}

bool DisarmedFor(Unit* champion)
{
    switch (KindOf(champion))
    {
        case ChampionKind::EnhancementShaman:
            return champion->HasUnitFlag2(UNIT_FLAG2_DISARM_OFFHAND);
        case ChampionKind::Hunter:
            return champion->HasUnitFlag2(UNIT_FLAG2_DISARM_RANGED);
        default:
            return champion->HasUnitFlag(UNIT_FLAG_DISARMED);
    }
}

int32 RageKeptOnStanceSwap(Player* warrior)
{
    int32 kept = 0;
    for (uint32 spellId : STANCE_RAGE_SPELLS)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (info && (warrior->HasSpell(spellId) || warrior->HasTalent(spellId, warrior->GetActiveSpec())))
            kept += warrior->CalculateSpellDamage(warrior, info, 0) * 10;
    }

    return kept;
}

bool DisarmStance(Player* warrior, bool stanceSwap)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(SPELL_DISARM);
    if (!info || info->CheckShapeshift(warrior->GetShapeshiftForm()) == SPELL_CAST_OK)
        return info != nullptr;

    if (!stanceSwap || !warrior->HasSpell(SPELL_DEFENSIVE_STANCE) ||
        warrior->GetSpellHistory()->HasCooldown(SPELL_DEFENSIVE_STANCE) ||
        warrior->GetSpellHistory()->HasGlobalCooldown(info) ||
        info->CheckShapeshift(FORM_DEFENSIVESTANCE) != SPELL_CAST_OK)
        return false;

    int32 const kept = std::min(static_cast<int32>(warrior->GetPower(POWER_RAGE)), RageKeptOnStanceSwap(warrior));
    return info->CalcPowerCost(warrior, info->GetSchoolMask()) <= kept;
}

uint32 ReadyDisarm(Player* peeler, Unit* champion, bool stanceSwap = false)
{
    if (!peeler->IsWithinMeleeRange(champion) || DisarmedFor(champion))
        return 0;

    if (peeler->getClass() == CLASS_ROGUE)
        return SpellReady(peeler, SPELL_DISMANTLE) ? SPELL_DISMANTLE : 0;

    return peeler->getClass() == CLASS_WARRIOR && KindOf(champion) != ChampionKind::EnhancementShaman &&
                   SpellReady(peeler, SPELL_DISARM) && DisarmStance(peeler, stanceSwap)
               ? SPELL_DISARM
               : 0;
}

bool DisarmSwapWanted(std::vector<Member> const& members, Unit* killTarget)
{
    return killTarget && KindOf(killTarget) == ChampionKind::Hunter &&
           std::ranges::none_of(members,
                                [](Member const& member)
                                {
                                    uint8 const cls = member->getClass();
                                    return cls == CLASS_ROGUE ||
                                           (cls == CLASS_WARRIOR && IsTankMember(member.player));
                                });
}

uint32 ReadyPeel(Player* peeler, Unit* champion, bool nearPackTank, bool danger, bool rangedDruid)
{
    switch (peeler->getClass())
    {
        case CLASS_PALADIN:
        {
            uint32 const hammer =
                danger ? ReadyInRange(peeler, champion, FirstKnownRank(peeler, HAMMER_OF_JUSTICE_RANKS)) : 0;
            return hammer && champion->GetDiminishing(GetDiminishingReturnsGroupForSpell(
                                 sSpellMgr->GetSpellInfo(hammer), false)) < DIMINISHING_LEVEL_3
                       ? hammer
                       : ReadyInRange(peeler, champion, SPELL_RAID_REPENTANCE);
        }
        case CLASS_WARRIOR:
            return ReadyDisarm(peeler, champion);
        case CLASS_ROGUE:
        {
            uint32 const dismantle = ReadyDisarm(peeler, champion);
            return dismantle ? dismantle : ReadyInRange(peeler, champion, SPELL_BLIND);
        }
        case CLASS_HUNTER:
            return ReadyInRange(peeler, champion, SPELL_FREEZING_ARROW);
        case CLASS_WARLOCK:
            return ReadyInRange(peeler, champion, FirstKnownRank(peeler, DEATH_COIL_RANKS));
        case CLASS_MAGE:
        {
            uint32 const nova = FirstKnownRank(peeler, FROST_NOVA_RANKS);
            return !nearPackTank && peeler->GetExactDist2d(champion) <= FROST_NOVA_REACH && SpellReady(peeler, nova)
                       ? nova
                       : 0;
        }
        case CLASS_DRUID:
        {
            uint32 const roots = FirstKnownRank(peeler, ENTANGLING_ROOTS_RANKS);
            bool const roller = !nearPackTank && !PlayerbotAI::IsHeal(peeler) &&
                                (!PlayerbotAI::IsMelee(peeler) || CatCaster(peeler, rangedDruid, roots));
            return roller ? ReadyInRange(peeler, champion, roots) : 0;
        }
        case CLASS_PRIEST:
            return ReadyInRange(peeler, champion, SPELL_PSYCHIC_HORROR);
        default:
            return 0;
    }
}

uint32 GroupUnitsWithin(std::vector<Member> const& members, Unit* centre, float radius)
{
    uint32 count = 0;
    for (Member const& member : members)
    {
        Pet* pet = member->GetPet();
        count += member->GetExactDist2d(centre) <= radius;
        count += pet && pet->IsAlive() && pet->GetExactDist2d(centre) <= radius;
    }

    return count;
}

std::vector<Needy> NeedyChampions(FactionChampionsDefenceState const& state, Player* bot,
                                  std::vector<Member> const& members, std::vector<Unit*> const& champions)
{
    Unit* const danger = DangerTarget(bot);
    std::vector<Needy> needy;
    for (Unit* champion : champions)
    {
        if (champion->HasUnitState(UNIT_STATE_LOST_CONTROL) || Guarded(state, champion))
            continue;

        ChampionKind const kind = KindOf(champion);
        if (kind == ChampionKind::Hunter)
        {
            if (!DisarmedFor(champion))
                needy.push_back({champion, true});

            continue;
        }

        bool const iced = ChampionIs(bot, champion, &Champion::iced);
        if (!IsMelee(kind) || champion->HasAuraType(SPELL_AURA_MOD_ROOT) ||
            (iced && !IsTauren(champion->GetEntry())))
            continue;

        Member const* victim = VictimIn(members, champion);
        bool const onRaid = victim && !IsTankMember(victim->player) &&
                            champion->GetExactDist2d(victim->player) <=
                                SwingReach(champion, victim->player) + PEEL_VICTIM_MARGIN;
        bool const warrior = kind == ChampionKind::Warrior;
        bool const crowded =
            !iced && warrior && GroupUnitsWithin(members, champion, BLADESTORM_RADIUS) >= PEEL_BLADESTORM_UNITS;
        bool const isDanger = champion == danger && !champion->HasUnitFlag(UNIT_FLAG_DISARMED);
        if (onRaid || crowded || isDanger)
            needy.push_back({champion, false, isDanger, iced, warrior, onRaid && victim->healer,
                             onRaid ? (*victim)->GetHealthPct() : 100.0f});
    }

    std::ranges::sort(needy, {},
                      [](Needy const& entry)
                      {
                          return std::tuple(entry.hunter, !entry.danger, entry.iced, !entry.warrior,
                                            !entry.healerVictim, entry.victimHealth,
                                            entry.champion->GetGUID().GetRawValue());
                      });
    return needy;
}

uint32 StanceForCast(Player* bot, uint32 spellId)
{
    static constexpr std::pair<ShapeshiftForm, uint32> STANCES[] = {{FORM_BATTLESTANCE, SPELL_BATTLE_STANCE},
                                                                    {FORM_DEFENSIVESTANCE, SPELL_DEFENSIVE_STANCE},
                                                                    {FORM_BERSERKERSTANCE, SPELL_BERSERKER_STANCE}};

    SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
    if (!info || bot->getClass() != CLASS_WARRIOR || info->CheckShapeshift(bot->GetShapeshiftForm()) == SPELL_CAST_OK)
        return 0;

    for (auto const& [form, stance] : STANCES)
        if (info->CheckShapeshift(form) == SPELL_CAST_OK && bot->HasSpell(stance))
            return stance;

    return 0;
}
}

void UpdatePeel(FactionChampionsDefenceState& state, Player* bot, std::vector<Member> const& members,
                std::vector<Unit*> const& champions, Unit* killTarget)
{
    state.peels.clear();

    std::vector<Needy> const needy = NeedyChampions(state, bot, members, champions);
    std::vector<Player*> peelers;
    if (!needy.empty())
        for (Member const& member : members)
            if (member->GetGUID() != state.grip.dk && FreeToAct(member.player) && AiOf(member.player) &&
                !HasCcDuty(member.player))
                peelers.push_back(member.player);

    bool const rangedDruid =
        std::ranges::any_of(members, [](Member const& member) { return RangedDruid(member.player); });
    bool const disarmSwap = DisarmSwapWanted(members, killTarget);
    for (Needy const& entry : needy)
    {
        Unit* champion = entry.champion;
        bool const nearPackTank =
            std::ranges::any_of(members,
                                [champion](Member const& member)
                                {
                                    return IsPackTank(member.player) &&
                                           member->GetExactDist2d(champion) < ROOT_AOE_CLEAR;
                                });
        bool const deterred = entry.hunter && champion->HasAura(SPELL_CHAMPION_DETERRENCE);
        NearestTakes(
            peelers, champion,
            [&](Player* peeler)
            {
                if (deterred && champion->HasInArc(static_cast<float>(M_PI), peeler))
                    return false;

                uint32 const spellId =
                    entry.iced || entry.hunter
                        ? ReadyDisarm(peeler, champion, entry.hunter && disarmSwap && champion == killTarget)
                        : ReadyPeel(peeler, champion, nearPackTank, entry.danger, rangedDruid);
                SpellInfo const* landing = spellId ? PeelLanding(spellId) : nullptr;
                if (!landing || champion->IsImmunedToSpell(landing) || !peeler->IsWithinLOSInMap(champion) ||
                    (PeelBreaks(spellId) && !ClearOfOurHits(members, champion)) ||
                    (champion != killTarget && landing->HasAura(SPELL_AURA_MOD_ROOT) && CarriesSpreadDot(champion)) ||
                    DiminishedBy(landing, champion) >= DIMINISHING_LEVEL_IMMUNE ||
                    (!state.guarded.empty() && sSpellMgr->GetSpellInfo(spellId)->IsAffectingArea()))
                    return false;

                state.peels[peeler->GetGUID()] = {champion->GetGUID(), spellId};
                return true;
            });
    }

    Release(state.peelNotes, [&state](ObjectGuid peeler, ObjectGuid) { return !state.peels.contains(peeler); });
    for (auto const& [peeler, duty] : state.peels)
        state.peelNotes.Set(peeler, duty.target);
}

SpellAt<uint32> PeelOrder(Player* bot) { return LiveDuty(bot, &FactionChampionsDefenceState::peels); }

bool CastPeel(Player* bot)
{
    SpellAt<uint32> const peel = PeelOrder(bot);
    if (!peel || !StandForCast(bot, peel.spell) || !ShiftForCast(bot, peel.spell))
        return false;

    uint32 const stance = StanceForCast(bot, peel.spell);
    return stance ? AiOf(bot)->CastSpell(stance, bot) : AiOf(bot)->CastSpell(peel.spell, peel.target);
}

bool BreakablePeelAt(Player* bot, Unit* champion)
{
    FactionChampionsDefenceState const* state = champion ? DefenceOf(bot) : nullptr;
    return state && std::ranges::any_of(state->peels,
                                        [champion](auto const& peel)
                                        {
                                            return peel.second.target == champion->GetGUID() &&
                                                   PeelBreaks(peel.second.spell);
                                        });
}
}
