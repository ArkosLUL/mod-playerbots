# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`; `--guide` the video guide's tactics), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H, 28-35k seen in the opening), 25-35k from behind. From 2.5 s,
every 2.5 s, Blood Mirror links her victim to the nearest other alive player
(70838), who takes each hit again after the victim's mitigation (70821): the
bot mirror tank (A: blood DK, B and C: bear druid) must be that player all
fight; at 25H one mirrored hit takes 40-50% of a bear's health. Main tanks: A
and C protection paladin, B warrior. An immune victim loses her (core threat
suppression), so the main tank's Divine Shield is blocked (r7). Shroud of
Sorrow ticks every 2 s on the whole raid (25H 4889, about 30% resisted), 69%
of the damage the 25H raid took before 4:00 on `6e62e1cd2`, its healers dry at
2:10-4:50 (B first), Divine Plea late (first about 2:02). Direct heals
collide (24-31% of 25H cast-time heals on `b377e9b0b`, about 26% on
`f1cd37a61`). From the link at 2.5 s the healers walk to their nodes and cast
only instants until about 5.5 s. Air phase at 2:07, then 100 s after she
reaches the centre (her walk 2.6-3.7 s, Incite Terror at its end, Bloodbolt
Whirl at the top about 7 s later: 3 ticks 2 s apart, each bolt landing about
850 ms after its tick, the last up to 2.5 s after the channel; she lands about
11.8 s after the cast). Whirls at 25 come at 2:17 and 3:59-4:00 (102-103 s
apart, under the 2 min cooldown of Aura Mastery, Divine Sacrifice and
Anti-Magic Zone), at 10 at 2:14 and 4:17 (122.5 s); a third after Berserk
(5:40 at 25H). Pacts at 0:20, then every 30 s, 2:34 after the first landing,
each 1.5-7 s. On 25-man the last Swarming Shadows warning comes 7.9-9.9 s
before the first fear and 1.6-3.1 s before the second. Each air phase stalls
her health about 20 s (~4%). Her first bite at 0:15 takes her top threat but
her victim; bot bites go to the most damage done (r8). Essence of the Blood
Queen lasts 60 s at 25 (75 s at 10), Frenzied Bloodthirst 10 s at 25 (15 s at
10), a bite on an immune target misses and leaves the biter frenzied. Berserk
at 5:30; 25N kills landed at 5:06-5:32 (median 5:15) until the upstream merge
in `f094c7a60` (median pull 5:30 there). Boss health is ×1.3 on this server
(`configurationOverrides` `AC_DUNGEON_SCALE_STAT_MODIFIER_RAID_*BOSS_HEALTH`).
Twilight Bloodbolt (4 at 25, 2 at 10) goes to random players but her victim,
the off-tank and Pact members, and splashes 6 yd, never its own target. Bots
carry Nitro Boosts (3 min). Avenging Wrath locks Divine Shield and Divine
Protection 30 s (61988, cleared with the 61987 marker unless Forbearance
runs); it comes back about 2:06, just before the first Whirl. Feral druids'
Barkskin cools 48 s (their own cast gaps), 60 s for others.

**Compositions on `f094c7a60`** (r11; an upstream merge in the build; 10
pulls per design, five healers at 25): 25N clean A 8, B 6, C 7, every miss at
Berserk (wipes at 5:57-5:58 with her at 0.6-5.2%, kills past 5:30 with 2-27
deaths), its first 25N miss after six builds met it; her health at 5:00 a
median A 15.6%, B 17.0%, C 15.6%. 25H 1 clean kill of 30 (icch10 A, 5:30),
every other pull a wipe at Berserk; her health at 5:00 median A 25.3%, B
23.2%, C 24.7% (19.8-24.5% on `f1cd37a61`), at Berserk 11.1%, 9.4%, 11.2%
(5.5-9.6%). A separate research lane studies the merge's slower kills. No
10-man jobs: 10N check passed on `42a171ef9`; 10H 0 of 30 on `6e62e1cd2`,
median wipe 4:01. 25N B over nine builds: 9, 7, 9, 10, 9, 9, 8, 10, 6 clean.

**Open failures, ranked** (deaths across the 60 pulls on `f094c7a60`, 25N /
25H; 10H on `6e62e1cd2`):

