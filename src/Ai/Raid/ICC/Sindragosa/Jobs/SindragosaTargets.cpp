/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "SindragosaTargets.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Creature.h"
#include "ICCSeams.h"
#include "SindragosaBeacons.h"
#include "SindragosaState.h"
#include "SindragosaTombModel.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Pet.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "Playerbots.h"
#include "RaidCombatHelpers.h"
#include "RaidDirectTargeting.h"
#include "RaidObs.h"
#include "Spell.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Timer.h"

namespace IccSindragosa
{
namespace
{
constexpr float TOMB_FLOOR_PCT = 40.0f;
constexpr float TOMB_WEAR_MARGIN_PCT = 25.0f;
constexpr float TOMB_SPLASH_MARGIN_PCT = 10.0f;
constexpr int32 TOMB_BREAK_LEAD_MS = 4000;
constexpr int32 TOMB_BREAK_REACT_MS = 500;
constexpr float TOMB_BREAK_MAX_MS = 9000.0f;
constexpr int32 TOMB_GONE_LEAD_MS = 3500;
constexpr float TOMB_FREE_DPS_MELEE = 3000.0f;
constexpr float TOMB_FREE_DPS_RANGED = 1500.0f;
constexpr float TOMB_HAND_DPS = 5000.0f;
constexpr float TOMB_HAND_SLACK = 0.5f;
constexpr int32 TOMB_HANDS_LEAST_MS = 1000;
constexpr float AIR_TOMB_FLOOR_PCT_25 = 10.0f;
constexpr float AIR_TOMB_FLOOR_PCT_10 = 15.0f;
constexpr float AIR_BURST_SPARE_PCT = 15.0f;
constexpr float AIR_REACH = 30.0f;
constexpr float AIR_PICK_KEEP = 0.75f;
constexpr uint32 SPELL_SG_AUTO_SHOT = 75;
constexpr float SPLASH_RADIUS_FALLBACK = 8.0f;
constexpr size_t TOMB_AOE_MIN = 2;
constexpr float TOMB_AOE_CLEAR = 3.0f;
constexpr float TOMB_AOE_STEP = 2.0f;
constexpr uint8 TOMB_AOE_STEPS = 4;
char const* const TOMB_AOE_SPELLS[] = {"blizzard", "rain of fire", "hurricane",
                                       "volley",   "flamestrike",  "death and decay"};

float TombFloorPct(Map const* map, bool air)
{
    if (!air)
        return TOMB_FLOOR_PCT;

    return map && map->Is25ManRaid() ? AIR_TOMB_FLOOR_PCT_25 : AIR_TOMB_FLOOR_PCT_10;
}

bool PeriodicHit(SpellEffectInfo const& effect)
{
    if (effect.Effect != SPELL_EFFECT_APPLY_AURA && effect.Effect != SPELL_EFFECT_PERSISTENT_AREA_AURA)
        return false;

    switch (effect.ApplyAuraName)
    {
        case SPELL_AURA_PERIODIC_DAMAGE:
        case SPELL_AURA_PERIODIC_DAMAGE_PERCENT:
        case SPELL_AURA_PERIODIC_LEECH:
        case SPELL_AURA_PERIODIC_TRIGGER_SPELL:
            return effect.Amplitude > 0;
        default:
            return false;
    }
}

bool DirectHit(SpellEffectInfo const& effect)
{
    switch (effect.Effect)
    {
        case SPELL_EFFECT_SCHOOL_DAMAGE:
        case SPELL_EFFECT_WEAPON_DAMAGE:
        case SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL:
        case SPELL_EFFECT_NORMALIZED_WEAPON_DMG:
        case SPELL_EFFECT_WEAPON_PERCENT_DAMAGE:
        case SPELL_EFFECT_HEALTH_LEECH:
            return true;
        default:
            return false;
    }
}

bool HitsTombs(Player* member) { return member->IsAlive() && !IsTombed(member) && IsRaidDpsBot(member); }

float TombFreeDps(Player* member)
{
    return PlayerbotAI::IsRanged(member) ? TOMB_FREE_DPS_RANGED : TOMB_FREE_DPS_MELEE;
}

bool HandAble(SgState const& st, Player* member)
{
    SgBotState const* bs = BotOf(st, member);
    return bs && IsDutyBot(member) && PlayerbotAI::IsRanged(member) && !IsBeaconed(member) && !bs->buffetTomb &&
           !bs->cold && !bs->chilled && !bs->unchainedHeld;
}
}

float HeldTombFloorPct(SgState const&, Map const* map, TombInfo const& tomb) { return TombFloorPct(map, tomb.air); }

bool SgSpellDamages(SpellInfo const* info)
{
    if (!info)
        return false;

    for (SpellEffectInfo const& effect : info->Effects)
        if (DirectHit(effect) || PeriodicHit(effect) ||
            (effect.Effect == SPELL_EFFECT_PERSISTENT_AREA_AURA && effect.ApplyAuraName == SPELL_AURA_PERIODIC_DUMMY))
            return true;

    return false;
}

float SgSpellRadius(SpellInfo const* info, Unit* caster)
{
    float radius = 0.0f;
    if (info)
        for (SpellEffectInfo const& effect : info->Effects)
            if (effect.HasRadius())
                radius = std::max(radius, effect.CalcRadius(caster));

    return radius > 0.0f ? radius : SPLASH_RADIUS_FALLBACK;
}

bool SgSplashesHeldTomb(std::vector<SgHeldTomb> const& held, SpellInfo const* info, Position const& landing,
                        float radius)
{
    bool const lasts = !info || info->GetMaxDuration() != 0;
    for (SgHeldTomb const& tomb : held)
        if ((lasts ? tomb.worn : tomb.healthPct <= tomb.splashPct) &&
            tomb.pos.GetExactDist2d(landing) <= radius + SG_TOMB_REACH)
            return true;

    return false;
}

bool IsSgTombHeld(SgState const& st, TombInfo const& tomb)
{
    if (tomb.skulled)
        return false;

    if (tomb.air)
        return st.phase == IccSindragosaPhaseId::Air && !st.released;

    return !tomb.danger && st.phase == IccSindragosaPhaseId::Last && tomb.guid == st.newestTomb &&
           !st.tombBreak.count(tomb.guid);
}

void UpdateTombBreak(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    std::vector<ObjectGuid> gone;
    for (ObjectGuid const& guid : st.tombBreak)
        if (!FindTomb(st, guid))
            gone.push_back(guid);

    for (ObjectGuid const& guid : gone)
        st.tombBreak.erase(guid);

    st.tombUntilMs = 0;
    TombInfo const* tomb = st.phase == IccSindragosaPhaseId::Last ? FindTomb(st, st.newestTomb) : nullptr;
    Creature* unit = tomb ? ObjectAccessor::GetCreature(*bot, tomb->guid) : nullptr;
    if (!unit)
        return;

    bool const pressing = tomb->danger || tomb->skulled;
    float dps = 0.0f;
    for (Player* member : members)
        if (HitsTombs(member))
            dps += pressing && PlayerbotAI::IsRanged(member) ? TOMB_HAND_DPS : TombFreeDps(member);

    float const breakMs =
        dps > 0.0f ? std::min(static_cast<float>(unit->GetHealth()) / dps * 1000.0f, TOMB_BREAK_MAX_MS)
                   : TOMB_BREAK_MAX_MS;
    int32 const landing = NextTombMs(st, bot, *tomb, now);
    if (landing <= TOMB_BREAK_LEAD_MS + TOMB_BREAK_REACT_MS + static_cast<int32>(breakMs) &&
        !st.tombBreak.count(tomb->guid))
        st.tombBreak.insert(tomb->guid);

    int32 left = std::max(landing - TOMB_GONE_LEAD_MS, 0);
    if (pressing)
        left = std::min(left, static_cast<int32>(breakMs));

    st.tombUntilMs = now + static_cast<uint32>(left);
}

void UpdateTombHands(SgState& st, Player* bot, std::vector<Player*> const& members, uint32 now)
{
    TombInfo const* tomb = st.phase == IccSindragosaPhaseId::Last ? FindTomb(st, st.newestTomb) : nullptr;
    Creature* unit = tomb ? ObjectAccessor::GetCreature(*bot, tomb->guid) : nullptr;
    std::vector<Player*> able;
    float need = -1.0f;
    if (unit && (!IsSgTombHeld(st, *tomb) || unit->GetHealthPct() > HeldTombFloorPct(st, unit->GetMap(), *tomb)))
    {
        float free = 0.0f;
        for (Player* member : members)
        {
            if (!HitsTombs(member))
                continue;

            free += TombFreeDps(member);
            if (HandAble(st, member))
                able.push_back(member);
        }

        int32 const left = std::max(NextTombMs(st, bot, *tomb, now) - TOMB_BREAK_LEAD_MS, TOMB_HANDS_LEAST_MS);
        float const pace = static_cast<float>(unit->GetHealth()) / static_cast<float>(left) * 1000.0f;
        need = (pace - free) / TOMB_HAND_DPS;
    }

    size_t const wanted = static_cast<size_t>(std::ceil(std::max(need, 0.0f)));
    size_t const most = static_cast<size_t>(std::ceil(std::max(need + TOMB_HAND_SLACK, 0.0f)));
    std::sort(able.begin(), able.end(), IccGuidLess());
    std::unordered_set<ObjectGuid> hands;
    for (Player* member : able)
        if (hands.size() < most && st.tombHands.count(member->GetGUID()))
            hands.insert(member->GetGUID());

    for (Player* member : able)
        if (hands.size() < wanted)
            hands.insert(member->GetGUID());

    std::vector<ObjectGuid> let;
    for (ObjectGuid const& guid : st.tombHands)
        if (!hands.count(guid))
            let.push_back(guid);

    for (ObjectGuid const& guid : let)
        st.tombHands.erase(guid);

    for (ObjectGuid const& guid : hands)
        st.tombHands.insert(guid);
}

namespace
{
bool TargetsByRule(Player* bot) { return IsTankPlayer(bot) || IsRaidDpsBot(bot); }

bool TakesMeleeTomb(SgState const& st, Player* bot)
{
    return !st.meleeTombs.empty() && IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot);
}

bool CastsLead(SgState const& st, Player* bot)
{
    return st.lastBlastMs && IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot);
}

