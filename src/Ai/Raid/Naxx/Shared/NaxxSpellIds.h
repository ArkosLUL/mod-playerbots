/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_NAXXSPELLIDS_H
#define PLAYERBOTS_NAXXSPELLIDS_H

#include <initializer_list>

#include "PlayerbotAI.h"

// use src/server/scripts/Northrend/Naxxramas/naxxramas.h for CreatureId, NaxxramasSay, NaxxramasEvent, NaxxramasMisc
namespace NaxxSpellIds
{
    inline bool HasAnyAura(Unit* unit, std::initializer_list<uint32> spellIds)
    {
        if (!unit)
        {
            return false;
        }

        for (uint32 spellId : spellIds)
        {
            if (unit->HasAura(spellId))
            {
                return true;
            }
        }
        return false;
    }

    inline Aura* GetAnyAura(Unit* unit, std::initializer_list<uint32> spellIds)
    {
        if (!unit)
        {
            return nullptr;
        }

        for (uint32 spellId : spellIds)
        {
            if (Aura* aura = unit->GetAura(spellId))
            {
                return aura;
            }
        }
        return nullptr;
    }

    inline bool MatchesAnySpellId(SpellInfo const* info, std::initializer_list<uint32> spellIds)
    {
        if (!info)
        {
            return false;
        }

        for (uint32 spellId : spellIds)
        {
            if (info->Id == spellId)
            {
                return true;
            }
        }
        return false;
    }
}  // namespace NaxxSpellIds

#endif
