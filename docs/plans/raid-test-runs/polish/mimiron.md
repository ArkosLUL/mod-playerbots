# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-39: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>`. Scenario `uld-mimiron`: the tank
presses the Big Red Button as the pull's start. Hard mode is real when Summon Flames (Initial) 64563
casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts Emergency Mode 64582 at phase 2; a
kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard mode runs from window 46.

**Spawn and code shape.** The stock spawn changed nothing (window 46). Only `MimironTick` writes shared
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
each); H3 32 s (fire bots culled, then the pocket); P4 the three parts at 50%, 100-180 s at 25. A clean
25n pull reaches P4 by 6:20-7:15; every body lost before P4 costs the clock (67: uld23's P3 ran 353 s
after 9 P2 deaths). In P4 the ACU hovers 15 yd above the chassis, out of every melee swing, so its pace
is the ranged's (`--p4pace`). At 25n P4 is a mana race: once two of four healers are out Hand Pulse
kills (`--pulse`); priests hold Hymn of Hope and the second Shadowfiend for P4 (Q15, `--mana`). **P4's
bombs split the raid** unless the escapes lean toward the MK II's tank (r33), and a lean leg must skirt
the MK II's 18 yd Shock Blast reach (r34). P4 ends only if all three parts die inside one Self Repair
window. **P2's killer is the second Frost Bomb** (48 s in, after barrage 1's storm): the melee flee 34 yd
into their bands, take a Heat Wave and a burst or two over the fuse, and heal reach decides who lives;
P2's healers spread across the 18 yd front row (r36, Q18). Other body losses: a burst a melee carries
into the wedge; P3 Water Spray where fire bots crowd the melee; P4 mines. Deafening Siren (25-man fire
bots, 13 yd as area auras count it) silences Growl and Dark Command.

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
- 25n window 106 (`891b80df7`, before r39): A 0/5, B 4/5, C 4/5; deaths Hand Pulse 53, mines 20.

**Open failures, ranked** (window 69, less r37-r38):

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
  cue for a due seed wave (manual note, `--pocket`); pending (window 107).
- r40: the raid waits in the north pocket from before the pull to the first seeds, then walks to its P1
  spots (Q20, `--opening`); pending.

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
  line with the bot still walking, so a re-aim gains nothing.

**User answers in force.**

- 2026-11-28, replacing the clean-kill done rule: polished at 8 of 10 hard-mode kills per composition on
  one build, whatever the deaths; the 10n check passes by the same rule.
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

**Open questions** (r39 has the evidence).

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
wait. r40's walk: ~70 yd to the camp, ~100 to the tank spot, from ~6 s before the wake. Shared, not
raised: Reincarnation into the killing lane, Ice Block ending inside a fuse. DC side: auras carried over
a logout, Boomer XP-500 trash west of the room.

## Round 40 (window 106's opening, the user's Q20 answer)

**Data:** window 106 (`w106-mimiron.md`: 25n post-merge regression on `891b80df7`, before r39; 15 pulls,
A 0/5, B 4/5, C 4/5) and its 15 traces; the manual trace `603_1_mimiron_1796138888.ndjson` as the
player-led reference. Reader `--opening` (new), `--summary`. Scratch `mim40/`: the opening baseline and
the pocket-to-P1 walk, now `--opening`.

Deaths (window 106, 146): Hand Pulse 53 (7 of 15 pulls), mines 20 (10), Rapid Burst 12, one wipe's Junk
Bots 11, Flames 10 (3; one in P1), one wipe's MK II melee 9, Heat Wave 8. No stop rules (Q20 brief).

**Verdict:** none on r39: window 106 predates it, window 107 runs it.

**The answer (Q20, 2026-12-05).** "Make a change to the strategy so bots wait for the start of the fight
at the pocket and then when first fire appears start running to positions where FL is dealt with" (FL:
phase 1).

**The opening, unattended (window 106, `--opening`).** DC drops the raid at (2717.0, 2570.7), on the P1
camp, and it stays there: the first wave (7.0-7.3 s) put 0 of 3 seeds within 24 yd of the north pocket
in all 15 pulls, 72-82 yd off it, on the camp. Flames on the raid: a median 85k (32-194k) in the first 40
s, 434k (276-555k) over P1, one P1 Flames death. The MK II woke at 13.0-13.4 s on a random roster member
(ranged 6, melee 5, tank 3, heal 1) and reached the tank spot at a median 38.8 s (21-69.5 s). The manual
pull, which stood in the pocket: 3 of 3 seeds in it, the bots left a median 3.0 s after the first seed,
8k in 40 s, 250k over P1, the MK II on the spot at 20.8 s.

**Fix (Firefighter, both sizes, one code path).**

- Before the pull: a bot in the room (75 yd of the centre, floor Z ±3) takes its `hmpocket` block slot
  on `ULDUAR_MIMIRON_POCKET_NORTH` (r39's layout) through a between-pulls node, `mimiron opening
  pocket`, and `follow` stands down while it has one. A master in the map outside the room keeps the
  bots following him, so a player walking the raid in or out still leads it.
- From the button: the tick sets step 4 (pocket forced north, no pick, no seed wait) while the MK II is
  fresh and unselectable and no `NPC_FLAMES_INITIAL` lives: the same block.
- At the first live seed: step 5 (`Opening`), each bot to its P1 spot: ranged and healers their `p1stack`
  camp slot, the main tank the tank spot (`p1tank`), other melee and tanks the tank spot too (`p1melee`).
  When the MK II turns selectable the P1 shape takes over (tank drag, reach); its first target stays
  random, and the DC tank still presses the button from where he stands.
- Release on a normal-mode pull: with `UlduarMimironHardMode` off none of this runs. With it on and the
  button unpressed (a declaration mismatch) no seed comes, so the raid holds the pocket until the MK II
  wakes at ~7.7 s and walks to P1 from there. Seeds despawn once the boss leaves `IN_PROGRESS`, so a live
  seed is always this pull's.
- Reader `--opening` and its test; findings doc § Phase 1, the handovers' pre-pull line, trace keys.

**Next window (25n and 10n):** before the pull 20 of 25 bots in the north pocket (8 of 10); steps pocket
+0 s, walk +~7.2 s; first wave mostly 3 of 3 seeds in the pocket (0 of 3 now); 10 s after the wake 20 of
25 within 40 yd of the tank spot (23-25 now, all 25 at the wake); Flames in the first 40 s 85k → under
20k, over P1 434k → under 300k. Costs: the MK II's pickup (median 38.8 s, must not get later), P1 length
(69-94 s), deaths on the walk or to a first MK II swing on a healer, P1 Flames deaths.

**Questions for the user.** None new; Q21 stays open.

**Points to navprobe.** None new: the north block (45 of 45 on the mesh, r39), the camp slots and the
tank spot are probed. The room test (75 yd, Z ±3) is a bound, not a point.

**Not picked.** P4 Hand Pulse (53 in window 106; stuck watch). Window 106's mines (20) and A's 0/5: after
window 107 reads r39.

**Shared code:** none (Mimiron's handover, spread, common, state, triggers, actions, definition, reader
and its test, findings doc, this log).

