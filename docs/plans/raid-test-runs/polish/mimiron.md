# Mimiron polish log (hard mode, Firefighter, 25 and 10)

Rounds 1-36: [history/mimiron.md](history/mimiron.md).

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

**10n model** (window 69). P3 is where the raid dies: nobody holds Junk Bots (90.6k hp, 8-9.5k a swing),
which go to the holy paladin unless the warlock's DoTs hold them; one body lost before or early in P3
(P2 storm, a spray, the warlock) and P3 runs 200-220 s on 2 cores while the pile reaches 5-10 and the
disc priest sits at 0-6% mana holding Hymn (Q15). Water Spray hits 15-21k on 22-28k pools: 17 of 39 hits
killed. P4 is the DPS check: the MK II reaches Self Repair first in every kill with the ACU 1.3-7.5
points behind, so a P4 with two ranged desyncs (uld30, 15.7 s).

**Compositions.**

- 25n window 68 (r36, `1c6935688`): hard-mode kills A 8, B 10, C 10, real in all 30: met the done rule.
  Before: 67 (r35) 9/6/10, 66 (r34) 9/7/8, 65 (r33) 8/7/8.
- 10n window 69 (r36's code, `e682fdec3`): kills A 3, B 9, C 6, real in all 30; every miss a full wipe
  (10-12 dead). 8 of 12 wipes end in P3 (A 6, B 1, C 1), 4 at Berserk in P4 (C 3, A 1).

**Open failures, ranked** (10n window 69, 30 pulls):

1. 10n P3 75 (A 51, B 9, C 15): Junk Bot 34, Assault Bot 15, Water Spray 11, ACU 8, Bomb Bot 7; the
   pile is downstream of a first loss (Q19 for the pile itself).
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

- Q19 (b) (2026-11-29): at 10-man the main tank taunts each P3 Junk Bot not on him and holds the pile at the
  room centre, where melee cleave it and the ranged keep the Assault Bots.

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
a 10n P3, 24 at 25n. Shared, not raised: Reincarnation into the killing lane, Ice Block ending inside a
fuse. DC side: auras carried over a logout, Boomer XP-500 trash west of the room.

## Round 37 (10n, build after e682fdec3, r36's code)

**Data:** window 69 (`window69-mimiron.md`, 30 valid 10n pulls, 64563 and 64582 in all 30) and window 68
(`window68-mimiron.md`, 30 valid 25n pulls on r36's `1c6935688`); traces from their pulls tables, the 12
10n pulls of 11-25 for the trend. Scratch `mim37/`: deaths by phase and composition, P3 timelines (adds,
targets, healer mana), every Water Spray hit's warning, cast and lock, Self Repair order. Reader `--p3`,
`--bomb`, `--mana`, `--firebots`, `--p4pace`, `--bombbots`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld7, uld10, uld13 A | wipe 5:28-6:37 | P2 storm 3-4 (Heat Wave, Flames, a healer twice), P3 6-8 (adds, 2 sprays) |
| uld22 A | wipe 7:48 | P2 2 melee (Flames); P3 219 s on 2 cores, Junk Bots 6 |
| uld1 A | wipe 7:26 | P3 199 s: warlock 4:48 (Junk Bots, ACU), disc dry from 5:27, Bomb Bot and Junk Bots from 6:42 |
| uld28 A | wipe 7:43 | P1 warlock (Flames); P3 204 s: disc to Water Spray 4:50, Junk Bots 6 |
| uld16 A | Berserk | P2 1; P3 mage to spray 5:36; H3 2 melee to spray; P4 179 s on 1 ranged |
| uld11 B | wipe 7:43 | P2 2 melee (Rapid Burst); P3 221 s: holy paladin to spray 4:55, Junk Bots 5 |
| uld27 C | wipe 6:06 | P2 3; P3 8 (Assault Bots 5) |
| uld6 C | Berserk | P1 mine; P3 shaman to spray twice 5:45-5:51, mage 6:09; P4 148 s on 1 ranged |
| uld30 C | Berserk | H3 mage to spray 5:45; P4 on 2 ranged: MK II repaired 8:48 with ACU at 7.0%, ACU 15.7 s later |
| uld3 C | Berserk | P3 melee to spray 4:31, 200 s; P4 167 s on 2 ranged |

The 18 kills had 0-3 deaths. Before Berserk: A P2 14, P3 51, H3 2; B P2 3, P3 9; C P2 6, P3 15, P4 12.
11-25's 12 10n pulls (uld1-6) had P2 3 and P3 4: one build here, so no regression called.

**Stop rules:** 25n met the done rule on window 68 (8/10/10); 10n not (3/9/6). P2 stuck, not picked.

**Verdict on r36 (25n, window 68): held on reach.** Second bomb (26 sampled): melee and tanks out of every
healer's reach at the blast 71 (A 19, B 28, C 24) against 102; seats spread (-60..+60) but 18-46 yd off
VX-001, the bomb flee moving them. P2 deaths A 10 → 36, B 21 → 13, C 20 → 8 (A's are uld13 and uld1,
each losing a healer to Rapid Burst at 3:19-3:24 and then phase 2); P2 healer deaths 12 → 11; melee and
tanks dead in the 22 s from the second cast 20 → 16 (A 11, B 3, C 2). Kept.

**Failure picked: the spray escape runs late (bug).** 39 Water Spray hits in P3 and H3 at 10n, 17 dead;
37 victims stood in a predicted lane of the spraying bot first, a median 0.41 s before the hit.

- Casters: 10 of 37 were casting while warned (4 dead), 9 of them 0.8-2.5 s ahead, and wrote their first
  spray note 0.75-1.97 s later or none (uld10 disc, uld6 mage dead; uld30's mage hit and killed 0.7 s
  later). `PlayerbotAI` yields while a cast prepares (`PlayerbotAI.cpp:337-410`), so the fire bot action's `interrupt` never
  runs, and `CutMimironCastsInFire` (`MimironDefinition.cpp:175`) asked only the flames trigger, which
  stands down in a lane. 25n: 12 of 72.
- Locks: 26 of 39 hits followed a rung 0 `spray locked` in the 2 s before. 18 were behind the bot's own
  step, aimed outside the real line every time, the bot still walking 3.4-7.9 yd short 0.05-1.06 s in;
  7 behind a flames leg under 2 s old (uld28's disc, uld18's mage dead), which `FleeFan`'s gate
  (`MimironActions.cpp:114`) refuses at equal `FORCED`.

**Fix.** `CutMimironCastsInFire` also cuts a bot standing in a spray lane with more than
`ULDUAR_MIMIRON_FIREBOT_SPRAY_CAST_FINISH_MS` (250 ms) left, noting `castcut` `<id> spray`. The flames
dodge stamps its booking's `msTime` (`MimironMine::flamesBookingMs`); the spray escape, with the bot in a
lane, lowers that booking to `COMBAT` while it is still the bot's last. 10 and 25, both modes; real players
are never cut, so the code runs the same with one.

**Reader:** `--firebots` prints per phase the spray cuts, the hits mid-cast (a cast in the snapshot 500
ms before) and the escapes locked behind a flames leg with the hits after one; `--fire` counts only
the flames cuts. A test. Window baseline: 10n mid-cast hits 7 (2 dead), flames locks 165, hits after
one 7 (2 dead); 25n 15 (3 dead), 303, 15 (1 dead). Findings doc: § "A dodge cannot cut a cast", § "A
flames leg must not hold the spray escape", the 10-man spray figures, `castcut`.

**Next window (10n):** spray cuts above 0; hits mid-cast 7 → 0-2; flames-locked escapes 165 → near 0,
hits after one 7 → 0; Water Spray deaths 15 → under 10, fewer P3 openers lost to it (7 of 12 wipes).
Costs to watch: cuts per pull (~11 casting-in-lane episodes a 10n P3), P3 healer output, fire dodges.

**Questions for the user.**

- **Q19: who holds the 10-man P3 Junk Bots.** At 10-man nobody tanks them: the main tank stands at the
  room centre under the airborne ACU and the off-tank on the Bomb Bot spot (Q10). A Junk Bot (90.6k hp)
  swings 8-9.5k at whoever has threat, so they gather on the holy paladin unless the warlock's DoTs hold
  them, and melee switch to them only at 4 alive. In kills 1-2 live at a time; once one body is lost the
  pile reaches 5-10, healers take 160-300k from it and the raid dies in P3 (8 of 12 wipes, 34 Junk Bot
  deaths). (a) At 10-man, melee take Junk Bots from 2 alive instead of 4 (they still hit healers until
  dead); (b) at 10-man, the main tank taunts each Junk Bot not on him and holds the pile at the centre,
  where melee cleave it and the ranged keep the Assault Bots; (c) leave it. Recommendation: (b).

**Not picked.** The 10n P3 pile (Q19). The P2 storm (stuck; 6 of 12 wipes, A 14 of 23 P2 deaths). P4
Self Repair at 10n: the MK II repairs first in all 18 kills with the ACU 1.3-7.5 behind, and the 10%
floor lets the pair go once all three are under it (uld30). The disc priest dry through P3 under Q15
(uld1, uld11, uld22).

**Shared code:** none (Mimiron's definition tick, flames and fire bot actions, state, constants, reader
and its test, findings doc, this log).
