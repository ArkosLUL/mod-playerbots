# Polish log: Twin Val'kyr (25H)

Trace slug `val-kyr-twins`, raid `toc`, scenario `totc-twins` (Barrett 35770 gossip, `preDone` {0,1,2},
60 s first-pull wait, DC engages Fjola on slot 0 once she turns attackable). Reader
`tools/botobs/bosses/val_kyr_twins.py` (`--summary` is the banner, `--deaths` and `--specials`; also
`--stack`, `--essence`, `--touch`, `--pact`, `--orbs`, `--tanks`, `--targets`), tests in
`tools/botobs/tests/test_val_kyr_twins.py`, soak planner test `tools/nativetest/twin_valkyr_soak_test.cpp`.
Older rounds and the door plan's record: `history/val-kyr-twins.md`.

## State

**Fight model.** One shared health pool; each twin's Surge hits every holder of the other colour
every 2 s (25H 4.5k, ~33k/s raid-wide). A special every 45 s from 45 s, the four kinds (Light Vortex,
Dark Vortex, Fjola's Pact, Eydis's Pact) once each per cycle: a Vortex (6 s cast heroic, 5 s channel)
is lethal to the wrong colour, a Pact shield (1.2M on 25H) must break inside 15 s for the kick, else
the twins heal 50%. Heroic Touch: 60k over 20 s on one player of the other colour. Orbs: 16 of each
colour roam at 7 yd/s on chords between 88 rim stalkers (9 in the entrance tunnel since core
`36aa5ea3b`), bursts of 11-15 Light on 25-man; one meeting a player within 3 yd blasts everyone
within 6 yd for 15k on 25H unless they hold its colour. Berserk at 6 min heroic. What kills raids:
Unleashed Light on a Dark raid, then Light Surge once its healers are dead.

**Plan in force (round 2, not yet pulled).** The guides' stack: the raid on one point beside a portal
of the colour it doesn't hold (Light camp by Light 2 when Dark, Dark camp by Dark 1 when Light), 4
soakers on 25-man and 2 on 10-man (ranged DPS, hunters first) catching the other colour's orbs on a
12 yd ring, camp moves after a raid swap, Pact swaps by Wowhead's cycle rule, no Touch swaps. Detail:
`docs/raids/trial-of-the-crusader/twin-valkyr.md` § Strategy.

**Compositions.** Door plan: done at 25H (window 6, 0 deaths) and 10H (window 7, 0 deaths), 25H kills
on every pool through 11-26. On core `36aa5ea3b` (build of `75bd5a0f4`, 3 core-sync pulls) A, B, C all
wiped (31, 30, 32 dead). Window 64 pulls the door plan again on that build. No pull of the stack plan.

**Open failures, ranked** (core-sync pulls, 93 deaths): Unleashed Light 46 (orbs spawning among the
door stands), Light Surge 24 (healers dead), melee from the twins 15, Dark Surge 6. All on the retired
door plan; round 2 answers them with the stack plan.

**Fixes in place.**

- r1: the harness pulls (DC lane P, `0498f87`): works, Fjola on the slot-0 tank at 0.27 s, Eydis on
  her own tank by 4.5 s in all three core-sync pulls.
- r2: the stack plan (this round): verdict on the next window.

**Tried and rejected.**

- The door plan: core `36aa5ea3b` put 9 orb stalkers among its stands (orbs within 3 yd of a stand
  13-15 a minute, 0 before): 46 Unleashed Light deaths in 3 pulls.
- The 2026-10 centre stack, no soakers: 56 Unleashed hits in one 25H kill.
- A normal raid hold through a Light Vortex under Aura Mastery: went with the door, the stack swaps in
  place.
- Touch swaps: the Touch hurts only the touched since core `512343e24`, a swap at the Light camp
  strands a stack bot Light 40 yd from a Dark portal.

**User answers in force.** 2026-11-28: replace the door plan with the guides' non-door plan (Wowhead
"The Parse Strategy", Warcraft Tavern 25-man).

**Open questions.** Round 2's Q1-Q3.

## Round 2 (2026-11-28, on Custom 36e84ae56: the user's stack-plan decision)

**Data.** The core-sync report `scratchpad/coresync/coresync/coresync-val-kyr-twins.md`, traces
`649_{1,2,3}_val-kyr-twins_1795877601` (toc1 A, toc2 B, toc3 C, 25H on the build of `75bd5a0f4`):
wipes at 3:21 / 3:26 / 3:50, 31 / 30 / 32 deaths. Window 64's report was not written yet.

