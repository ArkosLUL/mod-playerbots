/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "NaxxScripts.h"

#include "AreaDefines.h"
#include "NaxxDefinitions.h"
#include "RaidObs.h"

void AddSC_NaxxFourHorsemenBotScripts();

void AddSC_NaxxramasBotScripts()
{
    AddSC_NaxxFourHorsemenBotScripts();

    RaidObs::NameBossStates(MAP_NAXXRAMAS, {
        {NAXX_BOSS_PATCHWERK, "patchwerk"},
        {NAXX_BOSS_GROBBULUS, "grobbulus"},
        {NAXX_BOSS_GLUTH, "gluth"},
        {NAXX_BOSS_NOTH, "noth-the-plaguebringer"},
        {NAXX_BOSS_HEIGAN, "heigan-the-unclean"},
        {NAXX_BOSS_LOATHEB, "loatheb"},
        {NAXX_BOSS_ANUB, "anub-rekhan"},
        {NAXX_BOSS_FAERLINA, "grand-widow-faerlina"},
        {NAXX_BOSS_MAEXXNA, "maexxna"},
        {NAXX_BOSS_THADDIUS, "thaddius"},
        {NAXX_BOSS_RAZUVIOUS, "instructor-razuvious"},
        {NAXX_BOSS_GOTHIK, "gothik-the-harvester"},
        {NAXX_BOSS_HORSEMAN, "four-horsemen"},
        {NAXX_BOSS_SAPPHIRON, "sapphiron"},
        {NAXX_BOSS_KELTHUZAD, "kel-thuzad"},
    });
}
