# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at a median 4:15-4:19). Inhale Blight every 34 s from 25-30 s; 3 Inhaled
Blight from about 1:38 to the Pungent Blight at 2:08-2:12, and 3:54 to
4:24-4:28. Spore windows of 12 s every 40-45 s from about 0:20 (7 a pull, a
quarter of the fight). DC engages him from 42 yd, so he walks toward the door
and the holder drags him back. At 25H his swing (42k on plate DPS) kills a
damage dealer outright, and at 3 Inhaled Blight takes a tank from 70% to dead
in about 1.2 s. He aggroes a level 80 within 23 yd: slots 1-7 (18 yd) lie
inside, 8-18 (28.5 yd) outside. A pet is level 80 too and follows its reach
plus 2 yd off its owner's left (3.5 yd parked, up to 4.2 walking).

DC's start step doesn't wait on the opening: anything that engages him before
it voids the pull ("engaged before the start step"), and a start before the
opening walk begins leaves the raid at the drop. At the engage DC's tank has
no threat: his zone-wide combat puts everyone on his list at 0, so the first
threat source takes him: a pet's hit, a healer's proc at 0.2 s, a druid tank's
bear form at 0.02 s, or a passive pet's buff autocast (Furious Howl, Rabid:
PetAI casts positive spells in combat whatever its stance, 21-143 ms in). A
paladin tank 42 yd off has no threat until a hunter's Misdirection carries
some, 0.45-1.75 s in.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
then Inoculated, while the far stacks walk back to their slots, healing
nothing. The 8 s after a burst are 17% of a 25H pull; the bot healers land
about 37k a second there against 27k elsewhere. Vile Gas waits only 20 s from
the spore cast (`boss_festergut.cpp:222`), so it can come 8 s after the burst
or 0.3 s before the next wave. Its victim is disoriented 6 s, wandering up to
2.8 yd, and pulses 8 yd round itself every 2 s; each player hit pulses too.

At 10 his health is 12.24M (10N, kills at 3:05-3:38) and 17.77M (10H, about
59k raid damage a second; kills at 4:13-5:04). The swap at 9 Gastric Bloat
lands at about 2:20-2:30, so the second tank holds him through the second
cycle (2 Inhaled Blight about 3:18, 3 about 3:55). At 2 stacks his swing takes
17-26k off a 51-62k tank every 1.3 s: 3-5 s without a heal kills it. Both 10
healers stand in the one far stack.

His reach grows 20% a stack, and two things scale with it. Vile Gas takes a
random player past 14.5, 16.1, 17.7, 19.3 yd from his centre at 0-3 stacks
once 8 (25) or 3 (10) stand there, else anyone. His chase starts once the
holder is past both reaches plus 0.5 (10 yd, 14.8 at 3 stacks); he runs 11
yd/s to a tank's 7, so he gains 0.57 yd for each yard the holder walks past
that, and stops only at a 400 ms recheck that finds the holder still.

Dual spec: `spell id` resolves a spell of a bot's inactive spec, while
`CanCastSpell` (`Player::HasSpell`) refuses it, so a ready check on `spell
id` alone passes a spell the bot can't cast.

What kills 25H raids: the berserk. With a fifth healer for a damage dealer at
25 (DC `f291be0`, decision 61) A and B fall 0.3-1.4% of his health short at
5:00 on `2ecfc013c`; up to `f6aff54e5` the melee wore Giant Slayer, which does
nothing in ICC (replaced in `802b91e8b`). 10H on `f89dd28f9` loses little:
tanks at 3 stacks at 4:10-4:13 in two kills, one wipe after an opening hit on
a healer.

**Status** (30 pulls each unless said):

- 25N on `5d8570dba`: 4 of 30 pools valid (the rest engaged first), clean A 1
  of 1, B 3 of 3; 56 kills of 56, no death. On `2ecfc013c` clean A 10, B 10,
  C 10.
- 25H on `5d8570dba`: 14 of 30 pools valid, clean A 0 of 3, B 7 of 10, C 1 of
  1; kills 23 of 47. On `2ecfc013c` clean A 5, B 5, C 9; older builds in the
  boss doc's Test runs.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `5d8570dba` (103
pulls, voided ones included):

1. Opening spots 92: 85 engaged before DC's start step by a trailing pet,
   fixed r10; 7 valid pulls where DC started before the opening walk began
   (blessings or a ritual held it), open.
