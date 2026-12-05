# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-42: [history/mimiron.md](history/mimiron.md).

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
yd above the chassis, out of melee reach, so its pace is the ranged's (`--p4pace`) unless a P4 Magnetic
Core grounds it (Q22). At 25n P4 is a mana race: once two of four
healers are out Hand Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for
P4 (Q15, `--mana`). **P4's bombs split the raid** unless the escapes lean toward the MK II's tank (r33),
skirting his 18 yd Shock Blast reach (r34). **P4 ends only if all three start Self Repair inside the
first's 15 s cast**: since r41 the MK II goes first, the last part a median 4-4.5 s later. **P4 mines**
land 8 s after each Shock Blast, ~2 s before each barrage, and short at a wall, on the melee stack
(r43). **P2's killer is the second Frost Bomb** (48 s in, after barrage 1's storm): melee flee 34 yd
into their bands and take a Heat Wave and a burst or two over the fuse; heal reach decides who lives.
Other body losses: a burst a melee carries into the wedge; P3 Water Spray where fire bots crowd the
melee; P3 Bomb Bots. Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl
and Dark Command.

**10n model** (window 69). P3 is where the raid dies: Junk Bots (90.6k hp, 8-9.5k a swing) on a healer
until r38's main tank held them; one body lost early in P3 runs it 200-220 s on 2 cores while the disc
priest sits at 0-6% mana holding Hymn (Q15). The main tank holds the airborne ACU by taunts. Water Spray
hits 15-21k on 22-28k pools. P4 is the DPS check.

**Compositions.**

- 10n window 73 (r38): 9/8/8, met (25n window 72 met too, 9/10/9).
- 25n r42, clean A/B/C: window 109 8/6/9, 110 7/8/8, 111 10/7/5, not met; kills 9/8/10, 9/10/9,
  10/9/10 (Q23).

**Open failures, ranked** (windows 109-111, 90 pulls).

1. P4 Hand Pulse 147: ~75 in the five P4 wipes, most once two healers were out. Stuck watch.
2. P2 Rapid Burst 49, Heat Wave 27. Stuck.
3. P4 mines 46 (15/9/22; uld26 six melee to one clipped cast): r43.
4. Plasma Ball 39; Flames ~28; P3 Bomb Bot ~19, Water Spray ~17; Shock Blast 13.
5. 10n P2 23 (window 69: A 14, B 3, C 6): 6 of 12 wipes began in the second bomb's storm. Stuck.
6. P3 opens with a median 13.5 nodes within 20 yd of the centre, 8 from H2 (`--pocket`): source
   unread. A stranded healer needs navprobe of the east edge (x 2785-2800, y 2535-2560).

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
- P2 storm, kept, deaths did not fall: melee in two clumps at VX-001's back ±45° (r27, Q14); bomb
  flee resweeps allowing fire short of a burn (r30); each clump's escape in its band 30-90° off VX-001's
  back (`frostbomb far`, r32, Q16); band sweeps toward the healers' centre (r35, Q17).
- Held, r28-r34: P2 flames dodges take the bomb flee's sector screen, Q15 at 25n (r28); Rocket Strike
  dodge on the marker, Shock Blast hold yields to it, fire-allowed second sweep, rocket leg screens,
  deaths 8 → 0 (r29); P4 bomb escapes but the MK II target's lean toward him (`frostbomb lean`), and
  from 18 yd or more off him refuse a leg within it (`shock`) (r33-r34).
- r36: P2 healers across the 18 yd front row (Q18); held on reach (out of reach 102 → 71), P2 deaths
  A 10 → 36, B 21 → 13, C 20 → 8.
- Held, r37-r38: a spray-lane cast cut, the spray escape lowering a flames leg's booking (r37); the 10n
  P3 main tank on his Junk Bots, else the ACU, taunting a Junk Bot on a healer, the ACU off him, then
  any; melee on his Junk Bots first (Q19 b, `--junk`, r38).
