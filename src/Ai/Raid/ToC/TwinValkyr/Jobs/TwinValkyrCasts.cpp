/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "TwinValkyrCasts.h"

#include <algorithm>
#include <string_view>

#include "AiObjectContext.h"
#include "BossAuraTriggers.h"
#include "Pet.h"
#include "RaidDefensive.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TwinValkyrEssence.h"
#include "TwinValkyrState.h"

namespace ToCTwinValkyr
{
namespace
{
constexpr float COVER_LEAD_S = 2.0f;
constexpr float COVER_REACH = 4.0f;
constexpr std::size_t COVER_MIN_STACK = 3;
constexpr float SACRIFICE_MIN_PCT = 50.0f;
constexpr uint32 SPELL_AURA_MASTERY = 31821;
constexpr uint32 SPELL_DIVINE_SACRIFICE = 64205;
constexpr uint32 SPELL_DIVINE_GUARDIAN = 70940;

struct Interrupt
{
    uint8 playerClass;
    char const* spell;
    float range = 0.0f;
};

constexpr std::array<Interrupt, 7> INTERRUPTS = {{{CLASS_ROGUE, "kick"},
                                                  {CLASS_WARRIOR, "pummel"},
                                                  {CLASS_WARRIOR, "shield bash"},
                                                  {CLASS_DEATH_KNIGHT, "mind freeze"},
                                                  {CLASS_MAGE, "counterspell", 30.0f},
                                                  {CLASS_SHAMAN, "wind shear", 25.0f},
                                                  {CLASS_WARLOCK, "spell lock", 30.0f}}};

char const* ReadyInterrupt(Player* bot, Unit* twin)
{
    PlayerbotAI* botAI = AiOf(bot);
    if (!botAI || !bot->IsAlive())
        return nullptr;

    if (bot->getClass() == CLASS_WARLOCK && !(bot->GetPet() && bot->GetPet()->IsAlive()))
        return nullptr;

    for (Interrupt const& interrupt : INTERRUPTS)
    {
        if (interrupt.playerClass != bot->getClass() ||
            !(interrupt.range > 0.0f ? bot->IsWithinCombatRange(twin, interrupt.range) : bot->IsWithinMeleeRange(twin)))
            continue;

        uint32 const spellId = botAI->GetAiObjectContext()->GetValue<uint32>("spell id", interrupt.spell)->Get();
        SpellInfo const* info = spellId ? sSpellMgr->GetSpellInfo(spellId) : nullptr;
        if (info && !bot->GetSpellHistory()->HasCooldown(spellId) && ToCCanPayFor(bot, info) &&
            botAI->CanCastSpell(spellId, twin))
            return interrupt.spell;
    }

    return nullptr;
}

bool ReachesStack(TwinOrb const& orb, std::vector<Point> const& stack)
{
    std::optional<TwinValkyrSoakPlanner::Path> const path = PathOf(orb);
    if (stack.empty() || !path)
        return false;

    Point const last = path->At(std::min(path->length, orb.speed * COVER_LEAD_S));
    auto const hit = std::ranges::count_if(
        stack, [&](Point member) { return TwinValkyrSoakPlanner::SegmentGap(member, orb.at, last) <= COVER_REACH; });
    return static_cast<std::size_t>(hit) >= std::min(COVER_MIN_STACK, stack.size());
}

bool HoldsResistAura(Player* bot, TwinColour orbs)
{
    uint32 const aura =
        orbs == TwinColour::Light ? SPELL_FIRE_RESISTANCE_AURA_RANK_1 : SPELL_SHADOW_RESISTANCE_AURA_RANK_1;
    return bot->GetAuraOfRankedSpell(aura, bot->GetGUID()) != nullptr;
}

bool SacrificeUp(Player* member)
{
    return member->HasAura(SPELL_DIVINE_GUARDIAN) || member->HasAura(SPELL_DIVINE_SACRIFICE);
}

bool SacrificeReady(Player* member)
{
    return member->getClass() == CLASS_PALADIN && AiOf(member) && member->HasSpell(SPELL_DIVINE_SACRIFICE) &&
           !member->GetSpellHistory()->HasCooldown(SPELL_DIVINE_SACRIFICE) && RaidHasDivineGuardian(member) &&
           member->GetHealthPct() >= SACRIFICE_MIN_PCT;
}

bool SacrificeTurn(Player* bot)
{
    std::vector<Player*> const fighters = ToCFighters(bot);
    return std::ranges::none_of(fighters, &SacrificeUp) &&
           bot == Lowest(fighters, &SacrificeReady, [](Player* member) { return member->GetGUID(); });
}
}

bool InterruptsPact(Player* bot)
{
    TwinFight const& fight = FightOf(bot);
    Unit* twin = TwinOf(bot, fight.pact);
    if (!twin || TwinOf(bot, fight.shield))
        return false;

    if (!ReadyInterrupt(bot, twin))
    {
        NoteDerived(bot, "tv.interrupt", "none");
        return false;
    }

    auto const readyBefore = [&](Player* member)
    {
        return member->GetGUID() < bot->GetGUID() && ReadyInterrupt(member, twin) &&
               !MustSwap(member, WantOf(member), true);
    };
    bool const duty =
        !MustSwap(bot, NotedWant(bot), true) && std::ranges::none_of(LivingRaiders(bot), readyBefore);
    NoteDerived(bot, "tv.interrupt", duty ? "duty" : "standby");
    return duty;
}

bool InterruptPact(Player* bot)
{
    Unit* twin = TwinOf(bot, FightOf(bot).pact);
    char const* interrupt = twin ? ReadyInterrupt(bot, twin) : nullptr;
    return interrupt && AiOf(bot)->CastSpell(interrupt, twin);
}

void UpdateOrbCover(TwinValkyrState& state)
{
    TwinFight& fight = state.fight;
    TwinColour const harmful = OtherColour(fight.pull.raid);
    auto const soaksIt = [&](TwinAlly const& ally)
    { return ally.essence == harmful && std::ranges::find(fight.soakers, ally.guid) != fight.soakers.end(); };
    bool const covered = fight.vortex == TwinColour::None && std::ranges::any_of(fight.allies, soaksIt);
    fight.coverDue = TwinColour::None;
    state.cover = fight.pull.engaged && !covered ? harmful : TwinColour::None;
    if (state.cover.Get() == TwinColour::None)
        return;

    std::vector<Point> stack;
    for (TwinAlly const& ally : fight.allies)
        if (auto const stand = fight.stands.find(ally.guid);
            stand != fight.stands.end() && stand->second.role == TwinStandRole::Stack)
            stack.push_back(ally.at);

    if (std::ranges::any_of(fight.orbs, [&](TwinOrb const& orb)
                            { return orb.colour == harmful && ReachesStack(orb, stack); }))
        fight.coverDue = harmful;
}

char const* OrbCoverSpell(Player* bot)
{
    TwinColour const due = FightOf(bot).coverDue;
    if (due == TwinColour::None || bot->getClass() != CLASS_PALADIN || !bot->IsAlive())
        return nullptr;

    if (HoldsResistAura(bot, due) && !bot->HasAura(SPELL_AURA_MASTERY) && AiOf(bot)->CanCastSpell("aura mastery", bot))
        return "aura mastery";

    return SacrificeTurn(bot) && AiOf(bot)->CanCastSpell("divine sacrifice", bot) ? "divine sacrifice" : nullptr;
}

bool CastOrbCover(Player* bot)
{
    char const* spell = OrbCoverSpell(bot);
    if (!spell)
        return false;

    bot->InterruptNonMeleeSpells(false);
    if (!AiOf(bot)->CastSpell(spell, bot))
        return false;

    if (std::string_view(spell) == "divine sacrifice")
        FinishRaidCover(AiOf(bot), RaidCover::DivineSacrifice);

    return true;
}
}