2. Inoculated 8 (25H A 4, B 1, C 3): whole far sub-stacks of 3-6 missing one
   burst; in icch25's 3:14 wave goo flipped the far anchor 1.5 s before the
   burst, moving the stack 14 yd. Open.
3. Vile Gas spread 8 (25H A 2, B 1, C 5): 3 a leg melee's goo dodge 7.2 yd
   from a slot-7 victim, fixed r10; 2 a seventh-wave cast on a coming carrier
   (Known gap); a healer walking back from a burst past a victim; landings
   hitting 12.6 yd out (beyond the 12 yd step); a melee carrier walking.
4. Tank buttons 5 (25N iccn24 72%; 25H A icch1 72%, icch10 48%, icch13 69%,
   icch22 55%): not traced yet.
5. Nitro 3 (25H B icch8, icch20, icch26): the stand changed within 0.3 s of
   the boost, so the boosted walk ended at 4-12 yd.

Covers, lust, stack points, swap, externals, Hand of Sacrifice and raid heal
pass in every pull.

Then deaths: 25H at the berserk (Gaseous Blight 690 in 27 of 47 pulls at a
median 5:03, his melee 56, Gastric Bloat 12, Blighted Spores 8); 25H tanks
before it (icch8 3:35, icch1 2:50 and 2:56, icch16 2:50) and within 8 s of a
spore burst (decision 58, not built); 10H tanks at 3 Inhaled Blight; a paladin
holder keeping Divine Protection for 3 can fall under 25%, where its class
nodes cast Lay on Hands or Divine Shield and the bubble hands him on.

**Fixes in place**

- r1: ICC opener on him (damage held until a tank held him 2 s), brake for
  damage dealers at 100% of the holder's threat in his melee range, 120% out,
  release 10 under. Kept: one rip in 30 25H pulls on `0f8518b8e`, one at 10H
  on `42a171ef9` (a spree already running).
- r2: drag spot latched as it begins, ended once he stops within 2.5 yd or
  stops; a tank's last ready button kept for 3 Inhaled Blight, spent there
  under 70% (a button in 48 of 60 25H stretches on `0f8518b8e`).
- r2 (decisions 15, 19): spore halves at 25; hunter and rogue redirects on the
  holder or the taker. Worked: 1166 of 1220 casts, three stacks a window.
- r3: drag spot short of his chase stop by his overshoot. Worked at 25H: drags
  from 0:30 82 on `0f8518b8e`, 16-17 since.
- r3: ranged take slots 11-18 first, then 4-7. Worked: 25H Vile Gas on a
  player inside at 3 stacks 22 of 53, then 0-2.
- r4: far anchors back on their first spot between waves when clear. Worked at
  10H; neutral at 25H.
- guide (decision 62): planted healers, a priest external at 3 Inhaled Blight,
  Pungent Blight's cover on the raw hit with a shadow Aura Mastery paladin.
- r6 (decisions 72, 104, 114): opening spots, Hand of Sacrifice with HoTs on
  its paladin, Nitro Boosts past 15 yd. Spots held in 55 of 62 pulls; Nitro in
  every pull (20-35 uses).
- r7: pets passive until a tank held him 2 s (cap 5 s); a bot tank's stance or
  bear form above the stand walk; Vile Gas neighbours step 12 yd clear of the
  victim's spot; the Hand probe. Worked on `f6aff54e5`: lust 47 of 47, no 25N
  death, B's openings clean, no neighbour hit by the victim's wander.
- r8: external pick spec-aware; pet buff autocasts held with the pets; Vile
  Gas step inside a wave when it can rejoin; the planted healer last as a spare
  carrier. Worked on `2ecfc013c` in all three designs: Hand misses 21 to 0,
  tank buttons 18 to 2, externals 9 to 0, stack points 6 to 0, no pet first.
- r9: opening waits on a Ritual of Souls portal, then holds and breaks rituals;
  a global cooldown cover's holder casts nothing else; walks redirect at once
  and re-issue a stall; the deal kept through the burst; Killing Spree held
  on a stack; Vile Gas caught at its cast, its victim keeping its slot; a goo
  wait spreads off members and held stands. On `5d8570dba` covers 6 to 0 in
  A, B and C; the redirect let trailing pets engage him (r10).
- r10: opening walks keep each pet's clearance (its aggro range, reach, 2 yd
  follow, 1 yd); goo dodges keep 12 yd off other Vile Gas victims (in a wave
  only while gas steps are open), waived when nothing clears. Untested.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat (they passed 110% at 4-23 s on 25H), so a 90% cap throttles them all
  fight in a race decided by 0-3%.