bool TombHeld(SgState const& st, TombInfo const& tomb) { return IsSgTombHeld(st, tomb); }

bool OpenAirTomb(SgState const& st, TombInfo const& tomb)
{
    return tomb.air && TombHeld(st, tomb) && SgTombOpen(st, tomb);
}

void HeldTombsOf(SgState const& st, Map const* map, std::vector<SgHeldTomb>& out)
{
    out.clear();
    for (TombInfo const& tomb : st.tombs)
    {
        if (tomb.air || !TombHeld(st, tomb))
            continue;

        float const floorPct = HeldTombFloorPct(st, map, tomb);
        out.push_back({tomb.guid, tomb.pos, tomb.healthPct, floorPct, floorPct + TOMB_SPLASH_MARGIN_PCT,
                       tomb.healthPct <= floorPct + TOMB_WEAR_MARGIN_PCT});
    }
}

bool SplashesFlooredTomb(std::vector<SgHeldTomb> const& held, Spell* spell, Unit* caster)
{
    if (!spell->m_targets.HasDst())
        return false;

    SpellInfo const* info = spell->GetSpellInfo();
    return SgSpellDamages(info) &&
           SgSplashesHeldTomb(held, info, *spell->m_targets.GetDstPos(), SgSpellRadius(info, caster));
}

