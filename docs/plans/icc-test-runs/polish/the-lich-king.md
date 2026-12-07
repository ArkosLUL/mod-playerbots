# Polish log: The Lich King (25N, 25H)

Trace slug `the-lich-king`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-lich-king`: every earlier boss set done, dropped at the core's Frozen
Throne landing point (529.3, -2124.49, 840.86), a gameobject floor navprobe
can't see; DC picks Tirion's gossip, his intro (about 60 s) replays every pull
and ends with the Lich King attacking; Tirion respawns 20 s after a wipe; the
ICC zone buff is off. Comps: 25 2 tanks, 4 healers; 10 2 tanks, 2 healers.
Reader `tools/botobs/bosses/the_lich_king.py` (sections in its docstring;
`--summary` prints `--shamblings` and `--infest`), tests in
`tools/botobs/tests/test_the_lich_king.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/the-lich-king.md`. Older rounds:
`history/the-lich-king.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks. No done call yet.

**Fight model** (builds `71cd04ca2`, `6fb528b18`):

- Phase one: the holder at L1 (180°, 12), him at (179°, 19.5). Ghouls spawn
  beside him (155-205°, 20-24 yd) at 10 s then every 30 s; Shamblings spawn in
  front of him among the raid (2-18 yd from C; 32 of 108 past 30 yd of the
  free tank) at about 0:16 and 1:16. Each is in zone combat from its spawn,
  passive 5 s, then attacks its top threat, else a random non-tank (core
  `boss_the_lich_king.cpp` `StartMovementEvent`). A ghoul wave emerges about
  5 s before each Shambling.
- A Shambling's swing on a non-tank is 30-78k and kills in under half a
  second; its Shockwave cone follows its victim.
- Infest lands at about 0:07, 0:30, 0:52 and 1:15. At 25h the first two clear
  (median 4-5 s), the third leaves a third of the raid dying under it with the
  lowest healer still at about 67% mana (throughput, not mana); the holder
  (dead 0:35-1:33) and the free tank (0:40-1:30) fall around it, then his
  melee and the ghouls finish the raid: wipes 1:20-2:20, never out of phase
  one.
- At 25n phase one holds to the first winter (1:43-1:56) with both Shamblings
  (26-100%) and 5-12 ghouls still alive; the free tank dies under them on its
  forced walk to the spirit spot (7°, 62) beside the tank cluster, then
  Shamblings and Raging Spirits kill the cluster: wipes 2:23-4:01, phase two
  rarely.

**Compositions on `6fb528b18`** (10 pulls each, all wipes, 0 of 10 clean):

| | 25n | 25h |
|---|---|---|
| A | 2:36-3:03; Shockwave 93, Raging Spirit 82, Shambling 82 | 1:37-2:03; Infest 144, ghouls 57, his melee 54 |
| B | 2:23-4:01; Shambling 87, Shockwave 71, Raging Spirit 54 | 1:20-1:50; Infest 106, his melee 71, ghouls 49 |
| C | 2:44-3:11; Raging Spirit 111, Shambling 81, Shockwave 51 | 1:31-2:20; Infest 113, his melee 72, Shambling 59 |

**Open failures**, ranked by deaths over the 60 pulls:

1. Shamblings: melee 396, Shockwave 299; at 25n in the first winter once the
   free tank falls under the pile (question asked, r2), plus a member in a
   Shambling's first second in 11 pulls (r2 fix).
2. Infest at 25h: 363 (third cast onward).
3. First-winter Raging Spirits at 25n: melee 247, Soul Shriek 51.
4. His melee: 197 at 25h (median first death 1:02), the holder among them.
5. Drudge Ghoul melee: 157 at 25h, 57 at 25n.

**Fixes in place:**

- r1: no non-tank on-attacker DoTs, no healer target pickers, no Army of the
  Dead in phase one and the winters; the free tank taunts Shamblings first,
  holds its taunt off ghouls while one emerges, picks its own Shambling first.
  Verdict: works in all six comps (Shambling deaths before the first winter
  from 98 over six pulls to one or none in 26 of 30 25n pulls); a member still
  dies in a Shambling's first second in 11 of 60 pulls.
- r2: the free tank taunts and picks a Shambling in its emerge's last 1.5 s
  (`emerge`), and spares ghouls its taunt 55.5-63 s after the last Shambling
  appeared, so the cooldown is up. Verdict: pending.

**Ideas tried and rejected:**

- Taunting 2.5 s before the emerge (reasoned in r2, never pulled): the 3 s
  aura fades first, and a taunt only matches top threat, so healing threat
  retakes it before the free tank hits it.