- A fixed threat headroom on the brake for the opening: damage dealers would
  idle until the tank's slow opening threat cleared it, about 1-2% of the
  fight's damage.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); changing that is shared code for every raid.
- Loosening the r1 brake to win its 0.1-0.9% back: the rips it stopped killed
  7 damage dealers in 4 of 30 pulls.
- The drag to his full chase stop (r2): he walks on 0.57 d + 2 yd past his
  spawn and the next drag starts the other way.
- Ranged on 4 and 5 first for the nearer spore anchors: at 3 stacks only 7
  then stand past Vile Gas's range.
- Healers healing on the walk (r4): "set facing" and the healthstone use take
  a walking healer's tick first; both need blocking first.
- Spending the last button at 2 stacks under 40% (r5): of B's warrior holders
  keeping it there, 7 died at 2; of the 25 that reached 3, 7 died there.
- Beacon, Earth Shield and Sacred Shield on the holder (r5): they follow the
  main tank flag, yet the second holder gets the first's bot healing.
- Parry haste from melee in front (r5): 0.383 hits a second with 0-1 melee in
  front, 0.394 with 7 or more.
- A tank button timed to each burst (r5): at 3 stacks 11 of 50 holders with
  one up died against 18 of 129 without.
- Far stacks staying put after the burst (r5): Vile Gas can come 8 s later.
- The guide's Aura Mastery on spore bursts too (decision 98): its 2 min
  cooldown fits only the two Pungent Blights, 2:16 apart.
- Nitro Boosts on the holder's drag (r6): the drag's aim assumes a 7 yd/s tank.
- The Vile Gas victim stepping away (r7): it is disoriented and can't walk.
  Slots 14.5 yd apart: a new layout and probe for a 6 s problem.
- Holding pet buffs before the engage (r8): the hold node runs in the fight
  only, and a restore outside it has nothing to fire it; the fight hold came
  first in 47 of 47 pulls.
- ToC's staging ritual guard, no Ritual of Souls at all (r9): two helpers
  finish one within 0.6 s when the opening lets them walk.
- Leading the shared cover window by a global cooldown (r9): it moves every
  raid's covers; the hold is Festergut's.
- Undoing r9's immediate redirect for opening walks (r10): the tangent is what
  any re-aim converges to; a pet-blind margin fails again on the next pet.
- One wider margin for every bot (r10): a pet's offset depends on its reach,
  and past 28 yd no ring chord passes.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); every difficulty and size unless the
