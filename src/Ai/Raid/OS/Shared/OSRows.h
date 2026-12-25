/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_OSROWS_H
#define _PLAYERBOT_OSROWS_H

#include "AttackAction.h"
#include "MovementActions.h"
#include "Multiplier.h"
#include "OSGeometry.h"
#include "Player.h"
#include "PlayerbotAI.h"
#include "RaidDirectTargeting.h"
#include "RaidEncounter.h"
#include "RaidRedirectThreat.h"
#include "RaidSplash.h"
#include "Trigger.h"

#include <functional>
#include <optional>
#include <string>
#include <utility>

class GameObject;

namespace ObsidianSanctum
{
struct Stand
{
    Point at;
    float tolerance = CORRIDOR_ARRIVAL_TOLERANCE;
    bool forced = false;
    std::optional<float> z;
};

using RowTrigger = std::function<Trigger*(PlayerbotAI*, std::string const&)>;
using RowAction = std::function<Action*(PlayerbotAI*, std::string const&)>;

class OsRows
{
public:
    explicit OsRows(EncounterBuilder& builder) : _builder(builder) {}

    void Node(std::string const& trigger, RowTrigger makeTrigger, std::string const& action, RowAction makeAction,
              float priority, EncounterRow flag = EncounterRow::Plain)
    {
        _builder.Node(
            trigger, [=](PlayerbotAI* botAI) { return makeTrigger(botAI, trigger); }, action,
            [=](PlayerbotAI* botAI) { return makeAction(botAI, action); }, priority, flag);
    }

private:
    EncounterBuilder& _builder;
};

template <bool (*Holds)(Player*)>
bool Rule(PlayerbotAI* botAI)
{
    return Holds(botAI->GetBot());
}

bool ResolveStand(Player* bot, Stand const& stand, float& x, float& y, float& z);
PlayerbotAI* AiOf(Player* bot);
Unit* CurrentTargetOf(Player* bot);

class OsVeto : public Multiplier
{
public:
    using Vetoes = bool (*)(Player*, Action*, RaidSplashCache&);

    OsVeto(PlayerbotAI* botAI, char const* name, Vetoes vetoes) : Multiplier(botAI, name), _vetoes(vetoes) {}
    float GetValue(Action* action) override { return _vetoes(bot, action, _splash) ? 0.0f : 1.0f; }

private:
    Vetoes _vetoes;
    RaidSplashCache _splash;
};

class OsRowTrigger : public Trigger
{
public:
    using Due = std::function<bool(Player*)>;

    OsRowTrigger(PlayerbotAI* botAI, std::string const& name, Due due) : Trigger(botAI, name), _due(std::move(due)) {}
    bool IsActive() override { return _due(bot); }

private:
    Due _due;
};

class OsPickTrigger : public Trigger
{
public:
    using Pick = std::function<Unit*(Player*)>;

    OsPickTrigger(PlayerbotAI* botAI, std::string const& name, Pick pick) : Trigger(botAI, name), _pick(std::move(pick))
    {
    }
    bool IsActive() override;

private:
    Pick _pick;
};

class OsDoAction : public Action
{
public:
    using Act = std::function<bool(Player*)>;

    OsDoAction(PlayerbotAI* botAI, std::string const& name, Act act) : Action(botAI, name), _act(std::move(act)) {}
    bool Execute(Event /*event*/) override { return _act(bot); }

private:
    Act _act;
};

template <class Base>
class OsWalker : public Base
{
public:
    using Base::Base;

    bool Go(Stand const& stand)
    {
        Player* const bot = this->bot;
        if (bot->GetExactDist2d(stand.at.x, stand.at.y) <= stand.tolerance)
            return false;

        if (stand.forced && bot->IsMovementPreventedByCasting())
            bot->InterruptNonMeleeSpells(true);

        float x, y, z;
        MovementPriority const priority =
            stand.forced ? MovementPriority::MOVEMENT_FORCED : MovementPriority::MOVEMENT_COMBAT;
        return ResolveStand(bot, stand, x, y, z) &&
               this->MoveTo(bot->GetMapId(), x, y, z, false, false, false, false, priority, true);
    }
};

class OsMoveAction : public OsWalker<MovementAction>
{
public:
    using Where = std::function<std::optional<Stand>(Player*)>;

