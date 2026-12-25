/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NothBossHelper.h"

#include <algorithm>
#include <cmath>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#include "Group.h"
#include "NaxxSpellIds.h"
#include "NothSpellIds.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "Timer.h"

namespace NaxxNoth
{
bool CanDispelCurse(PlayerbotAI* botAI, Player* bot)
{
    if (!bot || !bot->IsAlive())
    {
        return false;
    }

    switch (bot->getClass())
    {
        case CLASS_MAGE:
        case CLASS_DRUID:
            return botAI->CanCastSpell("remove curse", bot);
        case CLASS_SHAMAN:
            return botAI->CanCastSpell("cleanse spirit", bot);
        default:
            return false;
    }
}

bool IsCurseDispeller(Player* member)
{
    PlayerbotAI* memberAI = member && member->IsAlive() ? GET_PLAYERBOT_AI(member) : nullptr;
    if (!memberAI)
    {
        return false;
    }

    std::string spell;
    switch (member->getClass())
    {
        case CLASS_MAGE:
        case CLASS_DRUID:
            spell = "remove curse";
            break;
        case CLASS_SHAMAN:
            spell = "cleanse spirit";
            break;
        default:
            return false;
    }
    return memberAI->GetAiObjectContext()->GetValue<uint32>("spell id", spell)->Get() != 0;
}
}  // namespace NaxxNoth

bool NothBossHelper::UpdateBossAI()
{
    _unit = ObjectAccessor::GetUnit(*bot, _unitGuid);
    if (!bot->IsInCombat())
    {
        Reset();
    }
    if (_unitGuid && (!_unit || !_unit->IsAlive()))
    {
        Reset();
    }
    if (!_unit)
    {
        _unit = AI_VALUE2(Unit*, "find target", "noth the plaguebringer");
        _unitGuid = _unit ? _unit->GetGUID() : ObjectGuid::Empty;
    }
    if (!_unit)
    {
        _state = nullptr;
        return false;
    }

    _state = &PhaseStateFor(_unit);

    uint32 now = getMSTime();
    bool balcony = _unit->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

    if (!_state->phaseKnown || getMSTimeDiff(_state->lastSeenMs, now) > StaleStateMs)
    {
        // First look at this Noth, or nobody has watched him for long enough that the old clock
        // says nothing about the phase running now.
        _state->phaseKnown = true;
        _state->balcony = balcony;
        _state->phaseStartMs = now;
        _state->crippleMs = 0;
        // Only a pull anchors the ground clock. Bots arriving later inherit whatever anchor
        // somebody else established, and fall back to watching for Cripple if there is none.
        _state->synced = !balcony && _unit->GetHealthPct() > 99.0f;
    }
    else if (balcony != _state->balcony)
    {
        _state->balcony = balcony;
        _state->phaseStartMs = now;
        _state->crippleMs = 0;
        _state->synced = true;
    }
    _state->lastSeenMs = now;

    if (!balcony && IsCastingCripple())
    {
        _state->crippleMs = now;
    }
    return true;
}

bool NothBossHelper::IsBlinkWindow() const
{
    if (!_state || !Is25Man() || IsBalconyPhase())
    {
        return false;
    }

    uint32 now = getMSTime();
    if (_state->crippleMs && getMSTimeDiff(_state->crippleMs, now) < BlinkWindowMs)
    {
        return true;
    }

    // Blink itself is cast triggered and instant, so it is never observable - the timer is the
    // only thing that catches the reset before the raid has already pulled the boss off the tank.
    if (!_state->synced)
    {
        return false;
    }

    uint32 elapsed = getMSTimeDiff(_state->phaseStartMs, now) + BlinkLeadMs;
    if (elapsed < FirstBlinkMs)
    {
        return false;
    }
    return (elapsed - FirstBlinkMs) % BlinkPeriodMs < BlinkLeadMs + BlinkWindowMs;
}

bool NothBossHelper::HasCurse(Unit* member) const
{
    if (!_unit || !member)
    {
        return false;
    }

    Unit::VisibleAuraMap const* auras = member->GetVisibleAuras();
    if (!auras)
    {
        return false;
    }

    for (auto const& slot : *auras)
    {
        AuraApplication* application = slot.second;
        if (!application)
        {
            continue;
        }
        Aura* aura = application->GetBase();
        if (!aura || aura->IsRemoved() || aura->GetCasterGUID() != _unit->GetGUID())
        {
            continue;
        }
        // Matching the dispel type rather than a spell id keeps this working in 25-man, where the
        // curse is a different DBC entry.
        SpellInfo const* info = aura->GetSpellInfo();
        if (info && info->Dispel == DISPEL_CURSE)
        {
            return true;
        }
    }
    return false;
}

