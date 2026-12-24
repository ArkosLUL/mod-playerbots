# Lane b-halion: Halion rebuilt to the settled play

Builds the 31 rows of `tactics/halion.md` for 10N/25N/10H/25H on one code path, with every `hal.*` cheat
and the server script that applied them gone. What lasts is in `docs/raids/ruby-sanctum/halion.md`; this
file holds what a reviewer should weigh, what is missing and what the closeout gets. `row n` is a row of
the tactic table.

## How the code is laid out

`src/Ai/Raid/RS/Halion/` in the boss folder shape. The definition's tick refreshes one shared state every
100 ms (`State/HalionTick.cpp`, the order of the jobs is there), then plans the ticking bot's own walk.

| Job file | Rows |
|---|---|
| `HalionRoles` (split, replacements, human tanks) | 14, 22, 27 |
| `HalionPortals` | 13, 15, 24 |
| `HalionBall` (ball, meteor, tank outside) | 1, 4-7 |
| `HalionCarriers` (slots, dispel, Freedom) | 8, 9, 19, 28 |
| `HalionThreat` (opener, brake, taunts, redirects), `HalionTanks` (cooldowns, externals, HoTs) | 2, 3, 16, 21, 23 |
| `HalionAdds`, `HalionGrips`, `HalionTargets` | 10-12, 31 |
| `HalionClump` (raid and tank inside), `HalionCovers`, `HalionAuras` | 16-18, 20 |
| `HalionLust`, `HalionBalance` | 29-31 |
| `HalionWalks` (one walk per bot, interrupting casts), `HalionHeals`, `HalionScripts` (creature sightings) | all |

`Jobs/HalionPlan.h` holds the split and all geometry without game headers;
`tools/nativetest/halion_plan_test.cpp` plays volleys, meteors, carriers and splits against it.

## Choices to look at

| Choice | Source | Against the table |
|---|---|---|
| Hunters stand 27-33 yd out, outside the ball, and don't cross with it | a ranged shot needs more than 25.83 yd from his middle (`Spell.cpp:7553-7559` with reach 18); they shift for arms, flames and marks like everybody | row 4 has nobody beyond 20 yd |
| The clump's gap is picked from where the tank will be when the beams start (`TankBearingAtStart`) | simulated: picked from where he stands, members ended up to 180° off his face and 2.3 yd from a beam | row 17 measures from his facing |
| The clump rests at the leading edge of its gap; it doesn't wait until the arm is 6 yd behind each member | simulated: walking 35-43% of a volley, 3.4 yd or more to a beam, 54-135° off his face, at beam speeds 0.13-0.158 rad/s and up to 0.5 s of lag | row 18, a tuning number |
| Late carrier: outside the whole ball changes flank, inside the clump shifts up to 25° or single places move | one move for all is simpler and keeps the arms rule; inside, a flank change would cross a beam | row 9 has bots within 12 yd step away |
| Any carrier is dispelled after 12.5 s, alone or not | seven stacks by then; more only make blast and patch bigger | row 9 stops at 8 s |
| Halion's own check of marks, flames, patches and beams replaces the generic ground avoidance | the generic one walks out of the ball and across beams | row 6 wanted no blanket veto |
| The outside tank turns to the Inferno only in melee reach and while nobody has 70% of his threat on Halion | a Halion who turns puts breath and cleave through the ball | row 10 doesn't say how he shares his time |
| Opener hold is Halion's own: 2 s of tank contact, 5 s after the first victim, 8 s at the latest | `RaidOpener` knows one boss, not one per realm | rows 2, 15, 23 name it |
| An Ember already farther from the Inferno than the death knight is left to taunts; the twilight tank never grips | "gripped away from the Inferno", and only the Ember tank may end up with it | row 10 doesn't say who grips |
| Channelled covers start as a volley ends, or under 50% health | a channel can't walk with the gap | row 20 deals one per volley |
| Dead twilight tank in phase two: Ember tank first, then the outside tank | the Ember tank is idle there once the adds are dead | row 22 names the outside tank |
| Heroism waits for 80% of the realm's people, 15 s at most | it doesn't reach the other realm, and leavers need 3-9 s | row 30 doesn't say |
| Another bot's tick interrupts a cast that would outlast the walk (`HurryCasters`) | a bot mid-cast gets no tick (`docs/engine/pitfalls.md`) | not in the table |

## Left out

- Druids shifting out of the snare (row 19), Shadow Protection as a stand-in for the aura (row 20): left to
  the class strategies.
- Raising the dead (row 27) is the class strategies' Rebirth. A druid in the other realm is refused by the
  core (`SpellInfo::CheckTarget` asks `CanSeeOrDetect`), so only one on the body's side can do it.
- Nothing places the raid before the pull; the ball forms once the fight is on. The flame ring closes after 5 s.
- An Inferno on a damage dealer isn't walked to the tank. No cooldown or potion window: only `RaidTankHoldMultiplier`,
  so one can still be spent seconds before 75% or 50%.

## Unproven until a pull

Everything but the planner. First: the 25H tank through an Inferno, a swing and a breath without the free
Pain Suppression; adds dead before the next meteor without Empowered Blood; the clump under two beams; the
handover at 50% on 10-man, where the tank has no healer for about 8 s; the client packet on the portals.
`halion.py --clock`, `--tanks`, `--adds`, `--cutter` and `--realms` answer these.

## For the closeout and others

- **Shared bug, not fixed here:** `PartyMemberToHeal::Check` (`src/Ai/Base/Value/PartyMemberToHeal.cpp`) lacks
  `bot->InSamePhase(player)`, so a healer can pick somebody in the other realm. `rs halion realm heal`
  covers it for Halion; Obsidian Sanctum's portals have the same case. With the shared fix that row goes.
- **Merging with `b-minibosses`** (in Custom since `321f47478`) conflicts in three files. `Shared/RSCheats.h` and
  `.cpp`: with both lanes in, nothing uses them, so delete both, and `RS_SPELL_PAIN_SUPPRESION` from
  `RSData.h`. `docs/raids/ruby-sanctum/README.md`: keep each lane's own rows; "Cheats" shrinks to one line, since no
  encounter has any, and the `Shared/` sentence loses `RSCheats`.
- Every Ruby Sanctum boss now declares `RaidTankHoldMultiplier` itself, so it can move to `RSStrategy.cpp`, first in
  the list; `docs/systems/consumables-and-burst.md` ("The tank wait") names the raids that have it, without this one.
- `RaidResistAura`, `RaidOpener` and the shared cover rota know one realm. If a second raid needs two,
  `HalionAuras` and `HalionCovers` are the parts to lift.
- When this directory goes, `facts/halion.md` holds more than the boss doc on purpose: burn chances around a
  meteor, corporeality's percentages, the ring of probed points.