    OsMoveAction(PlayerbotAI* botAI, std::string const& name, Where where)
        : OsWalker(botAI, name), _where(std::move(where)) {}
    bool Execute(Event event) override;

private:
    Where _where;
};

class OsPortalAction : public MovementAction
{
public:
    using Portal = std::function<GameObject*(Player*)>;
    using InReach = bool (*)(Player*, GameObject*);

    OsPortalAction(PlayerbotAI* botAI, std::string const& name, Portal portal, InReach inReach)
        : MovementAction(botAI, name), _portal(std::move(portal)), _inReach(inReach) {}
    bool Execute(Event event) override;

private:
    Portal _portal;
    InReach _inReach;
};

class OsTankAction : public OsWalker<AttackAction>
{
public:
    using Hold = std::function<bool(OsTankAction&, Player*)>;

    OsTankAction(PlayerbotAI* botAI, std::string const& name, Hold hold)
        : OsWalker(botAI, name), _hold(std::move(hold)) {}
    bool Execute(Event /*event*/) override { return _hold(*this, bot); }

    using AttackAction::Attack;
    void Face(Unit* target);
    void Leave(Unit* target);
    bool StandStill();

private:
    Hold _hold;
};

class OsPickAction : public RaidDirectAttackAction
{
public:
    using Pick = OsPickTrigger::Pick;
    using After = void (*)(Player*, Unit*);

    OsPickAction(PlayerbotAI* botAI, std::string const& name, Pick pick, After after)
        : RaidDirectAttackAction(botAI, name), _pick(std::move(pick)), _after(after) {}
    bool Execute(Event event) override;

private:
    Pick _pick;
    After _after;
};

class OsRedirectAction : public RaidRedirectThreatAction
{
public:
    using Tank = Player* (*)(Player*);
    using Dump = Unit* (*)(Player*);

    OsRedirectAction(PlayerbotAI* botAI, std::string const& name, Tank tank, Dump dump)
        : RaidRedirectThreatAction(botAI, name), _tank(tank), _dump(dump) {}

protected:
    Player* GetRedirectTank() override { return _tank(bot); }
    Unit* GetThreatDumpTarget() override { return _dump(bot); }

private:
    Tank _tank;
    Dump _dump;
};

template <class Decide>
RowTrigger When(Decide decide)
{
    return [decide](PlayerbotAI* botAI, std::string const& name)
    { return new OsRowTrigger(botAI, name, [decide](Player* bot) { return static_cast<bool>(decide(bot)); }); };
}

inline RowTrigger WhenOffPick(OsPickTrigger::Pick pick)
{
    return [pick](PlayerbotAI* botAI, std::string const& name) { return new OsPickTrigger(botAI, name, pick); };
}

template <class Made, class... Args>
RowAction MakeRow(Args... args)
{
    return [=](PlayerbotAI* botAI, std::string const& name) { return new Made(botAI, name, args...); };
}

using Button = uint32 (*)(Player* bot, char const* note);

inline RowTrigger WhenReady(Button button)
{
    return When([button](Player* bot) { return button(bot, nullptr) != 0; });
}

inline RowAction Do(OsDoAction::Act act) { return MakeRow<OsDoAction>(act); }
inline RowAction Press(Button button, char const* note)
{
    return Do(
        [=](Player* bot)
        {
            uint32 const spellId = button(bot, note);
            return spellId && AiOf(bot)->CastSpell(spellId, bot);
        });
}
template <class Target, class Spell>
RowAction Cast(Spell spell, Target target)
{
    return Do(
        [=](Player* bot)
        {
            Unit* unit = target(bot);
            return unit && AiOf(bot)->CastSpell(spell, unit);
        });
}
inline Unit* Self(Player* bot) { return bot; }
inline RowAction MoveTo(OsMoveAction::Where where) { return MakeRow<OsMoveAction>(where); }
inline RowAction Tank(OsTankAction::Hold hold) { return MakeRow<OsTankAction>(hold); }
inline RowAction Redirect(OsRedirectAction::Tank tank, OsRedirectAction::Dump dump)
{
    return MakeRow<OsRedirectAction>(tank, dump);
}
inline RowAction AttackPick(OsPickAction::Pick pick, OsPickAction::After after = nullptr)
{
    return MakeRow<OsPickAction>(pick, after);
}
inline RowAction UsePortal(OsPortalAction::Portal portal, OsPortalAction::InReach inReach)
{
    return MakeRow<OsPortalAction>(portal, inReach);
}
}

#endif