1. Damage: the raid lives to Berserk and wipes there, 25H her 9.4-11.2% short;
   Shroud of Sorrow 996 (215 / 781, 10H 130) kills after it. Picked r1 (mana),
   r6 (covers), r8 (heal spread, bites, redirects), r10 and r11 (first-vampire
   Misdirection, decision 89). The merge's slowdown is the research lane's.
2. Blood Mirror 44 (11 / 33, 10H 57) and her melee (14 / 16): at Berserk.
   Picked r1, r4, r9.
3. Twilight Bloodbolt: 25H Bloodbolt Splash 25 (11 pulls, median 2:34),
   regular 2 / 13.
4. Swarming Shadows 13 (3 / 10, 10H 32): 25H median 4:39. At 10H the first
   fear catches a carrier with no guard, the lone priest keeps no ward. Picked
   r2, r4 and r5 (partial); a third failing pick makes it stuck.
5. Singles: Delirious Slash 25H 8, Vampiric Bite 25N 2.

**`--guide` misses on `f094c7a60`** (pulls, r11 reader): first vampire 60 of
60; whirl personals 32 (25N A 3, B 6, C 6; 25H A 3, B 7, C 7); walk back 5
(25N A 2, B 2; 25H C 1); bite hold 3 (25H A, mind controls). Fixed in r11 but
walk back (known gap: the first fear on a carrier's fresh trail).

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first. Partial, carried by r3 and r4.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`BQL_WHIRL_TAIL_MS`). Works.
- r3, decisions 21 and 27: Fear Ward keeper (`bql.wardkeeper`); Tremor Totem
  per shaman party. Tremor works.
- r4: the class `fear ward on main tank` blocked for the fight. Works.
- r4: the shadow dodge keeps a target only on the ground, the mirror within
  5 yd of the main tank. Partial.
- r5, decision 34: the keeper wards, at any fear, the nearest other carrier
  with no guard whose trail outlasts the fear by 0.5 s. Works at the first
  fear and at 25N; partial at 25H.
- r5, decision 35: five melee groups, `GROUP_SPACING` 7.49, ground nodes
  near a group spot given up. Partial: a bolt on a still melee splashes 1.42
  others at 25N, 1.51 at 25H (from 2.22, 2.09).
- r6: class raid-cover nodes held while a Whirl before Berserk is ahead; a
  dealt cover that would not be back for the next Whirl waits for it unless
  another bot's of its kind is ready or it is a channel (`bql.coversave`);
  reader `--covers`. Works.
- r7: the main tank's Divine Shield blocked on the ground and once her Whirl
  starts (`icc bql main tank bubble hold`); reader `--loose`. Works.
- r8, decision 44: a bite goes to the most damage done on her
  (`IccBqlDamageScript`) among those the biter reaches in its Frenzy. Works.
- r8, decision 45: `icc bql heal spread` (`bql.healskip`), reader
  `--collisions`. Partial: collisions about unchanged, the 25H raid alive to
  Berserk.
- r8, decision 46: `icc bql redirect` on the main tank, generic redirects
  blocked, reader `--redirects`. Works.
- r9, decision 55: mirror healer (`bql.mirrorhealer`, `icc bql mirror heal`
  and `urgent`), a paladin's beacon on the main tank; reader `--mirrorheal`.
  Works.
- guide: bite hold (`bql.bitehold`), no bite pick on a player immune to
  physical, lust after the last Whirl, Whirl personals with a paladin's
  Divine Shield, saved personal buttons, stand walks detouring round shadows;
  reader `--guide`. On `f094c7a60` (r11 reader): bite timing, saved buttons,
  lust 60 of 60, immune picks 59 of 59, walk back 55, bite hold 56 of 59,
  personals 28 (r11 fixes them).
- r10, decision 81: Pact cover (`bql.pactcover`). Works: PASS 60 of 60, 2-4
  of 10 Pacts covered a pull, the last Whirl's covers kept.
- r10, decision 114: Nitro Boosts on Pact walks past 20 yd and on bite, keeper
  and mirror walks that decide a death. Works: PASS 60 of 60, 14-17 a pull.