bool IsSkullUnit(Unit* unit)
{
    return unit && (unit->GetEntry() == NPC_SG_SINDRAGOSA || unit->GetEntry() == NPC_SG_ICE_TOMB);
}

Unit* TombUnit(Player* bot, TombInfo const& tomb)
{
    Creature* unit = ObjectAccessor::GetCreature(*bot, tomb.guid);
    return unit && unit->IsAlive() && bot->IsValidAttackTarget(unit) ? unit : nullptr;
}

Unit* PickTomb(SgState const& st, Player* bot, bool (*wanted)(SgState const&, TombInfo const&))
{
    std::vector<TombInfo const*> ranked;
    for (TombInfo const& tomb : st.tombs)
        if (wanted(st, tomb))
            ranked.push_back(&tomb);

    auto const key = [](TombInfo const* tomb)
    { return std::make_tuple(tomb->danger ? 0 : 1, tomb->tier, tomb->healthPct); };
    std::sort(ranked.begin(), ranked.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
    for (TombInfo const* tomb : ranked)
        if (Unit* unit = TombUnit(bot, *tomb))
            return unit;

    return nullptr;
}

bool AirTomb(SgState const&, TombInfo const& tomb) { return tomb.air; }

bool MeleeTomb(SgState const& st, TombInfo const& tomb) { return st.meleeTombs.count(tomb.guid) != 0; }

bool Pressing(SgState const& st, TombInfo const& tomb)
{
    return tomb.danger || tomb.air || tomb.guid != st.newestTomb;
}

bool Breakable(SgState const& st, TombInfo const& tomb)
{
    return Pressing(st, tomb) || st.tombBreak.count(tomb.guid);
}

bool InShotRange(Player* bot, Unit* unit)
{
    SpellInfo const* shot = bot->getClass() == CLASS_HUNTER ? sSpellMgr->GetSpellInfo(SPELL_SG_AUTO_SHOT) : nullptr;
    return !shot || !bot->IsWithinRange(unit, bot->GetSpellMinRangeForTarget(unit, shot) + bot->GetMeleeRange(unit));
}

bool ReleaseReach(Player* bot, Unit* unit) { return InShotRange(bot, unit) && bot->IsWithinLOSInMap(unit); }
bool LeadReach(Player* bot, Unit* unit) { return ReleaseReach(bot, unit) && !bot->IsWithinMeleeRange(unit); }

Unit* SpreadTombPick(SgState const& st, SgBotState const* bs, Player* bot,
                     bool (*wanted)(SgState const&, TombInfo const&), bool (*usable)(Player*, Unit*) = nullptr)
{
    if (bs && bs->coverTomb)
        if (TombInfo const* tomb = FindTomb(st, bs->coverTomb))
            if (wanted(st, *tomb))
                if (Unit* unit = TombUnit(bot, *tomb))
                    if (!usable || usable(bot, unit))
                        return unit;

    std::unordered_map<ObjectGuid, uint32> attackers;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive())
            ++attackers[member->GetTarget()];

    std::vector<TombInfo const*> ranked;
    for (TombInfo const& tomb : st.tombs)
        if (wanted(st, tomb))
            ranked.push_back(&tomb);

    auto const key = [&](TombInfo const* tomb)
    {
        auto const itr = attackers.find(tomb->guid);
        float const taken = itr == attackers.end() ? 0.0f : static_cast<float>(itr->second);
        return std::make_tuple(tomb->danger ? 0 : 1, -tomb->healthPct / (taken + 1.0f), tomb->tier);
    };
    std::sort(ranked.begin(), ranked.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
    for (TombInfo const* tomb : ranked)
        if (Unit* unit = TombUnit(bot, *tomb))
            if (!usable || usable(bot, unit))
                return unit;

    return nullptr;
}

Unit* NewestToWear(SgState const& st, Player* bot)
{
    TombInfo const* tomb = st.phase == IccSindragosaPhaseId::Last ? FindTomb(st, st.newestTomb) : nullptr;
    if (!tomb || (TombHeld(st, *tomb) && tomb->healthPct <= HeldTombFloorPct(st, bot->GetMap(), *tomb)))
        return nullptr;

    return TombUnit(bot, *tomb);
}

bool TakesNewest(SgState const& st, SgBotState const* bs, Player* bot, Creature* boss)
{
    return FindTomb(st, st.newestTomb) && ((bs && (bs->buffetTomb || bs->chilled)) ||
                                           st.tombHands.count(bot->GetGUID()) || !bot->IsWithinLOSInMap(boss));
}

Unit* GroundTombPick(SgState const& st, SgBotState const* bs, Player* bot, Creature* boss, std::string& rule)
{
    rule = "break";
    bool const hiding = bs && bs->buffetTomb;
    bool const takes = TakesNewest(st, bs, bot, boss);
    Unit* unit = SpreadTombPick(st, bs, bot, &AirTomb);
    if (!unit)
        unit = PickTomb(st, bot, takes ? &Breakable : &Pressing);

    if (!unit && takes)
    {
        rule = "tomb";
        unit = NewestToWear(st, bot);
    }

    return unit && (!hiding || bot->IsWithinLOSInMap(unit)) ? unit : nullptr;
}

bool WearsLastTomb(SgState const& st, SgBotState const* bs, Player* bot)
{
    return bs && st.phase == IccSindragosaPhaseId::Last && IsRaidDpsBot(bot) && !PlayerbotAI::IsRanged(bot) &&
           (bs->buffetTomb ? bs->buffetTomb == st.newestTomb
                           : bs->chilled && (st.stands.cleaveOpen || st.beaconed.empty()));
}

Unit* LastTombPick(SgState const& st, SgBotState const* bs, Player* bot)
{
    if (!WearsLastTomb(st, bs, bot))
        return nullptr;

    Unit* unit = NewestToWear(st, bot);
    return unit && (!bs->buffetTomb || bot->IsWithinLOSInMap(unit)) ? unit : nullptr;
}

Unit* MeleeTombPick(SgState const& st, SgBotState const* bs, Player* bot)
{
    if (!TakesMeleeTomb(st, bot))
        return nullptr;

    if (bs && bs->coverTomb && st.meleeTombs.count(bs->coverTomb))
        if (TombInfo const* tomb = FindTomb(st, bs->coverTomb))
            if (Unit* unit = TombUnit(bot, *tomb))
                return unit;

    std::vector<TombInfo const*> ranked;
    for (TombInfo const& tomb : st.tombs)
        if (MeleeTomb(st, tomb))
            ranked.push_back(&tomb);

    auto const key = [bot](TombInfo const* tomb)
    { return std::make_tuple(tomb->danger ? 0 : 1, tomb->tier, bot->GetExactDist2d(tomb->pos)); };
    std::sort(ranked.begin(), ranked.end(), [&](TombInfo const* a, TombInfo const* b) { return key(a) < key(b); });
    for (TombInfo const* tomb : ranked)
        if (Unit* unit = TombUnit(bot, *tomb))
            return unit;

    return nullptr;
}

Unit* NearAirTombPick(SgState const& st, Player* bot)
{
    Unit* pick = nullptr;
    float best = 0.0f;
    for (TombInfo const& tomb : st.tombs)
    {
        Unit* unit = OpenAirTomb(st, tomb) ? TombUnit(bot, tomb) : nullptr;
        float const spare = SgTombSparePct(st, tomb);
        if (unit && bot->IsWithinMeleeRange(unit) && (!pick || spare > best))
        {
            pick = unit;
            best = spare;
        }
    }

    return pick;
}

Unit* LeadTombPick(SgState const& st, SgBotState const* bs, Player* bot)
{
    return CastsLead(st, bot) ? SpreadTombPick(st, bs, bot, &TombHeld, &LeadReach) : nullptr;
}

Unit* AirTombPick(PlayerbotAI* botAI, SgState const& st, SgBotState const* bs, std::string& rule)
{
    Player* bot = botAI->GetBot();
    bool const ranged = IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot);
    ObjectGuid const cover = bs ? bs->coverTomb : ObjectGuid::Empty;
    if (st.released)
    {
        rule = "release";
        TombInfo const* own = ranged && cover ? FindTomb(st, cover) : nullptr;
        Unit* unit = own ? TombUnit(bot, *own) : nullptr;
        if (unit && InShotRange(bot, unit))
            return unit;

        unit = ranged ? SpreadTombPick(st, bs, bot, &AirTomb, &ReleaseReach) : nullptr;
        return unit ? unit : SpreadTombPick(st, bs, bot, &AirTomb);
    }

    if (!ranged)
    {
        if (TombInfo const* tomb = cover ? FindTomb(st, cover) : nullptr)
            if (OpenAirTomb(st, *tomb))
                if (Unit* unit = TombUnit(bot, *tomb))
                {
                    rule = "hide";
                    return unit;
                }

        rule = "near";
        return NearAirTombPick(st, bot);
    }

    std::unordered_map<ObjectGuid, uint32> attackers;
    for (Player* member : MembersOnMap(bot))
        if (member != bot && member->IsAlive() && (IsRaidDpsBot(member) || IsTankPlayer(member)))
            ++attackers[member->GetTarget()];

    std::vector<std::pair<float, TombInfo const*>> held;
    for (TombInfo const& tomb : st.tombs)
        if (OpenAirTomb(st, tomb))
        {
            auto const itr = attackers.find(tomb.guid);
            float const taken = itr == attackers.end() ? 0.0f : static_cast<float>(itr->second);
            held.emplace_back(std::max(SgTombSparePct(st, tomb), 0.0f) / (taken + 1.0f), &tomb);
        }

    std::sort(held.begin(), held.end(), [](auto const& a, auto const& b) { return a.first > b.first; });
    auto const seen = [&](TombInfo const& tomb) -> Unit*
    {
        Unit* unit = TombUnit(bot, tomb);
        if (!unit || (tomb.guid != cover && !bot->IsWithinLOSInMap(unit)))
            return nullptr;

        rule = tomb.guid == cover ? "hide" : "tomb";
        return unit;
    };

    auto const pointBlank = [&](auto const& entry)
    {
        Unit* unit = seen(*entry.second);
        return !unit || !InShotRange(bot, unit);
    };
    if (bot->getClass() == CLASS_HUNTER && !std::all_of(held.begin(), held.end(), pointBlank))
        held.erase(std::remove_if(held.begin(), held.end(), pointBlank), held.end());

    ObjectGuid const current = bot->GetTarget();
    for (auto const& entry : held)
        if (entry.second->guid == current && entry.first >= held.front().first * AIR_PICK_KEEP)
            if (Unit* unit = seen(*entry.second))
                return unit;

    for (auto const& entry : held)
        if (Unit* unit = seen(*entry.second))
            return unit;

    rule = "lead";
    return LeadTombPick(st, bs, bot);
}

