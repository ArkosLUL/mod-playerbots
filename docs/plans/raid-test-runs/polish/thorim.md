# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--spree`, `--stalled`,
`--drift`, `--swings`, `--gauntlet`; the banner flags a starved server; `raidtest.py report` runs `--summary` on
every counted pull). Rounds 1-35: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w56) lever to Colossus 63-69 s,
Colossus 20-26, to the Giant 21-23, Giant 25-31, Giant dead to phase 2 21-22; normal-mode pulls lose the time in
the Giant fight (w56 34.5-37.5 s) or before the Colossus (w57 up to 82 s). Phase 2: tanks hold him on the tank spot
(2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every Unbalancing Strike; he
stands 4.5-4.8 yd off the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor +90/+180/+270°, his melee range
9.08), the two side slots on his front/back boundary; ranged on 6 camp spots with shelter rows from the Lightning
Charge cone (lit orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (38% of sheltering camp
bots called their shelter over 0.8 s late, w56-58). Chain Lightning every 15 s, p50 0.1 s past a whole cycle after
the one before, a third of the events casting nothing; 8 targets at ×1.5 a hop, hop 8 yd (8.9 under Heroism),
**players only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone; its bunny
walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s, its west and north legs ~8.4-8.8 yd from him, so a
covered slot's step lands out of his reach) and Frost Nova: she teleports every ~26 s, starts a 2.5 s cast 2.5 s
later, and roots everyone within 15 yd for 6 s (all four Magic; ~89% of roots end early, mostly by dispels). Sif is
unselectable. **His swing is 1.5 s and parry-hastened** (no `NO_PARRY_HASTEN`): 40-43% of the gaps between his
landed swings on one tank run under 1.2 s; with 3+ melee within 9.6 yd in his front half they average 1.80 s, with
none 2.0-2.1 s (`--swings`); the waiting tank stands in his front half and attacks for nearly every gap. Killing
Spree puts a rogue 3.3 yd behind him for 2.5 s.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Pools B and C send a bear as corridor tank, A a DK. Four healers at 25 (user).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms. w56 14-49% per pull, w57
up to 42%, w58 none (≤1%); Thorim's health curve was the same in w56 and w58 (same code), so starved windows
still compare on the race.

**What kills raids.** Hard mode at ilvl 226 is a race: the raid takes him ~0.50 %/s to the first tank death (health
p50 72/41/25/12-13% at +60/120/150/180 s, w56 and w58 alike), so a kill needs ~+190-230 s, and the tanks fall
first: first tank death p50 w58 +151 s (A 154, B 117, C 169; w57 134, w56 155) in 26 of 27 hard pulls, by
Thorim's melee 14, Unbalancing Strike 7. Up to +100 s the tanks take p50 6.8k/s (w57 6.9, w56 6.4; w57 split:
Thorim melee 3.3, Blizzard 1.6, Unbalancing 0.8, Volley 0.6); healer mana at +120 s p50 A 48%, B 34%, C 47% (w57).
After the first tank death Thorim's melee kills the raid; 8 of w58's 22 hard wipes ended under 6% of his health.
Deaths before the first tank death, w58 hard pulls: Lightning Charge 26 (camp 24), Chain Lightning 18, Volley 11,
Blizzard 3, Frost Nova 2, Frostbolt 2, Unbalancing 1 (63 in 27 pulls; w57 56 in 24, w56 50 in 25). Normal mode:
kills with 0-1 deaths.

**Compositions** (w58, build 20de5e95b, R33's Thorim code; one pull per pool; unstarved). Hard mode in 27, normal
in 3 (A uld13; C uld21, uld27). Hard-mode clean kills: A 3 (uld7 5, uld16 1, uld22 1), B 0, C 0: 3 of 27 (w57 4 of
24, w56 10 of 25 on the same code). Other hard kills A uld1 9, C uld9 6; 22 wipes at 0.6-49.4%, all 10 of B's.

**Open failures, ranked** (w58, before the first tank death unless noted):
1. The race: tank attrition (Thorim melee, parry-hastened: 57% of the gaps on a tank have 3+ front-half melee, w56
   48%; Q1) and healer mana; B's tanks fall first (+117 s). Four healers stay (user).
2. Lightning Charge 26, camp 24. w56-58's 60 camp deaths: rooted by Frost Nova 22 (Q2), chain waiters 19
   (mostly slowed on the walk after), re-targets refused by the bot's own walk 11 (R36), late casters (R36).
3. Chain Lightning 18 (w57 21, w56 23): slot to slot, camp to slot, tank to slot.
4. Volley 11, Frostbolt 2, Blizzard 3, Frost Nova 2.
5. Late gauntlet: 3 of 30 normal mode (w57 6).
6. Phase 1: Runic Smash 3, Iron Honor Guard, Cleave, Rune Giant melee, Stomp (one each).
7. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
   res code); a healthstone use stops a walking bot (`UseItemAction` StopMoving, shared; 1 death in w58).

