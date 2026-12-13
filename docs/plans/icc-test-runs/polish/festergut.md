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
on `852104884`, from 3.4 s on never more than one. Vile Gas waits only 20 s
from the spore cast (`boss_festergut.cpp:222`), so it can come 8 s after the
burst or 0.3 s before the next wave. Its victim is disoriented 6 s, wandering
up to 2.8 yd, and pulses 8 yd round itself every 2 s; each player hit pulses
too; its aura lands 1.0-1.8 s after the cast record. Malleable Goo flies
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

Dual spec: `spell id` resolves a spell of a bot's inactive spec, while
`CanCastSpell` (`Player::HasSpell`) refuses it, so a ready check on `spell
id` alone passes a spell the bot can't cast.

What kills 25H raids: the berserk. With a fifth healer for a damage dealer at
25 (DC `f291be0`, decision 61) A and B fall 0.1-2.7% of his health short at
5:00 on `347e9b710`. 10H on `f89dd28f9` loses little: tanks at 3 stacks at
4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N on `347e9b710`: 30 kills, clean A 10, B 10, C 10; 1 healer dead to
  his melee at 0:01 (A).
- 25H on `347e9b710`: every pull valid; clean A 3, B 6, C 9, kills A 4, B 7,
  C 9. On `852104884` clean A 3, B 7, C 9; older builds in the boss doc.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `347e9b710` (60
pulls, r11 reader), each fixed r12:

1. Opening spots 7 (25H A 4, C 2, 25N A 1): the slot-6 shaman's heal inside
   his reach as his drift dropped the slots (picked r11 and r12).
2. Vile Gas spread 3 (25N C, 25H B, C): Drain Soul pinning a stand walk
   twice, a victim's goo dodge 8 yd from a tank.
3. Inoculated 2 (25H A, C): goo thrown 0.8-1.2 s before a burst, landing
   4-5 s after it, moved the stack off it.
4. Nitro 2 (25N B, 25H B): a burst carrier's deal erased (a flicker); a
   bot's own goo dodge turning its walk, now skipped by the reader.

Covers, raid heal, lust, stack points, swap, tank buttons, externals and Hand
of Sacrifice pass in every pull; no pull engaged before DC's start step.

Then deaths: 25H at the berserk (Gaseous Blight 290 in 13 pulls, his melee
27 in 14, Blighted Spores 11, Gastric Bloat 4); 25H tanks within 8 s of a
spore burst (decision 58, not built); 10H tanks at 3 Inhaled Blight; a
paladin holder keeping Divine Protection for 3 can fall under 25%, where its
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
- r11: bot healers braked until the pets go loose: their swing is gone, but
  a heal in his reach still turns him (opening 3 to 7 pulls). No far anchor
  flip in a wave's last 4 s (`FG_FLIP_CUTOFF_MS`): worked, Inoculated 7 to 2.
- r12: slot stands kept through his drift before the pets go loose when out
  of his reach; a duty healer in his reach holds every spell till then; stand
  walks break harmful channels; a Vile Gas victim's dodge keeps 12 yd off
  all; goo landing 2.5 s past the burst waits for it; burst carriers keep
  the deal. Untested.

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

## Round 12 (build `347e9b710`, round 11's fixes)

**Read:** `w151-festergut-25n-job19.md` and `w151-festergut-25h-job20.md`;
60 traces, all valid: `--guide` on all, `--flips`, `--goo` and `--vilegas`
where they failed; scratch scans of his target and melee before the pets
went loose against each healer's casts and yards, Vile Gas casts against
each player's spot, stand walks against the bot's last action, goo flight
times against the hits (icch10: within 0.10-0.15 s).

**Deaths:** 25N: iccn19 Icntad (shaman, A) to his melee at 0:01. 25H:
Gaseous Blight 70140 246 in 11 pulls, 70137 44 in 2, his melee 27 in 14 (6
healers at 0:01: icch1, 4, 16, 28 A, icch18, 24 C), Blighted Spores 11,
Gastric Bloat 4, Pungent Blight 2 (icch21 2:14, icch19 4:27), Vile Gas 1.
Not clean: A icch1, 4, 19, 22, 25, 28 wiped at the berserk 0.1-2.7% short,
icch7 killed with 23 dead; B icch20, 23, 29 wiped, icch5 killed with 17; C
icch9 wiped.

**r11 verdict:** the healer brake failed: `dps assist` no longer fires, yet
opening misses rose from 3 to 7 (25N A 1, 25H A 4, C 2). The flip cutoff
worked: Inoculated misses 7 to 2, no far flip under 4 s before a burst.

**Failures:**

1. Opening (7). Every victim is the restoration shaman on slot 6. At
   1.18-1.40 s his drift past 10 yd drops the slot stands; in that tick the
   shaman, walking in about 11-14 yd from him, casts Riptide (Ancestral
   Awakening and Echoes of Light with it); he turns to it 2 ms later and
   hits 30-100 ms after: icch28 Riptide 1.263, hit 1.295 (39k); icch1
   1.404/1.472, 10.1 yd off and walking; icch18 1.183/1.234; icch24
   1.232/1.331. He also turns to healers 12-15 yd off at 1.15-1.29 s without
   a hit (icch13, 22, 25). His zone-wide combat puts every healer on his
   threat list, and the tank's threat is low that early. Slot 6 lies about
   24 yd from his drifted spot, 4 and 5 about 18, so the stand drop is
   needless there.
