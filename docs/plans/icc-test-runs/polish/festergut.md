# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics, `--flips` for anchor flips and shifts against each burst),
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
some, 0.45-1.75 s in. Healers without an opening spot walk in at the engage
past him; at about 1.25 s he drifts 10 yd off his spawn, the slot stands
drop, and a healer's generic `dps assist` swings at him.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
then Inoculated, while the far stacks walk back to their slots, healing
nothing. The 8 s after a burst are 17% of a 25H pull; the bot healers land
about 37k a second there against 27k elsewhere. A far anchor flip moves a 25
stack 14.4 yd: 1-3 s before the burst it left members out in 11 of 18 cases
on `852104884`, from 3.4 s on never more than one. Vile Gas waits only 20 s
from the spore cast (`boss_festergut.cpp:222`), so it can come 8 s after the
burst or 0.3 s before the next wave. Its victim is disoriented 6 s, wandering
up to 2.8 yd, and pulses 8 yd round itself every 2 s; each player hit pulses
too; its aura lands 1.0-1.8 s after the cast record.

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
25 (DC `f291be0`, decision 61) A and B fall 0.3-1.7% of his health short at
5:00 on `852104884`; Pungent Blight kills only players a late flip left
without Inoculated. 10H on `f89dd28f9` loses little: tanks at 3 stacks at
4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N on `852104884`: 30 kills, clean A 10, B 10, C 10; 3 healers dead to
  his melee at 0:01 (A).
- 25H on `852104884`: every pull valid; clean A 3, B 7, C 9, kills A 4, B 8,
  C 9. On `2ecfc013c` clean A 5, B 5, C 9; older builds in the boss doc.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `852104884` (60
pulls, r11 reader):

1. Inoculated 7 (25H A 5, C 2): 5 after a far anchor flip 1.0-2.8 s before
   the burst, fixed r11; 2 after a close shift 0.65-1.0 s before it, open.
2. Opening spots 3 (25N A): a healer killed by his melee at 1.3 s, fixed r11.
3. Nitro 3 (25H A 2, C 1): a late flip (r11 covers it), a Vile Gas step
   0.76 s after the boost, a deal flicker; open, minor.
4. Vile Gas spread 1 (25H C): a healer walking back from a goo wait passed
   the victim at the cast; open, minor.

Covers and raid heal pass once a Pungent Blight the kill cut off is skipped
(r11 reader); lust, stack points, swap, tank buttons, externals and Hand of
Sacrifice pass in every pull. The r10 opening fix held: no pull engaged
before DC's start step, nearest unit before the engage 23.7-25.0 yd.