std::vector<Player*> NothBossHelper::GetCursedMembers() const
{
    std::vector<Player*> cursed;
    std::vector<Player*> healers;
    std::vector<Player*> others;

    Group* group = bot->GetGroup();
    if (!group)
    {
        return cursed;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || !member->IsAlive() || !HasCurse(member))
        {
            continue;
        }
        if (PlayerbotAI::IsTank(member))
        {
            cursed.push_back(member);
        }
        else if (PlayerbotAI::IsHeal(member))
        {
            healers.push_back(member);
        }
        else
        {
            others.push_back(member);
        }
    }

    cursed.insert(cursed.end(), healers.begin(), healers.end());
    cursed.insert(cursed.end(), others.begin(), others.end());
    return cursed;
}

Player* NothBossHelper::GetAliveAssistTank() const
{
    Group* group = bot->GetGroup();
    if (!group)
    {
        return nullptr;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && PlayerbotAI::IsAssistTank(member))
        {
            return member;
        }
    }
    return nullptr;
}

Player* NothBossHelper::GetAliveAddTank() const
{
    if (Player* assist = GetAliveAssistTank())
    {
        return assist;
    }

    Group* group = bot->GetGroup();
    if (!group)
    {
        return nullptr;
    }

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (member && member->IsAlive() && PlayerbotAI::IsMainTank(member))
        {
            return member;
        }
    }
    return nullptr;
}

void NothBossHelper::ClampToRoom(float& x, float& y) const
{
    x = std::clamp(x, ROOM_MIN_X, ROOM_MAX_X);
    y = std::clamp(y, ROOM_MIN_Y, ROOM_MAX_Y);

    float dx = x - center.first;
    float dy = y - center.second;
    float r = std::sqrt(dx * dx + dy * dy);
    if (r > ROOM_MAX_RADIUS)
    {
        x = center.first + dx / r * ROOM_MAX_RADIUS;
        y = center.second + dy / r * ROOM_MAX_RADIUS;
    }
}

NothBossHelper::PhaseState& NothBossHelper::PhaseStateFor(Unit* boss)
{
    // Instances update on parallel map threads, so the container lookup needs guarding. The state
    // itself is only ever touched by the map thread that owns the instance, and unordered_map
    // nodes keep their address across rehashes.
    static std::mutex mutex;
    static std::unordered_map<uint32, PhaseState> states;

    std::lock_guard<std::mutex> guard(mutex);
    PhaseState& state = states[boss->GetInstanceId()];
    if (state.bossGuid != boss->GetGUID())
    {
        state = PhaseState();
        state.bossGuid = boss->GetGUID();
    }
    return state;
}

bool NothBossHelper::IsAddOfEntry(Unit* unit, uint32 entry, char const* name) const
{
    Creature* creature = unit ? unit->ToCreature() : nullptr;
    if (!creature)
    {
        return false;
    }

    switch (creature->GetEntry())
    {
        case NaxxSpellIds::NothPlaguedWarriorEntry:
        case NaxxSpellIds::NothPlaguedChampionEntry:
        case NaxxSpellIds::NothPlaguedGuardianEntry:
            return creature->GetEntry() == entry;
        default:
            // Reskinned spawns keep the name even when the entry does not. Only anything that is
            // not already a known add pays for the compare - up to a dozen of them are alive at
            // once on the third balcony.
            return botAI->EqualLowercaseName(creature->GetName(), name);
    }
}

bool NothBossHelper::IsCastingCripple() const
{
    Spell* spell = _unit->GetCurrentSpell(CURRENT_GENERIC_SPELL);
    if (!spell)
    {
        spell = _unit->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
    }
    if (!spell)
    {
        return false;
    }

    SpellInfo const* info = spell->GetSpellInfo();
    if (NaxxSpellIds::MatchesAnySpellId(info, {NaxxSpellIds::Cripple}))
    {
        return true;
    }
    return info && info->SpellName[LOCALE_enUS] &&
           botAI->EqualLowercaseName(info->SpellName[LOCALE_enUS], "cripple");
}

void NothBossHelper::Reset()
{
    _unit = nullptr;
    _unitGuid.Clear();
    _state = nullptr;
}