2. Vile Gas spread (3). iccn9: warlock Icnjal channelled Drain Soul from
   3:23.73 through the wave's end at 3:27.37 and walked only at 3:34.24,
   passing 4.9 yd from the planted Icnjba (slot 4) at the 3:35.287 cast;
   the aura landed on both. icch5: warlock Ichfal, pinned by Drain Soul from
   4:10.21 on a spore ring by slot 11, stood 7.85 yd from Ichfau (slot 9) at
   the 4:19.495 cast. `WalkTo` broke only Ritual of Souls; across 60 pulls a
   scan found stand walks 1.5 s or more late after Mind Flay 119 times
   (1.5-2.2 s) and Drain Soul 92 (up to 10 s). icch18: victim Ichsad (slot
   6) took a `spread` goo dodge 0.7 s after the 3:31.223 cast, to 8.8 yd
   from tank Ichsaa, wandered to 8.0, and 73174 hit the tank at 3:36.3 and
   3:38.3: the spread keepout is 8.5 yd and off inside a wave.
3. Inoculated (2). icch10: goo thrown 0:35.871 on the close stack, landing
   0:41.74; the burst came 0:36.71, but two members dodged and the close
   shift fired at once, so they missed it (22/25 at 2:14). icch3: goo thrown
   0:35.064 on the north far anchor (slot 5), landing 0:40.2, burst 0:36.27,
   3 missed (22/25 at 2:12). The hazard counted from the throw. The two
   late close shifts left open in r11 (`852104884` icch3 2:01, icch7 4:11)
   were the same: goo landing 4.1 and 4.8 s past the burst.
4. Nitro (2). iccn8: spare far carrier Icniar's spore burst at 0:33.397;
   `UpdateDeal` erased it from `fg.carrier` while the wave ran on, its stand
   flipped to close, it boosted at 0:33.454, and the wave cleared at 0:33.603
   (11.8 yd). icch20: mage Ichvah boosted at the wave's start 1:05.869; a
   goo flipped `fg.sporespot` at 1:06.439 and its own `fg.goo` `stand` turned
   it back (8.3 yd), which no boost can foresee.

**Fix:**

- `DesiredStand` (`FestergutStands.cpp`) keeps a slot stand through his
  drift until `fg.petsfree` when `InFgReach` says the slot is out of his
  reach: his melee range for the bot, the 2.66 yd leeway and
  `FG_OPENING_MARGIN` (16.5 yd).
- `IsFgHealHeld` (`FestergutTanks.cpp`): a duty bot healer inside that reach
  before `fg.petsfree` holds every spell; the brake multiplier zeroes
  `CastSpellAction`, heals included, before its heal exemption.
- `WalkTo` (`FestergutActions.cpp`) breaks any harmful channel as well as
  Ritual of Souls; a positive one (Hymn of Hope, Divine Hymn) still pins.
- `GetFgGooDodge`: a Vile Gas victim's dodge keeps `FG_GAS_KEEPOUT` (12 yd)
  off every member and held stand, in or out of a wave.
- `LiveGoo` (`FestergutGoo.cpp`) is every Festergut goo read, past an
  `ActiveGooPositions` check as Putricide's (a has-state read never creates
  the state): inside a wave it skips an impact whose landing
  (`ICC_FG_GOO_SOURCE` at `FG_GOO_SPEED`) is past the latest spore's time
  left by more than `FG_GOO_BURST_LEAD_MS` (2500), so no dodge, shift or
  flip moves a stack before its burst; the tick stores that burst time.
- `UpdateDeal` keeps burst carriers in `fg.carrier` until the wave clears.

**Reader:** `--opening` (each bot healer's slot, nearest yards to him,
untriggered casts within 16.5 yd and his melee on it before the pets go
loose, his non-tank targets), `--pins` (stand walks begun 1.5 s or more after
their stand, a flip, shift or own goo dodge restarting the clock, with the
bot's last other action), `--goo` lists each impact's landing against its
window's burst, and the Nitro line skips a walk the bot's own goo dodge
turned. Tested.

**Shared code:** none changed. Read only: `IcecrownHelpers::IccState` goo list, core `Unit::GetMeleeRange`
and `LEEWAY_BONUS_RANGE`, `ThreatManager` switch rules.

**Next window should show:** `--guide` opening passing in every pull, and
`--opening` with no cast within 16.5 yd before the pets go loose and no tank
death in the first 5 s; Vile Gas spread passing but on a carrier or between
tanks, `--pins` without Drain Soul or Mind Flay walks late; Inoculated
passing everywhere, `--goo` landings past the burst with no flip or shift
before it; Nitro passing; 25H A and B at 8 clean.
