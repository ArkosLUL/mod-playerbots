# Polish log: Blood-Queen Lana'thel (25N, 25H)

Trace slug `blood-queen-lana-thel`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-blood-queen`: the lower spire and the council set done, the
princes and the intro NPC despawned (an evading prince would undo the council's
kill); dropped in her bowl at (4575, 2769, 400.14); DC engages her on the main
tank; she respawns 20 s after a wipe; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/blood_queen_lana_thel.py` (`--summary` is `--pace`,
`--mirror` and `--whirl`), tests in
`tools/botobs/tests/test_blood_queen_lana_thel.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/blood-queen-lana-thel.md`.

## State

**Fight model.** Her melee lands about 20k on a tank from the front at 25N
(25k at 25H), 25-35k from behind. From 2.5 s, every 2.5 s, Blood Mirror links
her victim to the nearest other alive player (70838), who takes each hit again
after the victim's mitigation (70821): the bot mirror tank (A: blood DK, B and
C: bear druid) must be that player all fight. Shroud of Sorrow ticks every 2 s
on the whole raid (25H 4889), so healers run dry (25H 1:46-2:54) and the raid
dies to Shroud; once the mirror dies, a damage-dealer mirror takes over, dies,
and the link walks through the raid. Air phase at 2:07, then 100 s after she
reaches the centre (Incite Terror there, then Bloodbolt Whirl at the top about
7 s later: 3 ticks 2 s apart, each bolt landing 1.3 s or more after its tick,
the last third up to 2.5 s after the channel ends; she lands about 11.8 s
after the cast). On 25-man the Swarming Shadows 20 s after landing open about
1.5 s before the next fear, so every later fear lands on its carrier as the
trail starts. Each air phase stalls her health about 20 s (~4%). Bites from 0:15,
Berserk cast at 5:30; 25N kills land at 5:04-5:31, so a few seconds of damage
decide 25N.

**Compositions on `0f8518b8e`** (10 pulls per design): 25N clean A 10, B 7
(wipes iccn11, iccn20, iccn26; one short), C 10; 25H A 1 (icch25, the first
25H kill), B 0, C 0. 25N B over three builds: 6, 9, 7 clean, no trend.

**Open failures, ranked** (deaths across the 60 pulls on `0f8518b8e`):

1. Shroud of Sorrow 407 (25N 49, mostly in the B wipes; 25H 358): healers dry
   with every Innervate on a healer. Class healer mana use is shared code.
   Decision 20: no fifth healer.
2. Blood Mirror 161 (25N 13, 25H 148): mostly after the mirror's death; 25H
   mirrors die just after a landing (4:14-4:21 in 7 pulls, 2:31-2:40 in 4) to
   mirrored 26-31k hits with healers dry.
3. The Whirl's last third: bolt and splash deaths 25N 13 (9 after the air
   nodes let go), 25H 123 (86 after; Splash 50 of 50). Fix in r3.
4. Swarming Shadows 66 (25N 16, 25H 50), mostly the second Incite Terror's
   carrier and its pools: carriers dead within 12 s 25N 7, 25H 17. Fix in r3
   (a Fear Ward keeper, Tremor Totem timed to the fear).
5. Mirror late back after a landing: its shadow dodge counts as melee and
   keeps her (above the centre) in reach, so it oscillates between dodge and
   stand; a damage dealer takes the link at her first swing (+13.8 s from the
   cast) in 9 of 115 landings (`631_142` iccn20 Icnuav and `631_152` iccn10
   Icnkan died). Next candidate: small, BQL files only.
6. Berserk: 25N iccn20 B 3.8% at the cast with 22 alive.
7. Singles: iccn26 a holy priest carrier dead at 1:16 at its trail's end 60 yd
   off her, out of heal range, which cost the pull; Crimson Hall trash 2 of 60
   on `fbd076c73`, none on `0f8518b8e`.

**Fixes in place:**

- r1: opening hold (`bql.hold`), mirror walks beside the tank spot, tank
  stance node, druid Innervate on the driest healer. Works: opening Blood
  Mirror deaths 58 → 2 → 0 on `0f8518b8e`, bear form at 0:00, Innervates only
  on healers; 25H healers still dry.
- r2: the shadows carrier spends its own fear guard on her walk; Mass Dispel
  takes a feared carrier first, never from a priest on side duty. Partial:
  every warrior carrier free (7 of 7), a free priest's first pick in 10 of 22
  25N feared carriers; carrier deaths within 12 s 25N 10 → 7, 25H 14 → 17,
  shadows deaths unchanged: the rest are unguarded classes out of a free
  priest's reach (r3 keeper) and low carriers in their own pools.
