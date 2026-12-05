# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-40: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>`. Scenario `uld-mimiron`: the tank
presses the Big Red Button as the pull's start. Hard mode is real when Summon Flames (Initial) 64563
casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts Emergency Mode 64582 at phase 2; a
kill counts only then. Berserk 64238 at 10:00 is the clock.

**Spawn and code shape.** Only `MimironTick` writes shared
state, and state no tick refreshed for 1 s reads as missing. The gate opens at the button
(`e976e0bd8`): notes start at 0:00.

**Rosters.** Every pool: all eleven professions at 450, their perks and enchants. Tanks: A blood DK
off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy paladin,
disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man: main and
off-tank, the first two healers (A and B holy paladin and disc, C disc and resto shaman), melee ret, DK,
rogue, ranged mage, hunter and an affliction warlock (Q12).

**Fight model.** Z1 13 s (north pocket until the first seeds at ~7.2 s, then P1 spots, r40); P1
MK II 69-94 s; Z2+H1 48 s (Q1's hold band, walk-in 12.75 s before P2); P2 VX-001 68-103 s; H2 24 s
(wall pocket, r39); P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart (9-54 points
each); H3 32 s (fire bots culled, then the pocket); P4 the three parts at 50%, 90-180 s at 25. A clean
25n pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock. In P4 the ACU hovers 15
yd above the chassis, out of every melee swing, so its pace is the ranged's (`--p4pace`). At 25n P4 is
a mana race: once two of four healers are out Hand Pulse kills (`--pulse`); priests hold Hymn of Hope
and the second Shadowfiend for P4 (Q15, `--mana`). **P4's bombs split the raid** unless the escapes
lean toward the MK II's tank (r33), and a lean leg must skirt the MK II's 18 yd Shock Blast reach
(r34). **P4 ends only if all three start Self Repair inside the first's 15 s cast** (`--p4pace`); the
MK II goes first, the ACU last (window 107: 27 of 28). **P2's killer is the second Frost Bomb** (48 s
in, after barrage 1's storm): the melee flee 34 yd into their bands, take a Heat Wave and a burst or
two over the fuse, and heal reach decides who lives. Other body losses: a burst a melee carries into
the wedge; P3 Water Spray where fire bots crowd the melee; P3 Bomb Bots on healers; P4 mines.
Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl and Dark Command.

**10n model** (window 69). P3 is where the raid dies: Junk Bots (90.6k hp, 8-9.5k a swing) on a healer
until r38's main tank held them; one body lost early in P3 runs it 200-220 s on 2 cores while the disc
priest sits at 0-6% mana holding Hymn (Q15). The main tank holds the airborne ACU by taunts. Water Spray
hits 15-21k on 22-28k pools. P4 is the DPS check: the MK II reaches Self Repair first in every kill, the
ACU 1.3-7.5 points behind.

**Compositions.**

- 10n window 73 (r38, `253ef11e8`): 9/8/8, met (25n window 72 met too, 9/10/9).
- Manual raid 2026-12-01 (25n, the user leading): a kill at 8:39, 4 P4 deaths; its note reopened the boss.
- 25n window 107 (r39+r40, `4d5cf030b`): clean 8/7/7, hard-mode kills 10/9/7, not met (C: uld12, uld18
  wipes, uld21 reset).

**Open failures, ranked** (window 107).

1. P4 Hand Pulse 80, four causes: Berserk after a long P3 or P2 losses (32), the Self
   Repair desync (13, r41), two healers out from P4's start (13), 8 with healers in (uld1).
2. 10n P2 23 (window 69: A 14, B 3, C 6): 6 of 12 wipes began in the second bomb's storm. Stuck.
3. P3 Bomb Bots 6 (4 pulls), on healers in uld5 and uld14.
4. As P3 opens a median 13.5 burning nodes lie within 20 yd of the centre, 8 laid in H2 though 15 of 69
   H2 seeds landed there (`--pocket`): source unread.
5. uld1's stranded healer (55d) needs navprobe of the east edge (x 2785-2800, y 2535-2560) before a
   detour bound.

**Fixes in place** (round: what; verdict).

- Held, r1-r14: sight-free hazard read, fire left at any health in a handover (r1); handover band and
  walk-in (r2-3); core fetch at any ACU health (r4); spray escape far side, 18 yd lanes, no siren screen
  (r5); melee back into sight after Shock Blast (r6); holder screen 60.1 yd, unreachable step (r7);
  stranded least-burn walk-in, Rapid Burst via the Burst Target (r8); Bomb Bot step-out off the blast
  line (r9); spray dodge never defers to the barrage (r10); ranged short barrage arcs over P4 mines
  (r11); H3 fire bot cull (Q4), P4 ACU off-tank (Q5), cast cut in fire, least-burn flames fallback
  (r12); bomb leg test for formation and tank anchor, charge guard (r13); Revive Pet hold (r14).
- Held, r16-r26: P2 settle off fire (Q6), P4 healers on the 18 yd row (Q7) (r16); mine trigger and step
  at 3 yd (r17); settle turns ≤ 90° (Q9, r19); a spray step starts the 2.5 s fire hold (r20); no flee
  off the floor (r21); the off-tank takes every P3 Bomb Bot (Q10 a, `p3bomb`, r22); bear bomb tank in
  Dire Bear Form (r23); P4's leftover fire bots culled (Q13, r24); spray ladder 8 and 12 yd, Frost Bomb
  fan to 90° (r25); the bomb tank's siren screen (r26).
- P2 storm, kept, deaths did not fall (stuck): melee in two clumps at VX-001's back ±45° (r27, Q14); bomb
  flee resweeps allowing fire short of a burn (r30); each clump's escape in its band 30-90° off VX-001's
  back (`frostbomb far`, r32, Q16); band sweeps toward the healers' centre (r35, Q17).
- Held, r28-r29: P2 flames dodges take the bomb flee's sector screen, Q15 at 25n (r28); Rocket Strike
  dodge on the marker, Shock Blast hold yields to it, fire-allowed second sweep, rocket leg screens,
  deaths 8 → 0 (r29).
- Held, r33-r34: P4 bomb escapes but the MK II target's lean toward him (`frostbomb lean`), and from 18
  yd or more off him refuse a leg within it (`shock`).
- r36: P2 healers across the 18 yd front row (Q18, `MimironHardModeWedgeIndex`); held on reach (second
  bomb's melee out of reach 102 → 71), P2 deaths B 21 → 13, C 20 → 8, A 10 → 36 (uld13, uld1).
- Held, r37-r38: a cast cut for a spray lane, the spray escape lowering a flames leg's booking (r37,
  window 72); the 10n P3 main tank on his
  Junk Bots, else the ACU, taunting a Junk Bot on a healer, the ACU off him, then any; melee on his Junk
  Bots first (Q19 b, `--junk`, r38, window 73).
- r39: H2 and H3 hold a north or south wall pocket (`hmpocket`), the walk in waits up to 5 s for a due
  seed wave (`--pocket`). Held on placement in H2 (seeds by the centre 55/65 → 15/69), short on effect
  (P3's centre nodes 19.5 → 13.5, first-30-s Flames 144.5k → 134.5k); H3 mostly skipped (Q21).
- r40: the raid waits in the north pocket from before the pull to the first seeds, then walks to its P1
  spots (Q20, `--opening`). Held (Flames in 40 s 85k → 7k, over P1 434k → 250k).
- r41: the P4 floor holds the pair down to 2% (`ULDUAR_MIMIRON_PHASE4_HOLD_PCT`, was 10%), then ranged
  DPS take the ACU and melee the pair; pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A room-radius bound on detour waypoints: the floor is no circle; it needs navprobe.
- The first barrage's settle turn as the P2 cascade's cause: window 61 has the same deaths a pull either
  side of 70°.
- A melee-only or 45°-gated P4 bomb lean (window 64 model): out of reach 52 → 32 or 28, against 13 for
  every role.
- P2 lean variants (r35 model): unsnapped, toward VX-001 or the nearest healer, a reach-first far pass
  (against Q16).
- Re-issuing a spray escape over its own step (r37 model): every own-step hit was aimed outside the real
  line, the bot still walking.

**User answers in force.**

- Done rule (2026-11-28): 8 of 10 hard-mode kills per composition on one build, whatever the deaths;
  the 10n check alike.
- Q18 (2026-11-29 yes): in P2 the healers spread across the 18 yd front row as in P4 (Q7). Its stuck
  waiver covered r36 only.
- One code path, player or not: a player only changes who does a job he does himself.
- Q1: every Firefighter raid holds a band ~40 yd out through the 1→2 handover and walks in over its last
  ~13 s.
- Q3: no 15% fire bot sweep. Q4: fire bots kept through P3, culled in H3 so P4 starts without them. Q5:
  the off-tank tanks the ACU in P4.
- Q6 (a) with Q9 (a): once the beams stop, the P2 wedge takes the fewest-fire 120° arc within 90° of the
  re-aim.
- Q7 (a): P4 healers on the wedge's front row; Q8: that row stays at 18 yd.
- Q10 (a): the off-tank stands 10-12 yd off the ACU's ground spot, taunts every P3 Bomb Bot and takes the
  blast.
- Q12: only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`).
- Q13: fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.
- Q14: in P2 the melee and tanks stand in two clumps 90° apart behind VX-001 (r27); fix how, not whether.
- Q15: under Firefighter healer priests hold Hymn of Hope and their second Shadowfiend for P4.
- Q16: each clump's second-bomb escape kept 30-90° off VX-001's back on its own side, 60° apart (r32).
- Q19 (b) (2026-11-29, built r38): at 10-man the main tank taunts each P3 Junk Bot not on him and holds
  the pile at the room centre, where melee cleave it and the ranged keep the Assault Bots.
- Manual raid note (2026-12-01, built r39): between phases the raid waits in a wall pocket like (2779.44,
  2618.19), so the fire groups there and the room centre stays clear.
- Q20 (2026-12-05, built r40): the raid waits for the pull in the north pocket and runs to its P1
  spots at the first fire.
- Q21 (2026-12-05, no): in H3 the fire bots die first (Q4); the pocket follows the cull, not ahead of it.

**Open questions.** None.

**Stuck watch.** The P2 storm is stuck at both sizes (r26-r36): no P2 code without a user waiver. P4
Hand Pulse (r15, r21, r33): one more pick with it still first calls stuck; r41 took a cause beneath it,
the Self Repair desync. Water Spray (r5, r10, r25, r37, each a different cause): a fifth
pick asks about the 5 yd step itself.

**Watch.** P2: C's far sweeps land inside the other clump's screen; a bomb between a clump and VX-001
leaves the ±90° fan no own-side spot 34 yd off it; a clump is one fire target. Bombs: taunted ones hit
bystanders; the barrage dodge walks onto a live P4 bomb when no ring step is clean. Rockets: a fan with
every bearing off the floor stands still. P3: the bomb tank sits within 2 yd of his 12 yd spot a median
29%; the main tank reaches `p3tank` late; siren legs cross spray lanes; r37's spray cuts cost 11
casting-in-lane episodes a 10n P3, 24 at 25n; r38's 10n pile stands on the Bomb Bot spawn, one 8 s taunt
serves the ACU and every Junk Bot. H3: the cull loses to leftover Junk and Assault Bots, its melee in
their fire bot's spray. P4: `combat formation move` (shared, disperse 4.0) runs unscreened off-slot; the
tank-spot drag moves the raid 25-39 yd every ~30 s; melee sent to the ACU walk between slot and stack;
`shock none` boxes an escape in. r39: H2 Flames on the packed block 6.5k → 17.5k (no deaths). r40: the MK
II wakes on a random bot with the melee at its feet (uld2, uld19 lost a melee to its opening swings).
r41: a parked part still bleeds to splash and the main tank (~0.07%/s unaimed at 25n); ranged AoE ran
the ACU ahead once (uld16). uld21 reset 5.8 s after `EVENT_FINISH`, just before Mimiron turns
friendly, no evade cause found. Readers: `--bomb` figures only a sampled bomb, `--burst`
drops casts with no Burst Target sample, `mimiron.phase` flickers (H3, P2b, P3b). Off-mesh bots have no
flee leg. Shared, not raised: Reincarnation into the killing lane, Ice Block ending inside a fuse. DC
side: auras carried over a logout, Boomer XP-500 trash west of the room.

## Round 41 (window 107, r39 and r40 together)

**Data:** window 107 (`w107-mimiron.md`: 25n, 30 valid pulls on `4d5cf030b`, A 8, B 7, C 7 clean) and
its 30 traces. Readers: `--opening` (the orchestrator's read of 29 pulls, `v107/mim/`), `--pocket`,
`--pulse`, `--mana`, `--p4pace` and `--summary` on all 30; `postmortem.py` on uld2, uld19 and uld1.
Scratch `mim41/`: pocket and phase-death tallies, Self Repair rounds, part health and aim at uld18's
desync, uld21's end.

Deaths (173; 60 after 10:00 in the three wipes): P4 55, P2 27 (A 13, B 8, C 6), P3 13, P3b 8, P1 4, H3
4, P4b 2. By mechanic: Hand Pulse 80 (10 pulls; uld20 17, uld12 15, uld14 13, uld18 13, uld1 8), Rapid
Burst 15 (P2), MK II melee 15 (13 at Berserk), Flames 13, ACU Plasma Ball 12 (the wipes), Water Spray 8,
mines 8, Bomb Bot 6, Heat Wave 6.

- Not clean: A uld1 (kill 14: P2 3, P4 8 Hand Pulse 8:00-9:01 with healers in), uld19 (kill 8 at 10:13:
  P1 1, P2 6); B uld5 (kill 6: P3 Bomb Bots 2), uld14 (kill 18: a healer to a P3 Bomb Bot at 6:28, two of
  four healers out from P4's start, 13 Hand Pulse 8:44-9:37), uld20 (wipe: P2 7 melee to Rapid Burst at
  3:22-3:27, P3 170 s, Berserk 18); C uld12 (wipe: P2 3 melee to Flames, P3 157 s, P4 from 7:23, 9 dead
  9:22-9:30, 7 to Hand Pulse, Berserk 17), uld18 (wipe: the desync below, 1 death before it), uld21
  (reset, 1 death).

**Stop rules:** not polished (hard-mode kills A 10, B 9, C 7; C short). Hand Pulse is first again: not
picked (stuck watch); r41 takes the desync beneath one of its four causes.

**Verdict on r40 (pre-pull pocket): held.** 25 of 25 in the north pocket before every pull; the first
wave's 3 seeds in it in all 29 (0 of 3 in window 106); 20-25 within 40 yd of the tank spot 10 s after the
wake (20 of 25 or more in 29); Flames in the first 40 s median 7k (85k), over P1 250k (434k), no P1 Flames
death; MK II at the tank spot median 38.7 s (38.8); P1 76-86 s. Cost: two melee to the MK II's opening
swings (uld2 at 0:13.8, one 24.4k hit from full; uld19 at 0:22, four hits over 9 s before a taunt).

**Verdict on r39 (between-phase pockets): held on placement, short on effect.** H2: the pocket step in
30 of 30, 20 or more of 25 in it at the walk in 28 of 30, `seedwait` 8 of 30; seeds within 25 yd of the
centre 15 of 69 (55 of 65), 44 in the pocket. As P3 opened: burning nodes within 20 yd of the centre
median 13.5 (19.5; aim under 8), 8 of them laid in H2 (9.5); P3's first-30-s Flames 134.5k (144.5k; aim
under 90k). Cost: H2 Flames median 17.5k (6.5k), no H2 deaths, P3 median 120 s. H3: the pocket in 14 of
30 (the cull ends late), 20 or more in it at the walk in 4 of 14, 3 of 102 seeds in it; P4's opening
unchanged (centre nodes 4, first-30-s Flames 35.5k against 37k). Q21 no keeps that order.

**Failure picked: the P4 Self Repair desync (bug).** The strategy means the three parts to come down
level; under 10% it stops waiting for the ACU.

- uld18 (C), 1 death before it: at 8:45.2 MK II 3.0%, VX-001 3.7%, ACU 6.3%; melee 9-10 on the pair,
  ranged 9 on the ACU. MK II Self Repair 8:53.56 with VX-001 1.4%, the ACU 4.3%; VX-001 +11.2 s, the ACU
  +17.3 s, its last 3.9% at 0.22%/s (13.4k/s) after Hand Pulse took 3 ranged at 8:58-8:59; the MK II came
  back at 49.5% at 9:09.2, Berserk 25.
- Every phase 4 end (`--p4pace`, now listing each part's Self Repair): MK II first 27 of 28, the ACU at
  1.5-6.0%; the last part followed a median 8.2 s after the first, 7 over 10 s (10.1-12.6, uld18 17.3).
  The other order once: uld16's ACU ran ahead on ranged AoE (Hurricane, Starfall) and bled 0.4%/s
  unaimed; the pair followed at +11.1/+12.6 s.
- Cause: `GetMimironPhase4Focus` (`Jobs/MimironTargets.cpp:397-403`) lifts every hold once all three are
  under `ULDUAR_MIMIRON_PHASE4_HOLD_PCT` 10% (`Jobs/MimironCommon.h:163`); from there melee push the pair
  at 0.38-0.42%/s each while only ranged reach the ACU (0.33%/s, uld18 8:30-8:53), so a 2-point gap at 10%
  ends 4 points wide. Ties in a band go to the MK II, so ranged leave the ACU whenever the three share one.
- Margin: 15000 hp is 0.17% of the 25n hard-mode MK II or VX-001 (9.06M), 0.25% of the ACU (6.04M); 0.66%
  and 0.99% at 10n (2.27M, 1.51M). A part nobody aimed at lost ~0.07%/s at 25n (uld18 VX-001
  8:53-9:04).

**Fix (both sizes, both modes, one code path).** The hold floor is `max(2%, leader − 4)`
(`ULDUAR_MIMIRON_PHASE4_HOLD_PCT` 10 → 2): the pair keeps walking down 4 points under the ACU to 2% and
parks; melee take the ACU meanwhile (the existing 8-point rule). Once all three are under 2% nothing
holds: ranged DPS take the ACU, melee the highest pair part. Tanks never held and still don't. Reader:
`--p4pace` lists each part's Self Repair within 30 s of the first and whether all three started inside
the first's cast; its test. Findings doc § Phase 4 rendezvous.

**Next window (25n and 10n):** `--p4pace` Self Repair: all three inside the first's cast in every phase
4 end (27 of 28), the last part a median 8.2 s → under 5 s after the first, none over 10 s (7 of 28); the
ACU at or under 2% at the first repair (1.5-6.0%); no P4b. Costs: P4 to the first repair a few seconds
longer, P4 deaths while the pair waits, a parked part bleeding into Self Repair early (MK II under the
main tank), ranged AoE running the ACU ahead (uld16 shape).

**Questions for the user.** None new. Q21 answered no: recorded.

**Points to navprobe.** None.

**Not picked.** P4 Hand Pulse (stuck watch; four causes above). P2 (27 deaths: uld20's 7 melee to Rapid
Burst, uld19 6; stuck). P3 Bomb Bots on healers (6). The H2 pocket's leftover centre nodes. uld21's reset.

**Shared code:** none (Mimiron's common and targets, reader and its test, findings doc, this log).