Then deaths: 25H at the berserk (Gaseous Blight 270, first at a median
5:00-5:02, his melee 18, Blighted Spores 9, Gastric Bloat 8); 25H tanks
within 8 s of a spore burst (decision 58, not built); 10H tanks at 3 Inhaled
Blight; a paladin holder keeping Divine Protection for 3 can fall under 25%, where its
class nodes cast Lay on Hands or Divine Shield and the bubble hands him on.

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
- r11: bot healers braked until the pets go loose; no far anchor flip in a
  wave's last 4 s (`FG_FLIP_CUTOFF_MS`), the shift takes the goo. Untested.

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
Blight under 50% (58, not built); the video guide folded in (62); the swap at 9
and personals only under 25% (71); a paladin's Hand of Sacrifice at 3 Inhaled
Blight with HoTs on it (72); opening spots outside his aggro range (104); Nitro
Boosts where a run decides a death (114); every mechanic executed in every
pull, not in some or half (r7, 25N's misses fixed too, 131). No done call yet.

**Open questions:** none.

## Round 11 (build `852104884`, round 10's fixes)

**Read:** `w150-festergut-25n-job19.md` and `w150-festergut-25h-job20.md`;
60 traces, all valid: `--guide` on all (r10 and r11 reader), `--flips` on
all, `--race` and `--tanks` where deaths fell; scratch scans of his melee
hits before the pets went loose with each victim's actions before them, the
pre-roll nearest units, every far anchor flip and shift against its burst's
Blighted Spores (30 25H pulls), Nitro walks, Vile Gas aura and damage lag
after the cast record (304 casts).

**Deaths:** 25N: iccn7 Icnhac (priest) at 1.323 s, iccn19 Icntad (shaman)
1.333 s, iccn22 Icnwad (shaman) 1.340 s, all A, to his melee. 25H: Gaseous
Blight 70140 224 in 11 pulls, 70137 46 in 2, his melee 18 in 9, Blighted
Spores 9, Gastric Bloat 8, Pungent Blight 3 (icch1 2:11, icch10 4:28, icch16
4:29: each a player a late flip left out of a burst), Malleable Goo 1. Not
clean: A icch1, 4, 13, 16, 19, 22 wiped at the berserk 0.3-1.7% short, icch25
killed with 23 dead; B icch20, 23 wiped, icch29 killed with 25; C icch24.

**r10 verdict:** worked. Engaged before DC's start step 0 of 60 (85 of 103),
nearest non-tank unit before the engage 23.7-25.0 yd, every opening slot
held. Goo dodges: `spread` 1102, `stand` 1868, `tight` 14, `goo` 0; no Vile
Gas shared through a dodge. Covers' 2 misses (iccn25 A, iccn26 B) are a
second Pungent Blight cast at 4:24-4:25 that the kill at 4:25.7-4:26.8 cut
off: a reader rule, fixed. 25H A 3, B 7 clean: not yet 8.

**Failures:**

1. Healers hit in the opening (3 deaths, 12 more pulls with a healer his
   first victim at 0.17-0.34 s). Slot 1-7 healers wait at the drop and walk
   at the engage along his path to the main tank. At about 1.25 s he is 10
   yd off his spawn, `DesiredStand` (`FestergutStands.cpp`) drops the slot
   stands, nothing owns the healers' attack family, and generic `dps assist`
   fires (1295-1302 ms); the healer swings in his reach (an Improved Leader
   of the Pack heal at 1304-1316 ms shows the crit), he turns and kills it
   20-30 ms later, under the 300 ms snapshot. The early first victims each
   followed that healer's `dps assist` at 75-266 ms. `RaidOpener.cpp` holds
   only `IsRaidDpsBot`, `UpdateBrake` (`FestergutTanks.cpp:131`) skips
   healers, `ResolveTarget` returns nothing for them.
2. Inoculated (7 25H pulls): 5 follow a far anchor flip late in the wave
   (icch28 4:11 1.3 s before the burst, 5 of 9 missed; icch1 1:17 2.8 s;
   icch12 2:45 2.2 s; icch10 4:07 1.0 s; icch16 2:43 2.5 s and 4:10 2.0 s).
   `UpdateFlips` (`FestergutGoo.cpp:56`) flips any time in the wave; the
   stack walks 14.4 yd and its members arrive after the burst. Over 30 pulls:
   flips 1-3 s before the burst 18, 11 with a miss (5/9, 5/8, 3/7, 2/16,
   2/8, 2/7); from 3.4 s on no miss of more than one. 2 follow a close shift
   (icch3 2:01 1.0 s before, 3 melee 7.3-7.9 yd off the tank carrier; icch7
   4:11 0.65 s, 2 melee 11.6-11.9 yd off): left open.
3. Nitro (3): icch6 3:24.9 a late flip then the burst (12.3 yd); icch1
   4:50.3 a gas step 0.76 s after the boost (12.4); icch7 0:26.5 a deal
   flicker sending the bot back 183 ms later (3.2 yd). Left open.
4. Vile Gas (1): icch12 2:53.4 on a slot-14 ranged; a slot-5 healer walking
   back from a goo-wait spread spot passed 1.2 yd from it at the cast, the
   gas step began 0.74 s after, the aura landed on both at +1.57 s. Left
   open (Known gaps).

**Fix:**

- `IsFgBraked` (`FestergutTanks.cpp`) is also true for a duty bot healer
  until `fg.petsfree`: the brake block holds its `dps assist` and pickers,
  the multiplier zeroes all but heals on him, the brake stop ends a swing.
  Healers stay out of `fg.brake`, so `--race` brake time is unchanged.
- `UpdateFlips` takes the soonest Gas Spore's time left (`SporeLeftMs`, now
  shared with `UpdateGasClouds`) and leaves both far anchors alone inside a
  wave under `FG_FLIP_CUTOFF_MS` (4000); `UpdateShifts` then moves the stack
  at most 7.5 yd off one impact. The leg flip is unchanged.

**Reader:** `--guide` opening counts non-tank melee hits until the pets go
loose (or a tank took him, if later): it now fails iccn7, iccn19, iccn22.
Covers and raid heal skip a Pungent Blight cast that lands after the pull's
end: iccn25 and iccn26 pass. New `--flips`: each far flip and shift inside a
window against its burst, the stack's living bots and those its Blighted
Spores missed. Tested.

**Shared code:** none changed. Read only: `RaidOpener.cpp`, `ICCSeams.cpp`,
core `ThreatManager` (victim switch 110%/130%) and `Unit::EngageWithTarget`.

**Next window should show:** no healer hit by his melee before the pets go
loose (`--guide` opening passing in every pull); `--flips` with no far flip
under 4 s before its burst and far shifts there keeping their stacks whole;
Inoculated failing only on a late close shift; covers and raid heal passing
everywhere; 25H A and B at 8 clean.