- r3: air nodes held until 3 s after the Whirl aura is gone
  (`WHIRL_BOLT_TAIL_MS`, `BloodQueenTick.cpp`). Verdict pending.
- r3, decisions 21 and 27: a Fear Ward keeper priest (`bql.wardkeeper`) wards
  a later fear's unguarded shadows carrier; each shaman bot drops Tremor Totem
  on a node covering its party, pulsing about 0.5 s after Incite Terror
  (`bql.tremor`, `bql.tremorparty`). Verdict pending.

**Tried and rejected:**

- Ice Block as a carrier guard: it roots the carrier on its own trail.
- Will of the Forsaken as a guard: its fear immunity lasts 100 ms.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; 7, two tanks for every boss, no third; 8, four healers at 25 unless
a fifth is shown necessary, druids Innervate healers, not DPS. Done call: 8 of
10 clean per roster design at 25N and 25H, then the 10N and 10H checks; not
reached on `0f8518b8e`. 20, no fifth healer: rounds 4 and 5 pick her 25H
deaths; if no design reaches 8 of 10 clean at 25H on round 5's build, her 25H
done rule is waived (25N and the 10-man checks still apply). 21, one priest
keeps its Fear Ward through the first Incite Terror for the second one's
shadows carrier. 27, each shaman bot drops Tremor Totem where its party
stands, a pulse just after each Incite Terror, the party within 30 yd of it
through the fear, its earth totem back after.

**Open questions:**

1. The ward keeper at 10-man (decision 21). On `0f8518b8e` (25-man) the last
   Swarming Shadows warning came 8.1-9.7 s before the first Incite Terror (no
   carrier mid-trail, 0 of 60) and 0.5-3.4 s before the second (59 of 59). At
   10-man her first walk starts 3 s earlier on the same shadows timer and the
   next comes 120 s after, not 100 s, so the first fear should land on a
   carrier with 1-2.5 s of trail left and the second on none (projected from
   the core timers, no 10-man trace yet): the keeper skips its own first-fear
   ward and never spends it. Options: a keeper at 25-man only; or the keeper
   wards the first unguarded carrier at any fear (25-man unchanged).
   Recommended: the second.

## Round 3 (build `0f8518b8e`)

Read: `w130-blood-queen-lana-thel-25n-job5.md`, `w130-…-25h-job6.md`; all 60
traces by scratch scans (deaths by mechanic and time window, `--fear` second
waves, her melee on the main tank by facing after each landing, Whirl bolt and
splash hits against the air node release, the mirror's return after each
landing), then row by row `631_145` (iccn17 B, first Whirl), `631_142`
(iccn20 B, the mirror after the first landing), `631_133` (iccn1 A), `631_154`
(icch4 A), `631_140` (iccn26 B), `631_130` (iccn11 B).

**r2 verdict, per design** (second Incite Terror: carrier mid-trail / not
feared / dead within 12 s): 25N A 8/1/3, B 9/1/4, C 7/0/0; 25H A 7/2/6, B
9/1/8, C 8/2/3. Every warrior carrier cast Berserker Rage 1.2-2.7 s before the
fear and stayed free, but 3 of 7 died in their own pools at 8% health under
Shroud (`631_133` Icnbay). A free priest centred on the feared carrier first in
10 of 22 25N fears: held 0.3-2.2 s, 1 died; without one, held 1.7-4.0 s, 6
died. Shadows deaths 25N 16 → 16, 25H 44 → 50. Works where it reaches, no net
drop; the rest waits on question 2.

Deaths by mechanic: 25N Shroud 49, Splash 17, Swarming Shadows 16, Blood
Mirror 13, her melee 11, Twilight Bloodbolt 10; not clean iccn11 B (mirror dead
4:50, 15 alive at 5:00, wipe 5:22), iccn20 B (Splash 2:24, Blood Mirror on a
ranged 2:31, Berserk at 3.8%), iccn26 B (healer carrier dead 1:16, a healer
dry 1:53, main tank dead 3:05, wipe 3:26). 25H Shroud 358, Blood Mirror 148,
Splash 96, her melee 87, Twilight Bloodbolt 73 (Whirl) + 46, Swarming Shadows
50, Delirious Slash 29. By window at 25H: 0-2:00 11, first air 55, 2:30-3:50
93, second air 209, 4:15-5:30 462, after Berserk 89.

**Picked: the Whirl's last third.** Shroud and Blood Mirror rank higher but
follow healer throughput (question 1); the Whirl's bolt and splash deaths are
next (25N 13, 25H 123) and a bot bug.

