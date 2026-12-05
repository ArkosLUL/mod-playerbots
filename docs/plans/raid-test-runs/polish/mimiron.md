# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-41: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>`. Scenario `uld-mimiron`: the tank
presses the Big Red Button as the pull's start. Hard mode is real when Summon Flames (Initial) 64563
casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts Emergency Mode 64582 at phase 2; a
kill counts only then. Berserk 64238 at 10:00 is the clock.

**Code shape.** Only `MimironTick` writes shared state; state no tick refreshed for 1 s reads as
missing. The gate opens at the button: notes start at 0:00.

**Rosters.** Every pool: all eleven professions at 450, their perks and enchants. Tanks: A blood DK
off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy paladin,
disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man: main and
off-tank, the first two healers (A and B holy paladin and disc, C disc and resto shaman), melee ret, DK,
rogue, ranged mage, hunter and an affliction warlock (Q12).

**Fight model.** Z1 13 s (north pocket until the first seeds at ~7.2 s, then P1 spots, r40); P1
MK II 69-94 s; Z2+H1 48 s (Q1's hold band, walk-in 12.75 s before P2); P2 VX-001 68-103 s; H2 24 s
(wall pocket, r39); P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart (9-54 points
each); H3 32 s (fire bots culled, then the pocket); P4 the three parts at 50%, 88-170 s at 25. A clean
25n pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock. In P4 the ACU hovers 15
yd above the chassis, out of melee reach, so its pace is the ranged's (`--p4pace`), unless a P4 Magnetic
Core dropped it onto the chassis for the rest of P4 (r42). At 25n P4 is a mana race: once two of four
healers are out Hand Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for
P4 (Q15, `--mana`). **P4's bombs split the raid** unless the escapes lean toward the MK II's tank (r33),
skirting his 18 yd Shock Blast reach (r34). **P4 ends only if all three start Self Repair inside the
first's 15 s cast**: since r41 the MK II goes first, the last part a median 4 s later. **P2's killer is
the second Frost Bomb** (48 s in, after barrage 1's storm): the melee flee 34 yd into their bands, take
a Heat Wave and a burst or two over the fuse, and heal reach decides who lives. Other body losses: a
burst a melee carries into the wedge; P3 Water Spray where fire bots crowd the melee; P3 Bomb Bots; P4
mines. Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl and Dark Command.

**10n model** (window 69). P3 is where the raid dies: Junk Bots (90.6k hp, 8-9.5k a swing) on a healer
until r38's main tank held them; one body lost early in P3 runs it 200-220 s on 2 cores while the disc
priest sits at 0-6% mana holding Hymn (Q15). The main tank holds the airborne ACU by taunts. Water Spray
hits 15-21k on 22-28k pools. P4 is the DPS check, the ACU 1.3-7.5 points behind the MK II (pre-r41).

**Compositions.**

- 10n window 73 (r38): 9/8/8, met (25n window 72 met too, 9/10/9).
- Manual raid 2026-12-01 (25n, the user leading): a kill at 8:39, 4 P4 deaths; its note reopened the boss.
- 25n window 108 (r41, `f33624de4`): clean 7/9/6 (window 107: 8/7/7), hard-mode kills 8/10/9, not met
  (A: uld10, uld19 wipes, uld25 7 deaths; C: uld3 7, uld9 9, uld12 wipe, uld18 7).

**Open failures, ranked** (window 108).

1. P4 Hand Pulse 81 (12 pulls): two healers out from P4's start after P2 losses (uld10 22), the P4 core
   desync (uld19 20, r42), Berserk after P2 and a 171 s P3 (uld12 15), healers in (24 over 9 pulls).
2. P2 31 (A 6, B 11, C 14): Rapid Burst, Heat Wave, Flames, one Laser Barrage on 4 melee (uld9). Stuck.
3. P4 mines 13 (10 pulls).
4. P3 Water Spray 9 (uld11 5 melee in one spray at 5:55); P3 Bomb Bots 6, 5 on ranged.
5. 10n P2 23 (window 69: A 14, B 3, C 6): 6 of 12 wipes began in the second bomb's storm. Stuck.
6. P3 opens with a median 13.5 nodes within 20 yd of the centre, 8 from H2 (`--pocket`, window 107):
   source unread. A stranded healer needs navprobe of the east edge (x 2785-2800, y 2535-2560).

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
- r36: P2 healers across the 18 yd front row (Q18, `MimironHardModeWedgeIndex`); held on reach (out of
  reach 102 → 71), P2 deaths B 21 → 13, C 20 → 8, A 10 → 36.
- Held, r37-r38: a spray-lane cast cut, the spray escape lowering a flames leg's booking (r37); the 10n
  P3 main tank on his Junk Bots, else the ACU, taunting a Junk Bot on a healer, the ACU off him, then
  any; melee on his Junk Bots first (Q19 b, `--junk`, r38).
- r39: H2 and H3 wait in a wall pocket (`hmpocket`), the walk in up to 5 s for a due seed wave
  (`--pocket`). Held in H2 (seeds by the centre 55/65 → 15/69), short on effect (P3 centre nodes
  19.5 → 13.5); H3 mostly skipped (Q21).
- r40: the raid waits in the north pocket until the first seeds, then walks to its P1 spots (Q20,
  `--opening`). Held (Flames in 40 s 85k → 7k, over P1 434k → 250k).
- r41: P4 floor at 2% (`ULDUAR_MIMIRON_PHASE4_HOLD_PCT`, was 10%), then ranged on the ACU, melee the
  pair. Held (last part 8.2 → 4.05 s after the first, over 10 s 7 → 2 of 28).
- r42: in P4 a grounded ACU yields to `GetMimironPhase4Focus` (`--p4pace` behind-aim); pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A room-radius bound on detour waypoints: the floor is no circle; it needs navprobe.
- The first barrage's settle turn as the P2 cascade's cause: the same deaths either side of 70° (window
  61).
- A melee-only or 45°-gated P4 bomb lean (window 64 model): out of reach 52 → 32 or 28, against 13 for
  every role.
- P2 lean variants (r35 model): unsnapped, toward VX-001 or the nearest healer, a reach-first far pass
  (against Q16).
- Re-issuing a spray escape over its own step (r37 model): every such hit was aimed outside the real line.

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

**Open questions.** Q22: spend a saved Magnetic Core at P4's start on purpose (round 42).

**Stuck watch.** The P2 storm is stuck at both sizes (r26-r36): no P2 code without a user waiver. P4
Hand Pulse (r15, r21, r33): one more pick with it still first calls stuck; r41 and r42 took the Self
Repair desync beneath it (pair first, then a P4 core): a third desync pick calls stuck. Water Spray (r5,
r10, r25, r37, each a different cause): a fifth pick asks about the 5 yd step itself.

**Watch.** P2: C's far sweeps land inside the other clump's screen; a bomb between a clump and VX-001
leaves the ±90° fan no own-side spot 34 yd off it; a clump is one fire target. Bombs: taunted ones hit
bystanders; the barrage dodge walks onto a live P4 bomb when no ring step is clean. Rockets: a fan with
every bearing off the floor stands still. P3: the bomb tank on his 12 yd spot a median 29%; the main
tank late to `p3tank`; siren legs cross spray lanes; r37's cuts leave 11 (10n) and 24 (25n)
casting-in-lane episodes; r38's 10n pile stands on the Bomb Bot spawn, one 8 s taunt serving the ACU and
every Junk Bot. H3: the cull loses to leftover Junk and Assault Bots, its melee in their fire bot's
spray. P4: `combat formation move` (shared, disperse 4.0) runs unscreened off-slot; the tank-spot drag
moves the raid 25-39 yd every ~30 s; melee sent to the ACU walk between slot and stack; `shock none`
boxes an escape in. r39: H2 Flames on the packed block 6.5k → 17.5k. r40: the MK II wakes on a random
bot, melee at its feet. r41: a parked part bleeds ~0.07%/s unaimed (25n); the MK II repairs at 0.1-0.3%
under the main tank. r42: a grounded P4 ACU takes the pair's melee cleave; a carrier stands `pending`
under the ACU until a P4 core rots.
Readers: `--bomb` figures only a sampled bomb, `--burst` drops casts with no Burst Target sample,
`mimiron.phase` flickers (H3, P2b, P3b). Off-mesh bots have no flee leg. Shared, not raised:
Reincarnation into the killing lane, Ice Block in a fuse. DC side: auras kept over a logout, Boomer trash.

## Round 42 (window 108, r41)

**Data:** window 108 (`w108-mimiron.md`: 25n, 30 valid pulls on `f33624de4`, clean A 7, B 9, C 6; 64563
and 64582 in all 30) and its 30 traces. Readers: `--p4pace`, `--pulse` and `--summary` on all 30, the
extended `--p4pace` on window 107's 30 too. Scratch `mim42/`: part health and aim at uld19's P4 end, the
ACU's height over the chassis, core steps per pull, deaths by phase.

Deaths (176): P4 93, P2 31 (A 6, B 11, C 14), P4b 30 (uld19), P3 15, P1 2, P3b 2, other 3. By mechanic:
Hand Pulse 81 (12 pulls; uld10 22, uld19 20, uld12 15), Plasma Ball 15 (12 in the wipes), mines 13 (10
pulls), Rapid Burst 11+, Water Spray 9 (uld11 5), Heat Wave 8, Flames 7, Bomb Bot 6 (5 ranged), Rocket
Strike 5, MK II melee 5, Laser Barrage 4 (uld9).

- Not clean: A uld10 (wipe 9:07: two healers to P2's Heat Wave, two of four out from P4's start, 22
  Hand Pulse), uld19 (wipe: the P4 core below, P4b 30), uld25 (kill 7: 5 Hand Pulse, healers in); B uld23
  (kill 9: two healers and a ranged to P2's Rapid Burst, 5 Hand Pulse from 7:40); C uld3 (kill 7: a
  Bomb Bot, a spray, 5 in P4), uld9 (kill 9: 4 melee deaths to one P2 Laser Barrage at 3:03), uld12
  (wipe: P2 5, P3 171 s, P4 from 7:47, Berserk), uld18 (kill 7: 3 ranged to Hand Pulse at 6:58-7:01).

**Stop rules:** not polished (clean A 7, C 6; hard-mode kills 8/10/9). Hand Pulse first again: not
picked as such (stuck watch); r42 takes the desync beneath one of its causes.

**Verdict on r41 (P4 floor 2%): held.** `--p4pace` over 28 P4 ends: the last part a median 4.05 s after
the first (8.2), over 10 s 2 (7): uld18 11.5 s, inside the cast with 3 ranged dead, and uld19 17.7 s (the
core below); all three inside the first's cast 27 of 28 (27), the miss now the core, not the pair; the
ACU at the first repair median 2.0% (~3.8%); MK II first 24 of 28. No pair-first desync. P4 to the
first repair median 120 s. Correction: r41's uld16 (window 107) "ranged AoE" case was a P4 core at 7:37,
the same as uld19.

**Failure picked: a P4 Magnetic Core runs the ACU under the pair (bug).** The strategy levels the three
parts in P4 (`GetMimironPhase4Focus`); a grounded ACU outranks that.

- uld19 (A): the carrier looted a core off a handover Assault Bot at 6:41.6 (P4 6:41.5), held it and
  spent it at 7:39.7 (`hold-expiring`); the aura ran 7:43.7-8:03.8 (`mimiron.core`). Ranged `dpsrule`
  stayed `acu` 7:09-8:03 and all 10 hit it as it fell under the pair: 7:45.7 ACU 24.9, MK II 23.4, VX
  24.6; 7:58.7 9.6/15.5/16.6; 8:04.9 3.9/12.8/13.6. ACU Self Repair 8:14.3, MK II +13.9 s, VX +17.7 s;
  P4b, 30 dead.
- Window 107 uld16 the same: core 7:37.2, 10 ranged on the ACU 7:41-8:03, 28.8 → 4.2 against the pair
  26.4 → 12.8; last part +12.6 s, a kill. Early cores (uld1 7:08; window 107 uld27 7:06) left time to
  level: kills, P4 88-90 s at 0.54-0.56%/s, the fastest of either window.
- `--p4pace` over both windows: ranged aimed at an ACU 2+ points under both others only in these four
  pulls (uld19 14%, uld16 10%, uld1 15%, uld27 2%), nobody in the other 56.
- Cause: `MimironDpsPicker::BuildPriorityList` (`Jobs/MimironTargets.cpp:138-140`) lists a grounded ACU
  (64436) first for melee and ranged DPS, ahead of the P4 branch at `:163`, and ranged are always
  allowed it. Melee were kept off by `IsAllowedTarget`'s P4 focus check; pets already put P4 first
  (`Classes/MimironActions.cpp:1145`).
- The ACU then sat on the chassis (z 379.3 → 364.3 within 5 s) for the rest of P4 in all four, past the
  20 s aura. P4 use needs `MOVEMENTFLAG_HOVER` (`IsMimironCoreUseReady`): 11 of 13 cores carried into
  window 108's P4s sat `pending` until they rotted.

**Fix (both sizes, both modes, one code path).** The grounded priority applies outside P4 only
(`!IsMimironPhase4(bot)`), so in P4 ranged follow the rendezvous focus, grounded ACU or not; a P4 core
still lands and its +50% goes to whoever the focus sends. A player carrier is untouched. Reader:
`--p4pace` lists each P4 Magnetic Core with when the ACU reached the chassis, and per role the time aimed
at the ACU while it read 2+ points under both others; its test. Findings doc § Phase 4 rendezvous (and
the phase 3 wording of the grounded priority).

**Next window (25n):** a pull with a P4 core shows ranged behind-aim near 0 (10-15%), all three inside
the first's cast and the last part under 10 s; elsewhere r41's shape holds (median ~4 s, ACU ~2% at the
first repair). Cost: a P4 core buys less ACU damage, ranged leaving it at the band.

**Questions for the user.** Q22 (plan change). In P4 the ACU hovers 15 yd above the other two parts, so
only ranged DPS reach it, and while the MK II and VX-001 wait for it to catch up the melee have nothing
to hit. A Magnetic Core spent in P4 drops the ACU onto the chassis for the rest of the phase, in melee
reach, and it takes +50% for 20 s. Today that happens by accident in about 1 pull in 15. Should the
carrier (a) always save one core from late P3 and spend it in the first seconds of P4, with melee then
also allowed onto the grounded ACU under the same levelling rule, or (b) leave P4 cores as they are?
Recommended (a): the two pulls with an early P4 core ran P4 in 88-90 s at the fastest pace of either
window, against a median of about 120 s, and a shorter P4 means fewer Hand Pulse deaths, the top killer.

**Points to navprobe.** None.

**Not picked.** P4 Hand Pulse as such (stuck watch). P2 31 (stuck). uld11's five melee to one Water
Spray at 5:55 (Water Spray watch: a fifth pick asks about the step). P3 Bomb Bots 6, 5 on ranged. P4
mines 13.

**Shared code:** none (Mimiron's targets, reader and its test, findings doc, this log).