- r39: H2 and H3 wait in a wall pocket (`hmpocket`), walking in up to 5 s late for a due seed wave
  (`--pocket`). Held in H2 (seeds by the centre 55/65 → 15/69), short on effect (P3 centre nodes
  19.5 → 13.5); H3 mostly skipped (Q21).
- r40: the raid waits in the north pocket until the first seeds, then walks to its P1 spots (Q20,
  `--opening`). Held (Flames in 40 s 85k → 7k, over P1 434k → 250k).
- r41: P4 floor at 2% (`ULDUAR_MIMIRON_PHASE4_HOLD_PCT`), then ranged on the ACU, melee the pair. Held
  (last part 8.2 → 4.05 → 4.55 s after the first).
- r42: a grounded P4 ACU yields to the P4 focus. Held (behind-aim nobody in 89 of 89 P4s).
- r43: the mine step outside a barrage's swept band, ring-focus melee off a mine within 2.5 yd
  (`--mines`); pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A room-radius bound on detour waypoints: the floor is no circle; it needs navprobe.
- The first barrage's settle turn as the P2 cascade's cause: the same deaths either side of 70°.
- A melee-only or 45°-gated P4 bomb lean: out of reach 52 → 32 or 28, against 13 for every role.
- P2 lean variants: unsnapped, toward VX-001 or the nearest healer, a reach-first far pass
  (against Q16).
- Re-issuing a spray escape over its own step: every such hit was aimed outside the real line.
- No mine step in a whole barrage window nor for ring-focus melee (r17-r42): 40 ranged and 77 melee P4
  standing hits in windows 109-111 (r43).

**User answers in force.**

- Done rule (2026-11-28): 8 of 10 hard-mode kills per composition on one build, whatever the deaths;
  the 10n check alike. Reopened by the 12-01 manual raid; r42-r43 judged by clean (Q23).
- Q18 (2026-11-29 yes): in P2 the healers spread across the 18 yd front row as in P4 (Q7). Its stuck
  waiver covered r36 only.
- Q1: every Firefighter raid holds a band ~40 yd out through the 1→2 handover and walks in over its last
  ~13 s.
- Q3: no 15% fire bot sweep. Q4: fire bots kept through P3, culled in H3 so P4 starts without them;
  Q13: any left are culled early in P4 (r24). Q5: the off-tank tanks the ACU in P4.
- Q6 (a) with Q9 (a): once the beams stop, the P2 wedge takes the fewest-fire 120° arc within 90° of the
  re-aim.
- Q7 (a): P4 healers on the wedge's front row; Q8: that row stays at 18 yd.
- Q10 (a): the off-tank stands 10-12 yd off the ACU's ground spot, taunts every P3 Bomb Bot and takes the
  blast.