bool InAirReach(Player* bot, Creature* boss)
{
    return IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot) && !boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) &&
           bot->GetDistance(boss) <= AIR_REACH && bot->IsValidAttackTarget(boss) && bot->IsWithinLOSInMap(boss);
}

Unit* ResolveTarget(PlayerbotAI* botAI, SgState const& st, Creature* boss)
{
    Player* bot = botAI->GetBot();
    if (!TargetsByRule(bot))
        return nullptr;

    SgBotState const* bs = BotOf(st, bot);
    if (IsTombed(bot) || (bs && bs->unchainedHeld))
    {
        NoteDerived(bot, "sg.target", IsTombed(bot) ? "tombed" : "held");
        return nullptr;
    }

    if (IsRaidOpenerHeld(botAI, ICC_OPENER, boss))
    {
        NoteDerived(bot, "sg.target", "opener");
        return nullptr;
    }

    bool const hiding = bs && bs->buffetTomb;
    bool const flank = OnFlank(st, bot);
    bool const braked = st.brake.count(bot->GetGUID()) != 0;
    bool const restrained = flank || braked || (bs && bs->chilled);
    if (!hiding)
        if (Unit* skull = GetRaidHumanSkull(botAI, &IsSkullUnit))
            if (!restrained || skull != boss)
            {
                if (RaidObs::Active())
                    NoteDerived(bot, "sg.target", Tag("skull", skull));

                return skull;
            }

    std::string rule;
    if (st.phase == IccSindragosaPhaseId::Air)
    {
        Unit* tomb = AirTombPick(botAI, st, bs, rule);
        if (!tomb && !restrained && InAirReach(bot, boss))
        {
            NoteDerived(bot, "sg.target", "flying");
            return boss;
        }

        if (RaidObs::Active())
            NoteDerived(bot, "sg.target", tomb ? Tag(rule.c_str(), tomb) : std::string("air"));

        return tomb;
    }

    if (IsRaidDpsBot(bot) && PlayerbotAI::IsRanged(bot))
        if (Unit* unit = GroundTombPick(st, bs, bot, boss, rule))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "sg.target", Tag(rule.c_str(), unit));

            return unit;
        }

    if (Unit* unit = LastTombPick(st, bs, bot))
    {
        if (RaidObs::Active())
            NoteDerived(bot, "sg.target", Tag("wear", unit));

        return unit;
    }

    if (!hiding)
        if (Unit* unit = MeleeTombPick(st, bs, bot))
        {
            if (RaidObs::Active())
                NoteDerived(bot, "sg.target", Tag("melee", unit));

            return unit;
        }

    if (hiding)
    {
        NoteDerived(bot, "sg.target", "hide");
        return nullptr;
    }

    if (restrained)
    {
        NoteDerived(bot, "sg.target", flank ? "flank" : braked ? "brake" : "chilled");
        return nullptr;
    }

    if (boss->HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE) || !bot->IsValidAttackTarget(boss))
    {
        NoteDerived(bot, "sg.target", "none");
        return nullptr;
    }

    NoteDerived(bot, "sg.target", "boss");
    return boss;
}
}

