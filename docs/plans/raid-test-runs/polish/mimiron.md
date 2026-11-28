# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-34: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections).
Scenario `uld-mimiron`: the tank presses the Big Red Button as the pull's start. Hard mode is real when
Summon Flames (Initial) 64563 casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts
Emergency Mode 64582 at phase 2; a kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard
mode runs from window 46.

**Spawn and code shape.** The stock spawn (window 46) changed nothing: the core summons VX-001 and the
ACU at fixed points. From `2676bc65a` (55d) the folder follows `docs/raids/README.md` § "Boss folder
shape"; only `MimironTick` writes shared state, and state no tick refreshed for 1 s reads as missing.
From `e976e0bd8` (63) the gate opens at the button: the tick's notes start at 0:00, no phase changed.

**Rosters.** From window 34 every pool has all eleven professions at 450 with their perks and profession
enchants: compare deaths with window 33 and older only by mechanic and target, never by total. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man takes
the first six DPS, the same classes in every design: rogue, DK, enh shaman, ret paladin, mage, hunter; a
warlock joins Mimiron's 10-man group (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (the raid holds a band 40 yd out, walks in 12.75 s
before P2); P2 VX-001 68-103 s; H2 24 s; P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart
(9-54 points each); H3 32 s (fire bots culled); P4 the three parts at 50%, 100-180 s at 25. A clean 25n
pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock (window 65: P3 164-210 s on 4-6
melee, three Berserks).
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 10n P4 is the DPS check. At 25n P4 is a mana race: once two of four healers are out Hand
Pulse kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`).
**P4's bombs split the raid** unless the escapes lean toward the MK II's tank (r33), and a lean leg must
skirt the MK II's 18 yd Shock Blast reach (r34). P4 ends only if all three parts die inside one Self
Repair window. **P2's killer is the second Frost Bomb** (~51 s in, after barrage 1's storm): the melee
flee 34 yd into their bands, take a Heat Wave and a burst or two over the fuse, and heal reach decides
who lives (13% of those out of reach died, 4.5% in reach); P2's group order seats every healer on one
half of the 24 yd row, out of the far clump's reach (Q18). Other body losses: a burst a melee carries
into the wedge; P3 Water Spray where fire bots crowd the melee; P4 mines.
Deafening Siren (25-man fire bots, 13 yd as area auras count it) silences Growl and Dark Command.

**Compositions (25n).**

- Window 66 (r34, head `8b01793b7`, 30 pools): hard-mode kills A 9, B 7, C 8 (hard mode real in all
  30); wipes A uld10 (P4 179 s), B uld2 and C uld27 (Self Repair desync), B uld11 (P2 17, wipe 7:21), B
  uld29 (P3 196 s), C uld15 (P1 mine, P3 174 s); B uld8 and C uld24 killed after Berserk.
- Kills on `3309198bf` (65, r33) 8/7/8, `75bd5a0f4` (64, r32) 9/8/9. Berserk wipes over 62-66: 3, 2, 2,
  6, 5.
- 10n: window 49 (`06854755f`) the newest in this log: A met, B and C out of clock (Q12's warlock since).

**Open failures, ranked** (window 66, 30 pulls, 190 deaths before Berserk):

1. P4 66 (A 13, B 15, C 38): Hand Pulse 32, mines 13, Plasma Ball 8, Shock Blast 5 (none on a lean leg).
2. P2 52 (A 17, B 27, C 8; uld11 17): melee and tanks 28; in the 16 s from the second bomb 17 melee
   (Rapid Burst 13, Heat Wave 4; A 11, B 4, C 2) and 9 others. r35's pick under Q17.
3. P3 47: Junk and Assault Bot melee 15 (uld11 after its P2), Water Spray 12, Bomb Bots 11; 15 more in
   P3b, the Self Repair rounds after P4.
4. P4 Self Repair desync: two wipes in 66 (the MK II died with the ACU at 5.0% and 2.6%), uld28 in 65
   (the ACU first). Read `mimiron.dpsrule` and `GetMimironPhase4Focus`'s converge rule: next round's.
5. P1 10: uld15's four melee and uld18's two to one mine at 0:45; Plasma Blast on the main tank 2.
6. uld1's stranded healer (window 55d) needs navprobe of the east edge (x 2785-2800, y 2535-2560) before a
   detour bound.

**Fixes in place** (round: what; verdict).

- Held, r1-r14: hazard read without a sight test, bots leave fire at any health in a handover (r1);
  handover hold band and walk-in (r2-3); core fetch at any ACU health (r4); spray escape to the far
  side, 18 yd lanes, no siren screen (r5); melee walk back into sight after Shock Blast (r6); holder
  screen 60.1 yd and unreachable step (r7); stranded least-burn walk-in, Rapid Burst via the Burst
  Target (r8); Bomb Bot step-out off the blast line (r9); spray dodge never defers to the barrage (r10);
  short barrage arcs over P4 mines, ranged (r11); H3 fire bot cull (Q4), P4 ACU off-tank (Q5), cast cut
  in fire, least-burn flames fallback (r12); bomb leg test for the formation and the tank's anchor,
  charge guard (r13); Revive Pet hold (r14).
- Held, r16-r26: P2 settle off fire (Q6) and P4 healers on the 18 yd row (Q7) (r16); mine trigger and
  step at 3 yd (r17); settle turns at most 90° (Q9, r19); a spray step starts the 2.5 s fire hold (r20);
  no flee destination off the floor (r21); the off-tank takes every P3 Bomb Bot (Q10 a, `p3bomb`, r22);
  a bear bomb tank in Dire Bear Form (r23); P4's leftover fire bots culled (Q13, r24); spray ladder 8
  and 12 yd, Frost Bomb fan to 90° (r25); the bomb tank's siren screen (r26).
- r27: P2 melee in two clumps at VX-001's back ±45° (Q14); kept, P2 deaths rose since (stuck).
- r28: P2 flames dodges take the bomb flee's sector screen; held for the dodges. Q15: held (Hymn and the
  second Shadowfiend in P4).
- r29: Rocket Strike dodge reads the marker without VX-001, Shock Blast's melee hold yields to it, a
  fire-allowed second sweep, rocket leg screens; held (Rocket Strike deaths 8 → 1 → 2 → 0).
- r30: bomb flee resweeps its sector screens allowing fire short of a burn and an outlasted burst cone
  (`frostbomb fire`); sorting held, deaths did not.
- r32: each melee clump's P2 bomb escape held in its band 30-90° off VX-001's back, else the spot farthest
  from the other clump (`frostbomb far`, Q16); sorting held in B, partly A, not C; deaths did not fall.
  Kept; stuck.
- r33: every P4 bomb escape but the MK II target's own centres its fan on the bearing from the bomb to
  him (`frostbomb lean`); held (out of reach at the blast 52/54 → 7/22, 24/26 of 74 bombs in 66).
- r34: a P4 bomb escape from 18 yd or more off the MK II refuses a leg passing within it (`shock`); held
  (legs into the reach 158 → 27, Shock Blast hits on them 7 → 0).
- r35: a P2 melee or tank's band sweep starts from the bearing to the healers' centre, snapped to the
  fan's steps (`frostbomb lean`, Q17); pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A main-tank `Kill()` on adds under cheats: removed.
- A room-radius bound on detour waypoints: the floor is no circle round the room centre, so it needs
  navprobe.
- The first barrage's settle turn as the P2 cascade's cause: window 61 has the same deaths a pull either
  side of 70° (21 in 11, 36 in 19).
- A melee-only or 45°-gated P4 bomb lean (model on window 64): melee and tanks out of reach 52 → 32 or
  28, against 13 for every role; the 45° gate only trims the cone cost (+10% against +29%).
- Backing r33 out for window 65's drop: that came from Berserks after P2 melee losses, uld28 and uld29.
- P2 lean variants (r35 model): unsnapped (its shifted grid finds no band spot more often, 507 → 483 of
  713); toward VX-001 or the nearest healer (34%, 32% out of reach against the centre's 31%); a
  reach-first far pass (52 → 19% out, but within 60° of the other clump's slot 161 → 189 of 249,
  against Q16).

**User answers in force.**

- 2026-11-28, replacing the clean-kill done rule: polished at 8 of 10 hard-mode kills per composition on
  one build, whatever the deaths (window 64 on r32 met it, 9/8/9; 65 on r33 8/7/8; 66 on r34 9/7/8).
- Q17 (r34, yes): the stuck rule is waived for r35 only on phase 2's melee deaths after the second bomb.
- One code path: a strategy runs the same with or without a real player; a player only changes who does
  a job he does himself.
- Q1: every Firefighter raid holds a band ~40 yd out through the 1→2 handover and walks in over its last
  ~13 s.
- Q3: no 15% fire bot sweep. Q4: fire bots kept through P3, culled in H3 so P4 starts without them. Q5:
  the off-tank tanks the ACU in P4.
- Q6 (a) with Q9 (a): once the beams stop, the P2 wedge takes the fewest-fire 120° arc within 90° of the
  re-aim.
- Q7 (a): P4 healers on the wedge's front row; Q8: that row stays at 18 yd.
- Q10 (a) (2026-11-24): the off-tank stands 10-12 yd off the ACU's ground spot, taunts every phase 3 Bomb
  Bot and takes the blast.
- Q12 (2026-11-25): only Mimiron's 10-man group gets a third ranged DPS, a warlock (DC row `uld-mimiron`,
  DC `d8859c6`); every other boss's 10-man group unchanged.
- Q13 (2026-11-25): fire bots still alive when P4 starts are culled early in P4 (r24), extending Q4.
- Q14 (2026-11-26 yes): in P2 the melee and tanks stand in two clumps 90° apart behind VX-001 (r27); if
  they underperform, fix how they are done rather than drop them.
- Q15 (2026-11-26 yes): under Firefighter healer priests hold Hymn of Hope and their second Shadowfiend
  for P4 (r28; a shadow priest's 3 min Shadowfiend is damage).
- Q16 (2026-11-28 yes): each clump's second-bomb escape kept 30-90° off VX-001's back on its own side,
  60° apart (r32); its stuck waiver has ended.

**Open questions.** Q18 (round 35): phase 2 healers on the wedge's 18 yd front row, spread across it.

**Stuck watch.** The P2 storm is stuck (r26, r28, r30, r32, r35 under Q17): no P2 code without a user
waiver. P4 Hand Pulse picked r21 (off-floor legs) and r33 (bomb split), Q15 built against its mana race
in r28: one more pick with it still first calls stuck.

**Watch.** `--bomb` prints blast figures only for a sampled bomb (28 of window 65's 84 P4 casts had
none; the shock-leg count runs off the cast). C's far sweeps land inside the other clump's screen. A
clump is one fire target (melee and tank P2 Flames 3.2-5.1M). A bomb between a clump and VX-001 leaves
the ±90° fan no own-side spot 34 yd off it. A rocket fan with every bearing off the floor stands still.
The bomb tank sits within 2 yd of his 12 yd spot a median 29% of P3, and taunted bombs hit bystanders.
`--bombbots` reads a siren traced without its landing as on from P3's start. The main tank reaches
`p3tank` late; the ACU drifts toward him at its 30 yd chase. `combat formation move` (shared, disperse
4.0) runs unscreened off-slot in P4 and into live P4 bombs. The P4 tank-spot drag moves the raid 25-39
yd every ~30 s. Melee sent to the unreachable P4 ACU walk between slot and stack. The H3 cull loses to
leftover Junk and Assault Bots. The barrage dodge walks onto a live P4 bomb when no ring step is clean.
Siren legs cross spray lanes. A bot off the navmesh has no flee leg. `mimiron.phase` flickers (H3, P2b,
P3b), splitting reader spans. `--burst` drops casts whose Burst Target has no sample. A P4 Shock Blast
escape boxed in by fire, a live bomb and rockets (`shock none`, uld5's healers). Shared, not raised:
Reincarnation into the killing lane, Ice Block ending inside a fuse. DC side: auras carried over a
logout, Boomer XP-500 trash west of the room.

## Round 35 (build after 8b01793b7, r34's code)

**Data:** window 66 (`window66-mimiron.md`, 30 valid pulls; 64563 and 64582 in all 30), windows 64-65
for the second-bomb sample (809 melee and tanks); traces from its pulls table. Scratch `mim35/`: deaths
by phase and mechanic, phase spans, each melee storm death, melee reach over the fuse against deaths,
burst exposure in and out of the storm, a band and far-pass flee model, P2 healer seating against a
front-row spread. Reader `--bomb`, `--phases`, `--p4pace`, `--heal`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 3 | P2 3 melee 3:21-3:25, the clump's far escape 41.6 yd off VX-001, all 11 out of reach |
| uld10 A | wipe 31 | P2 1; P3 2; P4 179 s, 9 (Hand Pulse, mines) |
| uld2 B | wipe 27 | P4 1, P3b 3: the MK II died 9:10 with the ACU at 5.0%, Self Repair rounds |
| uld8 B | kill 14 | P1 3 (tank Plasma Blast); P3 3; P4 160 s, 6; killed 10:15 |
| uld11 B | wipe 30 | P2 17 (melee Flames 2:58-3:03 in barrage 1, then bursts, Heat Wave); P3 13, wipe 7:21 |
| uld29 B | wipe 30 | P2 4; P3 196 s, 4; P4 from 8:08 on two healers |
| uld15 C | wipe 32 | P1 4 melee to one mine 0:45; P3 174 s, 6; P4 on one healer, 13 |
| uld24 C | kill 11 | P2 2; P3 2; P4 154 s, 4; killed 10:23 |
| uld27 C | wipe 31 | P2 3; P4 153 s on two healers; the MK II died with the ACU at 2.6% |

The other 21 were 0-6. Before Berserk: P4 66 (A 13, B 15, C 38), P2 52 (A 17, B 27, C 8), P3 47, P3b
15, P1 10.

**Stop rules:** not polished (hard-mode kills A 9, B 7, C 8). P2 stuck, waived for this round (Q17).

**Verdict on r34: held; kept.** `--bomb` P4 legs from 18 yd or more off the MK II passing within it 158
→ 27, Shock Blast hits on them 7 → 0. P4 Shock Blast deaths 7 → 5, none on a lean leg: three melee and
uld5's two healers boxed in under a live bomb (`shock none`: fire 6, bomb 5, rocket 10). The lean holds
(1,939 `frostbomb lean ok`; out of reach at the blast 24 and 26 over 74 sampled bombs, 65: 7 and 22 over
56). P4 mines 20 → 13, Hand Pulse 32 → 32.

**Failure picked: the second bomb's melee escapes stand out of every healer's reach (bug, Q17).** 17 melee
and tanks died in the 16 s from it (Rapid Burst 13, Heat Wave 4), 9.6-14.1 s after its first snapshot,
at their escape spots 25-42 yd off VX-001 or walking back, at 48-77% health at the bomb; each took 11-27k
of bursts from a burst on its own escaped clump (3-6 melee a cast) plus 2-12k of Heat Wave.

- Burst exposure in the storm is the rest of P2's (melee-carried casts hit 5.1 melee against 5.3); the
  difference is healing. Over windows 64-66, melee and tanks with no healer within 41.5 yd for half the
  fuse died at 13% (42/318), those in reach 4.5% (22/491); healed over the fuse a median 3.6-5.3k
  against 11-15k. Out of reach and within 30° of the other clump 26% (20/76), in reach and apart 3%.
- Band escapes (`frostbomb ok`) were 34% out of reach, far ones 60% (28 of the 64 deaths), fire ones
  27%. Off VX-001's back: 0-30° 74-88% out, 30-60° ~50%, 60-90° 7-26%.
- Cause: the band sweep (`FleeFan`, `Classes/MimironActions.cpp:163-349`) tries bearings from straight
  away, which from a bomb near VX-001 runs deep behind it, away from the wedge; and P2's group order
  seats the healers at wedge indices 10-13 of 14, one half of the 24 yd row
  (`Jobs/MimironSpread.cpp:351-353`; uld1 at P2+59 s: healers −1..+47° off the wedge centre, clump a
  straight back 41.6 yd off VX-001, 66 yd from the nearest).
- Model (fan grid, band and floor only, healers at the blast): out of reach 39% plain, 31% leaning to
  the healers' centre, 29% the best band spot; the band and the seating cap it, hence Q18.

**Fix.** `GetMimironPhase2BombLean` (`Jobs/MimironWedge.cpp`): for a melee or tank whose clump band is
valid (hard-mode P2), the bearing from the bomb to the living group healers' centre, snapped to
`ULDUAR_MIMIRON_FLEE_FAN_STEP` off straight away so the band sweep tries the same bearings, nearest the
healers first; `MimironFrostBombAction` takes it when the P4 lean is absent (`frostbomb lean`). The
fire resweep keeps it; the unscreened sweep keeps its own-side start (`ownSide` for every bomb flee)
and its plain `frostbomb` note. A real healer counts in the centre like a bot; 10 and 25 alike; normal
mode has no bomb.

**Reader:** `--bomb` prints per phase 2 bomb its `frostbomb lean ok` escapes and the bots out of every
healer's reach at the blast (melee and tanks, the rest); a test. Baseline, second bomb (a sampled bomb
cast 40-60 s into P2, 22 in 66): melee and tanks out of reach 112, 108, 99 of 281, 220, 211 inside
(windows 64-66; 66: A 25, B 29, C 45). Findings doc: § "The band spot leans toward the healers", the
P2 healer seating, the `flee` row, `--bomb`.

**Next window:** `frostbomb lean ok` on most second-bomb melee band escapes; second-bomb melee and tanks
out of reach at the blast under 99 (model ~85); melee deaths in the 16 s from it under 17, P2 melee
Rapid Burst deaths under 19. Costs: no rise in `frostbomb far` sweeps (75), other-clump legs (31),
clump gap under 60° (6 of 19) or Frost Bomb blast hits.

**Questions for the user.**

- **Q18 (phase 2 healer seats).** In phase 2 the healers stand where group order puts them, which in
  every test roster is one half of the wedge's back row. When the second Frost Bomb lands on the melee,
  the melee clump on the other side escapes out of every healer's reach for its 10 s fuse, and a bot out
  of reach then dies three times as often (13% against 4.5% over three windows, 42 of the 64 melee deaths
  there). Choice: (a) seat the healers in phase 2 as in phase 4 (Q7): spread evenly across the wedge's
  18 yd front row, the ranged DPS behind (model: band escapes out of a healer's reach 22% → 1%, far ones
  47% → 31%; healers 6 yd nearer VX-001, so a bomb near it catches them a little more often); (b) keep
  group order and rely on r35's lean (out of reach 39% → ~31%). Recommendation: (a), the only change that
  reaches the far clump. It is a new P2 position, so it needs a stuck waiver too.

**Not picked.** P4 Self Repair desync (uld2, uld27): next. P4 Hand Pulse 32: symptoms of two healers out
(uld15, uld27, uld29). uld11's barrage-1 melee Flames: one pull, P2 stuck.

**Shared code:** none (Mimiron's wedge job and frost bomb action, its flee fan, reader and its test,
findings doc, this log).