- Q12: only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`).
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
- Q22 (2026-12-05, no): P4 Magnetic Cores are never saved or spent on purpose; not asked again.

**Open questions.** Q23 (r43): does clean (5 deaths or fewer) or the 11-28 kills rule close Mimiron?

**Stuck watch.** The P2 storm is stuck at both sizes (r26-r36): no P2 code without a user waiver. P4
Hand Pulse (r15, r21, r33): one more pick with it still first calls stuck; r41 and r42 took the Self
Repair desync beneath it: a third desync pick calls stuck. Water Spray (r5, r10, r25, r37, each a
different cause): a fifth pick asks about the 5 yd step itself. P4 mines (r11, r17, r43, each a
different cause): a fourth pick asks about the plan (chassis drift, melee stack).

**Watch.** P2: C's far sweeps land inside the other clump's screen; a bomb between a clump and VX-001
leaves the ±90° fan no own-side spot 34 yd off it; a clump is one fire target. Bombs: taunted ones hit
bystanders; the barrage dodge walks onto a live P4 bomb when no ring step is clean. Rockets: a fan with
every bearing off the floor stands still. P3: the bomb tank on his 12 yd spot a median 29%; the main
tank late to `p3tank`; siren legs cross spray lanes; r37's cuts leave 11 (10n) and 24 (25n)
casting-in-lane episodes; r38's 10n pile stands on the Bomb Bot spawn, one 8 s taunt serving the ACU and
every Junk Bot. H3: the cull loses to leftover Junk and Assault Bots, its melee in their fire bot's
spray. P4: `combat formation move` (shared, disperse 4.0) runs unscreened off-slot; the tank-spot drag
moves the raid 25-39 yd every ~30 s (55% of mine hits after an 8+ yd move since the cast), the main
tank's walk back held by the bomb leg test (uld26); melee sent to the ACU walk between slot and stack;
`shock none` boxes an escape in. r39: H2 Flames on the packed block 6.5k → 17.5k.
Readers: `--bomb` figures only a sampled bomb, `--burst` drops casts with no Burst Target sample,
`mimiron.phase` flickers (H3, P2b, P3b). Off-mesh bots have no flee leg. Shared, not raised:
Reincarnation into the killing lane, Ice Block in a fuse. DC side: auras kept over a logout, Boomer trash.

## Round 43 (windows 109-111, r42)

**Data:** windows 109-111 (`w109-mimiron.md`, `w110-`, `w111-`: 25n, 30 valid pulls each on
`8098ec469`, `925622771` and `afe3d613c`, clean A/B/C 8/6/9, 7/8/8, 10/7/5) and their 90 traces.
Readers: `--p4pace`, `--pulse` and `--mines` on all 90, postmortem on the wipes and uld26. Scratch
`mim43/`: P4 mine hits by mover, by time since Shock Blast and by mine age, landing distance off the MK
II, chassis drift, a barrage leg replay, melee time near mines.

Deaths (report tables, 90 pulls; + where a window's top 12 left it out): Hand Pulse 147, Explosion
63009 52 (P4 46: 15/9/22), Rapid Burst 49, Plasma Ball 39+, Flames 28+, Heat Wave 27, Bomb Bot 19+,
Water Spray 17+, Shock Blast 13, MK II melee 8+. Wipes: w109 uld22 (P4, Berserk after P2 losses), uld2,
uld14; w110 uld9 (P3), uld19; w111 uld11.

**Stop rules:** not polished by clean (B 6 in w109, A 7 in w110, C 5 in w111), as r42 judged. The
trend table's kills, 9/8/10, 9/10/9 and 10/9/10 (hard mode on the unclean ones unchecked), would meet
State's 2026-11-28 kills rule: Q23. Hand Pulse first again: not picked (stuck watch; ~75 of its deaths
in the five P4 wipes). P2 stuck.

**Verdict on r42 (a grounded P4 ACU yields to the focus): held.** `--p4pace` behind-aim nobody in 89 of
89 P4s. Two P4 cores: w109 uld22 at 8:47 (a wipe already lost to P2 losses, Berserk with the parts at
19-22%, the MK II never hit by it) and w111 uld21 at 7:31 (0 deaths, P4 96.7 s, all three inside the
first's cast). Last part a median 4.55 s after the first, 1 of 84 over 10 s; no desync wipe.

**Failure picked: P4 Proximity Mines (bug)**, 46 deaths, the top mechanic off stuck watch. Kills by
mover: barrage legs 15, standing 13 (6 from uld26's clipped cast), arc spread 3, combat formation 3,
frost bomb 3, reach spell 3, flames 2. Hits by mover: barrage 452 (3.4M), arc spread 283, standing 239,
combat formation 112, reach melee 86. 557 of ~1350 P4 hits fall 10-15 s after a Shock Blast (barrage
legs 307, standing 112): the core opens Spinning Up ~2 s after a cast lands (Shock Blast at 20 s then
every 30, mines 8 s later, Spinning Up at 30 s then every 60).

- Ranged: `IsMimironMineDodgeDue` (`Jobs/MimironDodges.cpp:120`) stood down for the whole barrage window
  (`IsMimironBarrageUp`: Spinning Up's cast to the last beam aura), so each cast's fresh mines stayed
  under the bots for ~14 s. `--mines`: 64 ranged P4 standing hits inside the 3 yd trigger 0.5 s before,
  40 of them clear of the swept band, where the step's fan (`MoveAwayClearOfMines`) already refuses the
  band at landing, as for the flames dodge (`Jobs/MimironDodges.cpp:154`).
- Melee with a ring focus never stepped: 77 P4 and 111 P1 melee standing hits inside 2.5 yd 0.5 s before.
  Within 2.5 yd of a mine is 1.09% of melee P4 snapshots (13.9 episodes a pull), so stepping there costs
  little uptime.
- uld26 (w111): a Frost Bomb flee at 7:25.4 and Shock Blast at 7:28.2 took the main tank to (2695,
  2543.5) on the west edge; his walk back to the tank spot (2724, 2557) waited on the bomb leg test until
  7:37.9. The cast at 7:37.0-7:38.8 put 7 of 10 mines 6.9-7.9 yd from the MK II at (2702.6, 2548.3),
  clipped along x ≈ 2696, onto 9 stacked melee; six died at 7:39.15, 0.2-2.5 yd from mines 1.3-2.1 s
  old.

**Fix (both sizes, both modes, one code path).** `IsMimironMineDodgeDue` defers to a barrage only while
the bot's own spot is inside the swept band (`GetMimironBarrageWindow`, `IsMimironSpotBarrageSafe` at
zero travel, as the flames dodge), and a melee or tank with a ring focus steps from a mine within
`ULDUAR_MIMIRON_MINE_UNDERFOOT_RADIUS` (2.5 yd, `Jobs/MimironCommon.h`). Rank and lock unchanged
(`ACTION_RAID - 1`, `COMBAT`). Reader: `--mines` counts melee mine steps and the standing hits inside
each group's dodge radius 0.5 s before, split by the barrage band; its test. Findings doc § The two adds
need opposite answers and What a trace answers.

**Next window (25n):** `--mines` P4 standing inside the dodge radius: ranged clear of the band near 0
(40 over 90 pulls, ~13 a window), melee down (P4 77, P1 111 over 90); melee mine steps above 0 in P1
and P4; P4 standing mine kills near 0, P4 mine deaths under ~15 a window. Costs to watch: Laser Barrage
or Shock Blast deaths up, `--p4pace` loss per second down (melee uptime).

**Questions for the user.** Q22 answered no: recorded. Q23 (stop rule). Your 2026-11-28 done rule
counts hard-mode kills whatever the deaths, and by it 25n Mimiron met on windows 108-111 (kills 8-10 per
composition). Since your 12-01 manual raid reopened the boss, r42 and r43 judged by clean kills (5
deaths or fewer), which no build met. Which bar closes Mimiron: (a) clean kills, or (b) kills, so 25n
is done and a 10n check comes next? Recommended (a): the loop has run on it since r42, and (b) would
close the boss with Hand Pulse and P4 mines still killing about 2 bots a pull (193 in 90).

**Points to navprobe.** Optional: the west edge round x 2696, y 2545-2553, where uld26's mines clipped.

**Not picked.** P4 Hand Pulse (stuck watch). P2 Rapid Burst and Heat Wave 76 (stuck). Barrage legs past
mines (replayed: 389 ranged legs had no mine-clear candidate, 174 one only on a shorter arc, 66 one at
the arc taken). The chassis drift (median 5.9 yd off the tank spot at landing): structural. Legs from
beside a mine closing on it (~85 hits). Plasma Ball, Bomb Bots, Water Spray.

**Shared code:** none (Mimiron's dodges and common, reader and its test, findings doc, this log).