Unit* GetSgTarget(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    if (!st)
        return nullptr;

    thread_local TargetMemo memo;
    Player* bot = botAI->GetBot();
    uint32 const now = getMSTime();
    if (memo.instance != bot->GetInstanceId() || memo.ms != now)
    {
        memo.instance = bot->GetInstanceId();
        memo.ms = now;
        memo.picks.clear();
    }

    auto const cached = memo.picks.find(bot->GetGUID());
    if (cached != memo.picks.end())
        return cached->second;

    Unit* pick = ResolveTarget(botAI, *st, boss);
    memo.picks[bot->GetGUID()] = pick;
    return pick;
}

bool IsSgMeleeTombPick(SgState const& st, Player* bot)
{
    PlayerbotAI* botAI = TakesMeleeTomb(st, bot) ? GET_PLAYERBOT_AI(bot) : nullptr;
    Unit* pick = botAI ? GetSgTarget(botAI) : nullptr;
    return pick && st.meleeTombs.count(pick->GetGUID());
}

bool IsSgLastTombPick(SgState const& st, Player* bot)
{
    PlayerbotAI* botAI = WearsLastTomb(st, BotOf(st, bot), bot) ? GET_PLAYERBOT_AI(bot) : nullptr;
    Unit* pick = botAI ? GetSgTarget(botAI) : nullptr;
    return pick && pick->GetGUID() == st.newestTomb;
}