**User answers in force:** the ICC decisions in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`: zone buff off, loop order,
two tanks only (7), four healers at 25 unless a fifth is shown necessary,
druids Innervate healers (8).

**Open questions:**

- Should DPS kill each Shambling in phase one once the add tank holds it,
  with the raid holding him above 70% (the brake) while one lives, instead of
  leaving Shamblings to the plague? Recommended yes: the plague leaves both
  alive into the first winter in every 25n pull, where they kill the free
  tank and then the tank cluster (465 Shambling deaths at 25n). At 25h a kill
  passes 20% Frenzy, which the stun rotation already covers.

**Watch next:**

- r2: `lk.taunt emerge` per Shambling, its first victim the free tank.
- 25h Infest: the healers keep mana but clear too slowly. Next ideas, before
  any fifth healer: heal the member nearest 90% first, healer idle time
  (priests' wands), tank buttons while the holder is under it.
- Raging Spirits in the first winter (25n), once Shamblings no longer kill
  the cluster.

## Round 2

**Read:** `w125-the-lich-king-25n-job7.md` and `w125-the-lich-king-25h-job8.md`
(head `6fb528b18`, 30 pulls each, one per pool), and all 60 traces through
the reader and scratch scripts; rows cited below from 25n B
`631_204_…_1796645079` and 25n A `631_210_…_1796645187`.

**Deaths per composition** (top mechanics over 10 pulls; wipe range):

- 25n A 2:36-3:03: Shockwave 93, Raging Spirit 82, Shambling 82, ghouls 18.
- 25n B 2:23-4:01: Shambling 87, Shockwave 71, Raging Spirit 54, ghouls 26.
- 25n C 2:44-3:11: Raging Spirit 111, Shambling 81, Shockwave 51, Soul
  Shriek 19.
- 25h A 1:37-2:03: Infest 144, ghouls 57, his melee 54, Shambling 40.
- 25h B 1:20-1:50: Infest 106, his melee 71, ghouls 49, Shambling 47.
- 25h C 1:31-2:20: Infest 113, his melee 72, Shambling 59, ghouls 51.

**Verdict on r1:** works at 25n A, B, C: Shambling melee and Shockwave now
start at the first winter (median first death 2:00, against 0:21-1:37 on
`71cd04ca2`), and 26 of 30 pulls lose one member or none before it. What is
left: a member dies in a Shambling's first second at 0:21 (pulls 1, 10, 12)
or 1:21 (11, 29), and a DK's Death and Decay still ticks on Shamblings. 25h
A, B, C: no early collapse from Shamblings, but 6 pulls lose a member at
0:21-0:28 to an emerging one; the raid dies at the third Infest before
Shamblings matter. Over both, 63 of 117 Shamblings emerge onto a non-tank
member (28 healers, 24 ranged, 11 melee), 12 onto a pet, 42 onto a tank.

**Picked:** Shamblings alive into the first winter at 25n (Shambling melee
250, Shockwave 215, median first death 2:00). Every 25n pull enters the
winter with both Shamblings at 26-100% and 5-12 ghouls; the plague, the only
thing meant to kill them, does not. In the winter the free tank walks, forced,
to its spirit spot (7°, 62) beside the tank cluster with the pile on it and
dies 3-15 s in (1:40-2:24): `631_210` free tank Icntam 80% to 43% at 1:47,
dead at 1:56.9 despite two Lay on Hands; the loose Shamblings' Shockwave and
melee then hit the cluster. Killing them is a kill-order change: asked (State,
open questions), not implemented.

**Second, independent and small (bug):** a Shambling emerges onto its top
threat before the free tank's taunt. `631_204`: Shambling 660 seen at
0:16.195; the free tank Icniab picks loose ghouls through its emerge
(`lk.target loose` 656, 657, 659); 660 emerges at 0:21.233 onto Icniao
(ranged), who dies at 0:21.642; `lk.taunt add 660` at 0:21.784, 660 on
Icniab at 0:21.955. `AssignTaunts` (`LichKingTanks.cpp`) taunted only an
emerged add on someone else, so the taunt always trails the first swing.

**Fix:**

- `LichKingTick.cpp` `Scan`: each add's first-seen time (`LkState::addSeen`,
  `AddInfo::seenMs`).
- `LichKingTanks.cpp` `RisingShambling`: the Shambling nearest the free tank
  in the last 1.5 s of its 5 s emerge; `AssignTaunts` elects `emerge` on it
  when no emerged Shambling is loose. The taunt goes out 3.5-5 s after the
  spawn and its 3 s aura spans the emerge.
- `LichKingTargets.cpp` `PhaseOnePick`: the free tank's pick is that
  Shambling (`lk.target emerge`), so its own threat holds once the aura
  fades.
- Review: `AssignTaunts` (`ShamblingDue`) holds the free tank's taunt off
  ghouls in phase one 55.5-63 s after the last Shambling appeared
  (`LkState::shamblingMs`). On `6fb528b18` the second one appeared 60.4-61.1 s
  after the first, and the free tank's 8 s taunt cooldown ran through the
  emerge window of 20 of 59 second Shamblings, 15 of them after a ghoul taunt.
- Reader `--infest` (each cast: members hit, cleared past 90% with median and
  longest hold, deaths with it on, living healers' mana at the cast), in
  `--summary`; tests. 25h baseline over 30 pulls: casts 1 and 2 cleared in a
  median 4-5 s (2 and 20 died); cast 3 hit 715, cleared 468, 247 died, lowest
  healer mana median 67%; cast 4 265 died, mana 44%.

Shared code: none. pb-check (`PB_JOBS=4`) green.

**Next window should show:** `lk.taunt emerge` on each Shambling about 3.5-4 s
after it appears, the second one's too (no free tank ghoul taunt in the 4.5 s
before it), and `lk.target emerge` on the free tank; in `--shamblings`
the free tank as first victim of every Shambling spawned in range, non-tank
first victims far under 63 of 117; no death at 0:21-0:28 or 1:21-1:28 from a
Shambling. Infest rows at 25h unchanged (no Infest change this round).
