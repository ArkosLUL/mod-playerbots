/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef PLAYERBOTS_RSDATA_H
#define PLAYERBOTS_RSDATA_H

enum CreatureIdsRS
{
    NPC_BALTHARUS_THE_WARBORN           = 39751,
    NPC_BALTHARUS_THE_WARBORN_CLONE     = 39899,

    NPC_SAVIANA_RAGEFIRE                = 39747,

    NPC_GENERAL_ZARITHRIAN              = 39746,
    NPC_ONYX_FLAMECALLER                = 39814,

    NPC_CHARSCALE_INVOKER               = 40417,
    NPC_CHARSCALE_INVOKER_H             = 40418,
    NPC_CHARSCALE_ASSAULTER             = 40419,
    NPC_CHARSCALE_ASSAULTER_H           = 40420,
    NPC_CHARSCALE_ELITE                 = 40421,
    NPC_CHARSCALE_ELITE_H               = 40422,
    NPC_CHARSCALE_COMMANDER             = 40423,
    NPC_CHARSCALE_COMMANDER_H           = 40424,

    NPC_HALION                          = 39863,
    NPC_TWILIGHT_HALION                 = 40142,
    NPC_METEOR_STRIKE_MARK              = 40029,
    NPC_METEOR_STRIKE_ARM_FIRST         = 40041,
    NPC_METEOR_STRIKE_ARM_LAST          = 40044,
    NPC_METEOR_STRIKE_FLAME             = 40055,
    NPC_COMBUSTION                      = 40001,
    NPC_LIVING_INFERNO                  = 40681,
    NPC_LIVING_EMBER                    = 40683,
    NPC_CONSUMPTION                     = 40135
};

enum GameObjectIdsRS
{
    GO_HALION_PORTAL_MIDDLE             = 202794,
    GO_HALION_PORTAL_ENTER              = 202795,
    GO_HALION_PORTAL_LEAVE              = 202796
};

enum SpellIdsRS
{
    SPELL_ENERVATING_BRAND              = 74502,

    SPELL_CONFLAGRATION                 = 74452,
    SPELL_FLAME_BEACON                  = 74453,

    RS_SPELL_TAUNT_WARRIOR              = 355,
    RS_SPELL_TAUNT_PALADIN              = 62124,
    RS_SPELL_TAUNT_DK                   = 56222,
    RS_SPELL_TAUNT_DRUID                = 6795,
    RS_SPELL_PAIN_SUPPRESION            = 69910,

    SPELL_FLAME_BREATH                  = 74525,

    SPELL_FIERY_COMBUSTION              = 74562,
    SPELL_MARK_OF_COMBUSTION            = 74567,

    SPELL_TWILIGHT_REALM                = 74807,
    SPELL_DARK_BREATH                   = 74806,
    SPELL_SOUL_CONSUMPTION              = 74792,
    SPELL_MARK_OF_CONSUMPTION           = 74795,
    SPELL_TWILIGHT_PULSE_PERIODIC       = 78861,
    SPELL_AWAKEN_FLAMES                 = 75889,
    SPELL_HALION_SCALE                  = 70507
};

#endif