**Fixes in place** (round: fix — verdict):
- R1: the DPS picker opens nothing before Thorim is in combat — held.
- R2: arena anchors only once Thorim is in combat (user) — held.
- R3: lever used from touching distance; bot leader walks to the Rune Giant — held (gated in R5).
- R4: a corridor bot past `BALCONY_5` may hit Thorim (`ThorimBalconyHitAllowed`) — held.
- R5: Giant walk only once the first Colossus doors open — held.
- R6: `RingBodyBridgesChain` breaks the deadband for a chain bridge — held.
- R7: gauntlet non-healers don't trail the leader while fighting — held.
- R8: off-tank spot (2107.25, −252.65) (user); only the tank he hits takes the tank spot — held.
- R9: corridor packs one at a time — held.
- R10: lever wait (user), Colossus pulled from the stop (user), Colossus cache scanned near his spawn — held.
- R11: Rune Giant hold (user), balcony walk from the ramp box, holder arrival 1 yd exact — held.
- R12: hold walk lowers the Giant-walk booking; Colossus stop at 29 yd — held.
- R13: ring anchor at the tank spots' midpoint plus `RelatchRingAnchor`; lane followers take the leader's waypoint —
  held.
- R14: lane waypoints near y −360 (user), squad gathered within 20 yd before the Colossus pull — held.
- R15: cannot-reach step for a floor bot Thorim can't reach — held.
- R16: corridor flee hold, Revive Pet hold on Sif's clock — held.
- R17: covered ring melee step out of Blizzard, `avoid aoe` held off ring melee (user) — held.
- R18: the swap fires only within 8 yd of the tank spot — held.
- R19: class taunts from past 8 yd held while he's on a non-tank or nobody, anchor exempt — held.
- R20: the anchor with its taunt cooling gets no spot while he's loose — held.
- R21: the Blizzard step's lead passes stay out of the jump of the camp and the other slots — held.
- R22: the step's first round stays 11 yd off the bunny's remaining walk — held.
- R23: a camp bot short of time for its row takes a cone step 45° off the cone; channels break in the lit cone —
  held.
- R24: a ring walk that would cross the lit cone holds; a stepped ring bot in the lit cone with no zone-clear point
  steps past 45° anyway — held.
- R25: gauntlet healers trail to 15 yd short of the leader (`ThorimGauntletTrailSpot`) — held.
- R26: a camp walk for orb 1 or 2 past another slot's body waits for Chain Lightning (user) — held; its cap R33.
- R27: the bunny's next 8 yd of path counts as Blizzard for the ring — held.
- R28: a stepped ring bot clear of the hazards re-steps while another slot is in its jump — held.
- R29: a ring walk or step under the lit orb ending in another group's jump waits for the chain (user) — held; its
  cap R33.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held; a shelter row inside the
  live cone takes the cone step — held (R32).
- R31: phase 2 walks re-issue once stalled 500 ms; a tank bound for the off-tank spot holds its charges — held.
- R32: a ring Blizzard step never walks across the lit cone; a failed camp cone step is searched again each scan —
  held.
- R33: the chain wait (R26 camp, R29 ring) with no cast bar ends at the predicted cast + 0.5 s — partly held.
- R34: `reach melee` held for ring melee — no effect on its target; backed out in R35 — confirmed (w58: reach
  walks and drift back, front-half swing share stayed 57%, so R34 did not raise it).
