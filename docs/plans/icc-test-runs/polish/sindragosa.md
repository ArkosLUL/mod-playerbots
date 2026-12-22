# Polish log: Sindragosa (25N, 25H, 10N, 10H)

Trace slug `sindragosa`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-sindragosa`: the raid is set on S (4449.19, 2484.57, 203.38)
on the balcony and the tank inside lair trigger 5604 at (4424.50, 2461.00),
24.2 yd off L, which flies her in; the tank walks to T and her landing
about 4 s later pulls. Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2
healers. Reader `tools/botobs/bosses/sindragosa.py` (`--guide` for the
guide's and the plan's tactics, `--air`, `--model`, `--cold`, `--last`,
`--unchained`, `--tanks`, `--stands`, `--hits`, `--tail`), tests in
`tools/botobs/tests/test_sindragosa.py`. Mechanics, layout and decisions:
`docs/raids/icecrown-citadel/sindragosa.md`. Older rounds:
[history](history/sindragosa.md).

## State

**Fight model.** Ground, an air phase 50 s in and every 110 s above 35%,
then the last phase (Mystic Buffet every 6 s on all in her sight, 8 s,
stacking; a beacon every 18-22 s, its tomb about 7 s later). Air: she
flies to the beacon point (4476.0, 2484.4, 247.9), casts 2/5/2/6 beacons,
bombs four times from the far station (markers 6 s apart, each blast 5.5
s after its marker, tombs block sight) and lands at L 5.5 s after the
4th; air damage only as she rises, beacons and lands. Ice Tombs (652,626
at 25, 301) land about 0.25 s before the 1st marker, so the 4th blast
comes about 23.9 s after them and Asphyxiation (8% a s, 22.5 s after
landing) 1.4 s before it. Ice Tomb 70157 skips a unit already carrying
it, so a beacon pair takes 2 x 16k but one tomb each. Asphyxiation strips
69700 (99% frost cut, untargetable): the prisoner is healable, in sight
only within about 2-2.3 yd of its block's centre, where no bot goes
(358). A point inside a tomb's ice block fails the core's sight check, so
ground area spells aimed at a tomb never land; the core adds the tomb's 6
yd combat reach to an area spell's radius. Blistering Cold: Icy Grip 33.5
s after the pull (32-37 s after touchdown), skipping holders of her Tank
Marker 71038 (her melee in the last 30 s), then a 5 s cast, 25 yd. Tail
Smash 20 s after the pull (16-20 s after touchdown), then every 22-27 s,
1 s cast, 20 yd round a point 20 yd behind her; one due in the Cold cast
fires as it lands; a holder within 5 yd of her makes her facing noise.
Cleave chains 10 yd off her victim through her front; Frost Breath is a
24° cone (10N 75°), 60 yd, plus anyone within 2 yd of her centre. 25H
Frost Bomb hits 150-200k, prisoners too; 25H runs under the 30% zone buff
(205). Her fly-in ends facing east 4.7-5.7 yd off L.

**Her chase** (boss doc Layout): a far new holder pulls her 16-31 yd.

**Layout (334-340 r24, F and free out r25, S, H, HT and one tomb spot
r28).** She is held at L (4419.19, 2484.57) facing east, her side to the
balcony: the holder waits at T before every landing (the pull and each
air release, the free tank at F), so she lands facing it. The Cold run
drifts her about 6 yd east a Cold. Stands polar from her latched spot (θ
from +x north toward +y west; latched while she stands still, 2 yd drift;
round L through the fly-in and air phases): T 270°/18, M 13°/17, F
320°/14 (the free tank between swaps, 293, 298, 357), Tout 270°/27, free
out 300°/27 turned 15° then 30° toward her tail, the last phase's tomb
333°/20 (384); the Tail Smash point 90°/20. Ground stands that stay while
S lies 28-36 yd off her latch (383): S (4449.19, 2484.57) ranged DPS and
circles, H (4448.19, 2478.57) healers, HT (4447.19, 2464.57) the last
phase's holder healers. Cold runs: melee `step` on their own line to 27
yd (M's at L (4445.50, 2490.64)), ranged, healers to their stand, in the
last phase all behind the newest tomb at 28 yd (385), other tanks the
escapes 0°/30, 20°/30, 40°/31. Hides behind the last-phase tomb from her:
melee +3°/4 yd, ranged and raid healers +3°/8, holder healers -3°/8. The
free tank waits 13 yd behind the beacon's spot from her (326). Air: stage (4453.0, 2484.57); beacon
pairs P1 (4426.0, 2479.57 and 2482.57) nearest her, P2 (4438.0, 2487.57
and 2490.57) and P3 (4438.0, 2471.57 and 2474.57) behind it; 10-man P1;
triangle centre (4434.0, 2481.07). At L every air spot is on S's side,
53° or more off her breath line. Bomb hides 3.5 yd behind a tomb, buffet
hides as above, tanks' 4, each stepping 1 yd in while off the floor but
never under 2.5 yd from its centre (r26). Floor z 203.4,
checked within 1.5 yd of L's height (the lower step at (4437.1, 2445.2)
z 199.5 fails); her snapshot z up to 3.4 yd over it.

**Heroic carriers (368, r27; 383, r28).** Six slots on five places:
healers 1 and 3 (4444.19, 2454.57), 2 (4472.94, 2484.57); DPS 4 (4442.94,
2509.57), 5 (4464.69, 2464.07), 6 (4464.19, 2504.57); each role its own
first, then the other's. At L 21.8-22.6 yd apart, 21.5+ off S, H, M, F,
T, 24+ off the Tail Smash point; `BACKLASH_KEEP` 21.5. Only 1 lies within
38 yd of T; `free out` is 13 yd off it, the melee step 19 off 4. A
carrier waits there from 29 to 42 s after the last Unchained Magic cast
(`stay N`). With Instability in the last phase only 2, 4 and 6, shared.
Normal skips the places.

**Tomb model (359, r26; boss doc Duties).** Air tombs are held to a
horizon 0.4 s after the 4th blast: an action goes through only while its
top roll fits the tomb's spare over floor (10%, 10-man 15%) plus margin
(1%, 2%); drain prior 0.5%/s, swings 1.5x top roll, ranged pick by spare
per attacker, `near` picks, hides by tank and DPS takers (r27).
`sg.tombmodel`, `--model`, `359 hold`.

**Status on 533cbd94e** (60 pulls, one per pool; 0 clean), closest and
median:

- A: 25N 9.8%, 19%; 25H 11%, 20%.
- B: 25N 11%, 20%; 25H 21%, 23%.
- C: 25N 15%, 16%; 25H 15%, 19%.

**Open failures**, ranked by `--guide` fails of those 60 pulls:

1. Last phase: `buffet peak` 59, `357 swap` 57, `buffet cover` 51,
   `healer hide` 40, `last covers` 26, `swap stacks` 25, `swap rhythm`
   22, `328 tomb arrival` 16.
2. Air tombs: `asphyxiation` 53, `359 hold` 49 (tombs high, not early
   breaks), `356 break` 37.
3. `cold hits` 33, `383 holder cold` 17, `backlash` 15 (all 25H).
4. `front hits` 25; `131 tail smash` 27 (waived, 276).


**Fixes in place** (verdicts on 533cbd94e)

- Hold or pass: r1-r10 (user answers below; the r2 holder, pets off a
  floored tomb, r3 tank stance, r4 raycast hides and crowded cast cut, r7
  no opener target, heroic stage walk clear of Instability, r10 re-pick,
  wait, tombed-holder taunt); animated 244, 246, 248, 249, 131 wait; r12
  latch drop, swap taunt in 5 yd of T; r14 floor height check, edge
  spots; r15/r16 stage detour; r18 air floor 10% (15%), burst over 15%
  spare, prisoner heals (300); r23 326, 327; r24 the rework 334-340. r28
  replaced the heal-range nodes (r11, r17) and alternating beacons (r21).
- r25 357 (`357 swap` 57 fails). Back-outs not met: `SWAP_TAUNT_AFTER_MS`
  8-10 s (holder deaths at breaths), `HIDE_WALK_LEAD_MS` 3000 (a ranged
  bomb death after `wait`), melee tombs to 90° (melee `front hits`).
- r26 358 and 359: hold the tombs (no model-made early break) but high.
  `BLOCK_KEEP` 2.5 kept.
- r27: 366's melee step, 368 and the tomb retune hold; 367's Disengage
  and `own`'s edge spots failed, fixed r28 (verdict in Round 28).
- r28 (to judge): 382-385 (Round 28).

**Ideas rejected**

- Her facing south with the raid east: an escape and spot B off the floor
  at the old hold spot. Holding her on the balcony (x 4450): S lands on
  its edge. Re-dragging her south in the last phase: the holder's walk
  round her sweeps breath and tail over the raid.
- Bomb hides on the nearest tomb within 5% of the healthiest (r3): all
  pile onto one; one hide tomb per bomb: against 142.
- A Frost Resistance Totem (r10): party-only. Skipping nodes whose walk
  crosses the Tail Smash zone: every one from S does. A healers' Cold run
  across her breath line (r11): Cleave killed its walk back. A 2 yd floor
  height check off her snapshot z (r14): it sits 3.4 yd over the floor.
- Letting the F free tank cast for threat (r17): its low threat cost no
  holder.
- Burst cooldowns on held air tombs already at the wear line (r18): they
  overshoot the floor.
- A higher floor for every last-phase tomb (r21, r23): only covered ones
  need it. Covering a stacked hider's tomb (r23, r24): 25N last-phase
  Asphyxiation 340, then 189 ticks (72 without), `buffet cover` no better.
- Ground area spells aimed at a tomb (r25): its ice block fails the sight
  check; the AoE aims between tombs.
- Floor gates on aimed damage alone (r18-r25): splash, ground ticks and
  procs broke 62 25H air tombs early on d8e1b007f (359).
- Carrier places 23 yd apart, or clear of the melee step too (r27): no
  five fit the balcony.
- A last-phase tomb at 336° (384's number): M and H 12.1 and 10.9 yd off
  it against the 12 yd dodge; 333° gives 13.0 and 11.6 (r28). Place 5 for
  Instability in the last phase: 17.5 yd off HT.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): every
difficulty and size, a design without the class skips the job (30);
Instability hold (83); healer carriers stop in the last phase (84, heroic
only since 244); healer split (85); Nitro budget (114); spare Aura Mastery
(118); every mechanic in every pull (131); heroic grip stop (141); bomb
hides over every held tomb (142); a heroic carrier keeps its ground node
into the air until Instability drops (149); HoTs and shields on both
tanks through her fly-in (172); the stuck rule waived for `backlash`
until it passes (187), for `asphyxiation` (188) and `131 tail smash` (276)
while each round's fix holds for its own cause; melee DPS keep breaking
air tombs after she lands (196); a healer in heal reach of a tank under
50% stops its stand walk (197); the holder survives the first Cold: HoTs
before the grip, externals through the Cold and the first landing, its
button saved for the Cold (209, its heal-range runs replaced by 383); five
healers at 25H (220, 244); healer carriers heal to 5 stacks once 209 is measured
(211, waiting); last phase: normal carriers cast to 2 Instability (lane
may tune 2-3), heroic ones stay silent, a holy paladin's Divine Shield or
a mage's Ice Block once, every carrier free under her 8% (244); tank buttons from 3 Buffet stacks (lane may tune 3-5),
externals at 5, no taunt from a tomb (246); last-phase melee chilled or
hiding wear the newest tomb to its floor (248); a rogue at its Chilled
stop casts Cloak of Shadows when ready and keeps attacking (249); 83, 211,
141, 197 and 209 numbers lane-tunable (250); 25H Tail Smash hits fixed without asking (265); the free
tank off her, auto attack off (293); the last phase's free tank waits at F
between swaps, walks to T for each (298); DPS personal burst saved for air
tombs (299); asphyxiating prisoners healed where healers see them (300);
Ice Tomb health as the server has it (301); the last phase's free tank
hides from 1 Buffet stack behind the newest tomb, waiting 12 yd off its
beacon (326), takes her back at ≤ 2 stacks (327); she is held at
L facing east with the raid on the balcony at her north flank (334); the
test starts on the balcony (335); air tombs as a triangle of pairs (336);
the Cold run kept (337); warlocks leave Icy Grip by Demonic Circle (338);
every air tomb held until the
4th bomb, then broken at once, ground AoE between the tombs, melee on
tombs 40° or more off her line to her tank and over 10 yd from it, ranged
casts landing 0.4 s after the 4th blast, 25N's lone tomb stays in P1
(356, replacing 171 and 247); the free tank waits at F 320°/14 on the
melee side toward her head, its Cold run 300°/27, the swap right after
the breath from T, last phase only; the taunt may move to 8-10 s after
the breath if holder deaths rise (357, replacing 328's wait move); no bot
heals from inside an ice block, air or last phase, beacons keep their
pre-shields and HoTs (358, reversing 313); a damage model keeps every air
tomb alive until the 4th Frost Bomb lands and breaks them all as fast as
possible after it, the 10% hold its target, lowered only while no tomb
breaks early (lane may tune; 359, replacing 356's floor gates); melee
leave the Cold along their own line to 27 yd (lane may tune 26.5-29.5),
ranged to S (366); gripped hunters Disengage, mages
Blink, only onto a clear landing (367); six heroic carriers on five
balcony places 21.5+ yd apart, two sharing one, `CAST_REACH` 50, normal
unchanged (368, replacing 355); a leap always toward the dodge spot
(382); ranged DPS fixed on S, healers on H, nobody walks after a Cold,
heroic carriers wait at their place (383); one last-phase tomb spot 20 yd
off her (lane may tune 2 yd and 5°), hides by role, two spots again if it
freezes another in 3 of 30 pulls or non-tanks' Buffet peaks rise (384,
replacing 245); the last-phase Cold dodged behind the tomb (385); no tank
place or tank run changes. Done call: not done; baseline f6aff54e5, 0
clean of 60 on 533cbd94e.

**Open questions**: none.

## Round 28 (382-385; w204 on 533cbd94e)

**Read:** decisions 382-385 with 209, 245, 254, 326, 338, 353-357 and
366-368; w204 25H job 1 and 25N job 2 (533cbd94e, 30 pulls each, all
wipes) with every pull's `--guide` and snapshots.

**Deaths a pull** (533cbd94e): 25N Frost Aura 9.7, her melee 7.2, Cleave
4.3, Frost Breath 3.4, Chilled 2.3, Blistering Cold 1.8, Backlash 1.4, Ice
Tomb 0.47, Asphyxiation 0.30, Tail Smash 0.20; 25H Frost Aura 14.7, her
melee 7.3, Cleave 3.1, Frost Breath 1.9, Chilled 1.3, Blistering Cold 1.2,
Ice Tomb 0.67, Asphyxiation 0.33, Tail Smash 0.30, Frost Bomb 0.07.

**Verdict on r27:** 366's melee step holds (797 of 815, 872 of 886 at
26-28 yd), `COLD_STEP` 27 stays. `368 places` 30/30; 25H `backlash` 15
pulls, one past its line of 14, but its hits fell 140 to 95: `BACKLASH_KEEP`
21.5 kept. The tomb retune holds: no early break, tombs at the 4th blast
13%/15% (14/16), break 2.3/3.0 s (2.4/3.2, aim 2), Asphyxiation ticks 35/56
(36/57); no back-out met, margins, `DRAIN_PRIOR_PCT_S` 0.5 and
`SWING_CRIT` 1.5 stay. Two bugs took Blistering Cold deaths to 36/55
(16/15): 367's Disengage (382) and `own`'s edge spots 10-24 yd off her
once S lay under 27 yd from her (16 of the 21 last-phase healer hits).

**Causes:** 382: 49 of 472 Disengages flew exactly backwards; right ones
still faced the pull a snapshot before (233 of 233), wrong ones their spot
(30 of 32), so the walk already ran and its facing won. Where it overwrites
the action's was not found by reading. 383: S was polar from her latch, so
each Cold's 6 yd drift moved it. 384: two spots 27-28 yd off her, hides from
14-22 yd away.

**Built** (coordinates with her at L):

- 382: the leap ends the bot's walk and spline before it faces; a failed
  cast is left to the walk. Behind a tomb it may turn up to 30° to pass
  the block by 5 yd.
- 383: S, H and HT fixed on L's ground while S lies 28-36 yd off her
  latch, else moved once; circles within 3 yd of S. The heal-range nodes,
  the grid and `own`'s edge spots are gone: a stand under 26 yd off her
  runs 30 yd out along its bearing, turned up to 60°. The frost aura
  paladin steps like melee. Heroic carriers wait at their place 29-42 s
  after the last cast.
- 384: one spot at 333°/20 (3° off the decision's 336°, inside its 5°: M
  13.0 and H 11.6 yd off it, not 12.1 and 10.9). Hides by role, each
  checked for floor, her sight and, holder healers, his; fallback straight
  behind, then 4 yd. Hiders step out along the shadow to 14-16 yd from 4.5
  s before the next landing; a late ranged or healer hide starts there, a
  late melee one waits for the next tomb. Instability in the last phase
  takes places 2, 4, 6 only, shared (5 is 17.5 yd off HT).
- 385: the last-phase Cold run to the ranged hide, for the holder's healers
  their own; warlocks to their circle first. It stays until its Buffet is
  gone.
- Two tombs on one spot: prisoners matched one to one, oldest tomb to
  longest tombed.
- Review: the leap waits out the global cooldown (40 of 329 first Blink
  tries failed on it, 34 leapt later; a failed try now ends the leap).
  Holder healers walk to HT once no Instability lies within 21.5 yd of the
  way (carriers kept places 1, 3 or 5 into 25H last phases, up to 5 s).

T, Tout, F, M, the free tank's Cold run and its hide are unchanged.

**Baselines (25H / 25N, 533cbd94e) and aims:**

| Line | Then | Aim |
|---|---|---|
| 382 leap way | 24 of 390 / 25 of 405 wrong (Blinks counted), 17 / 24 hit | 0 |
| 383 ranged ground | off S 33% / 33%, walked after 85% / 74% | 0 |
| 383 healer ground | off H 66% / 67%, walked 100% / 100% (747 runs); holder within 38 yd 80 / 86 of 90 | 0; no fewer |
| 383 holder cold | 10 of 116 / 7 of 126 (decision's window: 12, 6) | no more |
| 383 carrier wait | 175 of the 240 picked again walked off | 0 |
| 384 tomb spot, last beacons | 0 of 30 pulls | all |
| 384 hide walk | melee 21 / 20, ranged 19 / 19, healers 19 / 19 yd; about 3 s | under 15 |
| 384 moving | melee 33 / 35, ranged 34 / 36, healers 34 / 34% | under 30 |
| 384 frozen | 0 / 0 | 0 |
| buffet peak (median of pulls' worst) | melee 5 / 5, ranged 6 / 5, healers 5 / 6 | no rise |
| 384 holder sight | 8% / 12% out of reach or behind a tomb | under 10 |
| 385 last cold | 22 hits in 29 casts (ranged 11, healers 8) / 50 in 46 (28, 13); 4% / 3% behind a tomb | 0 hits |

**Back-outs:** two tomb spots (384) if a last-phase beacon freezes anyone
but its player in 3 of 30 pulls or non-tanks' Buffet peaks rise. 333° to
330° if M or H still splash. `HIDE_LEAVE_MS` 4500 to 6000 if hiders are
frozen. `NEXT_CAST_LATEST_MS` 42 s down if carriers stand idle.

**Navprobe** (tomb at 333°, the rest probed by the decisions): tomb
(4437.01, 2475.49); hides melee (4441.11, 2474.81), ranged (4444.77,
2473.18), holder healers (4443.44, 2470.57), T and Tout in sight from the
last; step out (4449.48, 2469.13), all z 203.4.

**Reader.** New lines above with their row functions; `384 tomb spot`
replaces `245 tomb spots`, `245 B healers` gone, `last beacons` wants spot
7, `366 cold runs` takes `tomb`, `buffet peak` names each role; `--last`
gives tombs by bearing and range. Tests.

**Code, shared code:** Sindragosa `Common`, `State`, `Tick`, `Beacons`,
`Unchained`, `Walks`, `Actions`; none shared.
