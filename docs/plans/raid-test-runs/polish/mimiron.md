# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-37: [history/mimiron.md](history/mimiron.md).

## State

**Reader and scenario.** `tools/botobs/bosses/mimiron.py <trace>` (`--help` lists the sections).
Scenario `uld-mimiron`: the tank presses the Big Red Button as the pull's start. Hard mode is real when
Summon Flames (Initial) 64563 casts at ~7.1 s, Flames 64566 ticks from the opening and VX-001 casts
Emergency Mode 64582 at phase 2; a kill counts only then. Berserk 64238 at 10:00 is the clock. 10n hard
mode runs from window 46.

**Spawn and code shape.** The stock spawn (window 46) changed nothing: the core summons VX-001 and the
ACU at fixed points. The folder follows `docs/raids/README.md` § "Boss folder shape"; only
`MimironTick` writes shared state, and state no tick refreshed for 1 s reads as missing.
From `e976e0bd8` (63) the gate opens at the button: the tick's notes start at 0:00, no phase changed.

**Rosters.** Every pool has all eleven professions at 450 with their perks and profession enchants. Tanks:
A blood DK off-tank, B and C a bear. Healers: A holy paladin, disc, resto shaman, resto druid; B holy
paladin, disc, resto shaman, holy priest; C disc, resto shaman, holy priest, resto druid. 10-man: main
and off-tank, the first two healers (A and B holy paladin and disc, C disc and resto shaman), melee ret,
DK, rogue, ranged mage, hunter and an affliction warlock (Q12).

