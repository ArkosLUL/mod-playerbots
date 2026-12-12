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
inside, 8-18 (28.5 yd) outside.

At the engage DC's tank has no threat: his zone-wide combat puts everyone on
his list at 0, so the first threat source takes him (a pet's hit at 0.07 s, a
healer's proc at 0.2 s). A warrior or druid tank enters in battle stance or
caster form, where it can't taunt.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
while the far stacks walk back to their slots, healing nothing. The 8 s after
a burst are 17% of a 25H pull; the bot healers land about 37k a second there
against 27k elsewhere. Vile Gas waits only 20 s from the spore cast
(`boss_festergut.cpp:222`), so it can come 8 s after the burst. Its victim is
disoriented 6 s, wandering up to 2.8 yd, and pulses 8 yd round itself every
2 s.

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

What kills 25H raids: the berserk. With a fifth healer for a damage dealer at
25 (DC `f291be0`, decision 61) A and B fall 0.1-9.1% of his health short at
5:00. 10H on `f89dd28f9` loses little: tanks at 3 stacks at 4:10-4:13 in two
kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each):

- 25N on `f094c7a60`: clean A 10, B 10, C 9, median 4:19 (10, 10, 10 on
  `f1cd37a61` and every build since `0f8518b8e`).
- 25H on `f094c7a60`, which also took an upstream merge: clean A 1, B 1, C 5;
  kills A 1, B 1, C 7 (clean 2, 1, 8 and kills 5, 2, 8 on `f1cd37a61`; clean
  8, 6, 10 on `f89dd28f9`; 10, 8, 8 on `98994c87b`).
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `f094c7a60` (25N 32
traces, 25H 30; r6 reader, then the r7 reader on the same traces):

1. Opening spots 61 (59 by the r7 rule, a pet on him before a tank in 57):
   pets and stance-less tanks, fixed r7;
   slots not all reached in 7 (icch19 none), untraced.
2. Hand of Sacrifice 27: all or nothing per pool; r7 probe `fg.handwhy`.
3. Tank buttons at 3 Inhaled Blight 23, untraced.
4. Externals at 3 Inhaled Blight 20, untraced; the priests' two are 3 min
   cooldowns against stretches 2:16 apart.
5. Vile Gas spread 20: the victim's wander, fixed r7 (15 of 23 shared casts);
   a landing on two within 8 yd (3) or on a spore stack (5) remains.
6. Lust 19: the stance gap, fixed r7.
7. Nitro Boosts 15 (1 by the r7 reader): reader artifacts.
8. Inoculated 11: 25H 7 real (17-22 of 25 short), unread; the rest reader.
9. Stack points 9, covers 7, raid heal 4: untraced.

Then deaths: 25H A and B at the berserk (Gaseous Blight 578, his melee 49,
Blighted Spores 14, Gastric Bloat 14); 25H tanks within 8 s of a spore burst
(decision 58, not built); 10H tanks at 3 Inhaled Blight; a paladin holder
keeping Divine Protection for 3 can fall under 25%, where its class nodes
cast Lay on Hands or Divine Shield and the bubble hands him on.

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
  Stack points, covers and raid heal pass in most pulls.
- r6 (decisions 72, 104, 114): opening spots, Hand of Sacrifice with HoTs on
  its paladin, Nitro Boosts past 15 yd. Spots held in 55 of 62 pulls but put
  pets in range; Hand in 36 of 62; Nitro in every pull (20-35 uses).
- r7: pets passive until a tank held him 2 s (cap 5 s); a bot tank's stance or
  bear form above the stand walk; Vile Gas neighbours step 12 yd clear of the
  victim's spot; the Hand probe. Untested.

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

## Round 7 (build `f094c7a60`, plan decision 131)

**Read:** `w145-festergut-25n-job19.md` (29 of 30 valid) and
`w145-festergut-25h-job20.md` (30); `--guide` on all 62 traces with the r6 and
r7 readers; scratch scans of first targets, tank paths, paladin rosters, Hand
gaps and every shared Vile Gas cast's auras and hits; DBC 69240, 71218,
69248, 71288, 73174, 355, 6795, 6940; `ConfusedMovementGenerator.cpp:28-41`,
`boss_festergut.cpp:224-236`, `BurstCooldowns.cpp:91-122`.

**Deaths:** 25N: his melee 7 in 6 pulls, about 0:04 (iccn14 Icnoad at 4.7 s).
25H: 20 wipes, all at the berserk 0.5-9.1% short; Gaseous Blight 578, his
melee 49, Blighted Spores 14, Gastric Bloat 14, Pungent Blight 2, goo 2.

