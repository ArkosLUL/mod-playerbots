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
his list at 0, so the first threat source takes him: a pet's hit, a healer's
proc at 0.2 s, a druid tank's bear form at 0.02 s, or a passive pet's buff
autocast (Furious Howl, Rabid: PetAI casts positive spells in combat whatever
its stance, 21-143 ms in). A paladin tank 42 yd off has no threat until a
hunter's Misdirection carries some, 0.45-1.75 s in.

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
25 (DC `f291be0`, decision 61) A falls 0.1-9.1% of his health short at 5:00;
up to `f6aff54e5` the melee wore Giant Slayer, which does nothing in ICC
(replaced in `802b91e8b`). 10H on `f89dd28f9` loses little: tanks at 3 stacks
at 4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N on `f6aff54e5`: 19 pulls the instance reset left (A 6, B 7, C 6), all
  clean, no death, median 4:18 (A 10, B 10, C 9 on `f094c7a60`).
- 25H on `f6aff54e5`, 28 pulls: clean A 1 of 8, B 6, C 7 of 10; kills A 3,
  B 7, C 8 (clean 1, 1, 5 on `f094c7a60`; 2, 1, 8 on `f1cd37a61`; 8, 6, 10 on
  `f89dd28f9`; 10, 8, 8 on `98994c87b`).
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `f6aff54e5` (25N 19
traces, 25H 28; r8 reader):

1. Hand of Sacrifice 21, tank buttons 18, externals 9 (always inside the
   Hand misses): the external pick was spec-blind, fixed r8.
2. Vile Gas spread 14: a cast landing just before a spore wave 12 of 18
   shared casts, fixed r8; a landing on two within 8 yd 3 (goo `spread`
   leftovers off their slots), tank on tank 1.
3. Opening spots 9: a Wolf's buff autocast in all 8 A misses, fixed r8;
   icch21 reached none of its 9 slots, untraced.
4. Stack points 6: the spare carrier moved the planted healer, fixed r8.
5. Inoculated 4 (6 by the r7 reader): a group missing one burst, untraced.
6. Covers 4: Divine Sacrifice dealt, not cast; shared `RaidDefensive`,
   untraced.
7. Nitro 1, swap 1 (icch1 Gastric Explosion). Lust and raid heal pass.

Then deaths: 25H at the berserk (Gaseous Blight 414, his melee 25, Blighted
Spores 14, Gastric Bloat 6, Pungent Blight 1); 25H tanks within 8 s of a spore
burst (decision 58, not built); 10H tanks at 3 Inhaled Blight; a paladin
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
  Stack points, covers and raid heal pass in most pulls.
- r6 (decisions 72, 104, 114): opening spots, Hand of Sacrifice with HoTs on
  its paladin, Nitro Boosts past 15 yd. Spots held in 55 of 62 pulls; Nitro in
  every pull (20-35 uses).
- r7: pets passive until a tank held him 2 s (cap 5 s); a bot tank's stance or
  bear form above the stand walk; Vile Gas neighbours step 12 yd clear of the
  victim's spot; the Hand probe. Worked on `f6aff54e5`: lust 47 of 47, no 25N
  death, B's openings clean, no neighbour hit by the victim's wander.
- r8: external pick spec-aware; pet buff autocasts held with the pets; Vile
  Gas step inside a wave when it can rejoin; the planted healer last as a spare
  carrier. Untested.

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

## Round 8 (build `f6aff54e5`, before the enchant fix)

**Read:** `w147-festergut-25n-job19.md` and `w147-festergut-25h-job20.md`,
leaving out the pulls the 14:00 instance reset cut (DC "Left the dungeon": 11
at 25N, 2 at 25H), 47 left; `--guide` on all 47 with the r7 and r8 readers;
scratch scans of cover records, the externals cast per stretch, holder auras,
pet casts and hold acts at the engage, Vile Gas casts against spore waves,
stack-point carriers, Inoculated records; `PetAI.cpp:248-326`,
`Spell.cpp:5849-5894` (`HandleThreatSpells`), `SpellIdValue.cpp`,
`PlayerbotAI::CanCastSpell`.

**Deaths:** 25N none. 25H: 10 wipes, all at the berserk; Gaseous Blight 414,
his melee 25, Blighted Spores 14, Gastric Bloat 6, Pungent Blight 1 (icch27);
one tank before it (icch5, 1:50).

