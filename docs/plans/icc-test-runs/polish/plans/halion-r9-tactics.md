# Halion, round 9: what to change at 25 heroic

From the 30 pulls of window 242 (build `3a9b15526`), phase two compared with window 234 (`be4cc1a46`). A, B and C are
the three roster designs. 1% of Halion is 0.76M health: 4.3 s in phase two, 5.5 s in phase three.

## 1. Answer

- **Today's plan can't win, even with nobody dead.** The three raids with all 25 alive at 8:00 had 2.9, 4.9 and 5.2%
  left: 15 to 28 s short (`measured`, three pulls). It needs damage before survival.
- Four changes give back damage we lose ourselves. Together at most **14 s for A, 22 s for B, 12 s for C**, 2 to 4% of
  him (`guess`: the parts added up, about two thirds of it replayed).
- That brings a full raid to the edge of 8:00. **It is not the 6 to 10% asked for: no room for deaths.**
- Nothing to win in cooldowns, potions, the realm split, who goes where, or the walks (`measured`).

## 2. The changes

### 1. Tricks and Misdirection go to the tank, and the brake lets go later

**Now.** A damage dealer stops on the dragon at 90% of the tank's threat, until under 80%. In phase two that is 112 s
of stopped dealers a pull and 1.1% of his health (0 to 5.6; A 1.4, B 1.2, C 0.3), `measured`. After the first 10 s
nothing helps the inside tank: 78 of 79 Tricks went to melee dealers, who then overtook him (31 stops began within 9 s
of one).

**Instead.**
- *Phase two:* every rogue and hunter inside gives Tricks and Misdirection to the inside tank whenever ready, never to
  a dealer. From 57% down, the hunter who keeps Misdirection for the first Inferno of phase three keeps it, and the
  rogue who goes outside keeps Tricks for the Embers.
- *Phase three, inside:* the same. *Outside* and *phase one:* as today (Inferno, Embers).
- *Brake:* 90/80% for the first 20 s after a dragon wakes, then 100/95%.

**Source.** The user's rule for Festergut: both on cooldown on the holder, never a dealer
(`docs/raids/icecrown-citadel/festergut.md:97`, code `ICC/Festergut/Jobs/FestergutTanks.cpp:201`). A boss turns only at
110% (melee) or 130% (`ThreatManager.cpp:698`). From 20 s on, 2 of 273 stopped dealers still climbed more than 0.1; in
the first 20 s, 15 of 72 did (`measured`).

**Replay,** 27 pulls. Today's rule comes out at 93 s stopped against 109 recorded (medians).

| Seconds saved in phase two | median | A | B | C | crossings of 110% |
|---|---|---|---|---|---|
| Brake alone | 3.5 | 4.2 | 5.3 | 0.6 | 4, as today |
| Redirects alone | 4.3 (0 to 25) | 5.7 | 5.6 | 0.6 | 0 |
| All of it | 4.3 | 6.0 | 6.9 | 0.6 | 0 |

A to C are means. No brake at all: 55 crossings. Phase three may add 2 s (`guess`, not replayed).

**Risk.** A dragon that turns kills the clump.

**Start.** `Jobs/HalionThreat.cpp:33` (brake), `:95`, `:175` (redirect tank), `:196` (saved Tricks); blocks at
`HalionDefinition.cpp:84`. Inside, block the class nodes that hand Tricks to a dealer.

**Must move.** Stopped time in phase two: 109 s median to 30 or less. **Out** when a dragon is on no tank for more than
0.3 s a minute after 50% (now 0.15), or when one turned dragon kills three in 2 or more pulls. Then the brake goes back
to 90/80% first; the redirects stay.

### 2. Nobody stops for Corporeality

**Now.** In phase three, while a realm's dragon stands at step 3 or lower (he takes 30% less there), every second
dealer of that realm stops until step 4. Cost: 0.8% of his health (`measured`).

**Instead.** They go on. The step corrects itself: the realm that deals less gets the softer dragon.

**Source.** "Stopping DPS in either realm should never be necessary" (`_guides-rs/text/halion.wotlkt.md:52`). Two
others allow short stops (`halion.totemz.md:138`, `halion.aestu.md:62`). The script reaches step 2 only when one realm
deals four times the other's damage (`docs/plans/rs-rebuild/facts/halion.md:198`); ours deal 1.03 to 1.14 to 1.

**Replay,** 25 pulls. Today's damage comes out 1% under the record. Seconds saved, median: **3.6** (0.8 to 16.6); A
2.4, B 6.1, C 3.6. An upper limit: some of the stopped would have walked. Steps 7 and up, where a tank is hit 30%
harder or more: 6% of the time with and without the stops (10% recorded).