- R35: reader `--swings` — held.
- R36: a lit orb breaks a camp bot's cast in the cone past its set-off (`thorim.castbreak`); a camp re-target clears
  the bot's own combat booking while an orb is lit — pending.

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: built and deleted (two whole-ring turns per orb cycle; boss doc).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points (boss doc).
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: saved 4 of 16 dying walkers against 6 (R23).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26 replay).
- The ring step kept on its own side of the bunny's path; a 10 yd ring lookahead (R27 replays).
- Backing R27 out after w46's 0/6 (R28): its target held.
- The ring chain wait also from a spot already in another group's jump (R29 replay).
- Kicking Sif's Frostbolt: she is `UNIT_FLAG_NOT_SELECTABLE` (R34).
- A Blizzard step inside his melee reach: no such point clears the zones and the other slots (R34 geometry).
- Holding `reach melee` for the ring (R34): drift past 20° 12.2% → 13.2%, slot-to-slot chain deaths 11 → 11, swing
  gaps with 3+ front-half melee 48% → 57% (R35).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, make the gauntlet clear faster; the gauntlet tank waits at the lever and pulls the
  Colossus from his 30 yd stop; the Giant is walked down to ~15 yd of the add fight; one more lane waypoint near
  y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- 2026-11-24: keep polishing Thorim on the 226 rosters with no end condition; the stop rules stay waived for him, as
  for Algalon, and he is not closed on mechanics.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): no fifth healer; keep 4 healers and keep polishing. Don't ask about a fifth healer
  again unless something new changes the picture.

**Open questions:** Q1 (R35) side slots behind his front half; Q2 (R35) Frost Nova step-out. Both unanswered,
restated in round 36.

## Round 36 (window 58: build 20de5e95b, R33 code after R35's backout; window 56: build 6d49b57ea with R33)

**Data:** `window58-thorim.md`, `window56-thorim.md` (session scratchpad `window58/window58/`, `window56/window56/`);
w58's 30 traces (epochs 1795725361-1795725405), w57's and w56's 30; the reader's sections and the new `--reaction`
on all 90; scratch scripts in the session scratchpad `thorim_r36/`.

**Pace:** w58 unstarved (snapshot gap mean 250 ms in every pull, no 10 s stretch past 301 ms); w56 14-49% of each
pull in gaps past 350 ms, w57 up to 42%. Health p50 at +60/120/150/180 s w58 71.6/41.2/25.4/12.9%, w56
72.0/40.8/24.8/11.5%: the same race.