**Verdict on r7** by composition: 25N A, B, C all clean (19 pulls), no early
melee death (7 in 6 pulls before). 25H clean A 1, B 6, C 7, kills 3, 7, 8,
against 1, 1, 5 and 1, 1, 7 on `f094c7a60`: up, no regression. Lust passed
47 of 47 (19 misses); Nitro 1 (15). Opening: B clean, C but icch21's slots,
A failed 8 of 14, each a Wolf first. No Vile Gas neighbour hit by the wander.
The Hand probe read `ready` through stretches with no Hand: that led to the
cause below.

**Failures picked**, by pulls missed:

1. Hand of Sacrifice (21), tank buttons (18), externals (9), all the same
   pulls. A holy priest holds Pain Suppression in its inactive spec: `spell
   id` resolves it, so `ExternalBlocker` passed and `UpdateExternal` ranked
   it first (index 0) for good. Its own trigger's `CanCastSpell` refused
   Pain Suppression and cast Guardian Spirit, or nothing once that was on
   cooldown, and no paladin was ever picked: their `icc festergut tank
   external` trigger checked about 1100 times, fired 0. Failing pulls open on
   Guardian Spirit (9 of 21, 0 of 26 passing), passing ones on Pain
   Suppression then Hands.
2. Vile Gas spread (14). 12 of 18 shared casts landed 0.3 s before a spore
   wave (about 2:31, 4:16, 4:45-4:50); the gas step is off inside a wave, so
   the stack formed on or round the victim, often the planted healer (icch3:
   gas 2:32.9, wave 2:33.18 to 2:45.16). 3 landed on two within 8 yd, goo
   `spread` leftovers 2.6 yd and more off their slots (icch5 0:42, icch16
   0:44, icch1 3:35) and icch4 4:16 6.5 yd off with no goo; 1 between the
   tanks (iccn13 4:17).
3. Opening spots (9). In A the hunter's Wolf turns him at 0.23-0.35 s: its
   Rabid, Furious Howl, Call of the Wild or Dash land 21-143 ms in, and a
   positive spell's threat goes to every enemy fighting its target
   (`HandleThreatSpells`). B and C pass on a druid tank's bear form at 24 ms.
   icch21 (C) reached none of 9 slots, untraced.
4. Stack points (6): `SpareCarrier` gave the planted healer, seated on its
   group's anchor, to an empty group for the whole wave (icch3, 4, 8, 11, 15,
   17); goo dodges add 1-1.6 s.
5. Inoculated (6): 2 the reader's: Pungent Blight's removal is recorded 10 ms
   before cast + 3 s (icch16 and icch20 read 0 of 25). The other 4 miss one
   burst for a group (icch11's north half the first wave), untraced.
6. Covers (4): Divine Sacrifice dealt (`icc.cover` 2) but not cast. iccn9's
   tank paladin ran `icc festergut cast pungent cover` 1.4 s before the
   landing, verdict FAILED; iccn17's holy paladin never fired, casting Holy
   Light. Shared `RaidDefensive`, left open.

**Fix:**

- `ExternalBlocker` (`FestergutDefensives.cpp`) returns `spell` unless the
  caster `HasSpell` it, so the pick ranks only castable externals.
- Pet buff hold (`HoldFgPetBuffs`, `IsFgPetBuffing` in `FestergutTargets.cpp`;
  the pet hold node): while held, the pet's positive autocasts go off, and
  come back as the stance does (`fg.petbuffs`).
- Gas step in a wave (`UpdateGasClouds`, `UpdateGasStep`; `gasStepsOpen`):
  steps also inside a spore wave while the longest gas ends 3 s
  (`GAS_REJOIN_MS`) before the first Gas Spore does.
- `SpareCarrier` (`FestergutSpores.cpp`) ranks a carrier seated on its own
  group's anchor last, and so does the pick across groups (review: with a
  human carrier beside it, the planted healer was a group's only spare);
  `SeatedOn` moved to `FestergutState`.

**Reader:** Inoculated skips removals inside the cast (fails 6 to 4); stack
points leave out `gas` stand time; docs for `fg.petbuffs`. Tested.

**Shared code:** none changed. Read only: `EncounterHelpers` pet hold,
`RaidDefensive` covers, `SpellIdValue`, core `PetAI` and `Spell`.

**Next window should show:** `--guide` Hand of Sacrifice, tank buttons and
externals passing in every pull, Pain Suppression or a Hand first; A's
opening with no pet first, `fg.petbuffs` `held` then `free`; Vile Gas spread
only on two-player landings, `gas` stands inside waves, Inoculated not worse;
stack points passing; 25H damage by 1:00 up on `f6aff54e5` with the enchant
fix.