**Verdict on r6** by composition: 25N A 10, B 10, C 9 clean (10 each before),
the early melee deaths new. 25H clean A 1, B 1, C 5, kills 1, 1, 7 (2, 1, 8 and
5, 2, 8 on `f1cd37a61`), on a build with an upstream merge another lane
studies: no regression call. Opening spots held, but their pets took him
first; Hand of Sacrifice in 36 of 62 pulls, none in the rest; Nitro used in
every pull, its fails the reader's.

**Failures picked**, all by pulls missed:

1. Opening spots (61). In about 50 pulls a pet held him first: owners on the
   spots pick him on their first tick (8-13 ms), `CommandPetAttack` sends the
   pet and it hits at about 0.07 s, while DC's tank has 0 threat. In 11 a
   healer's proc threat at 0.2 s turned him, the tank taunting him off by
   1.2 s with no hit landed: the reader's rule, not a miss.
2. Lust (19) and B's early melee deaths. In warrior-and-druid pulls the
   tanks enter in battle stance and caster form, the stand walk (RAID + 1)
   claims every pass for its 7 s walk, Taunt 355 needs Defensive Stance and
   Growl 6795 bear form, so `TauntUsable` (ICCSharedHelpers.cpp:354) fails
   and he stays on pets, melee and healers until about 7.5 s (iccn14 Icnoan
   hit 31.7k at 2.6 s). The lust waits for a tank held 3 s, so Heroism lands
   at 10.6-12.9 s in all 19.
3. Vile Gas spread (20). 69248 disorients the victim at half speed (aura 5,
   33); `ConfusedMovementGenerator` wanders it within a 4 yd box. Its
   71288/73174 pulse (8 yd, every 2 s) hit a neighbour 9.2-10.7 yd from its
   landing spot on the third pulse in 15 of 23 shared casts, at 7.2-7.7 yd by
   then (iccn14 1:27: the victim 2.8 yd off its spot, Icnoaf at 7.7). 3 more
   landed on two within 8 yd (icch14 4:15, icch7 4:20, icch17 2:09), 5 on a
   spore stack.
4. Nitro (15) and Inoculated (11), the reader's: the end of a 5 s walk counted
   a walk back or one cut by the pull's end or a death; Inoculated missed
   stacks landing during the 3 s cast and counted a Pungent Blight the kill
   cut off.
5. Hand of Sacrifice (27): all or nothing per pool, with the same paladins,
   health, range and mana either way and the last Hand 500-2200 s back. Not
   root-caused.

**Fix:**

- Pet hold (`FestergutTick.cpp` `UpdatePetHold`, `fg.petsfree`; node `icc
  festergut pet hold`, RAID + 12.5, on `EncounterHelpers`'
  `SetMinionStancesForHold`): passive from the engage until a tank holds him
  2 s, at most 5 s; the target pick then sends them.
- Tank stance (`GetFgTankStance`, node RAID + 13, like BQL's): Defensive
  Stance, else bear form, at once in the fight.
- Vile Gas step (`FestergutStands.cpp` `UpdateGasClouds`, `UpdateGasStep`,
  stand `gas`): each victim's spot as its gas lands; a non-tank bot within 12
  yd (8, the wander, a yard) steps to the nearest spot within 8 yd clear of all,
  until the gas ends.
- Hand probe: `fg.handwhy` per non-holder paladin (`ExternalBlocker`, split
  from `ReadyExternal`).

**Reader:** opening passes on a tank holding him with no non-tank hit and no
pet his target before it (hits on pets go untraced), with when pets went loose;
Nitro takes the farthest point within 5 s and skips cut walks; Inoculated
counts stacks landing before the cast does and skips a cut cast; a stretch
without a Hand names each paladin's blocker. On the same traces the opening
misses 59 of 62 (a healer's momentary turn now passes), Nitro 1. Tested.

**Shared code:** none changed. Read only: `EncounterHelpers` pet-hold and
hazard-sweep helpers, `ICCSharedHelpers` `TauntUsable`, `BurstCooldowns.cpp`.
The gas step walks at most 8 yd from a slot inside the probed 2-44 yd rings.

**Next window should show:** `--guide` opening passing in every pull with its
slots reached, pets loose by about 3 s; no 25N death in the first 10 s; lust
passing; Vile Gas spread failing only on a two-player landing or a stack, with
`gas` stands in `--stands`; Nitro and 25N Inoculated passing; every stretch
without a Hand naming its blockers; 25H damage by 1:00 at least
`f094c7a60`'s.