**Fight model.** Z1 13 s; P1 MK II 69-94 s; Z2+H1 48 s (Q1's hold band, walk-in 12.75 s before P2); P2
VX-001 68-103 s; H2 24 s; P3 ACU 98-210 s at 25, set by Magnetic Core landings ~54 s apart (9-54 points
each); H3 32 s (fire bots culled); P4 the three parts at 50%, 100-180 s at 25. A clean 25n pull reaches
P4 by 6:20-7:15; every body lost before P4 costs the clock (67: uld23's P3 ran 353 s after 9 P2 deaths).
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

**10n model** (window 69). P3 is where the raid dies: until r38 nobody held Junk Bots (90.6k hp, 8-9.5k a
swing), which went to a healer unless the warlock's DoTs held them; one body lost before or early in P3
(P2 storm, a spray, the warlock) and P3 runs 200-220 s on 2 cores while the pile reaches 5-10 and the
disc priest sits at 0-6% mana holding Hymn (Q15). The main tank cannot melee the airborne ACU: he holds
it by taunts, 5-7 a P3, most in its first 40 s, a paladin also by up to 20 judgements, and melees it
grounded (42-185 casts a P3). Water Spray hits 15-21k on 22-28k pools: 17 of 39
hits killed. P4 is the DPS check: the MK II reaches Self Repair first in every kill with the ACU 1.3-7.5
points behind, so a P4 with two ranged desyncs (uld30, 15.7 s).

**Compositions.**

- 25n window 68 (r36, `1c6935688`): hard-mode kills A 8, B 10, C 10, real in all 30: met the done rule.
  Before: 67 (r35) 9/6/10, 66 (r34) 9/7/8, 65 (r33) 8/7/8.
- 10n window 69 (r36's code, `e682fdec3`): kills A 3, B 9, C 6, real in all 30; every miss a full wipe
  (10-12 dead). 8 of 12 wipes end in P3 (A 6, B 1, C 1), 4 at Berserk in P4 (C 3, A 1).

**Open failures, ranked** (10n window 69, 30 pulls):

1. 10n P3 75 (A 51, B 9, C 15): Junk Bot 34, Assault Bot 15, Water Spray 11, ACU 8, Bomb Bot 7; the
   pile follows a first loss. r38 builds Q19 (b) on it.
2. 10n Water Spray 15 in 9 pulls, a key P3 loss in 7 of 12 wipes: r37's pick (casts and flames locks).
3. 10n P2 23 (A 14, B 3, C 6): 6 of 12 wipes began in the second bomb's storm (3:05-3:29). Stuck.
4. P4 Self Repair desync: 10n uld30; 25n uld2, uld22 (67). `GetMimironPhase4Focus`'s floor stops at 10%
   (`ULDUAR_MIMIRON_PHASE4_HOLD_PCT`), so below it nothing waits for the ACU.
5. 25n P4 Hand Pulse and mines; uld1's stranded healer (55d) needs navprobe of the east edge (x 2785-2800,
   y 2535-2560) before a detour bound.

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
- r28: P2 flames dodges take the bomb flee's sector screen; held. Q15: held at 25n.
- r29: Rocket Strike dodge on the marker, Shock Blast hold yields to it, fire-allowed second sweep, rocket
  leg screens; held (Rocket Strike deaths 8 → 0).
- r30: bomb flee resweeps allowing fire short of a burn and an outlasted cone; sorting held, deaths not.
- r32: each clump's P2 bomb escape in its band 30-90° off VX-001's back, else farthest from the other
  clump (`frostbomb far`, Q16); sorting held in B, partly A; deaths did not fall. Kept; stuck.
- r33: P4 bomb escapes but the MK II target's own lean toward him (`frostbomb lean`); held.
- r34: a P4 bomb escape from 18 yd or more off the MK II refuses a leg within it (`shock`); held.
- r35: P2 melee band sweeps start toward the healers' centre (Q17); ran, no effect; kept under Q18.
- r36: P2 healers across the 18 yd front row (Q18, `MimironHardModeWedgeIndex`); held on reach (second
  bomb's melee out of reach 102 → 71), P2 deaths B 21 → 13, C 20 → 8, A 10 → 36 (uld13, uld1).
- r37: a cast cut for a spray lane, and the spray escape lowers a flames leg's booking; pending.
- r38: 10n P3 main tank on Junk Bots on him, else the ACU; taunts a Junk Bot on a healer, the ACU off
  him, then any Junk Bot; melee take his Junk Bots first (Q19 b, `--junk`); pending.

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

**Open questions.** None.

**Stuck watch.** The P2 storm is stuck at both sizes (r26-r36): no P2 code without a user waiver. P4
Hand Pulse: one more pick with it still first calls stuck. Water Spray was picked r5, r10, r25 and r37,
each a different cause; if r37 holds and spray stays a top 10n killer, the next answer is the 5 yd step
itself, a question.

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
Junk Bot; ranged alone on Assault Bots delay cores. Shared, not raised: Reincarnation into the killing
lane, Ice Block ending inside a fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of
the room.

## Round 38 (10n, Q19 (b) on r37's code)

**Data:** window 69 (`window69-mimiron.md`, 30 valid 10n pulls on `e682fdec3`, hard mode real in all 30);
no newer Mimiron report, r37 merged but not pulled. Traces from its pulls table. Scratch `mim38/`: Junk
Bot victims, damage and kills by role, the main tank's aim and taunts, ACU victims and Plasma Ball, and
whether a taunt held. Reader `--p3`, `--junk` (new).

Deaths are r37's table (history): Junk Bot 34 in 10 pulls, Assault Bot 15, Water Spray 15, Plasma Ball
P4 15, Hand Pulse 10; 8 of 12 wipes end in P3.

**Stop rules:** 25n met the done rule on r36 (window 68) and is rechecked next window; 10n not (A 3, B
9, C 6). The pile is a first pick, so no stuck call.

**Verdict on r37:** pending (not pulled).

**Failure picked: nobody holds the 10n P3 Junk Bots (plan change, Q19 (b) answered).**

- Junk Bot time by victim: in the 18 kills the main tank 0-30% (median 3%), the ranged (the warlock's
  DoTs) 44-81%; healers 32-51% in four of A's seven wipes (uld1 51, uld16 45, uld22 37, uld28 32).
  Healers took 0-49k from Junk Bots in the kills, 149-297k in uld1, uld22, uld28, uld16 and uld3.
- The main tank aimed at the ACU 93-100% of P3 in 28 of 30 pulls: no Mimiron rule picks his P3 target
  (only P4's guards, `MimironDefinition.cpp`), and the generic tank picker left him on it. He cannot
  melee the airborne ACU (reach melee zeroed, `MimironMultipliers.cpp`), so it is held by taunts: 2-11
  a P3 (HoR, Taunt, Righteous Defense's 31790), Junk Bot taunts in 7 of 30 pulls only. The ACU was on
  him 47-98% of P3, on another player 1-28% (median 9%).
- Melee take a Junk Bot only at 4 alive (`ULDUAR_MIMIRON_JUNK_BOT_PILE`): 14-43% of their P3 (median
  22%) where melee lived into it.
- A taunt sticks: 7 of 9 Junk Bot taunts still had the add on him 4 s later. Junk Bot 33855 has no
  script, `flags_extra` 0; one spawns every 10 s (`boss_mimiron.cpp:1745`). Plasma Ball P3 (63689) hits
  9.5k median, 12.9k at most.

**Fix (10-man only, both modes; 25-man unchanged).** `IsMimironJunkBotHolder`: the main tank in P3.
`mimiron junk bot hold` (`ACTION_RAID`) aims him at the Junk Bot on him he is on, else the nearest on
him, else the ACU, under `mimiron junk bot holder target guard` (`DpsAssist`, `TankAssist`); he stays on
`p3tank`. `mimiron junk bot taunt` (`ACTION_RAID` + 5, taunt ready) taunts within 30 yd a Junk Bot on a
healer, else the ACU off him and not grounded, else any Junk Bot off him, nearest its victim first,
skipping a mob under a taunt aura. In P3 melee take Junk Bots on the main tank, a real one included,
ahead of the Assault Bot (review: P4's leftovers keep the old order); ranged keep the Assault Bots. A real main tank does the holding himself; the melee rule
reads the victim, so it runs the same. `ULDUAR_MIMIRON_BOMB_TANK_TAUNT_RANGE` became `_TAUNT_RANGE`.

**Reader:** `--junk` prints per P3 the Junk Bots seen and alive, their time by victim (main tank,
off-tank, role), damage and kills by victim, the main tank's aim by target, his taunts by target and
whom it was on, and the melee share on a Junk Bot; a test. Not in `SUMMARY`. Findings doc: § "Phase 3
is the DPS check", the 10-man paragraph; `--junk`.

**Next window (10n):** Junk Bot time on the main tank from a median 3% to over 60%; healers' Junk Bot
damage under 50k a pull; Junk Bot deaths 34 → under 10; his Junk Bot taunts 6-12 a P3; melee on a Junk
Bot over half their P3 (median 22%); A kills above 3. Costs: the ACU on another player above its median
9% of P3, mostly after a landing (a holder with a Junk Bot on him no longer melees the grounded ACU), or
more ranged Plasma Ball deaths; Assault Bots living longer and later cores (P3 109-170 s in
kills); Bomb Bot blasts on the centre pile; the main tank's deaths.

**Questions for the user.** None.

**Not picked.** The P2 storm (stuck). Water Spray (r37 pending). P4 Self Repair at 10n. The disc
priest dry through P3 under Q15. Righteous Defense as a second paladin taunt for the pile: only if
taunts run short.

**Shared code:** none (Mimiron's tank, target and definition files, constants, reader and its test,
findings doc, this log).