**Per pull** (hard unless noted; deaths before the first tank death, then the first tank death):
A: uld1 kill 9 (LC 5, Volley; +198), uld4 wipe 0.6% (Frostbolt, CL, LC; +180), uld7 **kill 5** (CL 2, LC; +157),
uld10 wipe 5.1% (LC, Volley; +151), uld13 normal kill 0, uld16 **kill 1** (none; +168), uld19 wipe 3.3% (none;
+120), uld22 **kill 1** (Volley; none), uld25 wipe 1.4% (none; +151), uld28 wipe 10.8% (LC 2; +137).
B: uld2 wipe 18.2% (Frost Nova, LC; +124), uld5 wipe 15.5% (none; +108), uld8 wipe 18.1% (none; +108), uld11 wipe
16.8% (none; +156), uld14 wipe 35.1% (CL; +107), uld17 wipe 5.8% (Blizzard 2, Volley; +173), uld20 wipe 12.9%
(Unbalancing; +116), uld23 wipe 16.4% (LC 4; +147), uld26 wipe 49.4% (LC 5, CL 3, Volley; +107), uld29 wipe 17.3%
(LC; +119).
C: uld3 wipe 1.2% (Volley, Frost Nova, CL; +171), uld6 wipe 15.4% (Volley 2, LC; +167), uld9 kill 6 (CL 2, Volley;
+152), uld12 wipe 19.1% (CL 6, Volley, Frostbolt, LC; +183), uld15 wipe 9.9% (LC; +153), uld18 wipe 3.7% (LC 2, CL,
Blizzard; +190), uld21 normal kill 0, uld24 wipe 17.6% (CL; +150), uld27 normal kill 1, uld30 wipe 3.2% (Volley;
+172).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 3, B 0, C 0 (traces' hard-mode latch;
the report's raw 4/0/2 counts three normal kills). Not polished.

**R35 verdict (R34 backed out): reach and drift back, the race did not recover.** Hard pulls, w58 (w57, w56):
`reach melee` walks to the first tank death 846 (0, 759); drift past 20° 11.6% (13.2, 12.2); swing gaps with 3+
front-half melee 57% (57, 48); landed swings on the tanks 0.46/s (0.47, 0.44); first tank death p50 +151 s (134,
155); Chain Lightning before it 18 (21, 23); hard clean 3 of 27 (4 of 24, 10 of 25). The front-half share stayed
57% without R34, so R34 did not cause it; w56's 10 clean on this code was the high end of the spread. Per
composition w58 / w56: A clean 3 of 9 / 6 of 10, first tank death +154 / +175; B 0 of 10 / 1 of 8, +117 / +135;
C 0 of 8 / 3 of 7, +169 / +168.

**Failure picked: Lightning Charge on the camp walkers** (26 before the first tank death, the worst after the race,
whose fix waits on Q1). w56-58 camp deaths to it before the first tank death: 60 (rooted 22, chain waiters 19,
refused re-targets 11; overlapping). Two root causes are bugs (the strategy means the bot to walk at the lit):
- **A cast in progress blocks the walk.** `PlayerbotAI::UpdateAI` (`PlayerbotAI.cpp:340-418`) waits out a
  preparing spell, running no strategy or tick for that bot; R23 broke channels only. `--reaction`, w56-58 before
  the first tank death: 276 of 720 sheltering camp bots called their shelter over 0.8 s after the lit (w58 98 of
  277), mostly after a Chain Heal, Shadow Bolt, Incinerate, Lightning Bolt or Fireball begun just before; the cone
  hit 27% (75) of them against 12% (53) of the rest, 25 dead against 32.
- **The bot's own walk refuses its re-target.** `IsWaitingForLastMove` (`MovementActions.cpp:1059-1071`) turns away a
  combat move while the previous combat walk's time runs: row to cone step, home to row, walk to chain wait. w58
  uld26 +101 s: Ulebau's step `wait ... held by combat 3.6s`, it and Ulebad dead 21 yd short. 63 bot-windows, 28
  hit, 7 dead.

**Fix** (Thorim files only):
- `ThorimTickCampCastBreaks` (`ThorimCamp.cpp`, from `TickThorim`): during the 4.8 s warning any bot's tick sends
  `RequestSpellInterrupt`, once per lit stamp, to a bot-run Ranged-role member on the floor, unrooted, in the lit
  cone, whose movement-pinning cast has over 0.5 s left and ends past its set-off (the chain wait's end when it
  holds a row walk still beating the cone, else now; review: the first cut took any bridging orb 1/2 walk as held,
  so a bot whose row walk was too late after the wait kept its cast); note `thorim.castbreak`. Players' casts
  untouched.
- `ThorimReleaseRetargetedCampWalk` (`ThorimStands.cpp`, positioning action, Ranged): while an orb is lit, clears a
  combat-or-lower booking for a point over 1 yd from the new one; forced Blizzard steps keep theirs.
- Reader `--reaction` and the banner's starved flag (tested); boss doc § Shelters and Chain Lightning, reader entries.

**Next window should show** (hard pulls; `--reaction`, `--shelters`): `thorim.castbreak` notes on the order of w58's
98 late calls; calls past 0.8 s well under w58's 35%; refused re-targets near 0; camp Lightning Charge deaths before
the first tank death down from 24 toward ~15 (rooted ones stay, Q2); healer mana and the race not worse.

**Seen, not picked:** a healthstone use stops a walking bot (`UseItemAction.cpp:337-341`, shared; w58 uld6 Uldwaq
stood 2.5 s, 20 yd short, dead; ~7 unrooted stand-stills a window). Chain waiters slowed by a Volley on the walk
after (19 deaths in three windows); the wait is the user's call (R26/R33).

**Questions** (from round 35, unanswered, not built):
- **Q1. Pull the ring's side slots behind his front half?** His swing is parry-hastened; with 3+ melee in his front
  half his swings come every 1.80 s against 2.0-2.1 s with none, about 15% more of his melee, which is half the
  tanks' intake and the race every wipe loses. The side slots sit at anchor ±90°, exactly on the boundary; w58
  without R34 still had 57% of the gaps with 3+ front-half melee. Moving them to ±105° keeps them behind with the
  facing jitter seen, at the cost of the side-to-back gap: 10.7 yd instead of 12.4 against Chain Lightning's 8.5 yd
  reach. A second lever: the waiting tank stops meleeing from the off-tank spot. Recommended: ±105° now, the waiting
  tank later if `--swings` still shows the 0-front gaps under 1.2 s near 40%.
- **Q2. Step ranged out of Sif's Frost Nova?** She teleports, then roots everyone within 15 yd 5.1 s later for 6 s;
  a rooted camp bot cannot leave a lit cone: 22 of w56-58's 60 camp Lightning Charge deaths before the first tank
  death were rooted. Recommended: yes, camp and healers within 16 yd of her landing spot walk to 16+ yd during those
  5 s (ring melee and tanks stay).

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc).
