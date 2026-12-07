# Polish log: Festergut (25N, 25H)

Trace slug `festergut`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC engages him
on the main tank; Stinky is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race` and
`--vilegas`), tests in `tools/botobs/tests/test_festergut.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at 3:51-4:07). Inhale Blight every 34 s from 25-30 s; 3 Inhaled Blight from
about 1:38 to the Pungent Blight at 2:08-2:11, and 3:54 to 4:24-4:27. Spore
windows of 12 s every 40-45 s from about 0:20 (7 a pull, a quarter of the
fight). DC engages him from 42 yd, so he walks toward the door and the holder
drags him back. At 25H his swing (42k on plate DPS) kills a damage dealer
outright, and at 3 Inhaled Blight takes a tank from 70% to dead in about 1.2 s.

His reach grows 20% a stack, and two things scale with it. Vile Gas takes a
random player past 14.5, 16.1, 17.7, 19.3 yd from his centre at 0-3 stacks
once 8 (25) or 3 (10) stand there, else anyone; the slots sit at 18 yd (1-7)
and 28.5 yd (8-18). His chase starts once the holder is past both reaches plus
0.5 (10 yd, 14.8 at 3 stacks); he runs 11 yd/s to a tank's 7, so he gains 0.57
yd for each yard the holder walks past that, and stops only at a 400 ms
recheck that finds the holder still.

What kills 25H raids on `0f8518b8e`: in B, a tank death at or before the first
3-stack stretch hands him to the raid and the drags chain, else the raid ends
1-3% short at the berserk; in C, Vile Gas through the melee leg at 3 stacks,
then the berserk.

**Status on `0f8518b8e`** (30 pulls each): 25N clean A 10, B 10, C 10 (meets
the 25-man rule, as on `e01f91cf8` and `fbd076c73`); 25H clean A 10, B 4, C 8
(A 3, B 1, C 3 on `fbd076c73`). 25H raid damage a second, median: A 235k, B
221k, C 237k (219k, 207k, 216k on `fbd076c73`).

**Open failures**, ranked by 25H deaths:

1. B wipes, 6 of 10 (Gaseous Blight 131 deaths across the 30, his melee 94):
   a tank dead at 1:20-2:00 (icch17, 20, 8), then 7-16 drags from 0:30 and his
   melee or Gastric Explosion through the raid; icch5 lost three melee to Vile
   Gas at 2:14 and hit the berserk at 208k; icch11 and icch2 ran 1-3% short
   (220.7k). Drag aim fixed r3; the early B tank deaths are unread.
2. Tank deaths to his melee at 3 Inhaled Blight: 15 of 60 stretches, 3 in the
   first, the rest 3:32-4:28; B tanks (warrior and bear) die earliest (also
   icch23 1:19, kill). Healing on the tank past the buttons is unread.
3. Vile Gas through the melee leg at 3 stacks, 2:12-2:15: 14 deaths at 25H
   (icch27 7, icch12 4, icch5 3), 8 at 25N in 5 pulls. Fixed r3.
4. One early rip: icch24 (C), two melee took him at 0:13.5-0:14, one died
   with a Gastric Bloat on him. Unread.
5. A paladin holder keeping Divine Protection for 3 can fall under 25%, where
   its class nodes cast Lay on Hands or Divine Shield; the bubble hands him on.
   Watch for it in `--tanks` round a Divine Shield cast.

**Fixes in place**

- r1: ICC opener on him (hold damage until a tank held him 2 s) and the brake
  extended to damage dealers at 100% of the holder's threat in his melee range,
  120% out, release 10 points under. Verdict (r2, r3): early rips fixed, one in
  30 25H pulls on `0f8518b8e`. Kept.
- r2: the drag's spot latched as it begins, ended once he stopped within 2.5
  yd or stopped, not mid-cast, with the holder parked on it. Verdict (r3):
  failed, 9 pulls with three drags or more from 0:30 (11), the spot itself
  wrong; latch and end kept, the aim replaced in r3.
- r2: a tank down to one ready button keeps it under 3 Inhaled Blight and at
  3 spends it only under 70% (`kept`), the human call likewise. Verdict (r3):
  partly, a button cast in 48 of 60 stretches (45 of 119 before), tank
  deaths in the first stretch 3 (9-10), in any stretch 15. Kept.