bool IsSgTargetHeld(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    if (!IsSgLive(botAI))
        return false;

    // attacking from inside an ice block strips the aura that shields the prisoner
    return IsTombed(bot) || (TargetsByRule(bot) && !GetSgTarget(botAI));
}

bool IsSgRestrained(PlayerbotAI* botAI)
{
    SgState const* st = LiveStateOf(botAI);
    if (!st)
        return false;

    Player* bot = botAI->GetBot();
    SgBotState const* bs = BotOf(*st, bot);
    return st->brake.count(bot->GetGUID()) || OnFlank(*st, bot) || (bs && bs->chilled);
}

SgHoldUnits GetSgHoldUnits(PlayerbotAI* botAI)
{
    Player* bot = botAI->GetBot();
    SgHoldUnits units;
    units.autoRepeat = bot->GetCurrentSpell(CURRENT_AUTOREPEAT_SPELL);
    if (units.autoRepeat)
        units.shot = ObjectAccessor::GetUnit(*bot, units.autoRepeat->m_targets.GetUnitTargetGUID());
    // don't clear a healer's target, dps assist puts it right back and the two eat every tick it could heal in
    if (TargetsByRule(bot))
        units.target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();

    if (TargetsByRule(bot) || bot->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
        units.victim = bot->GetVictim();

    return units;
}

uint8 GetSgHoldDue(PlayerbotAI* botAI)
{
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    SgBotState const* bs = st ? BotOf(*st, bot) : nullptr;
    if (!bs || !bot->IsAlive())
        return 0;

    auto const [victim, target, autoRepeat, shot] = GetSgHoldUnits(botAI);
    auto const offTomb = [](Unit* unit) { return unit && unit->GetEntry() != NPC_SG_ICE_TOMB; };
    uint8 due = 0;
    if (bs->buffetTomb && (offTomb(victim) || offTomb(target) || (autoRepeat && !shot) || offTomb(shot)))
        due |= SG_HOLD_ALL;

    bool const restrained = st->brake.count(bot->GetGUID()) || OnFlank(*st, bot) || bs->chilled;
    if (restrained && (victim == boss || target == boss || shot == boss))
        due |= SG_HOLD_HER;

    if (bs->unchainedHeld && bot->IsNonMeleeSpellCast(false, false, true))
        due |= SG_HOLD_CAST;

    Guardian* pet = bot->GetGuardianPet();
    if (IsSgTombStop(botAI, victim, SgTombAim::Swing) || IsSgTombStop(botAI, target, SgTombAim::Target) ||
        IsSgTombStop(botAI, shot, SgTombAim::Shot) || IsSgPetTombStop(botAI, pet))
        due |= SG_HOLD_TOMB;

    return due;
}

bool IsSgTombStop(PlayerbotAI* botAI, Unit* unit, SgTombAim aim)
{
    if (!unit || unit->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, unit->GetGUID()) : nullptr;
    if (!tomb || !TombHeld(*st, *tomb))
        return false;

    if (!tomb->air)
        return unit->GetHealthPct() <= HeldTombFloorPct(*st, unit->GetMap(), *tomb);

    Player* bot = botAI->GetBot();
    switch (aim)
    {
        case SgTombAim::Shot:
            return SgSwingStops(botAI, bot, unit, true);
        case SgTombAim::Swing:
            return SgSwingStops(botAI, bot, unit, false);
        case SgTombAim::Target:
            return !SgTombOpen(*st, *tomb) && (bot->IsWithinMeleeRange(unit) || !CastsLead(*st, bot));
    }

    return false;
}

bool IsSgPetTombStop(PlayerbotAI* botAI, Unit* pet)
{
    Unit* victim = pet ? pet->GetVictim() : nullptr;
    if (!victim || victim->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, victim->GetGUID()) : nullptr;
    if (!tomb || !TombHeld(*st, *tomb))
        return false;

    if (!tomb->air)
        return victim->GetHealthPct() <= HeldTombFloorPct(*st, victim->GetMap(), *tomb);

    return SgSwingStops(botAI, pet, victim, false);
}

bool IsSgBurstTomb(PlayerbotAI* botAI, Unit* unit)
{
    if (!unit || unit->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, unit->GetGUID()) : nullptr;
    return tomb && tomb->air && (!TombHeld(*st, *tomb) || SgTombSparePct(*st, *tomb) > AIR_BURST_SPARE_PCT);
}

bool IsSgOnHeldTomb(PlayerbotAI* botAI)
{
    Unit* target = botAI->GetAiObjectContext()->GetValue<Unit*>("current target")->Get();
    if (!target || target->GetEntry() != NPC_SG_ICE_TOMB)
        return false;

    SgState const* st = LiveStateOf(botAI);
    TombInfo const* tomb = st ? FindTomb(*st, target->GetGUID()) : nullptr;
    return tomb && TombHeld(*st, *tomb);
}

void GetSgHeldTombs(PlayerbotAI* botAI, std::vector<SgHeldTomb>& out)
{
    out.clear();
    SgState const* st = LiveStateOf(botAI);
    if (st)
        HeldTombsOf(*st, botAI->GetBot()->GetMap(), out);
}

bool GetSgTombAoe(PlayerbotAI* botAI, uint32& spellId, Position& at)
{
    spellId = 0;
    Creature* boss = nullptr;
    SgState const* st = LiveStateOf(botAI, &boss);
    Player* bot = botAI->GetBot();
    if (!st || !IsRaidDpsBot(bot) || (!PlayerbotAI::IsRanged(bot) && bot->getClass() != CLASS_DEATH_KNIGHT) ||
        IsTombed(bot) || bot->isMoving() || bot->IsNonMeleeSpellCast(false, false, true))
        return false;

    SgBotState const* bs = BotOf(*st, bot);
    if (bs && (bs->unchainedHeld || bs->buffetTomb))
        return false;

    std::vector<Position> tombs;
    float sumX = 0.0f;
    float sumY = 0.0f;
    float sumZ = 0.0f;
    for (TombInfo const& tomb : st->tombs)
        if (tomb.air && TombUnit(bot, tomb))
        {
            tombs.push_back(tomb.pos);
            sumX += tomb.pos.GetPositionX();
            sumY += tomb.pos.GetPositionY();
            sumZ += tomb.pos.GetPositionZ();
        }

    if (tombs.size() < TOMB_AOE_MIN)
        return false;

    SpellInfo const* info = nullptr;
    for (char const* name : TOMB_AOE_SPELLS)
    {
        uint32 const id = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", name)->Get();
        info = id && !bot->GetSpellHistory()->HasCooldown(id) ? sSpellMgr->GetSpellInfo(id) : nullptr;
        if (info)
        {
            spellId = id;
            break;
        }
    }

    if (!info)
        return false;

    float const count = static_cast<float>(tombs.size());
    Position const centre(sumX / count, sumY / count, sumZ / count);
    float const dx = bot->GetPositionX() - centre.GetPositionX();
    float const dy = bot->GetPositionY() - centre.GetPositionY();
    float const away = std::max(std::hypot(dx, dy), 0.001f);
    float const radius = SgSpellRadius(info, bot);

    std::vector<SgHeldTomb> held;
    HeldTombsOf(*st, bot->GetMap(), held);
    Creature* const spared = boss && IsSgRestrained(botAI) ? boss : nullptr;

    for (uint8 step = 0; step <= TOMB_AOE_STEPS; ++step)
    {
        float const shift = std::min(static_cast<float>(step) * TOMB_AOE_STEP, away);
        Position const point(centre.GetPositionX() + dx / away * shift, centre.GetPositionY() + dy / away * shift,
                             centre.GetPositionZ());
        size_t reached = 0;
        bool clear = true;
        for (Position const& tomb : tombs)
        {
            float const gap = tomb.GetExactDist2d(point);
            clear = clear && gap >= TOMB_AOE_CLEAR;
            reached += gap <= radius + SG_TOMB_REACH ? 1 : 0;
        }

        if (!clear || reached < TOMB_AOE_MIN || SgSplashesHeldTomb(held, info, point, radius) ||
            !SgAirAoeFits(botAI, info, point) || (spared && spared->IsWithinDist3d(&point, radius)) ||
            !bot->IsWithinLOS(point.GetPositionX(), point.GetPositionY(), point.GetPositionZ(),
                              VMAP::ModelIgnoreFlags::M2, LINEOFSIGHT_ALL_CHECKS) ||
            !botAI->CanCastSpell(spellId, point.GetPositionX(), point.GetPositionY(), point.GetPositionZ()))
            continue;

        at = point;
        return true;
    }

    return false;
}

void CutFlooredTombCasts(SgState const& st, std::vector<Player*> const& members)
{
    if (st.tombs.empty() || members.empty())
        return;

    std::vector<SgHeldTomb> held;
    HeldTombsOf(st, members.front()->GetMap(), held);
    if (held.empty())
        return;

    for (Player* member : members)
    {
        PlayerbotAI* ai = IsDutyBot(member) ? GET_PLAYERBOT_AI(member) : nullptr;
        if (!ai)
            continue;

        Spell* spell = member->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        bool const precast = spell && spell->getState() == SPELL_STATE_PREPARING;
        if (!precast)
            spell = member->GetCurrentSpell(CURRENT_CHANNELED_SPELL);

        if (!spell)
            continue;

        ObjectGuid const targetGuid = spell->m_targets.GetUnitTargetGUID();
        TombInfo const* tomb = targetGuid ? FindTomb(st, targetGuid) : nullptr;
        if (tomb && !tomb->air && TombHeld(st, *tomb))
        {
            Creature* target = ObjectAccessor::GetCreature(*member, targetGuid);
            if (target && target->GetHealthPct() <= HeldTombFloorPct(st, target->GetMap(), *tomb))
                ai->RequestSpellInterrupt();

            continue;
        }

        if (!tomb && SplashesFlooredTomb(held, spell, member))
            ai->RequestSpellInterrupt();
    }
}
}