mechanic is heroic only (30); two far spore groups at 25 (15); redirects on
cooldown on the holder or the tank taking him over (19); the holy paladin and
discipline priest heal the holder first after each burst and at 2-3 Inhaled
Blight under 50% (58, not built); the video guide folded in (62); the swap at 9
and personals only under 25% (71); a paladin's Hand of Sacrifice at 3 Inhaled
Blight with HoTs on it (72); opening spots outside his aggro range (104); Nitro
Boosts where a run decides a death (114); every mechanic executed in every
pull, not in some or half (r7, 25N's misses fixed too, 131). No done call yet.

**Open questions:** none.

## Round 10 (build `5d8570dba`, round 9's fixes)

**Read:** `w149-festergut-25n-job19.md` and `w149-festergut-25h-job20.md`;
103 traces (56 25N, 47 25H, voided pulls included): `--guide` on all with
the r9 reader; scratch scans of the pre-roll snapshots (the nearest player or
pet to his spawn, moving or not), the opening walks' paths, DC's run start to
engage, each multi-hit Vile Gas's victims and goo dodges, the Inoculated
misses' stacks and anchor flips, Nitro walks; `w148b` (`2ecfc013c`) pre-rolls
for comparison.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 603 in 27 of 47 pulls
(median 5:03), 70137 87 in 4, his melee 56 in 25, Gastric Bloat 12 in 12,
Blighted Spores 8 in 3; tanks before the berserk icch8 3:35, icch1 2:50 and
2:56, icch16 2:50.

**r9 verdict:** covers worked in A, B and C (6 to 0). The redirect broke the
opening (below). Inoculated 7 of 30 to 8 of 47 and Vile Gas 9 of 30 to 8 of
47, by new causes; the seventh-wave stack case fell from 6 to 2, the slot-5
goo wait case to 0. Ritual hold not judged: the regression hid the opening.

**Failures:**

1. Engaged before DC's start step (85 of 103; 2 of 62 on `2ecfc013c`): in
   every one the raid was mid opening walk (begun about 4.6
   s before the engage, 10-28 s after DC's run start) and a hunter's Worm or a
   mage's Water Elemental, trailing on its owner's inner side, stood at
   22.6-23.3 yd in the last pre-roll snapshot (22.3-22.7 in the first in the
   pull) while its owner walked a tangent at 26.0-26.4 yd (drop, toward slot
   12, re-aimed at slot 16 as soon as `PathClear` passed at 26, then 18).
   Valid pulls had the walk done (pets parked at 25.0-25.7) or not begun. r9's
   `WalkTo` takes a new spot at once, so the walk re-aims every tick and
   converges on his 26 yd edge; before it the late re-aim passed via ring
   slots (chords 26.6 yd or more) and pets stayed at 23.0-23.3. Core: the boss
   aggroes a pet at `GetAggroRange(pet)` (23 at level 80), 3D, no radii; a
   following pet sits `GetCombatReach() + PET_FOLLOW_DIST` off its owner at
   `PET_FOLLOW_ANGLE` (left), all parked pets measured 3.50 yd.
2. Opening not begun by DC's start (7 valid): the opening waits on paladin
   blessings and rituals; DC started right after (iccn23 held 1 s, icch19 30
   s). DC-side timing, left open.
3. Vile Gas (8): icch20 1:26, icch25 1:28, icch21 2:49, 8-10 hit: the victim
   a healer on slot 7 (4285.62, 3140.54); a melee on leg 2 (15.2 yd off) took
   a goo dodge `spread` to (4278.53, 3137.97), 7.2 yd from it, and the pulse
   spread. `GetFgGooDodge` never looked at gas: a close role's `spread` is the
   goo alone. icch9 4:50 and icch21 4:47 (6 hit): the seventh-wave cast on a
   coming carrier. icch30 2:56 a healer walking back from a burst past a
   victim; icch15 4:14 and icch30 landings co-hitting at 12.6 yd; icch10 a
   melee carrier walking; icch9 a ranged at 9.9 yd.
4. Inoculated (8): sub-stacks of 3-6 missing one burst. icch25 3:14 wave: goo
   at 3:25.0 flipped the far anchor 1 to 2, 1.5 s before the 3:26.5 burst,
   moving the far stack about 14 yd off its carrier. Not fixed: a flip near
   the burst should shift locally; needs its own round.
5. Nitro (3): boost, then the stand changed within 0.2-0.3 s (goo out, leg,
   close at the wave; a carrier deal flicker; far to slot), so the boosted walk
   ended at 4-12 yd. Minor, left.
6. Tank buttons (5): not traced this round.

**Fix:**

- `OpeningStand` checks paths with `OpeningPathClearance`: the bot's own 26
  yd, or per living non-totem combat minion in `m_Controlled` its aggro range
  plus `m_CombatDistance`, its combat reach, `PET_FOLLOW_DIST` and
  `FG_OPENING_PET_MARGIN` (1 yd), 27.5 for a 1.5 yd pet; the slot itself still
  on the bot's 26. A simulation of the re-aiming walk from the drop over
  w149's slots reaches every slot at 27.5 (closest 27.55); past 28 yd the
  walk stops at the first ring slot.
- `GetFgGooDodge` adds every other victim's gas spot at `FG_GAS_KEEPOUT` (12,
  moved to `FestergutCommon.h`) to the goo; `spread`, then `tight`, then the
  goo alone (`fg.goo` `goo`). Review: only while `gasStepsOpen`, so inside a
  wave a dodger isn't sent off a gassed carrier's burst the gas step keeps it
  on; all three 25H pulls on `5d8570dba` whose goo dodges ran bots into a gas
  (icch20's 1:30 among them) dodged between waves.

**Reader:** `--guide` opening spots names the non-tank bot or pet nearest his
spawn before the engage and fails one inside 23 yd (`preroll_nearest`);
`fg.goo` documents `goo`. Tested.

**Shared code:** none changed. Read only: `m_Controlled`, core
`Creature::CanStartAttack` and `GetAggroRange`,
`FollowMovementGenerator`, `PetDefines.h`.

**Next window should show:** no pull engaged before DC's start step; the
opening line's nearest before the engage 23.5 yd or more wherever the walk ran
and every slot held where it ran to the end; `fg.goo` `goo` rare and no Vile
Gas shared through a goo dodge; covers still 0 misses; 25H A and B at 8 clean.