- r2 (decisions 15, 19): spore halves at 25; hunter and rogue redirects on the
  holder or the taker. Verdict (r3): worked, 1166 of the 1220 casts the
  cooldowns allowed, all on the holder or the taker; three stacks a window,
  `far` and `far2` 6-8 each, spore-window damage a second equal to the rest.
- r3: the drag spot aimed short of his chase stop by his overshoot,
  (0.57 d + 2) / 1.57, at least 1.5 yd past his chase range, never short of
  his spawn. Verdict: pending.
- r3: the ranged take slots 11-18 first, then 4-7. Verdict: pending.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat (they passed 110% at 4-23 s on 25H), so a 90% cap throttles them all
  fight in a race decided by 0-3%.
- A fixed threat headroom on the brake for the opening: damage dealers would
  idle until the tank's slow opening threat (it drags him 3-8 s) cleared it,
  about 1-2% of the fight's damage, more than the early deaths cost on average.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); changing that is shared code for every raid.
- Loosening the r1 brake to win its 0.1-0.9% back: the rips it stopped killed
  7 damage dealers in 4 of 30 pulls.
- A fifth 25H healer for the tank deaths (decision 8): a damage dealer less is
  about 4% of raid damage in a race lost by 1-28%, and the deaths sit where
  the holder had no button left; buttons first.
- The drag to his full chase stop, waiting for him to settle (r2): he walks on
  0.57 d + 2 yd past his spawn and the next drag starts the other way.
- Ranged on 4 and 5 first for the nearer spore anchors: at 3 stacks only 7
  then stand past Vile Gas's range.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
four healers at 25 unless a fifth is shown necessary (8), the loop runs without
asking (12); 25N and 25H first, the 10-man checks once 25H passes too (4); two
far spore groups at 25 (15, Q1); hunters and rogues spend every Misdirection and
Tricks of the Trade on cooldown on the holder, or the tank taking him over at a
swap, never on a damage dealer (19). No done call yet.

**Open questions:** none.

## Round 3 (build `0f8518b8e`)

**Read:** `w130-festergut-25n-job7.md` and `w130-festergut-25h-job8.md` (30
pulls each); every 25N and 25H trace through scratch scripts (each drag's
start, end and where it left him against his and the holder's tracks, a fit of
that overshoot, Vile Gas casts against his stacks and who stood past its
range, tank buttons per 3-stack stretch); `--drags`, `--vilegas`, `--race`,
`--tanks` on icch20, 27, 24 and the B wipes.

**25H deaths by pull, short:**

- A: 10 clean, tank deaths only (icch13 2:00, icch4 4:00, 16 4:05, 10 4:14,
  7 4:22).
- B wipes: icch8 (tank 2:00, 12 drags from 0:30, his melee through the raid
  from 4:12, 195.8k), icch20 (tank 1:52, 16 drags, both tanks dead by 2:57,
  wiped 3:58), icch17 (tank 1:20, 7 drags, Gastric Explosion ×11 at 4:27),
  icch5 (Vile Gas ×3 at 2:14, 9 drags, berserk at 208k), icch11 (tank 4:13,
  berserk at 220.7k); icch2 killed at 5:07 with 29 dead to the berserk.
  B clean: icch23 (tank 1:19), 14, 29, 26.
- C: icch27 and icch12 lost the melee leg to Vile Gas at 2:12-2:13, then the
  berserk; icch6 clean with 5 (tank 3:35); icch24's only death a melee at
  0:13; the rest one death or none.
- 25N: 30 clean kills at 3:51-4:07; Vile Gas 8 deaths at 2:13-2:15 in 5
  pulls, his melee 1.

Across the 30 25H: Gaseous Blight 131, his melee 94, Vile Gas 14, Gastric
Explosion 11, Pungent Blight 8, Gastric Bloat 3, Blighted Spores 2, own blow
2, Malleable Goo 1.