**Deaths by mechanic** (reader `--deaths`): toc1 Unleashed Light 17, Light Surge 7, melee 7; toc2
Light Surge 10, Unleashed Light 9, Dark Surge 5, melee 5, Twin Spike 1; toc3 Unleashed Light 20, Light
Surge 7, melee 3, Touch of Light 1, Dark Surge 1. First deaths: toc1 four at 1:06-1:07 to Light blasts
in the tunnel, toc3 three at 0:24 to the first burst.

**Picked: the door no longer keeps orbs off.** The world update `2026_11_21_00` (in core `36aa5ea3b`)
spawns 9 of the 88 Bullet Stalkers among the door stands; the ranged rows stood 0.4-1.5 yd from one,
so an orb spawned there blasts on them at its first pulse, and every orb leaving the back five walks
out through the stack. Orbs within 3 yd of a door stand went from 0 (40 traces to 11-26) to 13-15 a
minute. Not a bug: a plan change, decided by the user.

**Change.** The guides' stack plan, door code removed (`Jobs/TwinValkyrDoor` gone):

- `Jobs/TwinValkyrCamp`: two camps on Light 2 and Dark 1, every spot derived from the portal and
  `ARENA_CENTER` and checked against 74 arena traces (each stood on in 34-60 of them, z 394.4-394.8);
  the job deal (tanks, 4/2 soakers, the stack); the camp hold; the stand walk.
- `State/TwinValkyrTick`: the raid colour, camp and special cycle; the lust window on a brute-force
  shield or the 3rd special.
- `Jobs/TwinValkyrSoak` + pure `TwinValkyrSoakPlanner.h` (native test): soak jobs on the 12/10 yd
  ring, blast reach kept 7 yd off every other-colour player.
- `Jobs/TwinValkyrOrbs`: an orb a same-colour holder will meet first, its blast clear of the bot, is
  no hazard (the stack ignores soaked orbs, a soaker ignores the stack's).
- Wants: no Touch reason; tanks hold, stack the raid's colour, soakers their camp's; Vortex walks go to
  the nearest portal; no portal within 42 yd of an idle twin before the pull.
- Targets: `reach` (10 yd off the stand) replaces `door`; normal ignores a Pact on the raid's own twin.
- Removed: Touch swaps and their Nitro, the normal raid hold and its raid cover, door stands and hold.
- Probes: `tv.stand` (was `tv.door`), `tv.raid`, `tv.camp`, `tv.soak`; essence reasons `tank`, `stack`,
  `soak`.
- Reader: `--deaths`, `--specials`, `--stack` (replacing `--door`), `--orbs` by source orb and job.
- Staging puts the raid on the Dark camp's stands before the pull; the DC row needs no change.

**Next window should show** (`--summary`, `--stack`, `--orbs`): the camp move to the Light camp
within ~8 s of the engage with the stack's median under 2.5 yd once settled; soak jobs mostly
`caught`, soak-colour orbs near the stack mostly `soaked`, few `on stack` blasts; raid-colour blasts
`stack caught` with Empowered uptime on the stack; per special the table's swaps (stack in place,
soakers out and back), camp moves after each raid swap, `swap`/`brute` Pact answers as the cycle
says; Unleashed Light deaths near zero.

**Verdict on r1.** Works: every core-sync pull engaged with Fjola on the slot-0 tank.

**Questions for the user.**

- Q1. Soakers are ranged DPS only (hunters, shadow priests, the rest), never healers, 4 on 25-man and
  2 on 10-man. Wowhead prefers a disc priest and a resto druid among them. Recommended: keep DPS
  soakers; revisit only if the next window shows soakers dying to Vortexes they can't reach in time.
- Q2. Nobody catches orbs while the soakers walk for a Vortex of the raid's colour (~12 s), during a
  camp move or a shield swap's Pact; the stack dodges. Warcraft Tavern calls Divine Sacrifice and Aura
  Mastery for that window. Recommended: wait for the window's `--orbs` before adding a raid cover.
- Q3. Before the pull soakers fetch Light at Light 1 (~80 yd round trip), since Light 2 sits 8 yd from
  idle Fjola. Recommended: keep it; under DC the pull comes ~9.5 s after the portals.
