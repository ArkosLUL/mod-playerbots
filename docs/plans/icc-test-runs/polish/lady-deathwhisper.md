# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--adds` and `--shades`), tests in
`tools/botobs/tests/test_lady_deathwhisper.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lady-deathwhisper.md`. Older rounds:
`history/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier); phase 2 starts on the first hit at least
her remaining mana, wipes all threat, and on heroic she can't be taunted. Phase 1
waves of 7 at 25 (3 per door, alternating 2+1 fanatic/adherent, 1 at the
entrance at x -524 on the stairs behind the raid) from 5 s, every 60 s (N) or
45 s (H); heroic phase 2 adds 3 from one door every 45 s. 25H Cult Fanatic damage
modifier 80.5 (25N 56.3), Deformed 241.5: a swing kills cloth in one or two hits.
Adds open on a random player and go to healers on heal threat; both tanks stand
on her between waves, 50-60 yd from the doors. Phase 2: every 12 s 3 shades
(25H) each chase the player nearest its spawn bar her victim, rooted 2 s, then
5.1-5.3 yd/s for 5 s; the first swing lands at about 7 yd and blasts 20 yd round
the victim for ~23k (25H; 25N hits the victim only), on a raid Frostbolt Volley
keeps low. A bot mid-cast runs no triggers, so it can't dodge.

What kills 25H: phase 1, fanatics on non-tanks (never picked up, or picked up and
lost), then a tank under the pile-up, then the cascade. Phase 2 (16 of 30 pulls
on `fbd076c73`, from 6-41 s): Vengeful Blasts through the raid, and her melee on
non-tanks at the open.

**Status on `fbd076c73`.** 25N: A 9/10, B 10/10, C 10/10 clean (kills 1:42-4:40,
0-6 deaths): done rule met. 25H: A 0/10, B 0/10, C 0/10, all wipes, 28-33
deaths, 1:51-6:06.

**Open failures, 25H, ranked** (30 pulls, `fbd076c73`; before the first tank
death, median 2:38, in brackets):

1. Fanatic melee 304 (104). Non-tank deaths to adds: 84 never held (door
   stands and entrance Misdirection in place, R2), 77 lost by a tank; 176
   fanatic losses, the tank on another target in most (`TankPick` takes the
   nearest loose add first, so a taunt is a 3 s loan).
2. Vengeful Blast 131 (100): 96 blasts, 448 hits, 94 bystander deaths. Victim
   pinned by a cast begun after its shade appeared in 58 (R2 fix); free but
   caught in 37 (16-to-12 yd stop-and-go legs, walls, the fallback spot walking
   past the shade, a forced leg kept after the shade stepped into its path);
   cast begun before the spawn in 1.
3. Shadow Cleave 101 (40); Frostbolt Volley 78 (40); her melee 78 (25), at the
   phase 2 open, before a tank holds her.
4. Necrotic Strike 35, adherent melee 29, Consecration 22 (Dominate Mind), Death
   and Decay 17.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): partial, kept. Losses to the unit
  hitting the add 225 to 92; fanatic losses and deaths to lost adds kept their
  rate a minute.
- R2 shade-cast hold (`icc lady deathwhisper shade cast hold` vetoes) and no
  Dominate Mind duty while chased: verdict due on the next window.
- R2 door stands (`ldw.door`), entrance add owner (`ldw.entrance`) and hunter
  Misdirection duty (`ldw.md`), generic Misdirection held in phase 1; the walk
  to a stand waits while its path enters a hazard: verdict due on the next
  window.

**Tried and rejected.** None yet.

**User answers in force.** Two tanks, four healers at 25 (no third tank, no fifth
healer without evidence). The loop runs without asking; plan questions go to the
user once per window. Phase 1 tanks wait at their door spawn points before each
wave, not on her (plan decision 13; the stand moved, see Open questions);
hunters Misdirect the entrance add onto the nearer tank as it spawns (decision
14). Done call: 25N met on `e01f91cf8` (30 of 30) and `fbd076c73` (A 9, B 10,
C 10); no change may cost 25N.

**Open questions.**

- Decision 13 named the door spawn points, but each sits at the back of a walled
  passage and sees no other door, so a tank there can't see or taunt its side's
  outer adds. R2 stands it 24 yd in front of the middle door instead, in sight
  of all three. Recommend keeping it there.
- Unexplained barrier break: her mana goes from 99.9% to 0 between two
  snapshots. 25N at 18-34 s in 26 of 30 pulls on `e01f91cf8`; 25H at 6-41 s in
  16 of 30 on `fbd076c73` (3 of 30 on `e01f91cf8`). No roster player's `dealt`
  jumps by 1M at a break, so a pet, a guardian or a non-roster unit would have
  to land it. A new Kor'kron Vanquisher (37035) unit shows up at the break's
  millisecond in 14 of 16 25H breaks, and at other times in pulls with no break:
  a lead, not a cause.

## Round 2 (`fbd076c73`)

**Read.** `w128-lady-deathwhisper-25n-job3.md`, `w128-lady-deathwhisper-25h-job4.md`;
all 30 25H traces with `--phases --adds` and scratch scripts (now `--shades`);
snapshot, `ldw.dodge`, move and cast rows around blasts in `631_100`, `631_96`,
`631_110`.

**Deaths.** 25N: 30 kills, 0-6 deaths; fanatic melee 10 (5 pulls), Consecration
6, Vengeful Blast 5; iccn10 (A) 6 deaths, 4 to a never-held fanatic at
1:15-1:21. 25H: 30 wipes, 28-33 deaths; a pull: fanatic melee 10.1 (15.9 on
`e01f91cf8`), Vengeful Blast 4.4, Shadow Cleave 3.4. Phase 2 came at 6-41 s in
16 pulls (3 on `e01f91cf8`). Before the first tank death: fanatic melee 104,
Vengeful Blast 100, Frostbolt Volley 40, Shadow Cleave 40, her melee 25.

**Picked.** Vengeful Blast. Fanatic melee ties it before the first tank death,
but splits into never held (Q1, Q2) and lost (R1's cap in place), so the blast is
the worst failure a fix reaches now.

In 58 of 96 blasts the victim was in a cast-time spell it began after its shade
appeared, 0.8-2.2 s before the blast, the shade 10-17 yd away: Chain Heal 14,
Steady Shot, Lightning Bolt, Arcane Blast, Incinerate, Holy Light, Cyclone, Hex,
Fear. A bot mid-cast runs no triggers (`PlayerbotAI::UpdateAIInternal` yields
while its spell prepares), so the dodge, which would cut the cast
(`IccDeathwhisperDodgeAction::Dodge`), never runs. `631_100` 1:41.95: Ichhas,
13.3 yd from its shade after a dodge leg, starts Chaos Bolt; the shade crosses
12 yd at 1:42.17 and closes at 5.1 yd/s; the next dodge comes at 1:43.15, the
blast at 1:43.24 hits 11 and kills 7.

The other 37: the victim was free and dodging. Each leg ends 16 yd from where
the shade stood and it closes to 12 again; `631_96` 1:49.66, Ichdad backed into
the south wall at y 2150 and the fallback spot walked it past the shade.
`631_96` 1:34.03: a blast-clear leg for another shade's victim kept walking
after Ichdaq's own shade stepped into its path.

**Fix (bug: the victim is meant to outrun its shade).**
`IccLadyDeathwhisperShadeCastMultiplier` (`Family::Spell`, live): a bot a live
shade has as victim gets 0 on a cast-time spell, channels and autorepeat aside
(they don't pin), whose `CalcCastTime` is at least the time the shade needs to
reach the 12 yd dodge trigger at its live run speed (`LdwShadeLeadMs`,
`DeathwhisperHazards.cpp`). The Dominate Mind duty skips and releases a chased
caster (`LdwUpdateCcDuties`). One code path at 10/25 and N/H; a player's casts
are untouched. Reader `--shades` (in `--summary`), tested. Shared code: none.

**Next window should show.** 25H `--shades`: "victim mid-cast" near 0 (58 of 96
now), hold vetoes in every phase 2 pull, blasts well under 6 a phase 2 pull and
Vengeful Blast deaths well under 131; free blasts about 37. 25N stays at least 8
clean per composition, median kill near 1:56, Vengeful Blast deaths at most 5.

**Plan decisions 13 and 14 (Q1, Q2 yes, added after the pick).** Both in the
same change set, every difficulty, with or without a player:

- Door stand (`LdwDoorStand`, `DeathwhisperTanks.cpp`; node `icc lady
  deathwhisper door`, rule `lady deathwhisper door hold`): in phase 1 a bot tank
  whose `TankPick` falls through to her (no loose or held add of its side) walks
  to its side's stand 24 yd in front of the middle door: low (-598.0, 2179.0)
  for the main tank, high (-598.0, 2243.26) for the other, navprobed, since a
  spawn point sees only its own door. While it waits, only the stand, the
  dodges and a battle res move it, and its walk (`LdwDoorWalk`) waits while the
  straight path enters a hazard's dodge trigger, or it undoes the dodge (review
  fix). Needs two bot tanks; phase 2 keeps the old picks.
- Entrance add (`TrackEntranceAdds`): an add whose summon home is the entrance
  spawn (-524.25, 2211.92) belongs to the bot tank nearest it when first seen,
  her tank excluded in phase 2 (`ldw.entrance`); in phase 1 `TankPick` gives it
  to that tank, not the y side. The scan widens from 100 to 120 yd: the spawn is
  111 yd from her, so it was seen about 1.3 s late.
- Misdirection duty (`LdwUpdateMisdirect`, `ldw.md`): for an entrance add no
  tank has held yet, the bot hunter nearest it with Misdirection ready and no
  shade on it targets it (`ldw.target` `entrance`), stops an Auto Shot on
  anything else, casts Misdirection on its tank, then Steady Shots it while the
  proc runs (`IccLadyDeathwhisperRedirectAction::Execute`). 5 s uncast passes
  the duty on. Phase 1 blocks the generic `misdirection on main tank`: on
  `fbd076c73` it fired 4.4 s after the entrance add spawned (`631_100`, Ichhaj
  onto Ichhaa), spending the cooldown on whatever add the hunter shot.
- Reader `--adds`: each wave's tank distances to the nearer door stand, and per
  entrance add its tank, duty, first Misdirection cast and first tank hold;
  tested. Shared code: none (the redirect base class is overridden, not
  changed). Risk: a barrier break while both tanks wait opens phase 2 with them
  about 49 yd from her.

**Next window should show (13, 14).** 25H `--adds`: every wave after the first
spawns with each tank within 3 yd of its stand, unless it still holds adds; the
first tank hold median under 3 s (0-17 s a wave now) and "never held" near 0; each
entrance line shows a duty and a Misdirection by that hunter on its tank within
about 1 s, then held by that tank; non-tank deaths to never-held adds well under
84 (30 pulls, before the first tank death). Her melee at the phase 2 open must
not rise (78 deaths). 25N stays at least 8 clean per composition.

**Previous fix verdict (R1 fanatic cap).** Partial, kept. Up to the first tank
death (78 min of pull against about 103 on `e01f91cf8`): losses to the unit
hitting the add 92 (A 27, B 39, C 26) against 225, a minute 2.2 to 1.2; fanatic
losses 176 against 238, 2.3 to 2.2 a minute; non-tank deaths to lost adds 77 (A
25, B 25, C 27) against 94, 0.9 to 1.0 a minute. `ldw.addcap` holds on 16 bots
in `631_102`. The tank on another target is now most losses. 25N A 9 of 10 on
one build is no regression.
