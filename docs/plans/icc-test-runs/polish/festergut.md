# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics, `--flips` for anchor flips and shifts against each burst,
`--opening` for healers in his reach before the pets go loose, `--pins` for
stand walks begun late),
tests in `tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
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
it voids the pull, and a start before the opening walk begins leaves the raid
at the drop. At the engage DC's tank has no threat: his zone-wide combat puts
everyone on his list at 0, so the first threat source takes him: a pet's hit,
a healer's proc or its own `dps assist` swing at 0.2-0.3 s, a druid tank's
bear form at 0.02 s, or a passive pet's buff autocast (21-143 ms in). A
paladin tank 42 yd off has no threat until a hunter's Misdirection carries
some, 0.45-1.75 s in. Healers without an opening spot walk in at the engage,
passing about 11 yd from him; at 1.2-1.4 s he drifts 10 yd off his spawn and
the slot stands drop. A heal cast then within 12-14 yd of him (Riptide,
Renew, Wild Growth) turns him to the healer while the tank's threat is low.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
then Inoculated, while the far stacks walk back to their slots, healing
nothing. The 8 s after a burst are 17% of a 25H pull; the bot healers land
about 37k a second there against 27k elsewhere. A far anchor flip moves a 25
stack 14.4 yd: 1-3 s before the burst it left members out in 11 of 18 cases
on `852104884`, from 3.4 s on never more than one. Vile Gas waits 20 s from
the spore cast (`boss_festergut.cpp:222`): on `ab30657c7` 338 of 366 casts
came 20.0-20.2 s after it, 8 s past the burst, 18 at 21-23 s behind his own
casts. Its targets are picked at the cast round where its target stands (7.7
yd off was hit, 9.1 not). Its victim is disoriented 6 s, wandering up to 2.8
yd, and pulses 8 yd round itself every 2 s; each player hit pulses too; its
aura lands 1.0-1.8 s after the cast record. Malleable Goo flies
from Putricide's balcony at 12 yd/s, landing 4-7 s after the throw (within
0.15 s of the hits); one thrown just before a burst lands up to 5 s after it.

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
25 (DC `f291be0`, decision 61) A and B fall 0.4-1.6% of his health short at
5:00 on `ab30657c7`. 10H on `f89dd28f9` loses little: tanks at 3 stacks at
4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N on `ab30657c7`: 30 kills, clean A 10, B 10, C 10, no death.
- 25H on `ab30657c7`: every pull valid; clean A 3, B 7, C 8, kills A 6, B 7,
  C 9. On `347e9b710` clean A 3, B 6, C 9; older builds in the boss doc.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `ab30657c7` (60
pulls, r12 reader), each fixed r13:

1. Opening spots 2 (25H A, 25N C): a hunter's `pet acid spit` had its Worm
   spit on him inside the pet hold, turning him to it before the tank (a pet
   before the tank was picked r7, r8 and r13, a different path each; a
   fourth round hits the stuck rule); one 25N raid never left the drop,
   cause not in the trace, which `fg.openwait` now names.
2. Vile Gas spread 2 (25H A, C): the slot-5 healer walking back from a goo
   wait into its neighbours as the gas was cast, or cast on at the spread
   spot and then walking home (picked r7-r13, a new cause each round).
3. Tank buttons at 3 Inhaled 1 (25H A): a paladin holder at 23% after a
   burst at 2 stacks spent Divine Protection (decision 71), none left at 3.
4. Nitro 1 (25H A): a melee he flickered to for 0.2 s, not a tank (reader).

Covers, raid heal, lust, stack points, swap, externals, Hand of Sacrifice
and Inoculated pass in every pull; no pull engaged before DC's start step.

Then deaths: 25H at the berserk (Gaseous Blight 300 in 14 pulls, his melee
16 in 11, Gastric Bloat 5, Blighted Spores 5), Pungent Blight 2; 10H tanks
at 3 Inhaled Blight; a paladin holder keeping Divine Protection for 3 can
fall under 25%, where its class nodes cast Lay on Hands or Divine Shield and
the bubble hands him on.

**Fixes in place**

- r1: ICC opener on him, brake for damage dealers at 100% of the holder's
  threat in his melee range, 120% out, release 10 under. Kept.
- r2: drag spot latched as it begins; a tank's last ready button kept for 3
  Inhaled Blight, spent there under 70%; spore halves at 25; redirects on the
  holder or the taker (1166 of 1220 casts).
- r3: drag spot short of his chase stop by his overshoot (drags from 0:30 82
  to 16-17); ranged on slots 11-18 first (Vile Gas inside at 3 stacks 22 of
  53 to 0-2).
- r4: far anchors home between waves when clear. Worked at 10H.
- guide (decision 62): planted healers, a priest external at 3 Inhaled
  Blight, Pungent Blight's cover on the raw hit with a shadow Aura Mastery.
- r6 (decisions 72, 104, 114): opening spots, Hand of Sacrifice with HoTs on
  its paladin, Nitro Boosts past 15 yd.
- r7: pets passive until a tank held him 2 s (cap 5 s); tank stance above the
  stand walk; Vile Gas neighbours step 12 yd clear; the Hand probe.
- r8: spec-aware externals; pet buff autocasts held; Vile Gas step inside a
  wave when it can rejoin; the planted healer last as a spare carrier.
- r9: opening waits on a Ritual of Souls portal; a global cooldown cover's
  holder casts nothing else; walks redirect at once; the deal kept through
  the burst; Killing Spree held on a stack; Vile Gas caught at its cast; a goo
  wait spreads. Covers 6 to 0.
- r10: opening walks keep each pet's clearance; goo dodges keep 12 yd off
  other Vile Gas victims. Worked on `852104884`: 0 of 60 engaged early (85
  of 103), no gas shared through a goo dodge, `goo` branch never used.
- r11: bot healers braked until the pets go loose: their swing is gone, but
  a heal in his reach still turns him (opening 3 to 7 pulls). No far anchor
  flip in a wave's last 4 s (`FG_FLIP_CUTOFF_MS`): worked, Inoculated 7 to 2.
- r12: slot stands kept through his drift before the pets go loose when out
  of his reach; a duty healer in his reach holds every spell till then; stand
  walks break harmful channels; a Vile Gas victim's dodge keeps 12 yd off
  all; goo landing 2.5 s past the burst waits for it; burst carriers keep
  the deal. Worked on `ab30657c7`: opening heal hits 7 pulls to 0, no walk
  held by Drain Soul or Mind Flay, Inoculated 2 to 0, no gas shared through
  a dodge.
- r13 (decision 58): while Vile Gas is due (`fg.gasdue`) a spread ranged or
  healer starts no stand walk; a ranged or healer victim holds its cast spot
  (stand `gassed`); `pet acid spit` held with the pets; the holy paladin and
  discipline priest heal the holder after a burst at 2-3 stacks under 50%;
  `fg.openwait`. Untested.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat, so a 90% cap throttles them all fight in a race decided by 0-3%.
- A fixed threat headroom on the opening brake: 1-2% of the damage idles.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); shared code for every raid.
- Loosening the r1 brake: the rips it stopped killed 7 damage dealers in 4
  of 30 pulls.
- The drag to his full chase stop (r2): he walks on 0.57 d + 2 yd past.
- Ranged on 4 and 5 first: at 3 stacks only 7 then stand past Vile Gas.
- Healers healing on the walk (r4): "set facing" and the healthstone use take
  a walking healer's tick first.
- The last button at 2 stacks under 40% (r5): 7 holders died at 2 of those
  keeping it, 7 of 25 at 3.
- Beacon, Earth Shield and Sacred Shield on the holder (r5): they follow the
  main tank flag, not the holder.
- Parry haste from melee in front (r5): 0.383 hits a second against 0.394.
- A tank button timed to each burst (r5): 11 of 50 holders with one up died
  against 18 of 129 without.
- Far stacks staying put after the burst (r5): Vile Gas can come 8 s later.
- Aura Mastery on spore bursts too (decision 98): its 2 min cooldown fits
  only the two Pungent Blights.
- Nitro Boosts on the holder's drag (r6): the drag assumes a 7 yd/s tank.
- The Vile Gas victim stepping away (r7): it is disoriented. Slots 14.5 yd
  apart: a new layout for a 6 s problem.
- Pet buffs held before the engage (r8): nothing restores them outside the
  fight; the fight hold came first in 47 of 47 pulls.
- No Ritual of Souls at all (r9): two helpers finish one within 0.6 s.
- Leading the shared cover window by a global cooldown (r9): it moves every
  raid's covers.
- Undoing r9's immediate redirect for opening walks (r10): any re-aim
  converges on the tangent. One wider margin for every bot (r10): a pet's
  offset depends on its reach, and past 28 yd no ring chord passes.
- The shared ICC opener holding healers (r11): shared code for every ICC
  boss, where Festergut's brake already covers it.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); every difficulty and size unless the
mechanic is heroic only (30); two far spore groups at 25 (15); redirects on
cooldown on the holder or the tank taking him over (19); the holy paladin and
discipline priest heal the holder first after each burst and at 2-3 Inhaled
Blight under 50% (58; built r13 as one window: 8 s past a burst, 2-3 stacks
and under 50% together); the video guide folded in (62); the swap at 9 and
personals only under 25% (71); a paladin's Hand of Sacrifice at 3 Inhaled
Blight with HoTs on it (72); opening spots outside his aggro range (104);
Nitro Boosts where a run decides a death (114); every mechanic executed in
every pull, not in some or half (r7, 25N's misses fixed too, 131). No done
call yet.

**Open questions:**

1. Decision 58 reads two ways: one window (8 s past a burst, 2-3 stacks and
   the holder under 50% together) or two. Built as one, which covers the
   icch10 miss and leaves the raid heal alone otherwise. Recommendation: keep.

Answered: question 1 plan decision 203 (keep). The round 13 reviewer's
stuck-rule question for `opening` and `vile gas`: plan decision 204 (both
keep polishing).

## Round 13 (build `ab30657c7`, round 12's fixes)

**Read:** `w152-festergut-25n-job19.md` and `w152-festergut-25h-job20.md`;
60 traces, all valid: `--guide`, `--opening`, `--pins` and `--bursts` on
all; scratch scans of Vile Gas casts against the Gas Spore casts and each
player's track, the pre-pull walks, the 10H traces' opening swings.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 255 in 12 pulls, 70137 45
in 2, his melee 16 in 11, Gastric Bloat 5, Blighted Spores 5, Pungent Blight
2 (icch18 2:13, icch11 4:28), Malleable Goo 1; all but Pungent Blight at the
berserk. Not clean: A icch1, 7, 19, 22 wiped 0.4-1.6% short, icch4, 13, 16
killed with 22-28 dead after the berserk; B icch5, 8, 23 wiped; C icch9
wiped, icch24 killed with 22 dead.

**r12 verdict**, the same in every comp: the opening heal hold worked (no
healer hit or dead at 0:01, against 7 pulls and 6 deaths; one Renew within
16.5 yd at 2.2 s drew no turn). The channel break worked: no late walk after
Drain Soul or Mind Flay (92 and 119); of 28 late walks 21 waited out goo on
their stand, the rest followed Evocation (2.1-4.0 s), Divine Hymn or casts
(1.5-1.8 s). Goo landing waits worked: Inoculated 2 pulls to 0. No gas
shared through a dodge; no carrier deal flicker.

**Failures:**

1. Opening (2). icch28 (A): hunter Icieau's `pet acid spit` at 0.31 s (Kill
   Command 0.19 s) inside the pet hold: `CastPetAcidSpitAction` has the pet
   cast on the owner's target past its passive state. He turned to the
   hunter at 0.26 s, Icieax 1.31, the Worm 1.52, the tank 2.05; the paladin
   tank 41 yd off had threat only from Misdirection (1.70) and its taunt
   (1.79). No damage. iccn27 (C): the raid never left the drop in its 30 s
   pre-pull window (elsewhere walks began 7.8-30 s before), all 25 there and
   alive at 80-95% mana, DC's prep 67.5 s against about 34; no pre-pull note
   reaches a trace, so the gate is unknown.
2. Vile Gas spread (2), both the slot-5 healer, third cycle, 8 s past the
   burst. icch13 (A) 2:08.7: goo on slot 5 sent it to a goo wait spot east
   of slots 14 and 16, 9.1-9.9 yd from them; as the goo aged out it walked
   back between them from 2:06.9, and the cast came mid-walk 3.9 and 7.7 yd
   from them: 4 hit. icch12 (C) 2:05.3: cast on it alone at the spread
   spot; it then walked to slot 5, and Ichman, stepping off the cast spot,
   stepped toward it: 69248 disoriented 3 at the landing, two pulses hit
   Ichman 6 yd off.
3. Tank buttons (1). icch10 (A): paladin holder Ichkaa at 23% after the
   1:17 burst at 2 stacks cast Divine Protection at 1:21.1 (decision 71),
   nothing at 3 stacks 1:38-2:08. Over 30 25H pulls, 189 bursts: the holder
   under 50% in 67, under 25% in 8, no tank death before the berserk, the
   holder getting 16-28% of bot healing.
4. Nitro (1). icch10: melee Ichkan boosted at 0.43 s on its opening walk
   while his target 0.30-0.49 s (zone threat noise); the rule is about the
   tank he is on.

**Fix:**

- `UpdateGasDue` (`FestergutTick.cpp`) latches each burst's time; `fg.gasdue`
  is 1 from 5.5 to 11.5 s past it (`FG_VILE_GAS_AFTER_BURST_MS` less
  `FG_VILE_GAS_LEAD_MS`, plus `FG_VILE_GAS_LATE_MS`) until a Vile Gas cast.
  `IsFgGasHeld` (`FestergutGoo.cpp`): a ranged or healer bot outside a wave
  with no member or held stand within `FG_SPREAD_KEEPOUT` (8.5 yd) starts no
  stand walk (`fg.gashold`).
- `DesiredStand`: a ranged or healer Vile Gas victim, no carrier, holds its
  cloud spot (stand `gassed`) while the gas lasts; tanks and melee as before.
- `FestergutDefinition.cpp` blocks `pet acid spit` while `IsFgPetHeld`.
- Decision 58: `GetFgHolderHeal` (`FestergutDefensives.cpp`) and `icc
  festergut holder heal` at `ACTION_RAID + 0.5`, below the stand walk: a
  holy paladin or discipline priest bot, once the pets are loose, within 8 s
  of a burst at 2-3 stacks, heals the tank he is on under 50% with
  `CastRaidThroughputHeal`, not while a Pungent cover is pending
  (`fg.holderheal`).
- `fg.openwait` (`UpdateOpeningReady`): the opening gate, re-written every
  fight tick so it reaches the trace; `5` (review) when it never ran before
  the engage, which `0` would have passed off as ready.

**10-man check (review):** `HEALER_SLOTS_10` starts on slots 1-3, 18 yd out
inside his aggro range, so neither healer has an opening spot; both walk in
at the engage and his drift can bring both into `InFgReach`, holding both
until `fg.petsfree`. On 10H traces his 0-stack swing is 15-21k at about 1.7
and 4.1 s, the tank's worst 73% at 5.9 s: two or three unhealed swings on a
full tank. No change; the boss doc's Known gaps names it.

**Reader:** `--pins` restarts on the bot's own `fg.gashold` and at the end
of a goo throw's 8.5 s within 7.5 yd of the walk's spot (28 late walks to 7
on `ab30657c7`); the Nitro line counts only a tank as his; the opening line
names `fg.openwait` when a bot was off its slot. Tested.

**Shared code:** none changed. Read only: `CastRaidThroughputHeal`
(`RaidCombatHelpers.cpp`); the hunter's `pet acid spit`, blocked by name.

**Next window should show:** `--guide` opening passing in every pull, no
pet on him before a tank, its line naming the gate if a raid stays at the
drop; Vile Gas spread passing but on a carrier or between tanks, with
`fg.gashold` `hold` notes 5.5-11.5 s after bursts; tank buttons and Nitro
passing; `fg.holderheal` `due` only after bursts, `--bursts` holder share
up, `--healers` walking no longer; 25H A and B at 8 clean.

