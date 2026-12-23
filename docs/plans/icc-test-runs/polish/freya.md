# Polish log: Freya (25-man, hard mode: all three Elders alive)

Trace slug `freya` (pulls file as `elder-stonebark`), raid `uld`, DC scenario `uld-freya`, pools `uld1`-`uld30`
(design A/B/C by (n-1) mod 3), item level 226. Reader `tools/botobs/bosses/freya.py` (`--help`; for this round
`--burn` and `--across`), tests in `tools/botobs/tests/test_freya.py`. Mechanics and decisions:
`docs/raids/ulduar/freya.md`. Rounds 1-22: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/freya.md` (its
history file for 1-21).

## State

**Fight model.** 150 stacks of Attuned to Nature (+8% healing on her each) come off by adds: a lasher 2, a trio member
10, the Conservator 25. Six waves, two each of lashers, trio and Conservator, one of each kind per block of three,
every 60 s or 5 s after the set dies. A minute after the sixth spawns the script drops the stacks whatever still
lives, and Nature Bombs start 5 s later, every 18 s. Berserk at 10 min.

- **Lashers** (10): spawn within 15 yd of her, submerged 5 s; every 10 s each resets threat and charges a random
  player; Detonate 15 yd on death. The Army's DK casts at the camp anchor; the add tank picks up loose ones; melee
  leave lashers under 15%.
- **Trio**: die within 11 s of each other or revive. The Snaplasher's Hardened Bark gives capped swings that kill a
  tank; the add tank chains his buttons and the healers' externals under it.
- **Conservator**: Grip (pacify and silence) outside 6 yd of a Healthy Spore, once at +6 s; a spore every 2 s, 20 yd
  front-left of its facing; Nature's Fury every 14 s.
- **Eonar's Gift** every 45 s heals her and her adds if it lives 12 s.
- **Elders**: Ground Tremor, Iron Roots, Unstable Sun Beams, and +20% health each on her and every add: Freya 8.70M,
  Conservator 4.93M, ten lashers 5.22M, trio 5.08M.

**Rosters.** A has a blood DK as add tank, B and C a bear; four healers.

**Status on `9aed8c1b4`** (30 pulls): 30 kills, median 6:17, 51 deaths; clean A 9, B 9, C 10 of 10. **Done** by the 8
of 10 rule since `6b408e72a`; reopened for kill time only.

| Sixth wave (`--across`) | Pulls | Spawn to kill | Wave lived | Freya at its spawn / stacks gone | Deaths |
|---|---|---|---|---|---|
| Conservator | 12 | 124 s (97-191) | 45 s | 94% / 100% | 8 in 4 pulls |
| Lashers | 8 | 119 s (95-170) | 42 s | 85% / 90% | 4 in 3 |
| Trio | 10 | 115 s (108-177) | 36 s | 98% / 100% | 6 in 4 |

**Open failures, ranked** (`9aed8c1b4`, 51 deaths)

1. Lasher waves: Flame Lash 14, lasher melee 12, in 11 and 10 of 30 pulls. Earlier builds lost whole raids here once
   the add tank died under a pile out of every healer's range (R22).
2. Nature Bomb 8 in 7 pulls, not root-caused; Unstable Energy 2, Sunbeam 2.
3. Freya's melee 5 in 2 pulls, Snaplasher 3 in 2.

**Fixes in place** (round: fix, verdict)

- R1: area taunts held while she lives, Righteous Defense while its target is on another tank. Held.
- R2: Unstable Sun Beam trigger 8 yd, clearance 11, escapes toward Freya. Held.
- R3: ranged walk to a ghoul-held pack. Held where tested.
- R4: melee reach, charges and set behind kept out of a low lasher's blast. Held.
- R6, R10, R18: a low lasher hitting a player is shot first, ahead of the Gift on the back line. Held.
- R7: a lasher tail dies before the trio; the add tank's buttons wait for the trio. Held.
- R8: a loose Snaplasher is kited while slower, else killed in the split; threat shed. Held.
- R9, R12, R16: externals wait for the add tank, one layer at a time, next one 1.5 s early. Held.
- R11, R14, R15: walks away from a Gift cut, walk round lashers to it, no DoT spreads off it. Held.
- R13, R14: no walk or charge into a live bomb; static-floor fallback. Held.
- R17: a melee bot kills the low lasher chasing it. Held.
- R19: escapes share hazards. Held.
- R20: the Army is cast at the camp anchor. Held.
- R22: a healer is sent to a tank under lashers out of heal range. Held: the build with it (`6b408e72a`) reached the
  done rule.
- R23: Freya burned while a sixth-wave Conservator lives. **Not judged yet.**

**Tried and rejected**

- A 16 yd spread from lashers: melee damage halved, the raid wiped faster.
- Holding damage off a loose Snaplasher: its bark never ran out and its siblings revived.
- Walking the back line off a submerged pack: left it out of the ghouls' reach (user).
- Externals on the add tank at 25% health: came too late.
- Holding damage off the Snaplasher for a later burn: breaks the trio's shared death.

**User answers in force**

- Proposal 15 of the Ulduar speedrun study (2026-12-23): the burn, as a try that goes out again if it wipes raids. No
  other study proposal for her is agreed; the raid standing on the lasher pack (28) is rejected.
- The Elder trash is despawned. The add tank keeps his buttons for the trio (Q2); last resort 50% under lashers (Q16).
  Only damage-cut buttons hold the externals (Q14). Externals are allowed on the main tank (Q9).
- Kite a loose Snaplasher only while it is slower (Q4, Q7). Two trio waves close together are accepted (Q8).
- Ranged walk to a ghoul-held pack (Q3), finish a lasher tail before the trio (Q5), shoot a low lasher on the back
  line before the Gift (Q6). Melee fill the Gift under 5 ranged (Q10). The Gift walk goes round lashers (Q11).
- A third healer at 10-man (Q13). A chased melee bot kills its chaser first (Q18). The DK walks to the camp for Army
  (Q19). A healer leaves the camp for a tank under lashers (Q20).

**Open questions.** None.

## Round 23 (base 9c5770c57)

**Data.** The 30 baseline pulls on `9aed8c1b4`, traces `603_321` to `603_351_elder-stonebark_1797768*` (no 324), all
read by script; 334 and 335 also singly. Core `boss_freya.cpp`, `SpellInfoCorrections.cpp`.

**What the study said, checked.** It holds: 12 of 30 Conservator sixths, 124 s (97-191) from its spawn to the kill,
health as above (traces' max health x 1.6 / 1.2 for her, x 1.6 for adds), the aura dropped a minute after the sixth
spawn (l. 614-622), she can die at any stack count. **Two corrections.** Spores come every 2 s, not 8
(`SpellInfoCorrections.cpp:2029`): a Conservator that stands still piles about a dozen on one spot, so there is always
a fresh spot 20 yd off, about three moves a burn. The Grip is one cast at +6 s, and in 21 of the 60 Conservator waves
(2 of the 12 sixths) it landed on nobody; cause open, a protection paladin's silence on it shortly before in 14 of the
21.

**Root cause of the lost time.** The raid kills 4.93M of Conservator while Freya heals back to full: 1% of the damage
goes out with her as target until the stacks are gone, and Bloodlust waits for that (49 s after the spawn, at 0
stacks).

**The fix.** The full version, both bosses on one spore, not ranged on Freya and melee on the Conservator. Moving her
is not the hard part: she follows the main tank, and he can take the same spore walk the add tank already makes. It is
also the only version that gives cleave on both, and melee cover. Details in the boss doc, "The burn under a
Conservator sixth":

- `Jobs/FreyaBurn.{h,cpp}`, `FreyaBurnState` (on under 45 stacks with only a Conservator up; the shared spore spot),
  written by the tick.
- Bloodlust and cooldowns open (`UldSharedMultipliers.cpp`, Freya's branch only); the Conservator leaves the DPS list;
  the Gift stays first; Misdirection and Tricks go to Freya's holder; the add tank's held buttons and externals are
  released.
- Tanks stand 5 yd past the spore, melee behind her in its cover. `set behind`, `tank face`, reach and the step out of
  her hitbox are held there: set behind and the spore node undid each other (100 against 138 melee orders a wave).
- 10 and 25, normal and hard take the same path. A player tank who parks her elsewhere: after 6 s the raid takes a
  spore near her; with none there (the usual case, spores drop 20 yd from the Conservator) melee fight the
  Conservator on its spore until she stands by one (`freya.burnapart`), ranged stay on her.
- Nature Bombs meet a living Conservator for the first time (in the 12 baseline sixths the first fell 5-8 s after it
  died): no spore, melee stand or Nature's Fury shelter under a live bomb or behind one is walked to.

**Fixed spots for navprobe:** none. Every stand derives from a live spore, clipped to the floor
(`ValidateStaticFloorPoint`).

**Next window should show**, `--across` over all pulls, **Conservator sixths only** (lasher and trio sixths are the
control and should not move):

- the burn called in every one, first Bloodlust near +0 s at 25 stacks (now 49 s, 0 stacks);
- over 80% of the damage dealers' damage with her as target (now 1%), Conservator within about 5 yd of her (now 24);
- Grip seconds a bot not above the baseline's for melee and tanks (7 and 10), though the wave now lives about twice as
  long;
- Freya under about 45% when the stacks go (now 100%), and spawn to kill 104 s or less (now 124);
- no Gift that lived (now 0 of 35), and no more than 8 deaths in 12 pulls;
- `freya.burnapart` never `1` for more than a few seconds with a bot main tank.

**Back out** (revert the round's commits) if she is over 45% or the kill is not 20 s sooner, if deaths rise, or if
it wipes raids. Expect about 10 such pulls in 30. If only the cover fails (Grip up, share on her down), the smaller
step is left: ranged on Freya, melee on the Conservator.

**R22 verdict.** Held, see State.

**Not covered:** with the add tank dead nobody holds the Conservator while the raid burns her, so it goes for
whoever has threat (no add tank died in the 60 baseline Conservator waves).

**Bugs met elsewhere, not fixed:** the Grip that lands on nobody (above; a core question, and it helps the raid).

**Shared code:** Freya's branch of `UldSharedMultipliers.cpp`.

**Verdict** (window 213 on `d7cf9fb65`, 31 pulls): 29 kills, clean 26, median 6:09 (6:16), 113 deaths (51). `--across`, 11
Conservator sixths (12 before): spawn to kill 98 s (124; line 104), her health with the stacks gone 42% (100; line 45),
Bloodlust 1 s after the spawn (49), 93% of the damage on her (1), the Conservator 3 yd from her (24), 3 of 24 Gifts lived.
29 deaths in 4 of them, 24 in one wipe (`603_179`) whose fifth wave's lashers still lived as the sixth spawned, so the
burn was never called; the 10 pulls with it had 5 deaths (line 8 in 12) and 10 kills. **The burn holds.** The other wipe
(`603_157`) fell to the third wave's lashers. Both are failure 1, on design A.