- Timing (`boss_blood_queen_lana_thel.cpp:310` Whirl at the top, `:312` down
  7 s later): over 119 Whirls the air nodes let go 6.0-6.4 s after the cast,
  the tick the 71772 aura is gone (`whirlDone`, `BloodQueenTick.cpp:96-99`,
  `AirSpread`, `BloodQueenStands.cpp:56`); the last bolt lands up to 2.47 s
  later (median 1.99 s); she lands 5.4-5.85 s after the release.
- `631_145`: Whirl 2:17.291, air nodes `0` at 2:23.461, last-tick bolts cast
  2:24.096-2:24.615, splashes 2:24.615-2:25.570 on melee walking in (`air0`,
  groups 1-3): Icnrak's bolt splashed 7 within 6.2 yd; Icnran and Icnras died
  to Splash.
- All pools (`--whirl`): splashes before the release 25N 59, 25H 51, after it
  575 and 436 (two thirds on melee); Whirl deaths after it 25N 9 of 13, 25H
  86 of 123.
- Ruled out: her melee from behind after a landing (none in 120 landings, only
  at the opening).

**Fix** (BQL files only): `whirlDone` waits `WHIRL_BOLT_TAIL_MS` (3 s) after
the last duty tick that saw the aura (`whirlLastMs`, `BloodQueenState.h`), so
melee, spares and the mirror keep their air nodes until the last bolts have
landed and let go about 2.5 s before she lands, when none can reach her
anyway. Reader `--whirl`: per Whirl the release and last bolt from the cast,
splashes before and after the release, players hit twice, bolt and splash
deaths before and after; in `--summary`; tests. Same code at 10/25,
normal/heroic, with or without a player. Shared code: none.

**Next window should show:** `--whirl` air nodes let go about +9.2 s, after
the last bolt (+7.6-8.7 s); splashes after the release near the before-count
(25N ~1 per Whirl, from ~10), players hit twice near 0, no Whirl death after
the release; 25H Splash deaths 96 → under 50. `--mirror`: no more damage
dealers on the link after a landing than 9 of 115 (the mirror walks back 3 s
later and had about 6 s spare).

**Answers after the pick** (plan decisions 20, 21 and 27), on top of
`519777c8d`. Evidence on `0f8518b8e` (all 60 traces, scratch scans): shamans
dropped Tremor Totem through `RaidAntiFear` 8.5-11.5 s before Incite Terror,
so its first pulse after the fear came at a random 0-3 s; her walk to the
centre takes 2.55-3.17 s; at each fear 263 of 1500 shaman party members stood
over 30 yd from their shaman; a second fear's carrier got its warning 0.3-3.4 s
before the fear, and the shadow priest stood within 30 yd of it in 43 of 58.

- 21: with two or more priest bots, one keeper (a non-healer first, then the
  lowest guid: the shadow priest in every design) keeps Fear Ward through the
  first Incite Terror; in later windows it wards the nearest carrier with no
  guard up or ready whose trail outlasts the fear, walking within 28 yd and
  sight at forced priority (`icc bql keeper ward`, `bql.wardkeeper`). A lone
  priest keeps its first-fear ward for Mass Dispel.
- 27: from 8 s before her walk each shaman bot not on side duty holds a
  lattice node within 22.5 yd of its party's stands (tanks and side duty left
  out) and drops Tremor Totem once her walk has 2.5 s left, cutting a cast:
  first pulse about +0.5 s. Its spell casts wait from her walk until the drop,
  its earth totems until 4.5 s after she arrives, then Strength of Earth goes
  back. Over the air spread its party takes air nodes within 21 yd of the
  shaman's node (`icc bql tremor totem`, `bql.tremor`, `bql.tremorparty`).
- 20: recorded, no code.
- Reader `--fear`: per shaman its drop and first pulse against the fear and
  its party feared and freed by that pulse; a carrier's Fear Ward from another
  player; the keeper. Tests. Same code at 10/25, normal/heroic, with or
  without a player. Shared code: none (`RaidAntiFear` untouched; the BQL
  multiplier subclass holds a shaman's casts).

**Next window should also show:** `--fear` each shaman's drop 2-3 s before
the fear and its pulse at +0.2 to +1.0 s, freeing most of its feared party;
the keeper's ward on the second fear's carrier before the fear, that carrier
`not feared`; carriers dead within 12 s under 25N 7, 25H 17, and Swarming
Shadows deaths under 25N 16, 25H 50.

Previous verdict: r2 partial (above).