**Risk.** After many deaths in one realm the split runs away. 10 man and normal have the same script rule; not replayed
there.

**Start.** `Jobs/HalionBalance.cpp:24` (`EaseRealm`), its calls at `:61`, and `HoldFor` in `HalionThreat.cpp:109`.

**Must move.** Time stopped as `balance`: 0. **Out** when step 8 or higher shows in more than 2% of the time with 21 or
more alive, or tanks die at step 7 or higher in 3 more pulls than now.

### 3. The Ember tank stands on the far side of the ball

**Now.** An Inferno makes every Ember within 15 yd stronger, 30% every 2 s. An Ember needs 1.55 times its base health
on average, 1.98 times after 9 s beside one (1,030 Embers). The extra is 4.9M a pull, 6% of Halion (`measured`). The
Ember tank takes whatever ball place he is dealt, 15 to 17 yd from the Inferno (medians): on the edge.

**Instead.** In phases one and three he takes the ball's edge farthest from Halion's tank, where the Inferno is held.
No new floor: it lies in the 5 yd ball.

**Source.** `_guides-rs/text/halion.aestu.md:38`: too close to the Inferno, "the increase in their health will soak up
too much DPS"; the add tank stands "directly on the raid". The 15 yd: same file, line 24.

**Arithmetic and replay.** Moving the recorded Embers on him 5 yd farther cuts their time beside the Inferno by 22%
(3 yd: 17%), about 1.1M less for the Embers. Over 114 waves of phase three, 1M less into Embers went with 0.5M more on
Halion. So 0.5M: **3 to 4 s**. A link, not proof: late waves are also the messy ones.

**Risk.** Fires can cover the edge; today's search for a clear place then applies. A place outside the ball (9 yd: 30%)
is work for `raid-positions`, if this pays.

**Start.** `Jobs/HalionBall.cpp:302` (`BallSlotOf`), `Jobs/HalionPlan.h:312` (`BallSlot`).

**Must move.** Ember health needed: 1.55 to 1.45 times or less (replay: 1.43). **Out** over 1.50, or when Embers kill
more than now.

### 4. The rogue puts Expose Armor on a dragon that lacks an armor debuff

**Now.** The rogue leaves it out once the raid has a warrior or a hunter's worm, in whichever realm. So the inside
dragon wears no 20% armor debuff at all in B (phases two and three), and 19% of phase three in C. A's warrior covers
inside (`measured`).

**Instead.** In phases two and three, a rogue whose realm holds no living warrior and no worm keeps Expose Armor on
that realm's dragon.

**Source.** `docs/classes/rogue.md:18` (the rogue fills the gap). A filmed kill has Sunder Armor inside
(`docs/plans/halion-video-study/facts/kills-inside.md:154`).

**Arithmetic.** 8 to 9% on armored hits, less one finisher in 30 s: B 4 to 5 s, C 2 to 3 s, A nothing (`guess`). No
replay: hits on the dragon aren't in the trace.

**Risk.** The rogue loses a little damage. He stops when a warrior or worm joins his realm.

**Start.** A node of Halion's own in `HalionDefinition.cpp:57`, asking for the realm. Not the class trigger
(`src/Ai/Class/Rogue/RogueTriggers.cpp:235`): only this boss splits the raid.

**Must move.** Time debuffed inside: B 0 and C 19% to 85%. **Out** when B's melee in phase two, while not stopped,
don't gain at least 3% against its own casters.

## 3. Order of building

All four in one round, built 2, 1, 4, 3: each has its own figure in the trace. Trace redirects and brake apart, so
either can go back.

Reader: the walk judge must count Twilight Cutter as danger. Over 85% of the inside walks it calls needless fall in the
9 s of a beam volley (`measured`).

**Judge the window** by raids with 22 or more alive at 8:00: 3 to 5% left before, 2% or less after. I would stake a
night on 1 and 2; 3 and 4 are cheap to add.

## 4. For the user

**Still missing.** Even if all four work, raids that lose people run out of time. You asked for the numbers then: 15 to
28 s short today with nobody dead, 0 to 16 s after this round (`guess`). His 1.3 health modifier is then
open.

**Rulings in the way.** None. Heroism stays in phase three (449): phase two is only 2 to 3% slower than in window 234,
which also had it in phase three, not 10% (`measured`).

**Ideas without a source.**
- A potion before the pull through `Playerbots.RaidPrePull` (off; Halion "not sorted yet",
  `docs/plans/raid-pre-pull/raid-pre-pull.PLAN.md:191`): about 2 s (`guess`).
- Melee stop at 77% until the third Inferno is dead, so all go in together (polish log, untested).

**Would settle an open point.** A 25 heroic log or video from an add tank's own view, with the Embers' health in sight.