- r10, decision 89: first-vampire Misdirection (`bql.firstvampire`). Failed
  60 of 60: the ICC opener redirect spent it at 0:00.2; r11 blocks that.
- r11: first-vampire hunter's opener redirect blocked; Whirl personals press
  any time once the Whirl has ticked; a paladin's Avenging Wrath held for a
  Whirl its bubble would be ready for; Charge blocked while she is off the
  ground; a ground bite hold latched off once let go. Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.
- A keeper ward with no trail margin: carriers with 0.04-0.11 s of trail
  left at the first fear spent the second fear's ward.
- A healer hold on topped-up targets (raid 85%, tank 90%) for 25H mana: by
  replay it holds few casts and loses more effective healing than it saves.
- Both tanks put over the air phase (the guides): on the main tank each
  would take the other's bolt splash; the mirror keeps an air node, back on
  the main tank for the landing.
- A Beacon of Light per tank from two holy paladins (Wowhead): no design has
  two.
- The video sheet's spread rings, Pact marker, class bite order and
  clock-timed cover stagger: the lattice, Pact spot and damage-done ranking
  hold the same, and covers go by the predicted hit.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks; 61 (replaces 8's four), five healers at 25, two at 10;
8's druids Innervate healers, not DPS; 21, one priest keeps its Fear Ward for
the shadows carrier; 27, Tremor Totem per shaman party just after each Incite
Terror; 30, a change runs at every difficulty unless its mechanic is
heroic-only or a window shows normal loses by it; 34, at every fear the keeper
wards the first fear target without a ward; 35, five melee groups at every
difficulty; 40 (replaces 20's waiver), her 25H target stays 8 kills of 10 per
design, deaths not counted; check the strategy against the guides; 44, a bite
to the most damage done that the biter reaches, nearest on a tie; 45, at her
fight only, raid healers skip a member another healer's direct heal is on, the
shared heal pick unchanged; 46, Misdirection and Tricks on the main tank on
cooldown, amended by 89, one hunter's first Misdirection on the planned first
vampire; 44 and 46 at every difficulty; 55, one direct healer per design, no
discipline priest, puts the mirror tank first, at every difficulty; 62, the
video guide folded in; 81, Aura Mastery or Divine Sacrifice on each Pact; 114,
Nitro Boosts only where the run decides a death; every mechanic polished until
bots do it in every pull, not some. Done call: 25N 8 of 10 clean per design
(met on `98994c87b`, `6e1e78f04`, `71b843665`, `b377e9b0b`, `6e62e1cd2`,
`f1cd37a61`; missed on `f094c7a60`), 25H 8 kills of 10 per design, then the
10N (passed on `42a171ef9`) and 10H checks (clean kills).

**Open questions:** none.

## Round 11 (build `f094c7a60`)

Read: window reports `w145-blood-queen-lana-thel-25n-job17.md` and
`-25h-job18.md`; all 60 traces through `--guide` (before and after the reader
fix), `--pace`, `--bites`, `--redirects`; casts of the personal buttons and
Avenging Wrath against each Whirl's ticks, Misdirection casts with their
acting node, snapshot health around saved-button casts, bite-hold spans and
biter positions in the three mind-controlled pulls, shadow ticks after each
carrier's trail.

**Deaths by mechanic** (30 pulls each). 25N: Shroud 215 (9 pulls, median
5:32, Berserk), her melee 14 (8), Blood Mirror 11 (9), Swarming Shadows 3,
Twilight Bloodbolt 2, Vampiric Bite 2; all but the bolts at 5:30 or later.
25H: Shroud 781 (29 pulls, median 5:31), Blood Mirror 33 (21), Bloodbolt
Splash 25 (11, median 2:34), her melee 16 (14), Twilight Bloodbolt 13,
Swarming Shadows 10 (median 4:39), Delirious Slash 8. No trash pull.

**Picked** (every `--guide` line missed in a pull, ranked by pulls missed):
first vampire 60, whirl personals 32, saved buttons 14 and bite timing 7
(reader), walk back 5 (left open), bite hold 3.

**Root causes:**

- First vampire: the shared ICC opener (`icc opener redirect`,
  `GetBqlOpenerBosses` names her) casts the planned hunter's Misdirection on
  the main tank at 0:00.17-0:00.3 (e.g. `631_365`), so with the 30 s
  cooldown nothing is left at 8 s. `IsBqlRedirecter` blocked only the generic
  nodes.
- Whirl personals, press window: `GetBqlWhirlPersonal` gates on
  `toFirst <= 1000`, but `GetBqlWhirlHit` sets the hit at the aura's
  periodic timer plus 850 ms, so the gate opens only in the 150 ms before
  each tick; presses cluster at 1850-2100 ms of each 2 s tick, and a bot whose
  update misses that slice presses nothing. Holy paladins' Divine Shield
  failed on the GCD after Divine Sacrifice and had no second slice.
- Whirl personals, retribution paladins: 73 of 77 misses had cast Avenging
  Wrath in the 31 s before the Whirl (it comes back about 2:06); its 61988
  marker forbids Divine Shield and Divine Protection 30 s.
- Saved buttons (reader): 12 of 14 were feral Barkskin at 3:07-3:12, a 48 s
  cooldown back before the 3:59 Whirl; the rest were last-resort presses the
  hits took under 25% (29% to about 9%, 44% to 21.9%, 25% to 11.5%) read off
  the snapshot before the cast.
- Bite timing (reader): all 11 air-spread bites landed after Berserk (5:30+).
- Bite hold, 25H A: `631_362` the target, a cat druid, Feral Charged onto her
  while she levitated (z 412), out of reach; `631_385` the ground hold flipped
  2, 0, 2 mid-walk at 1:15 and the Frenzy ran out; `631_383` a hunter biter
  mid Steady Shot at release while its target walked back to its stand.
- Walk back: in 4 of the 5 pulls a carrier's trail ended at 2:09 under the
  first Incite Terror, the feared bot standing in it (`bql.dodge` `blocked`,
  3-10 ticks); 3-11 more at trails ending 2:57-2:59 and 4:40, not traced.

**Fix** (Blood-Queen files only; same code at 10/25, normal/heroic, with or
without a player; no shared code touched):

- `icc bql first vampire redirect hold` blocks `icc opener redirect` for the
  first-vampire hunter until a vampire is seen (`IsBqlFirstVampireHunter`).
- `GetBqlWhirlPersonal` presses once the Whirl aura has ticked
  (`WhirlTicked`), the 1 s lead kept for the first bolt.
- `icc bql wrath hold` blocks `avenging wrath` for a paladin on Whirl
  personal duty while the next Whirl before Berserk is under the 61987
  marker's 30 s and Divine Shield or Divine Protection would be ready by it
  (`IsBqlWrathHeld`, `BubbleReadyBy`: Forbearance gone and cooldown back).
- `icc bql off ground leaps` blocks `Family::Charge` while she is off the
  ground (`IsBqlQueenOffGround`).
- `UpdateBiteHold` latches the ground (chain) hold off once a biter with a
  target may bite, until its Frenzy ends (`BqlState::biteChainOff`).
- Reader: saved buttons take a player's shortest own cast gap as its
  cooldown and its lower health of the snapshots either side of the cast
  (review: 1 s after also took hits after the press; same 60 of 60); bite
  timing counts spreads before Berserk only. Tests added; now 60 of 60 each.

**Next window should show:** `first vampire` PASS in every design at 25, the
hunter's Misdirection at about 8 s on the `bql.firstvampire` player and her
15 s bite on it; `whirl personals` PASS (75% at the first Whirl) in every
design, presses spread over the channel, paladins' Divine Shield up and
Avenging Wrath cast after the first Whirl; `bite hold` no mind control, no
Feral Charge while she is aloft, no 2-0-2 flip; saved buttons, bite timing,
pact cover, nitro, lust PASS 60; her health at Berserk lower than on
`f094c7a60`, more 25H kills; 25N back to 8 of 10 clean only once the merge's
slowdown is answered.

**Previous verdict** (r10, per composition, on `f094c7a60`): Pact cover
works in A, B and C at 25N and 25H (PASS 60; covered 25N A 3, B 2-3, C 3-4,
25H A 2-4, B 2, C 3-4); Nitro Boosts work in every design (PASS 60, medians
14-17 a pull); the first-vampire Misdirection failed in every design (0 of 60,
spent by the ICC opener at the pull), fixed above.
