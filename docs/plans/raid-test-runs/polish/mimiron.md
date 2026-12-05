# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-38: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections).
Scenario `uld-mimiron`: the tank presses the Big Red Button as the pull's start. Hard mode is real when
Summon Flames (Initial) 64563 casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts
Emergency Mode 64582 at phase 2; a kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard
mode runs from window 46.

**Spawn and code shape.** The stock spawn changed nothing (window 46). The folder follows
`docs/raids/README.md` § "Boss folder shape"; only `MimironTick` writes shared state, and state no tick
refreshed for 1 s reads as missing. The gate opens at the button (`e976e0bd8`): notes start at 0:00.

**Rosters.** Every pool has all eleven professions at 450 with their perks and profession enchants. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man: main
and off-tank, the first two healers (A and B holy paladin and disc, C disc and resto shaman), melee ret,
DK, rogue, ranged mage, hunter and an affliction warlock (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (Q1's hold band, walk-in 12.75 s before P2); P2
VX-001 68-103 s; H2 24 s (wall pocket, r39); P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s
apart (9-54 points each); H3 32 s (fire bots culled, then the pocket); P4 the three parts at 50%,
100-180 s at 25. A clean 25n pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock (67: uld23's P3 ran 353 s after 9 P2 deaths).
In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace is the ranged's
(`--p4pace`). At 25n P4 is a mana race: once two of four healers are out Hand Pulse kills (`--pulse`);
priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`). **P4's bombs split the
raid** unless the escapes lean toward the MK II's tank (r33), and a lean leg must skirt the MK II's 18
yd Shock Blast reach (r34). P4 ends only if all three parts die inside one Self Repair window. **P2's
killer is the second Frost Bomb** (48 s in, after barrage 1's storm): the melee flee 34 yd into their
bands, take a Heat Wave and a burst or two over the fuse, and heal reach decides who lives; P2's healers
spread across the 18 yd front row (r36, Q18). Other body losses: a burst a melee carries into the wedge;
P3 Water Spray where fire bots crowd the melee; P4 mines. Deafening Siren (25-man fire bots, 13 yd as
area auras count it) silences Growl and Dark Command.

**10n model** (window 69). P3 is where the raid dies: Junk Bots (90.6k hp, 8-9.5k a swing) on a healer
until r38's main tank held them; one body lost early in P3 runs it 200-220 s on 2 cores while the disc
priest sits at 0-6% mana holding Hymn (Q15). The main tank holds the airborne ACU by taunts. Water Spray
hits 15-21k on 22-28k pools. P4 is the DPS check: the MK II reaches Self Repair first in every kill, the
ACU 1.3-7.5 points behind.

**Compositions.**

- 25n window 72 (r37, `6b408e72a`): hard-mode kills 9/10/9, the done rule met (68: 8/10/10).
- 10n window 73 (r38, `253ef11e8`): 9/8/8, met: Mimiron done (72: 6/9/7; 69: 3/9/6).
- Manual raid 2026-12-01 (25n, the user leading, pre-merge build): a kill at 8:39, 4 deaths, all P4 (Hand
  Pulse 2 healers and a ranged, the MK II a melee). Its note reopens the boss (r39).

**Open failures, ranked** (window 69 less what r37-r38 answered; no newer death table):

1. 10n P2 23 (A 14, B 3, C 6): 6 of 12 wipes began in the second bomb's storm (3:05-3:29). Stuck.
2. P4 Self Repair desync: 10n uld30; 25n uld2, uld22 (67). `GetMimironPhase4Focus`'s floor stops at 10%
   (`ULDUAR_MIMIRON_PHASE4_HOLD_PCT`), so below it nothing waits for the ACU.
3. P4 Hand Pulse (3 of the manual raid's 4 deaths) and mines; uld1's stranded healer (55d) needs
   navprobe of the east edge (x 2785-2800, y 2535-2560) before a detour bound.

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
- Held, r28-r29: P2 flames dodges take the bomb flee's sector screen, Q15 at 25n (r28); Rocket Strike
  dodge on the marker, Shock Blast hold yields to it, fire-allowed second sweep, rocket leg screens,
  deaths 8 → 0 (r29).
- r30: bomb flee resweeps allowing fire short of a burn and an outlasted cone; sorting held, deaths not.
- r32: each clump's P2 bomb escape in its band 30-90° off VX-001's back, else farthest from the other
  clump (`frostbomb far`, Q16); sorting held in B, partly A; deaths did not fall. Kept; stuck.
- Held, r33-r34: P4 bomb escapes but the MK II target's lean toward him (`frostbomb lean`), and from 18
  yd or more off him refuse a leg within it (`shock`).
- r35: P2 melee band sweeps start toward the healers' centre (Q17); ran, no effect; kept under Q18.
- r36: P2 healers across the 18 yd front row (Q18, `MimironHardModeWedgeIndex`); held on reach (second
  bomb's melee out of reach 102 → 71), P2 deaths B 21 → 13, C 20 → 8, A 10 → 36 (uld13, uld1).
- Held, r37-r38: a cast cut for a spray lane, the spray escape lowering a flames leg's booking (r37,
  window 72; manual 25n P3: one Water Spray hit, 8 cuts, none mid-cast); the 10n P3 main tank on his
  Junk Bots, else the ACU, taunting a Junk Bot on a healer, the ACU off him, then any; melee on his Junk
  Bots first (Q19 b, `--junk`, r38, window 73).
- r39: H2 and H3 hold a north or south wall pocket (`hmpocket`), and the walk in waits up to 5 s past its
  cue for a due seed wave (manual note, `--pocket`); pending.

**Tried and rejected.**

- The 15% fire bot sweep: it fell inside landings, and dead fire bots only let fire build (Q3).
- Fire bots kept into P4: 25 s of P4, spray deaths and silences for ~0.3M of healable fire (Q4).
- Uncapped fewest-fire settle: 131-140° turns walked ranged across VX-001 into the storm (Q9).
- A 20 yd P4 healer row: spares a quarter of Shock Blast flights, costs a tenth of heal reach (Q8).
- `MoveAwayFromCreature` Bomb Bot step (30 yd legs along the chase); a victim-centred blast disc (left the
  bomb's side open); the siren screen on spray escapes (blocked them).
- A main-tank `Kill()` on adds under cheats: removed.
- A room-radius bound on detour waypoints: the floor is no circle; it needs navprobe.
- The first barrage's settle turn as the P2 cascade's cause: window 61 has the same deaths a pull either
  side of 70°.
- A melee-only or 45°-gated P4 bomb lean (window 64 model): out of reach 52 → 32 or 28, against 13 for
  every role.
- P2 lean variants (r35 model): unsnapped, toward VX-001 or the nearest healer, a reach-first far pass
  (against Q16).
- Re-issuing a spray escape over its own step (r37 model): every own-step hit was aimed outside the real
  line with the bot still walking, so a re-aim gains nothing.

**User answers in force.**

- 2026-11-28, replacing the clean-kill done rule: polished at 8 of 10 hard-mode kills per composition on
  one build, whatever the deaths; the 10n check passes by the same rule.
- Q18 (2026-11-29 yes): in P2 the healers spread across the 18 yd front row as in P4 (Q7). Its stuck
  waiver covered r36 only.
- One code path: a strategy runs the same with or without a real player; a player only changes who does
  a job he does himself.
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

**Open questions** (r39 has the evidence).

- Q20: should DC's `uld-mimiron` row park the raid at the north pocket before the pull instead of the P1
  camp, so the first wave seeds away from the MK II? Recommended yes.
- Q21: should the H3 pocket go ahead of the fire bot cull (Q4)? Recommended no.

**Stuck watch.** The P2 storm is stuck at both sizes (r26-r36): no P2 code without a user waiver. P4
Hand Pulse: one more pick with it still first calls stuck. Water Spray (r5, r10, r25, r37, each a
different cause): a fifth pick asks about the 5 yd step itself.

**Watch.** `--bomb` prints blast figures only for a sampled bomb. C's far sweeps land inside the other
clump's screen. Taunted bombs hit bystanders. Siren legs cross spray lanes. A clump is one fire target.
A bomb between a clump and VX-001 leaves the ±90° fan no own-side spot 34 yd off it. A rocket fan with
every bearing off the floor stands still. The bomb tank sits within 2 yd of his 12 yd spot a median 29% of
P3. The main tank reaches `p3tank` late; the ACU drifts toward him at its 30 yd chase. `combat formation
move` (shared, disperse 4.0) runs unscreened off-slot in P4. The P4 tank-spot drag moves the raid 25-39
yd every ~30 s. Melee sent to the unreachable P4 ACU walk between slot and stack. The H3 cull loses to
leftover Junk and Assault Bots, and its melee stand in their fire bot's spray (uld16 lost 2 at 7:08). The
barrage dodge walks onto a live P4 bomb when no ring step is clean. A bot off the navmesh has no flee
leg. `mimiron.phase` flickers (H3, P2b, P3b). `--burst` drops casts whose Burst Target has no sample. A
P4 Shock Blast escape boxed in (`shock none`). r37's spray cuts cost casts: 11 casting-in-lane episodes
a 10n P3, 24 at 25n. r38's 10n pile stands on the Bomb Bot spawn; one 8 s taunt serves the ACU and every
Junk Bot; ranged alone on Assault Bots delay cores. r39's pocket is a ~8 s walk in, 6 s more after a seed
wait. Shared, not raised: Reincarnation into the killing lane, Ice Block ending inside a fuse. DC side:
auras carried over a logout, Boomer XP-500 trash west of the room.

## Round 39 (25n manual raid, the user's between-phase pocket note)

**Data:** the manual trace `603_1_mimiron_1796138888.ndjson` (2026-12-01, 25n, the user leading his
alts; kill at 8:39, Firefighter real). Window 68's 30 traces (`window68-mimiron.md`, r36) as the
unattended baseline. No window 106 Mimiron report at the start. Reader `--summary`, `--pocket` (new),
`--handover`, `--firebots`, `--pulse`. Scratch `mim39/`: pocket baseline over window 68, seed wave gaps.

Deaths: 4, all P4: Hand Pulse two healers and a ranged (7:33-7:37), the MK II a melee (7:55). No stop
rules this round (manual brief).

**Verdict on r37:** held (window 72, 25n 9/10/9); the manual P3 took one Water Spray hit (16k, no death)
with 8 spray cuts, none mid-cast. **r38:** held (window 73, 10n 9/8/8, Mimiron done); not in this 25n
trace. Its taunt gate (`ClassTauntReady`) now reads `GetSpellHistory()->HasCooldown`, the same check
after `6d12c7b89`.

**The note.** "Between phases bots should wait in the pockets similar to X: 2779.4382 Y: 2618.191 Z:
364.32318 so that fire patches are grouped there and the center of arena remains clear."

- Between phases, unattended (window 68, `--pocket`): H2's 65 seeds landed 55 within 25 yd of the centre;
  P3 opened on a median 19.5 burning nodes within 20 yd of it (9.5 laid in H2) and took 144.5k Flames
  in its first 30 s. H3: 72 of 99 seeds, 4 nodes (all laid in H3), 37k, 12 P4 tank spot moves in 29.
  Handover Flames medians 6.5k (H2) and 7k (H3). The manual pull was no better: 14 of 25 nodes at the
  centre at P3, 10 laid in H2, 116k.
- Seed timing into H2 (window 68): 13 seeds at 0-6 s, 16 at 11-15, 36 at 18-24; the walk-in cue
  (Mimiron into the ACU) is 14 s. A pocket alone catches the 11-13 s waves; most land on the walk in.
- Core: from VX-001's death (`EVENT_SAY_VX001_DEAD`, H2+7 s) each wave stops all older chains for good
  (`npc_ulduar_flames_initial`, `_createTime < GetData(10)`), so a pocket wave stays in the pocket after
  the next one. Waves are 30 s apart (148 of 189 gaps over 10 traces; the rest read as sampling).

**Fix (Firefighter, both sizes, one code path).** Step `Pocket` (4) of `MimironHandoverStep`, written by
the tick: from VX-001 spent and off the chassis (H2), or the ACU spent and off VX-001 (H3), with no
fire, Junk, Assault or Bomb Bot alive, everyone takes an `hmpocket` slot: a block `ceil(sqrt(n))` rows
deep, 4 yd each way, outer row on the north pocket (the user's point) or its mirror south, picked once
by fewest nodes within 20 yd, then nearest the raid. Walk in (3) at the cue (ACU seat 0 holds Mimiron;
VX-001 on the chassis); melee, refused a `p3wedge` slot, keep the pocket until P3. A seed clock (newest
34363 guid) holds the pocket past the cue while a wave is due within 5 s, up to 1 s late (`seedwait`).
Drinks stay held in the pocket; `follow` too. H1 keeps its band (Q1). Reader `--pocket` and its test;
findings doc § handovers, the wave freeze, the trace keys.

**Next window (25n and 10n):** a pocket step in every H2, and in H3 where the adds died before 18.8 s;
at the walk in 20 of 25 bots in the pocket (8 of 10); H2 seeds within 25 yd of the centre 55 of 65 →
under 25; P3 opening centre nodes median 19.5 → under 8; P3 first-30-s Flames 144.5k → under 90k; `seedwait`
in about a third of H2s. Costs: H2 Flames above its 6.5k median (the waves land on the packed block),
walk-in deaths, ranged on their P3 slots up to ~4 s into P3 after a wait, P3 length.

**Pre-pull sentence.** In the manual raid the bots stood at the point before the pull and the first wave
seeded there; its chains reached the raid only at 38 s, 50k of first-wave chain damage against a 133k
window 68 median, P1 Flames 250k against ~420k. Unattended, DC parks the raid in the P1 camp and the
first wave burns it from 8-21 s. So it reads as a pre-pull spot worth having: Q20.

**Questions for the user.**

- Q20: DC's `uld-mimiron` row parks the raid in the P1 camp before the pull. Should it park them at the
  north pocket instead, so the first wave seeds there, away from the MK II's tank spot? One manual pull
  took 50k of first-wave fire against a 133k median. Recommended yes (a DC change, not this lane's).
- Q21: in H3 the fire bot cull (Q4) ran a median 21 s, past the 18.8 s cue, so the pocket mostly skips
  H3. Should the pocket go ahead of the cull, walking the raid out while fire bots live and taking them
  into P4? Recommended no: Q4's reasons stand, and H3 laid only 4 centre nodes.

**Points to navprobe** (z 364.32; 25-man block, 8 yd either side, rows 0 and 16 yd in):

- North: (2772.93, 2622.84), (2779.44, 2618.19), (2785.95, 2613.54); (2763.63, 2609.82), (2770.14,
  2605.17), (2776.65, 2600.52).
- South: (2785.95, 2525.38), (2779.44, 2520.73), (2772.93, 2516.08); (2776.65, 2538.40), (2770.14,
  2533.75), (2763.63, 2529.10).
- Navprobe (orchestrator, 2026-12-05): (2785.95, 2613.54) and (2785.95, 2525.38) lie 4.2 and 4.1 yd
  off the mesh. Both pockets moved 4 yd sideways, away from the wall, to (2776.18, 2620.52) and
  (2776.18, 2518.40); the full 25-man block of each (lateral -8 to 8 in 2 yd steps, rows 0 to 16 yd
  in) is on the mesh, 45 of 45 points within 0.5 yd of a poly.

**Not picked.** P4 Hand Pulse (3 of 4 manual deaths; stuck watch). The P2 storm (stuck).

**Shared code:** none (Mimiron's handover, spread, state, tick, definition and constants, reader and its
test, findings doc, this log).