**r2 verdicts.** Drag latch: failed. From 0:30 nine pulls had three drags or
more (eleven on `fbd076c73`); 12 of 117 drags ended within 2.5 yd of his
spawn. Last button: partly, a button in 48 of 60 stretches at 3 Inhaled
Blight (45 of 119 on the two builds before), first-stretch tank deaths 3 (9 on
`fbd076c73`), but a tank still died in 15 stretches, mostly the second.
Redirects: worked, 1166 of 1220, all on the holder or the taker. Spore halves:
worked, three stacks a window, `far` and `far2` 6-8 each, damage a second in
spore windows equal to the rest. r1 brake: one rip (icch24 0:13).

**Picked 1: drags chaining past his spawn** (bug, r2's own target). icch20
`--drags` from 2:13: five drags in 17 s, each with the holder parked on the
spot 10 yd past his spawn, each leaving him 4.7-7.9 yd past it on the far side
(`past` 6.7, 4.7, 5.7, 7.9, 5.9), the next starting 0.21-0.27 s later the
other way. Root cause: `DragSpot` (`FestergutStands.cpp:28`) put the holder at
his full chase stop beyond the spawn. The chase
(`TargetedMovementGenerator.cpp`, `pitfalls.md` "A chase doesn't settle") starts once the holder is past both
reaches plus 0.5 and heads for its near point at 11 yd/s to its 7 until a
400 ms recheck finds it still, so he gains 0.57 yd for each yard the holder
walks past that range and arrives with way on. Over the drags from 0:30 that
began 3.4-10.5 yd off, least squares gives `past` = 0.43 d + 2.0; at the
chase's own 0.57 the residual has median 1.9, 80% within about 7.5 yd where
he moved (`--drags` reads where he stopped, the first sample from a drag's
end). With d 3.5-10 that leaves him 4-8 yd past, over the 3.5 yd trigger,
and the next drag starts.

**Fix 1:** `DragSpot` (`FestergutStands.cpp:36-40`) leads the spot past his
spawn by reach − (0.57 d + 2) / 1.57, which centres the fitted landing on his
spawn (the least-squares fit lands him within 2 yd of it), at least reach + 1.5 − d so the holder stands 1.5 yd past his chase
range (else he never moves; `FG_DRAG_PULL` asserted over `FG_STAND_PARK`),
never short of his spawn. d 6 at no stack: 6.6 yd past the spawn instead of 10.
Constants `FG_DRAG_CATCH_UP`, `FG_DRAG_OVERSHOOT`, `FG_DRAG_PULL` in
`FestergutCommon.h`. Latch and end unchanged.

**Picked 2: Vile Gas through the melee at 3 Inhaled Blight** (bug).
`boss_festergut.cpp:224-236` takes players past combat range 5 (his reach plus
6.5 from his centre: 14.5, 16.1, 17.7, 19.3 yd at 0-3 stacks), anyone when
fewer than 8 (25) or 3 (10) stand there. At 3 stacks the 18 yd ring falls
inside, and the ranged took 4, 5, 11-14, 6, 7, 15, 16: ten ranged put six on
the outer ring, with slot 8's healer 7 out, one short. Over the 60 pulls
every cast with the quota met (292) went out; at 3 stacks 41 of 72 casts were
short of it, and 37 of those landed inside. icch27 2:08: "3 stack(s), 19.3 yd: 7 past; on Icidag (melee)
IN, 12 hit"; 4:19 the same with 6 hit.

**Fix 2:** `RANGED_SLOTS` (`FestergutTick.cpp:40`) takes 11-18 first, then
4-7: at 25 the ranged fill all eight outer slots, so 9 stand past 19.3 yd with
slot 8's healer (C's nine ranged too); at 10 they take 11-13. Healer and melee
fill orders unchanged; the two moved to 17 and 18 walk 18 yd to their spore
anchor instead of 10. Shared code: none. Reader: `--drags`, `--vilegas` (in
`--summary`); tested.

**Next window should show:** 25H `--drags` with most drags from 0:30 ending
within 3.5 yd of his spawn, `past` around 0 either side, few followed by
another within 1 s, and `--race` at most two drags from 0:30 in most pulls;
if `past` runs below −3, lower `FG_DRAG_OVERSHOOT`. `--vilegas` with 8 past
at every 25-man cast and none on a player inside at 3 stacks. 25N 10/10/10,
25H A 10 and C 8 held, B up from 4. Then read the B tank deaths at 1:19-2:00:
the holder's health, buttons and heals in the 5 s before.
