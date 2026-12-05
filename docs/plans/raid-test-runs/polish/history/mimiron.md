# Mimiron polish history

Rounds 1-37 of the Mimiron polish loop, oldest first; [the log](../mimiron.md) holds State and the newest round.

## Round 1 (build 02925e260, DC 5443dbc)

**Data:** window 8, one valid pull per pool (`raidtest.py report --boss mimiron --raid uld --head
02925e260 --pulls 10`), plus window 7's smoke wipe on uld2 (`--head 61011f323`). Traces
`env/dist/logs/botobs/603_<n>_mimiron_<epoch>.ndjson`. No DC veto inside any pull. Comparison:
three older human-led wipes on the same map (`603_26_mimiron_1795128319`, `_1795182524`,
`_1795186335`), which reached phase 4.

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-121130-29` | `603_29_…_1795349556` | wipe 10:41 in P3 at Berserk (10:13), ACU ~15% | 32: P1 Proximity Mine 2; handover fire 1; P2 Heat Wave/Rapid Burst 7; P3 Bomb Bot 10, Plasma Ball 7 (all after Berserk), Water Spray 3, Assault Bot 2 |
| uld2 | `tr-20261122-121150-30` | `603_30_…_1795349578` | wipe 9:24 in P3 | 35: P1 Plasma Blast tank 1 then ranged 4, Shock Blast 1, fire 1; handover fire 2; P2 Boomer XP-500 trash 2, Rapid Burst 1, fire 1, Frost Bomb 1; P3 Plasma Ball 7, Bomb Bot 5, Water Spray 4, Assault Bot 3, Junk Bot 2 |
| uld3 | `tr-20261122-121109-28` | `603_28_…_1795349533` | wipe 6:53 in P2 | 32: handover fire 7 (melee); P2 Heat Wave/Rapid Burst 18, fire 6, Laser Barrage 1 |
| uld2 (w7) | `tr-20261122-101642-31` | `603_31_…_1795342659` | wipe 7:10, raid dead in P2 | 31: P1 Plasma Blast tank 2 (soulstoned once); P2 Heat Wave/Rapid Burst 21, fire 2; P3 Junk Bot 4, Bomb Bot 1, Plasma Ball 1 |

All four, 130 deaths: P2 Heat Wave/Rapid Burst 47, fire 20 (10 in the 1→2 handover, 9 in P2, 1 in
P1), P3 Bomb Bot 16, ACU Plasma Ball 15, P3 adds 11, Water Spray 7, P1 Plasma Blast 7 (3 on the tank,
4 on ranged after it), mines 2, Boomer XP-500 2, Shock Blast, Laser Barrage and Frost Bomb 1 each.

**What wipes the raid.** Two pulls die in P2 (uld3, w7 uld2), two in P3 (uld1 at Berserk, uld2 by
attrition); none reached P4. P2 is a mana wall here: it ran 136-258 s against 80-89 s in the human-led
pulls (raid output on VX-001 roughly half), and in both P2 wipes three of four healers were under 10%
mana about 100 s into it, then the raid fell to Heat Wave within ~30 s (w7 uld2 4:35-4:58: 15 deaths).
Healers enter P2 low partly because of the handover: across it one human-led raid's healers went
46/55/67/59 → 66/66/63/65 (drinking), while in the bot-only pulls 10 of 16 healers lost 5-22 points
(uld3 56/57/64/52 → 69/37/54/32, uld2 58/60/45/64 → 42/55/35/66, w7 uld2 63/47/47/44 → 41/50/36/55,
uld1 48/68/75/59 → 59/55/60/66), entering P2 at 32-69%. The roster DKs' missing talents (~25 of 71) shave raid damage, which lengthens P2 and
let uld1 reach Berserk in P3; not worked around.

**Failure picked: bots stand in fire through the phase handovers.** With no player in the raid
nothing is followed (the handover's mover is `follow`), so the raid stands where P1 ended for ~48 s,
in the field P1 laid. Bots then sit in burning nodes: runs of 20-90 consecutive Flames ticks with 0-1
dodges (uld3 Uldzas 90, Uldzab 66, Uldzam 58; uld2 Uldyaq 44; uld1 Uldxag 31), against runs of a few
ticks in combat. Two causes:

1. **Nodes inside the west door's model are invisible to the hazard read.** `ReadMimironFirefighterHazards`,
   `ReadMimironMarkers` and `IsMimironSpotMineSafe` scanned `"nearest npcs"`, and
   `NearestUnitsValue::Calculate` keeps only units passing `IsWithinLOSInMap`. uld3: ten melee and the
   off-tank stacked on (2688.2, 2558.3) from 1:44; Uldzay was ticked by node 4294968963 at 2.3 yd for
   34 s and by 4294968977 at 2.2 yd from 2:14, fell to 26-35% health, and over the ~10 passes before
   its death at 2:17.25 wrote no `mimiron.flee` note (its last `flames` notes are from the 0:13 pull;
   the trigger's `cov` row for the non-combat engine: 157 checks, 2 fires). By the trigger code
   (`UldTriggers_Mimiron.cpp:271-328`) two nodes in 3.5 yd, or one at under 60%, must fire; the only
   per-unit filter left is sight. Meanwhile `mimiron drink guard` (same read, 15 yd) kept vetoing
   their `eat`, so farther nodes were visible, and Uldzax 0.7 yd off saw the same nodes and dodged at
   2:15.3. Standing bots under 55% health ticked by fire drew no flee note within 1.2 s in 102 of 109
   samples inside the alcove (x < 2695), against 10 of 20 out of combat and 9 of 20 in combat in the
   room. The closed west door, `GO_MIMIRON_DOOR_1` 194776 at
   (2677.9, 2569.83), `DOOR_TYPE_ROOM` so closed while the boss is in progress, has display 8684
   (`UL_GNOMEWING_DOOR_01.MDX`) with a GameObjectDisplayInfo box of x -6.1..14.5, y -17.9..18.1: world
   x 2671.8-2692.4, y 2552.0-2587.9, the whole alcove including the phase 1 tank spot (2691.6,
   2568.5). The uld2 pair that burned at (2677.9, 2559.7) stood on the door line. The door as the
   blocker is by elimination; not navprobed (no Docker in this lane).
2. **The parked 80% rule never trips in a handover.** Outside the door box the trigger did see the
   node, but with nothing to heal four idle healers top a parked bot within a second: uld2 Uldyaq sat
   44 ticks in node 4294969055 at 76-100%, Uldyav 22 ticks at 88-100%, and both dodged only once P2
   started (Uldyaq at 3:38, 1.3 s after its first target). The 80% line (`ULDUAR_MIMIRON_FLAMES_PARKED_DODGE_HEALTH_PCT`)
   exists to stop exactly this ("healers held parked bots above 60, so one node never ended"); the
   health gate's premise is uptime lost by leaving, and a handover has nothing to attack.

**Classification:** bug. The strategy means bots to leave fire, handovers included (the drink guard and
fire hold guard exist for the handover); they don't.

**Fix** (Mimiron files only, any size and difficulty):

- `FindMimironFloorUnits` (`UldEncounter_Mimiron.cpp`): a grid search by entry over `SightDistance`
  with no sight test, now used by the fire/bomb/fire-bot read, the mine and rocket marker read and
  `IsMimironSpotMineSafe`. Normal mode reads mines and rockets the same way.
- `MimironDodgeFlamesTrigger`: after the existing gates, a standing bot with no mech attackable
  (`GetMimironRingFocus` null) leaves any burning node, at any health. Walking bots keep the 60% gate
  (review), so a human-led raid's followers crossing the field aren't thrown off the walk and held
  from `follow` for 2.5 s per node.
- `MimironProximityMineAction` (review): `FindNearestCreature`, the trigger's own lookup, instead of
  `"nearest npcs"`. The trigger saw alcove mines the action couldn't, so melee there never dodged
  them in a handover.

Not changed: `GetMimironBombBotChasing` (Bomb Bots are selectable and live in P3, away from the door).

Seen in review, not picked: w7 uld2 Uldyaj stood in two nodes for 7 s casting Revive Pet (8.8 s),
which no trigger interrupts; the handover rule should move it before the cast starts.

**Not picked.**

- P2 Heat Wave/Rapid Burst attrition (47) is the mana wall above: the handover fix is the part a bug
  fix reaches; the rest is raid output (gear, DK talents) and the plan question Q1.
- P3 Bomb Bots (16, 10 in uld1): ranged a Bomb Bot chases stay and shoot by design and die when it
  lands; worth its own round once raids reach P3 reliably.
- P1 Plasma Blast on roster B's warrior main tank (uld2, both windows, 1:16): Last Stand took window 1,
  Shield Wall window 2, and window 3 went to a paladin's Hand of Sacrifice (30%), which the claim then
  held against Pain Suppression or Guardian Spirit; the tank died, and in window 8 the MK II then
  killed four ranged with Plasma Blast and one with Shock Blast before the off-tank had it. Candidate
  for round 2: the healer external order (Guardian Spirit or Pain Suppression ahead of Hand of
  Sacrifice) and the off-tank pickup after a main tank death.
- uld2 P2: a Frost Bomb flee ran two melee from the west stairs (x 2665) 25 yd further west into the
  corridor, where Boomer XP-500 trash (34192, 72 in the trace, roaming 100+ yd west of the room
  centre) blew them up. A DC `preDespawn` of them would remove it, if wanted.

**Next window should show** (`mimiron.py --fire`, `--phases`; trace scripts in the lane scratchpad):

- No fire deaths in the handovers (window 8: 10 in three of four pulls), handover Flames damage per
  pull far below window 8's (uld3 Z2+H1 1.75M, uld2 283k, uld1 206k), and no run of 10+ consecutive
  ticks on a standing bot with no `flames` flee note in Z or H spans.
- Inside the door box (x 2672-2692, y 2552-2588) standing bots ticked by fire under 55% health draw a
  `flames` flee note within ~1 s, as in the room.
- More `flames+N` flee notes in Z/H spans, and no new A-B-A between the flames dodge and anything else
  there (nothing else moves bots in a handover).
- No handover mine hits on melee in the door box without a `mine` flee note.
- Healer mana at P2 start no lower than window 8's; it may not rise, since the drink guard still vetoes
  drinks within 15 yd of a node (Q1).

**Questions for the user.**

- **Q1 (plan change): a bot-only handover position.** With no player in the raid, the 1→2 handover
  leaves the raid in the phase 1 field, melee in the west alcove, so healers can't drink (15 yd drink
  guard) and P2 opens from the west in a line. Should a bot-only raid walk itself to clean ground for
  the handover and walk in over the last ~10 s, as human leaders do (stand ~45 yd out, then the
  centre)? Recommendation: yes, for the 1→2 handover only, keyed on no real player in the raid like
  Yogg-Saron's phase 1 start; it targets the mana wall that ends two of four pulls.
- **Q2: the DK talent fix** (open on the plan's roster row) matters here: P2 length is the mana wall
  and uld1 lost to Berserk with the ACU at ~15%. Recommendation: fix provisioning before judging P2
  and P3 output on these rosters.

**User answer (2026-11-22):** yes. A bot-only raid gets its own phase 1 to 2 handover position:
out to clean ground about 45 yd from the centre, back in over the last ~10 s, triggered by no real
player in the raid (like Yogg-Saron's walk-in). Round 3 drops that trigger under the user's one code
path decision: every Firefighter raid holds the band.

## Round 2 (Custom eda15422d, round 1 merged as e939553d1)

**Data:** nothing new. Round 1 is merged but no window has pulled it yet (window 10 will), so this
round skips the stop rules, the verdict on round 1 and the failure ranking, and builds the user's
answer to Q1. Read for the shape: the three human-led wipes (`603_26_mimiron_1795128319`,
`_1795182524`, `_1795186335`) and window 8's bot-only fields (`603_28/29/30_…`, `603_31_…` from
window 7). Trace scripts in the lane scratchpad.

- **Human leaders** stood 43-47 yd west (bearing 165-200° off the room centre) through the handover,
  after a detour to 55-63 yd at +10 s in two of three; set off 35-40 s in; stood 23-36 yd out (median)
  at phase 2 and 8 yd five seconds later. Healers drank at +2 to +12 s (1-7 drinks a handover).
- **Bot-only fire at the end of phase 1:** 3-25 live nodes, all at 147-217° and 18-79 yd from the
  centre. Scoring 24 bands (below) on those fields picks 120-150° or 225-255°, with 1-6 of 25 slots
  inside the drink guard's 15 yd at the pick, still 0-6 when re-scored at +17 s and +34 s. Those fields
  never grew toward a band: the raid stood in them, and a chain stops while a player is within 4 yd of
  its head.
- **Script clock** (`boss_mimiron.cpp`): MK II beaten at 0 (NOT_SELECTABLE, damage zeroed under 15000),
  VX-001 summoned at the room centre at 17 s, Mimiron into VX-001 seat 0 at 35 s and seat 1 at 44 s,
  `SetData(1, 2)` at 47.75 s. The pull opens with a NOT_SELECTABLE full-health MK II for ~13 s; the 2→3
  handover summons the Aerial Command Unit 5 s after VX-001 is beaten.

**Built** (Mimiron files and reader only; any size, Firefighter only):

- `MimironHandoverStep`, per instance, refreshed by `TickMimironObs` while nothing is attackable (trace
  latch `mimiron.handover`). Needs Firefighter, the boss in progress, no real player of the group on the
  instance (`MimironBotLedRaid`, removed in round 3), no Aerial Command Unit, and a
  NOT_SELECTABLE MK II under `ULDUAR_MIMIRON_SPENT_HEALTH_PCT` (10). Then **Hold** with no VX-001,
  **Late** with a fresh unselectable VX-001 not riding, **WalkIn** once Mimiron sits in its seat 0 or 1.
  Anything else, None.
- **Hold band**, picked once when the step leaves None (`mimiron.hold`, "<deg> deg <n> fire"): of 24
  bearings 15° apart, fewest burning nodes within 20 yd of the band's middle (40 yd out), ties nearest
  the phase 1 tank spot so the handover's seeds land beside the phase 1 field. Every living member gets
  an `hmhold` slot: rows at 44, 40 and 36 yd from the centre, outer row first, 4 yd apart along a row
  (25-man: 9/9/7, about ±21° at the outer row; 10-man 4/4/2).
- **Walk in:** `DeriveMimironSpreadSlot` hands out the usual phase 2 slots on the staging VX-001
  (`hmwedge` east for ranged, `p2melee` west of VX-001 for melee and tanks), 12.75 s before phase 2.
- **`mimiron handover drink hold`** vetoes `drink`/`eat` in Hold off the bot's slot, and in Late and
  WalkIn: a food-cheat drink stops the bot thinking for up to 20 s, and the walk in starts 18 s after
  VX-001's summon. Off the slot (review): the leg under way fails the formation action every tick, and
  the engine hands that tick to `drink`.
- Reader `mimiron.py --handover` (with tests): step times, the band, raid distance from the centre at
  phase 1 end, +10 s, walk in and phase 2, bots on a phase 2 slot at phase 2, healer mana, drinks,
  Flames and deaths. A phase latch blip splitting phase 1 (P1, Z, P1b) still finds the handover (review).

Player-led raids kept `follow` until round 3. Normal mode is unchanged.

**navprobe for the orchestrator:** the band spans 36-44 yd from the room centre at any bearing. The
findings doc has the floor flat and on mesh to 45 yd on all 16 headings (the retired lap plan, commit
`ab43383d3`: 24/24 at 35, 40 and 44, three east headings off at 48), but nothing between headings.
Check: `navprobe --map 603 --nav 0x09 ring 2744.65 2569.46 364.32 <r> 72` for r = 36, 40 and 44. A
failing arc means a lower `ULDUAR_MIMIRON_HOLD_OUTER_RADIUS` or skipping those bearings in the pick.

**Next window should show** (`mimiron.py --handover`, `--fire`, `--bomb`, `--heal`, `--flips`):

- In every pull reaching phase 2: `mimiron.handover` 1, 2, 3 once each, the walk in about 12.7 s
  before phase 2, one `mimiron.hold` row.
- Raid median ~40 yd from the centre at +10 s and at the walk in, melee out of the alcove; at phase 2
  most living bots on a phase 2 slot (aim: 80%+).
- No handover fire deaths (window 8: 10 in three of four pulls) and handover Flames far under window 8's
  (uld3 1.75M, uld2 283k, uld1 206k).
- Handover drinks (window 8: none) and healer mana at phase 2 at or above phase 1's end (window 8: 10 of
  16 healers lost 5-22 points).
- Phase 2's opening Rapid Burst no worse than window 8 (human walk ins: 324-399k in 30 s).
- No A-B-A between `mimiron arc spread action` and the fire dodge in the Z and H spans.

Watch: the first Frost Bomb's cleared count (`--bomb`); a band north or south of the field may split
the fire in two, and one bomb clears only 30 yd. Drinks started just before VX-001's summon may walk
in up to ~2 s late. Phase 1 chains keep spreading until VX-001 dies, 1.22 yd/s toward the nearest
player: on window 8's fields the nearest slot sits 13-15 yd from a node, so the band's near edge can
burn within ~10 s. If `--fire` shows hold-slot dodges dominating Z and H, drop the tie-break toward the
phase 1 tank spot for the band farthest from the fire.

**Questions for the user:** none new. Q2 (DK talents) is DC lane S, merged.

## Round 3 (Custom 60f6769dc, round 2 merged there)

**Data:** nothing new. Rounds 1 and 2 are merged but no window has pulled them; the newest Mimiron
traces on disk are still window 8's (`603_28/29/30_…`) and window 7's `603_31_…`. Stop rules, verdict
and failure ranking skipped. This round carries out the user's one code path decision (2026-11-22, the
effort's decisions row): a strategy runs the same code with or without a real player in the raid, and a
real player only changes who does a job he is doing himself.

**Changed** (Mimiron files and reader only):

- `MimironBotLedRaid` removed: the handover step (`ReadMimironHandoverStep`, was
  `ReadMimironBotLedHandoverStep`) runs in every Firefighter raid, so a player-led raid holds the band,
  walks in and keeps the drink hold too. `GetMimironBotLedHandoverStep` renamed `GetMimironHandoverStep`.
  RaidObs keys unchanged (`mimiron.handover`, `mimiron.hold`, `mimiron.slot` `hmhold`).
- `mimiron handover follow hold` (new block): zeroes `follow` while a step is on and the bot has a slot.
  With a player leading, `follow` takes every tick the formation lets go (on the slot it stands down,
  mid-leg it fails), so the bot would walk to the player and back: the A-B-A that phase 1's camp needed
  sight fixes for. Only `follow`, only until phase 2 (the step goes None once VX-001 is selectable or on a
  wipe).
- Real players: nothing in the handover moves another unit, and a player keeps his `hmhold` index, which
  just stays empty wherever he stands, so the band's layout is the same code with or without him.
- Reader `mimiron.py --handover`: positions, slot counts and healer mana count bots only (a human is never
  moved by the handover); steps print as `steps:`, and a pull without them as "not Firefighter, or a build
  without the handover hold" (review: window 7 and 8's bot-only traces predate round 2 too). Test with a
  human healer standing on the room centre.
- navprobe (orchestrator, 2026-11-22): `navprobe --map 603 --nav 0x09 ring 2744.65 2569.46 364.32 <r> 72`
  gave 72/72 on mesh at r = 36, 40 and 44, so the band's floor is checked every 5°; header and findings
  doc say so.

Bot-only pulls are unchanged by this round: their step was already on, and `follow` never runs there
(window 8: 276-326 `follow` rows a pull, all `USELESS`; the human-led `603_26_…_1795128319` had 585 `OK`).

**Next window should show:** round 2's list (the window still judges rounds 1 and 2); this round's
block can't show in a bot-only pull. A player-led pull, when one comes, should show `mimiron.handover`
1, 2, 3, the bots on the band and then on their phase 2 slots, the player wherever he chose, no `follow`
row with verdict `OK` from a bot between step 1 and phase 2, and no `follow`/`mimiron arc spread action`
A-B-A in the Z and H spans (`--flips`).

**Questions for the user:** none.

## Round 4 (build 697052475, rounds 1-3 built)

**Data:** `raidtest.py report --boss mimiron --raid uld --head 697052475 --pulls 10 --runs
tr-20261122-164334-10,tr-20261122-164414-11,tr-20261122-164434-12,tr-20261122-164836-13`. No DC veto
inside any pull. Trace scripts in the lane scratchpad (`mim4/`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `…-164334-10` | `603_12_…_1795365867` | wipe 8:44 in P3, ACU ~74% | 32: P1 Proximity Mine 2; P2 Flames 8 (3 melee at 3:26-3:28 crossing fire in a Frost Bomb escape under Heat Wave, 5 at 4:03-4:10 after a barrage), Heat Wave 1; P3 Bomb Bot 10, Water Spray 6, Assault Bot 3, Junk Bot 2 |
| uld3 | `…-164414-11` | `603_13_…_1795365908` | wipe 10:30 in P3 at Berserk, ACU ~16% | 32: P2 Flames 1; P3 Bomb Bot 12, Water Spray 7, Junk Bot 2, Assault Bot 1, Berserk Plasma Ball 9 |
| uld2 | `…-164836-13` | `603_15_…_1795366169` | wipe 10:30 in P4 at Berserk, parts at 20-23% | 31: P1 Plasma Blast on the main tank 1; P4 Rocket Strike 2, Hand Pulse 2; Berserk 26 |
| uld2 | `…-164434-12` | `603_14_…_1795365875` | voided: "kill" 2:42, 2 deaths | normal mode, see below |

Three valid pulls, 95 deaths: Berserk 35, Bomb Bot 22, Water Spray 13, Flames 9 (all P2), Assault and Junk
Bots 4 each, P4 Rocket Strike and Hand Pulse 2 each, mines 2, Heat Wave 1, Plasma Blast 1. First phase 4
of a bot-only pull (uld2, 8:24).

**Verdict on rounds 1-3 (handover):** held. Every pull ran `mimiron.handover` 1, 2, 3 once, walk in
12.9-13.2 s before P2, one hold band (240, 240, 150 deg, 0 fire). Raid median 36-40 yd out at +10 s and
the walk in, 18 yd at P2; on a P2 slot at P2 22, 24 and 19 of 25. Handover fire deaths 0 (window 8: 10
in three of four pulls), handover Flames 14k/106k/22k (window 8: 206k-1.75M). Healer mana across it:
3 of 12 healers lost 5-15 points (window 8: 10 of 16 lost 5-22). The mana wall is gone: P2 ran 103, 78
and 83 s (window 8: 136-258 s, human 80-89 s) with 9, 0 and 1 deaths (window 8: two pulls wiped in P2).
Still no handover drink in any pull. Round 3's player-led path can't show in bot-only pulls.

**Voided uld2 run `tr-20261122-164434-12` (DC side, for the orchestrator).** Not a hard-mode pull and not
a real kill:

1. The pool arrived straight from its Iron Assembly kill (`tr-…-163606-9`, instance 11) unrefreshed: the
   first snapshot (t 168 ms) has all 25 stacked on the drop (2717.0, 2570.7) at 20-100% health and 0-99%
   mana, no pre-roll snapshot at all, and DC's record shows `start: engaged`, `startStep: object` never
   reached, status only "preparing pull 1". The engage came ~3 s after the run start.
2. What engaged him: the moonkin Uldyas had cast Starfall (53201) at Iron Assembly 1 s before that kill
   (`603_11_stormcaller-brundir_1795365440`, t 365206). AzerothCore keeps a positive aura's remaining time
   across logout (`PlayerStorage.cpp` `_LoadAuras`, only negative or `AURA_EXPIRES_OFFLINE` auras tick
   offline), so it came back live 70 s later, which only a logout between the runs explains (a 10 s aura);
   at t 2 ms its stars (53195, 53198) hit Mimiron, whose seat on
   the MK II at (2744.65, 2569.46) is 27.7 yd from the drop, inside Starfall's 30 yd.
3. So no button: normal mode. Phase 1 opened 7.7 s in (normal script: talk, sit at 6 s, +2 s; hard mode
   13 s), no Flames 64566 and no Emergency Mode in the trace.
4. The "kill": the raid also damaged Mimiron himself (33350, 1,742,400 hp): 100 → 83% in the first 20 s
   (Starfall), then 82 → 0% across 2:01-2:42 in P2 (pets, Lightning Bolt, Corruption, Devastate and procs
   targeting him; 120 casts at him in the first 10 s, ~560 in 1:50-2:40). His death set `BOSS_MIMIRON` DONE
   (`BossAI` death), so RaidObs closed `kill` and DC's `bossState(10)==3` predicate called success. In the
   ten hard-mode traces he never leaves 100% (at most 7 casts at him, in two human-led pulls). Why he is hittable only
   here is not traced; the likely difference is that the Starfall put him into combat before
   `JustEngagedWith` made him NOT_SELECTABLE.

For DC: strip carried-over auras (or at least periodic damage ones such as Starfall, Hurricane, Volley,
Blizzard, Death and Decay) at spawn or before the teleport, or keep the drop over 30 yd from his seat;
and a refresh-before-teleport would also have stopped the low-health arrival. The runner's void was right.

**Failure picked: the Magnetic Core loop stops once the Aerial Command Unit is at or below 25%.**
Berserk (35) is the largest bucket, and phase 3 is where the time goes: 244 s+ (uld1), 375 s (uld3), 196 s
(uld2). Airborne the unit loses 0.04-0.18%/s (grounded 0.42-1.77%/s), so after two landings it is all
cores. In uld3 the second landing ended at 6:17 with the unit at 28%, 23% by 6:29; the third Assault Bot
died at 6:39 and its carrier Uldzay wrote `mimiron.corestep no-corpse` at 6:40, then three more corpses
(7:40, 9:19, 9:37) went unlooted (`no-corpse` again from the next carriers at 9:19 and 9:52). The unit sat at
16-23% for 211 s until Berserk (16% at 10:00), the 15% fire bot sweep never came (fire bots 8.8 alive on average, 20 at
most), and 24 of uld3's 32 deaths fell in that stretch (Bomb Bot 7, Water Spray 6, Junk Bot 2, Berserk 9).
uld2 hit the same gate: its third Assault Bot died at 6:44 with the unit at ~10%, `no-corpse` at 6:45, and
the unit took until 7:52 to die airborne; phase 4 then hit Berserk with the parts at 20-23%, ~65 s short.

Root cause: `MimironMagneticCoreAction::Execute` (`UldActions_Mimiron.cpp:1565`) gated the fetch on
`!acuLow` (`GetHealthPct() <= ULDUAR_MIMIRON_CORE_HOLD_RELEASE_PCT`) whether or not a core was in hand. The
trigger still fired on the corpse, the action skipped collecting and fell through to `if (!core)` →
`no-corpse`. The 25% line is one of the hold's escapes ("where the phase ends before another core
matters"), written for a core in hand; at 0.04-0.18%/s airborne a bot raid's phase does not end.

**Classification:** bug. The strategy means every corpse to become a landing (the core is the phase's only
killable window, the hold ends once the next Assault Bot is up); the 25% gate was meant to spend a held
core, not to stop fetching one.

**Fix** (Mimiron files only, every size and mode, with or without a player):
`MimironMagneticCoreAction::Execute` skips the fetch only when the core in hand is due now
(`core && (expiring || acuLow || (chaining && ready))`); with empty bags the carrier fetches at any unit
health. Unchanged above 25%, and a held core at or under 25% still goes down at once. Header comment and
findings doc say the escapes end the hold, never the fetch. Review: the action's own comment still gave
the old reason for the 25% line (the phase ends there) and now gives the new one (one landing takes
about what's left). The 3→4 handover is untouched: the beaten unit is NOT_SELECTABLE, so
`GetUldUnitByEntry` misses it and the trigger is off.

**Next window should show** (`mimiron.py --p3`, `--notes mimiron.corestep`):

- With the unit at or under 25% airborne and an Assault Bot corpse up, `loot` then `use` from the carrier,
  never `no-corpse` (uld3 3, uld2 1 this window), and a third landing in pulls that reach 25%.
- Phase 3 shorter in those pulls: the stretch at or under 25% airborne ~30-60 s, not 211 s (uld3) or 68 s
  (uld2); a uld3-like pull reaching the 15% fire bot sweep and phase 4.
- Nothing different above 25% (core steps, landings and their cadence as this window).

**Not picked.**

- Bomb Bots (22, uld1 10, uld3 12; uld2 0). In uld2 ranged cast at Bomb Bots 2.8 times a second of
  bomb-alive time and killed all eight; in uld1 and uld3 0.7, and from 6:51 on uld3's got 0-3 casts each.
  Ranged with the bomb as target spent GCDs on `corruption on attacker`, `shadow word: pain on attacker`
  and the like (rel 15-19.5, above the nukes at 0.5-5) on other units, and dodged fire bot lanes. Part of
  it is phase 3 length (fewer living ranged, bigger fire bot pile), which this fix shortens; the "on
  attacker" DoTs during a Bomb Bot are the candidate for round 5.
- Water Spray (13) with 7.5-8.8 fire bots alive on average (15-20 at most) in uld1 and uld3: the findings
  doc's own cull warning ("nine to fifteen alive ... would say a cull was right"). uld3's pile came from the
  missing 15% sweep (above). uld1 never got the unit under 74%, so its pile was the kept-bot plan itself; a
  plan question if it persists after this fix.
- uld1 P2 Flames (8): melee crossing fire in the 3:26 Frost Bomb escape under Heat Wave, and four ranged
  and a healer after the 4:06 barrage.
- Phase 4 core: in uld2 the carrier looted a phase 3 corpse at phase 4 start (8:24), held it, and walked it
  toward the unit from 9:19 to Berserk, a melee off the rendezvous. The core is a phase 3 tool; a small
  `IsMimironPhase3` gate on `MimironMagneticCoreTrigger` would stop it.
- Handover drinks still 0.

**Questions for the user:** none.

## Round 5 (build d2874f536, round 4 built)

**Data:** `raidtest.py report --boss mimiron --raid uld --head d2874f536 --pulls 10`: one valid pull per
pool, no DC veto inside any. Trace scripts in the lane scratchpad (`mim5/`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-184807-13` | `603_13_…_1795373329` | **kill** 10:09, parts down 9:51.9 | 9: P1 Proximity Mine 1; P2 Flames 1; H2 Heat Wave 1, Flames 1; P3 Water Spray 1; P4 Hand Pulse 2, Plasma Ball 1, Shock Blast 1 |
| uld2 | `tr-20261122-184907-14` | `603_14_…_1795373390` | wipe 10:25 in P4 at Berserk | 30: P1 Flames 1 (0:17); P2 Rapid Burst/Heat Wave 3 (melee, 3:57); P3 Water Spray 2; P4 Berserk 24 (10:01-10:20) |
| uld3 | `tr-20261122-184928-15` | `603_15_…_1795373410` | wipe 10:06 in P4 at Berserk | 31: P3 Water Spray 8, Bomb Bot 7, Flames 2; P4 Hand Pulse 7, Plasma Ball 4, Assault Bot 1 (8:56-10:00), Berserk 2 |

70 deaths: Berserk 26, phase 4 attrition before it 16, Water Spray 11, Bomb Bot 7, Flames 5, P2/H2 Heat
Wave and Rapid Burst 4, mine 1. Deaths count revives: uld3's Uldzad died three times in phase 3.

**The uld1 kill was hard mode.** Mimiron cast Summon Flames (Initial) 64563 at 7.1 s and every 30 s
after, an event scheduled only with `_hardmode`, which only the button's `SetData(0, 7)` sets; phase 1
opened at 13.2 s (the hard-mode intro); Flames 64566 ticked from 15 s (348k in phase 1); VX-001 cast
Emergency Mode 64582 at phase 2 start and every phase 3 bot cast it; the clock is the 10-minute one (uld2
and uld3 cast Berserk 64238 at 10:00.1-10:00.3), and uld1's parts went down at 9:51.9, before it.

**Stop rules:** one kill of three, 9 deaths in it: not polished. No failure picked three times.

**Verdict on round 4 (core fetch at or under 25%): held.** `no-corpse` 0 in all three (window 9: uld3 3,
uld2 1); every corpse at or under 25% was looted and used (uld1 6:32 → 6:34, uld2 7:59 → 8:05, uld3 7:55 →
8:01). Airborne at or under 25%: 15.5, 18.5 and 54 s (window 9: uld2 68, uld3 211 s). All three reached phase 4
(window 9: one); phase 3 ran 143, 208 and 237 s in uld1-3 (window 9: 244+, 196, 375). Above 25% as before: landings
53-59 s apart, the core held 3-22 s for `hold-bot-up`.

**What still wipes is the clock, and phase 3 sets it.** With phase 4 at ~150 s (uld1: 153 s), the
10-minute Berserk leaves phase 3 ~157 s; uld1 used 143 and killed 8 s short of it, uld2 (208 s, plus a
115 s phase 1 against 85-86) reached phase 4 with 66 s left, uld3 (237 s) with 71. A landing comes every
~54 s (the core goes down as the next Assault Bot spawns, and each landing delays the add timers 25 s),
so phase 3 is landings × 54 s, and the count is set by what a landing takes: uld1 35.2/34.7/6.8 points,
uld2 15.3/24.8/21.8/10.7, uld3 27.0/25.6/21.9/6.0. Airborne the unit takes almost nothing (0.12-0.24%/s).

- uld3's landings lost their ranged: alive at its four landings 7.7, 5.0, 3.1, 1.8 (ranged on the floor
  2.89M against 3.87M in uld1 and 4.70M in uld2). 15 of its 17 phase 3 deaths were Water Spray (8) and Bomb
  Bots (7), 11 deaths in the first 85 s. Its phase 4 attrition (12) is that raid, two healers short,
  in a 71 s phase 4 Berserk ended anyway.
- uld2's first landing took 15.3 points: its six melee moved 72% of it, 69 `mimiron fire bot action` moves
  against 86 `reach melee` (spray lanes under the landed unit), 0.47M against 1.67M from uld1's eight.

**Failure picked: bots stand in a Water Spray line their escape cannot leave.** 11 deaths, 8 in the pull
that lost its phase 3; the same lanes drive the uld2 churn above.

1. **The escape dead-ends where lanes cross.** 14 of 26 hits came within 5 s of an `unsafe ... spray11`
   note from the victim, 6 of the 11 deaths (uld3 Uldzao and Uldzat 4:50.7, Uldzad 4:56.4, Uldzae 7:22.7;
   uld2 Uldyah 6:41.9, Uldyat 7:16.4): the fan refused all eleven bearings for spray, then the unfiltered
   fallback found its straight sidestep in a lane too, and the bot stood. `MimironFireBotAction::Execute`
   (`UldActions_Mimiron.cpp:910-917`) stepped to 5.0 yd off the first lane, near side only, and `FleeFan`
   refused any spot within 4.5 yd of any lane or, for casters and healers in 25-man, 17 yd of any fire bot
   (`:242`, `IsMimironSpotFireBotSafe`). Fire bots arrive three at a time and walk to nearby flames, each
   with a live and a predicted lane: at 4:50.2 in uld3 melee Uldzao stood in three lanes of two fire bots
   9.3 and 12.3 yd off, and every spot 4 yd around it lay in one to four. Replay (lanes rebuilt from the
   snapshot before each of the 677 `spray` notes, 18 yd lanes): where the bot stood in a lane, near side
   then far side without the siren screen cleared every `unsafe` note in uld2 and uld3 and three of four
   in uld1. Each half alone falls short (uld3, 16 yd lanes): the siren screen dropped, 1 of 20 `unsafe`
   notes; the far side with the screen kept, 18 of 20. The screen alone blocked most casters' `fallback`
   notes (uld3 21 of 24).
2. **The lane was short.** Water Spray is radius 15 (`EffectRadiusIndex` 18) and the cone test adds the
   victim's 1.5 combat reach, 16.5 yd; hits measured from where the fire bot stood after spraying reach 16.3
   yd, against `ULDUAR_MIMIRON_FIREBOT_SPRAY_LENGTH` 16. uld3 Uldzad (4:45.2, 16.3 yd) drew no `spray` note.

The other four deaths were bots already moving under the lock (`spray locked`: uld1 Uldxau, uld3 Uldzal,
and uld3 Uldzad and Uldzaq at 5:18, revived seconds before).

**Classification:** bug. The strategy means the spray escape to leave the line (the sidestep to 5.0, the
ground-fire screen already dropped for it); it stood in it.

**Fix** (Mimiron files only, every size and mode, with or without a player):

- `MimironFireBotAction`: the near side first, then across the lane to the far side (5.0 + |side| yd),
  the unfiltered fallback only after the far side.
- The spray escape's fans skip the siren screen (`sirenScreen` on `MoveTowardClearOfMines`/`FleeFan`, on
  for every other caller): a silence costs a cast, the spray kills.
- `ULDUAR_MIMIRON_FIREBOT_SPRAY_LENGTH` 16 → 18, everywhere a lane is tested (escape, trigger, formation
  spots, the reader's lane test).

**Also fixed (round 4's review): a real player carrying a core.** `GetMimironCoreCarrier` picked only bots,
so a player looting and using cores raced the bot carrier for corpses. Now a living real player on the map
who holds a core, or has held one since the last handover (`MimironFightState::playerCoreCarrier`, reset
with the fight state at each handover and wipe), is the carrier, and every bot's core trigger stands down,
one holding a banked core too; with no such player the bot pick is unchanged. Bot-only pulls cannot show it.

**Next window should show** (`mimiron.py --p3`; `spray.py`, `sim.py`, `p3time.py`, `landings.py` in
`mim5/`):

- Water Spray deaths well under 11 (uld3 8); no hit within 5 s of the victim's `spray unsafe` note (14 of
  26 this window); `spray none` followed by a far-side `ok` where lanes cross.
- No hit at 16-18 yd from a bot with no `spray` note.
- Phase 3 ranged alive at the landings near full (uld3 7.7 → 1.8), and fewer landings needed.
- Deafening Siren on phase 3 casters and healers not much up (window 10: ranged 76/118/102, healers
  10/40/46 applications), since the escape may now land within 17 yd of a fire bot.
- No new A-B-A from the far-side crossing: phase 3 `fire bot <-> reach melee` 148/230/163, `arc spread <->
  fire bot` 39/127/106, `fire bot <-> reach spell` 63/77/63 this window.
- Carrier: bot-only pulls unchanged (`mimiron.carrier` Uldxay, Uldyay, Uldzay). A player-led pull (needs
  the user): a player who loots a core shows as `mimiron.carrier`, and no bot writes `corestep` while he
  lives.

**Not picked.**

- Bomb Bots (7, all uld3): nine bombs, 7-27 casts each, four exploded at 25-59%; round 4's candidate (the
  "on attacker" DoTs while a Bomb Bot is up) stands.
- The spray step-out against `reach melee` under a landed unit (uld2's first landing above): a predicted
  lane counts from the moment a fire bot picks its flame, however far it still has to walk. Timing it is
  a change to the lane model; next if the churn outlives this fix.
- uld2's 115 s phase 1 (30 s of the clock), not traced. The fire bot pile reached 6.0 average and 11 at
  most in uld3, near the findings doc's cull line (nine to fifteen); a plan question if spray deaths
  persist after this fix.
- Flames 5, phase 2 4, uld1's phase 4 4.

**Questions for the user:** none.

## Round 6 (build a55056c40, round 5 built)

**Data:** `raidtest.py report --boss mimiron --raid uld --head a55056c40 --pulls 10`: one valid pull per
pool, no DC veto inside any. Scripts in the lane scratchpad (`mim6/`: `p1.py`, `p1melee.py`,
`melee_ev.py`, `pos.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-212514-14` | `603_14_…_1795382759` | wipe 10:18 in P4 at Berserk | 33: P1 Flames 2; P3 Bomb Bot 1, Plasma Ball 1, Water Spray 1; P4 Plasma Ball 2, Hand Pulse 2; Berserk 24 |
| uld2 | `tr-20261122-212635-15` | `603_15_…_1795382838` | wipe 10:19 in P4 at Berserk | 30: H1 Flames 2 (one bot twice); P2 Rocket Strike 1; P3 Bomb Bot 1; P4 Plasma Ball 4, Flames 2, mine 1; Berserk 19 |
| uld3 | `tr-20261122-212434-13` | `603_13_…_1795382716` | wipe 10:29 in P4 at Berserk | 32: P2 Rapid Burst 2; H3 Bomb Bot 1; P4 Hand Pulse 4 (melee), Plasma Ball 1, revived bot 2; Berserk 22 |

95 deaths: Berserk 65, phase 4 before it 18, everything else 12. Water Spray 1.

**Stop rules:** no kill: not polished. No failure picked three times (phase 1 is new).

**Verdict on round 5 (spray crossing, 18 yd lanes): held.** Water Spray hits on the roster 5 (window 10:
26), deaths 1 (11), `spray unsafe` notes 0 (20), hits within 5 s of one 0 (14). Escapes: `ok` 170/103/67,
`none` 18/17/10, `locked` 95/63/42. Phase 3 ran 151, 151 and 130 s (window 10: 143, 208, 237) with 3, 1
and 0 deaths (3, 2, 17). The carrier change had no player-led pull to show it.

**The clock, phase by phase** (Berserk 64238 at 10:00; the transitions Z1, Z2, H1-H3 cost ~117 s
fixed):

| Pull | P1 | P2 | P3 | P4 reached | P4 before Berserk |
|---|---|---|---|---|---|
| window 10 uld1 kill | 86.0 | 92.0 | 143.2 | 7:18.4 | needed 153.4 |
| uld1 | **115.2** | 91.3 | 151.3 | 7:55.6 | 124 |
| uld2 | **136.8** | 90.4 | 150.7 | 8:15.3 | 105 |
| uld3 | **127.4** | 86.2 | 129.6 | 7:41.7 | 138 |

Phase 3 now fits; phase 1 lost the clock. With the kill's 86 s phase 1, phase 4 would have had 153, 156
and 179 s. Phase 1 across the last 14 traces is bimodal: 84-98 s or 112-154 s.

**Failure picked: after a Shock Blast escape, melee stand out of sight with no target for the rest of
phase 1.** Raid damage on the MK II runs the same to ~1:04 in fast and slow pulls (42-44% left); then
the slow ones lose half their rate. Melee dealt 3.45/3.54/3.59M in phase 1 against 5.43/5.67/5.75M in
three fast pulls; their aim at the MK II was 48/53/40% against 96-100%. Per 10 s (`p1melee.py`), melee
in uld1 had no target from 1:10 to 1:59 at 24-28 yd, uld3 none from 1:10 to phase end (2:20), uld2 77%
none from 1:10; round 5's slow uld2 (`603_14_…_1795373390`, 115 s) shows the same.

- uld1 1:04.322: nine melee run the Shock Blast escape (`MimironShockBlastAction`,
  `UldActions_Mimiron.cpp:338`) west from the MK II at (2686.4, 2569.7) to x 2671.8-2675.3, Z 365.4-365.9,
  the raised alcove floor; at 1:04.429 every one fires `drop target` (`invalid target`, which needs
  `AttackersValue::IsValidTarget`: possible target and `IsWithinLOSInMap`, `AttackersValue.cpp:249`).
- 1:10-1:50: `mimiron set dps priority action` FAILED 31 times; `mimiron.dpsrule` stays `mkii`, so
  `ResolveTarget` picks the MK II and `Attack` refuses it at its sight check (`AttackAction.cpp:149`).
  `mimiron target guard` vetoes `dps assist`; `reach melee` and `mimiron approach target action` need a
  current target. The bots fall to non-combat actions (`loot roll`, `suggest dungeon`) and stand.
- The MK II moved to (2698.5, 2560.6) at ~1:14, 22-35 yd from them, and nothing brought them back.

navprobe was not run (no Docker in this lane); sight is read from the server's own verdict above.

**Classification:** bug. The strategy means melee to hit the MK II after every Shock Blast; they stood.

**Fix** (Mimiron files only, every size and mode, with or without a player): `MimironSetDpsPriorityAction`
walks a melee bot that cannot see its resolved target to a standable spot in melee range on its side,
over a mine-safe leg (`GetMimironSightApproach`, the bearing fan `GetMimironTargetApproach` already
uses, without its fire-only gate), noted `mimiron.close sight`. Shock Blast (`ACTION_RAID + 5.5`) still
holds the tick through the cast, and the spot is refused inside the circle.
Review: the walk sat outside the guards that hold `mimiron approach target action` (uld1's alcove melee
dodged flames at 1:17 and 1:19, so it could walk them back through the fire), so it now yields to a
formation slot, a laser barrage and the frost bomb, rocket and fire holds; their predicates moved to
`UldEncounter_Mimiron`.

**Next window should show:**

- Phase 1 at 84-98 s in every pull (this window 115/137/127).
- Melee aim at the MK II in phase 1 near 100% (`p1.py`; 48/53/40%) and melee phase 1 damage near 5.5M.
- `mimiron.close sight` notes after Shock Blast casts, followed by `mkii` attacks within a few seconds,
  and no melee run of non-combat actions in phase 1.
- Phase 4 reached by ~7:20 with ~150 s before Berserk.

**Not picked.**

- Phase 4 Plasma Ball and Hand Pulse attrition before Berserk (18): it is ~150 s long and the kill
  only needs the clock.
- Bomb Bots 3, Flames 6.

**Questions for the user:** none.

## Round 7 (build 1fa3c332c, round 6 and the shared PickDefensive fix built)

**Data:** window 14, `raidtest.py report --boss mimiron --raid uld --head 1fa3c332c --pulls 10`: one valid
pull per pool, no DC veto inside any. Scripts in the lane scratchpad (`mim7/`: `regen.py`, `flat.py`,
`leash.py`, `track.py`, `shockesc.py`, `holder.py`, `landtgt.py`; round 6's `mim6/p1.py`, `p1melee.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-103146-19` | `603_19_…_1795429957` | **reset** 3:23.8 in P1, MK II at 31.5% | 4: Napalm Shell 1 (ranged 1:45); Flames 2 (off-tank 2:41, rezzed, 2:43); Proximity Mine 1 (melee 3:01) |
| uld2 | `tr-20261123-103207-21` | `603_21_…_1795429968` | wipe 10:39 at Berserk, P4 opened 10:28.7 | 31: P1 mines 2 (melee 0:45), Flames 1, Plasma Blast on the main tank 1 (1:15); P2 Heat Wave 3 and Rapid Burst 3 (ranged 3:08-3:53, melee 4:50-4:52), Frost Bomb 1 (melee 4:45); P3 Bomb Bot 1; Berserk 19 |
| uld3 | `tr-20261123-103146-20` | `603_20_…_1795429958` | wipe 10:29 at Berserk | 31: P2 Heat Wave 1, Rapid Burst 4 (3:35-3:57), Flames 2 (4:03, 4:10); P3 Bomb Bot 2; P4 Shock Blast 1 (9:21); Berserk 21 (from 10:03) |

66 deaths: Berserk 40, P2 Heat Wave/Rapid Burst 11, Flames 5, Bomb Bot 3, mines 3, Plasma Blast, Napalm
Shell, Frost Bomb and Shock Blast 1 each. Water Spray hit 5 and 4 times, no death.

**Stop rules:** no kill: not polished. No failure picked three times.

**uld1's reset was the fight, not the harness.** RaidObs closes `reset` when the boss state goes back to
NOT_STARTED, which only Mimiron's evade does (`BossAI::_Reset`); 24 of 25 were alive and out of combat at
teardown, DC logged no stall (`stallAtEnd` empty) and files every pull that ends without a kill as a wipe.
At 3:18.9 both tanks' Shock Blast escapes ran west up the corridor past the closed door ((2662.4, 2558.6, 368.7)
and (2650.6, 2577.3, 372.4), the main tank 80.2 yd from Mimiron's spawn (2742.53, 2560.99)), the MK II
chased the main tank into the doorway after its cast, and the encounter reset 4.9 s after the escape. The
one evade in the script is Mimiron's 80 yd from his spawn (`boss_mimiron::UpdateAI`); the last sample,
220 ms before the close, had him at 74.9 yd and closing, farther than in any of the other 19 Mimiron
traces (56.8-66.6). The core never evades a raid creature on an unreachable target (below), so the leash
is the only fit, but the crossing itself is not sampled.

**Verdict on round 6 (melee walk back into sight): held.** Melee aim at the MK II in phase 1 97% and 85%
in uld2 and uld3 (window 13: 48/53/40%), melee phase 1 damage 5.28M and 5.25M (3.45-3.59M),
`mimiron.close sight` 4, 10 and 7 a pull. Phase 1 93.5 s (uld3) and 104.2 s (uld2) against 115-137 s;
uld1's 190 s is the bug below. Left: uld3 melee had no target 51-67% of 1:00-1:20, after the second Shock
Blast. Phase 4 still came late, now from phase 3.

**The clock** (Berserk at 10:00; window 10's kill: P1 86, P2 92, P3 143, P4 at 7:18):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | before Berserk |
|---|---|---|---|---|---|---|---|---|
| uld1 | 190.3, reset | | | | | | | |
| uld2 | 104.2 | 48.3 | **128.9** | 24.3 | **277.6** | 32.1 | 10:28.7 | -29 |
| uld3 | 93.5 | 48.0 | 97.7 | 24.1 | **198.5** | 31.9 | 8:27.2 | 93 |

uld2 entered phase 3 with 6 ranged and 5 melee (11 dead in P1 and P2) and needed five landings of 9-19
points. uld3's two first landings took 30 and 35 points; at 13.7% in the third the 15% fire bot sweep
took the ranged (5 of 5 on fire bots from 7:09.8, ACU 20.5 → 7.8), and the last 6.5 points waited 51 s
for a fourth landing. uld2's fourth landing lost its last ~2 s the same way at 14.3%.

**Failure picked: the MK II flags its tank unreachable, so it is immune and heals.** Berserk is the
biggest bucket and uld1 never got past phase 1. Its MK II went 69.4 → 100% at 0:47.6 and 57.6 → 90.8 →
100% at 1:53.6-1:55.5 (`--unreach`), +33.3 points per step, and its health stood still under the raid's
fire 0:40.6-1:04 and 1:46.6-2:11.

- Core (`Creature.cpp`, `Combat/CombatManager`, `UnitAI::EvadeTimerExpired`): a failed chase path sets
  `SetCannotReachTarget(victim)`; `IsEvadingAttacks` then evades every hit (`SPELL_MISS_EVADE`,
  `MELEE_HIT_EVADE`), and 5 s into the 10 s timer `NpcRegenHPIfTargetIsUnreachable` (1, no override)
  heals max/3 each 2 s regen tick; in a raid the timer restarts instead of evading. It clears only on a
  chase spline that dispatches, a chase that arrives, or the creature stopping to cast: both spans ended
  at the MK II's next Shock Blast (1:04.3, 2:11.6).
- Both opened as the main tank walked back to his spot (2691.6, 2568.5) through the MK II after a west
  escape into the door box ((2678.1, 2572.1) at 0:34.5, (2680.5, 2558.1) at 1:41.7): at 0:40.6 he stood
  0.4 yd from it, at 1:46.6 3 yd. Back on the spot within its reach and sight, the chase had nothing to
  re-path, so the flag held.
- That west escape is every pull's: the holder's first Shock Blast escape goes west (straight away from
  an MK II east of him) in all 20 Mimiron traces, r 61-68 yd from the room centre; the flag followed in
  2 of uld1's 4, none elsewhere. No other trace shows a rise or a frozen MK II.

**Classification:** bug. The strategy holds the MK II on the tank spot for the raid to kill; its own escape
geometry hands the MK II an unreachable tank, and once a leash-crossing reset.

**Fix** (Mimiron files only, every size and mode, with or without a player):

- **Holder screen.** In phase 1 (`MimironPhase1Active`) every flee fan refuses the MK II's victim a spot
  farther from the room centre than the tank spot + `ULDUAR_MIMIRON_HOLDER_RADIUS_SLACK` (7: 60.1 yd) or
  than it stands (`GetMimironHolderRadius`, `IsMimironSpotHolderSafe`; the unfiltered fallback too),
  counted as `hold` in `mimiron.flee`. 7 keeps the shock escape's ±90° bearings (56 yd); replayed on the
  20 traces it refuses 1-7 holder legs a pull (uld1 13), every one into the alcove. It also keeps Mimiron
  within ~69 yd of his spawn.
- **Step out.** `mimiron unreachable trigger` / `mimiron unreachable step action` (`ACTION_RAID + 2`):
  while the MK II's flag names the bot (`GetMimironUnreachableMech`, the AQ40 Twin Emperors precedent), it
  walks to both reaches + `ULDUAR_MIMIRON_UNREACH_STEP_MARGIN` (4) off the MK II toward the room centre
  (toward the bot if the MK II stands within that of the centre), fire screened then not (`unreach`, `unreach
  fire`), so the chase re-paths; the formation walks it back. Only the flagged bot moves; a real player
  flagged is left alone.
- **Probe and reader.** `mimiron.unreach` (whom the flag names, per instance); `mimiron.py --unreach` lists
  its spans with the MK II's health and every rise over 3 points off the Self Repair floor, with tests.
  Findings doc: "An MK II that cannot reach its tank is immune and heals".

navprobe not run (no Docker in this lane). The orchestrator may check the ±90-112° escape points from the
spot, e.g. (2691.6, 2549.4), (2691.6, 2587.6), (2699.8, 2548.6), (2699.8, 2588.4): if the north and south
ones are off mesh, the fan falls to the next bearing, then `shock fire`, then `shock anchor`.

**Next window should show:**

- No MK II health rise in phase 1 (`--unreach`; window 14: 3 in uld1), any `mimiron.unreach` span on the
  holder ≤ ~3 s with `unreach ok` steps, and no `reset`.
- The holder's Shock Blast escapes ≤ 60.1 yd from the room centre, north or south (`hold` counts in
  `shock` notes; `holder.py` 0 legs past it), and `shock anchor` rare.
- Mimiron ≤ ~70 yd from his spawn (`leash.py`; window 14 max 74.9).
- Phase 1 84-104 s in every pull; melee sight losses after the first Shock Blast no more than now.

**Not picked.**

- The 15% fire bot sweep firing mid-landing (Q3), a target order change.
- Phase 2 Heat Wave and Rapid Burst (11, both full pulls; uld2's P2 129 s): next round's candidate.
- Flames 5, Bomb Bots 3, mines 3.

**Questions for the user.**

- **Q3 (plan change): hold the 15% fire bot sweep while the ACU is on the floor.** At 15% every kept fire
  bot joins the ranged kill list above the ACU; when that line falls inside a landing the ranged leave the
  one window the ACU takes damage (grounded 0.87-1.30%/s, airborne 0.11-0.12%/s). uld3 lost its third
  landing to it and waited 51 s for a fourth; uld2 lost the end of its fourth. Recommendation: yes, sweep only
  while the ACU is airborne (or once it lifts), keeping "killed before phase 4".

**Review.**

- uld1's reset is not the leash: Mimiron was 74.8 yd from his spawn (2742.53, 2560.99, 364.40) at
  3:23.552 and gaining ~2 yd/s, the MK II still chasing the tank, so 80 yd was out of reach by the
  3:23.772 close. Nor is the leash the only evade: the MK II's own `EnterEvadeMode` takes Mimiron with
  it, and the core calls it from `Creature::SelectVictim` when it finds no acceptable victim. Cause
  open; the holder screen still keeps the holder out of the corridor it happened in.
- The first west escape holds in 19 of 20 traces; `603_14_…_1795365875` (normal mode) tanks at the centre.
- One other rise exists: `603_15_…_1795373410`, P4 45.3 → 78.6 at 10:01.6, the wipe. The flag reaches
  phase 4, where the step action also runs.
- The flag's two spans ran 24-25 s each (0:40.6-1:04.3, 1:46.6-2:11.6).

**User answer (2026-11-23), Q3:** why does the sweep exist at all? Emergency Fire Bots put out fire
patches, so killing them earlier only lets the fire build faster. The sweep's only job is to keep fire
bots out of phase 4, and that was never measured there. Approved: drop the 15% sweep
(`ULDUAR_MIMIRON_FIREBOT_CLEANUP_PCT` and what hangs off it) for one window and measure phase 4 fire
against the spray.

## Round 8 (build 523b2f60f, round 7 built)

**Data:** window 15, `raidtest.py report --boss mimiron --raid uld --head 523b2f60f --pulls 10`: one valid
pull per pool, no DC veto inside any. Baselines for the new view: windows 10, 13 and 14 traces. Scripts in
the lane scratchpad (`mim8/`: `late.py`, `p2deaths.py`, `stuck.py`, `legs.py`, `movers.py`, `where.py`,
`botlog.py`, `burstcone.py`; round 7's `mim7/leash.py`, `holder.py`; round 6's `mim6/p1.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-124209-14` | `603_14_…_1795437770` | **kill** 9:39, parts down 9:22.4, hard mode | 10: P3 Bomb Bot 1, Flames 1 (the same ranged, rezzed); P4 Hand Pulse 5, Proximity Mine 3 |
| uld2 | `tr-20261123-124048-13` | `603_13_…_1795437690` | wipe 10:32 in P3 at Berserk | 31: P1 Flames 1, Shock Blast 1 (a ranged); P2 9 (Heat Wave 3, Flames 3, Rapid Burst 3), 7 of them bots that never walked in (below); P3 Bomb Bot 4, Water Spray 2 (one bot twice), Assault Bot 1; Berserk 13 |
| uld3 | `tr-20261123-124350-15` | `603_15_…_1795437871` | wipe 10:27 in P4 at Berserk | 32: P3 Water Spray 3, Bomb Bot 2, ACU Plasma Ball 1; P4 Flames 2 (one melee twice), mine 1, Hand Pulse 1; Berserk 22 |

73 deaths: Berserk 35, P2 9, Bomb Bot 7, Hand Pulse 6, Water Spray 5, mines 4, Flames 4 outside P2, Shock Blast,
Assault Bot and ACU Plasma Ball 1 each. The uld1 kill was hard mode: Summon Flames Initial at 7.1 s,
Flames from 14 s, Emergency Mode at phase 2, no Berserk cast.

**Stop rules:** one kill of three (10 deaths): not polished. No failure picked three times.

**Verdict on round 7 (holder screen, unreachable step): held.** No MK II health rise in phase 1 and no
`mimiron.unreach` span at all (window 14: three rises, 24-25 s spans), no reset. Holder Shock Blast legs
2/4/2, none past 60.1 yd (`holder.py`); `shock` notes with `hold` refusals 2/3/2, every escape `ok` but one
`shock fire ok` and one `none` (uld2), `shock anchor` only ever `locked`. Mimiron at most 61.0-65.1 yd from his spawn (window 14:
74.9), and that only as the beaten MK II parks at (2795, 2598). Phase 1 84.9, 89.4 and 85.9 s (window 14:
93.5-104.2, uld1's 190 s reset). Melee aimed at the MK II 100% of phase 1 in all three, 5.35-5.92M melee
damage, no `close sight` walk needed.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | before Berserk |
|---|---|---|---|---|---|---|---|---|
| uld1 | 84.9 | 48.1 | 81.5 | 24.4 | 142.9 | 32.2 | 7:07.3 | 173, kill at 9:22 (P4 135 s) |
| uld2 | 89.4 | 48.3 | **136.4** | 24.3 | **320.6**, unfinished | | | -, Berserk in P3 |
| uld3 | 85.9 | 48.0 | 80.5 | 24.4 | **222.4** | 32.1 | 8:26.4 | 94 |

uld1's landings took 36.5 and 39.7 points, uld3's 23.1/17.8/19.5/16.1, uld2's 15.1/17.4/6.8 with Assault Bots
alive 98 s median (uld1 39 s) after its phase 2 losses.

**Built first: the user's Q3 answer.** Fire bots stay kept through phase 3, the phase 4 handover and phase 4:

- `GetMimironKeptFireBots` keeps every live fire bot while the hard-mode encounter is in progress near the
  room (no ACU, phase 4 or 15% test); `ULDUAR_MIMIRON_FIREBOT_CLEANUP_PCT` removed.
- `MimironSetDpsPriorityAction::BuildPriorityList` has no fire bot entry left (the sweep, the melee cull
  behind the Assault Bot, the ranged "loose one" behind the mech), and `MimironSetDpsPriorityTrigger` no
  longer fires in the phase 4 handover for a fire bot in the room, which was the handover cull (window 15:
  237 and 49 bot-s aimed at fire bots in H3). The spray and siren dodge, the target exclusions and the
  splash guard stay and now reach phase 4 too.
- Reader `mimiron.py --firebots`, from phase 3 on, per phase: fire bots alive at open and close, mean, max,
  gone; Flames, Water Spray and Deafening Siren (applications and raid-seconds silenced) on the raid; aim
  at fire bots; splash guard veto rows; spray or siren steps.

Baseline (fire bots never reached phase 4 in windows 10-15): P4 Flames 0.3-2.9k/s (w15 2.8 and 2.9, w14
1.4-1.7, w13 1.4-2.3, w10 0.3-1.5), P4 spray, siren and splash holds 0; P3 Flames 1.1-8.2k/s (w15 8.2/1.1/4.2), P3
Water Spray 2/7/9 hits in window 15.

**Failure picked: bots left in the phase 1 fire through the handover walk-in die in phase 2's opening.**
uld2's phase 2 opened with six deaths in 5 s (2:42.7-2:47.9, five bots, one twice) and lost the pull
with them: phase 2 ran 136 s, phase 3 321 s. All five, and a sixth that died at 4:40, had stood 51-55 yd
west of the room centre at phase 2's start, round (2691, 2575) in the phase 1 field, while 16 of 24 were
on their slots (`stuck.py`).

- Uldyap: hold slot substituted to its own spot at 1:56 (`substitute r12`), `approach none` at 2:13.6, then
  its walk-in slot `hmwedge 5/13` (2758, 2581), 65 yd east, at 2:17.84, and no `mimiron arc spread action`
  move, accepted or refused, until a Frost Bomb flee at 2:38.7 (`botlog.py`). The phase 1 field lay
  across every leg: straight 12.1 yd of burn in two overlapping nodes, the best one-waypoint detour 9.9 yd
  (`legs.py`, on the snapshot's 40-node cap, so if anything more).
- Cause: `GetMimironSlotApproaches` (`UldEncounter_Mimiron.cpp:713` at `5c73b742d`) offers a straight walk,
  a `cross` of at most 4 yd and one burn (`:838`) or a detour whose two legs miss all fire (`:847-859`);
  else nothing, and `MimironArcSpreadTrigger` stands down on an empty answer
  (`UldTriggers_Mimiron.cpp:125-127`). The hold was written for a bot near its slot; 40-70 yd out, a walk-in
  across the phase 1 field rarely has a clean leg.
- Healers then chased them: from 2:31 to 2:43 all four swung between `reach party member to heal` (targets
  50+ yd off) and their wedge slots, 165 and 167 refused moves, healing 28-42k a 2.5 s bucket.
- Every window shows it: 1-8 bots 30-57 yd out at phase 2 in all eight pulls of windows 13-15, and 16 of
  the 26 phase 2 deaths there were theirs (w15 uld2 7 of 9, w14 uld3 4 of 7, w14 uld2 3 of 7, w13 uld3 2
  of 2).

**Classification:** bug. The handover's walk-in (Q1) means every bot on its phase 2 slot at phase 2; these
never start walking.

**Fix** (Mimiron files only, every size and mode, with or without a player): `GetMimironSlotApproaches`, when
nothing clean is left, the goal is over `ULDUAR_MIMIRON_SLOT_STRANDED_DISTANCE` (30) away and the bot is at
60% or more, offers the least-burn of the straight leg and the standable detour waypoints, mines still
refused (both legs mine-safe), noted `stranded N` (yd of burn). Near its slot a bot keeps holding. A
walking bot keeps the 60% fire gate, so the crossing isn't thrown back by its first tick.

**Also fixed, small and independent: the Rapid Burst screen saw no cone.** Since core `29aadbcb2`
(2026-09-21) VX-001 parks a Burst Target (34211) where a random player stands and casts 63382 on it
(`boss_mimiron.cpp:1422-1427`, `:1533-1553`); `ReadMimironRapidBurstWindow` looked for a raid member
carrying 63382 (`UldEncounter_Mimiron.cpp:1712` at `5c73b742d`), and no roster aura row for 63382 exists in
any window 13-15 trace. So the fan, slot approaches, target approach and arc spread never refused a
live cone: 33 accepted legs ended in one in window 15 (arc spread 20, flames dodge 13) and 171 ticks,
306k, hit bots that walked in after the cast (10.5% of the window's Rapid Burst damage; uld3 205k). Now the
cone runs from VX-001 to the Burst Target holding VX-001's 63382, else VX-001's own aura and facing. The
reader's `--burst` took the cast target as carrier, so it kept 8 of window 14 uld2's 25 casts and called
every carrier ranged; it now names the roster member nearest the Burst Target at the cast (16 of uld2's
casts in window 15 then had the target sampled).

**Next window should show:**

- Fire bots (`--firebots`): alive at P4's open and through it (0 in every pull so far); P4 Flames per second
  against 0.3-2.9k/s; P4 Water Spray hits and deaths, siren raid-seconds and splash guard holds, all 0 so
  far; P3 the same against window 15; no raid aim at fire bots in H3 or P4. Watch phase 4's length and
  part damage: the splash guard now holds AoE on the stack while a fire bot is within 12 yd of it.
- Stranded: every living bot within ~30 yd of the centre at phase 2's start (`stuck.py`; 1-8 out in
  windows 13-15), `stranded N` notes in Late and WalkIn, Flames in the handover above window 15's 8-31k but
  no handover death, no early phase 2 deaths among the walk-in's stragglers, and no healer `reach party
  member to heal` A-B-A at phase 2's start.
- Rapid Burst: `burst` refusals in `flee` notes, walked-in hits (`burstcone.py`) well under window 15's
  171 ticks, and `--burst` covering most casts.
- Round 7's checks stay: no MK II rise, no reset, phase 1 84-104 s.

**Not picked.**

- Bomb Bots (7) and Hand Pulse (6, five in uld1's phase 4 kill).
- Water Spray (5, in uld2 and uld3) with the sweep still on; the next window reads it with fire bots kept.
- uld3's phase 3 (222 s): landings of 16-23 points against uld1's 37-40, the clock's remaining lever.
- Healers leaving the wedge to reach a far bot (`reach party member to heal` against `mimiron arc spread
  action`): only with stranded bots here; if it outlives the fix, a Mimiron hold on the reach while on a
  slot.

**Questions for the user:** none. Q3's measurement is the next window's.

**Review.**

- `stranded` also ran in phase 1: the phase 1 test in `GetMimironSlotApproaches` guards only the
  substitute ring, against the findings doc's "phase 1 keeps holding". Window 15 had ranged over 30 yd off
  their `p1stack` slot with fire down for 174-511 samples a pull (~240 ms each). Now skipped while
  `MimironPhase1Active`.
- Its 60% gate was looser than the 75% a 4 yd `cross` needs: one Flames tick (3.6-4.1k in uld2, 15-19% of a
  caster) took a 60-75% walker under the walking dodge's 60%, which threw it off the leg. Now the crossing's
  75%; uld2's six stragglers stood at 100% at the walk in.
- It still runs in Hold, phase 2, phase 3 and phase 4, not only in Late and WalkIn. Window 15 had bots over
  30 yd off their slot with fire down for 315-1084 `p3wedge` and 601-928 phase 4 `hmwedge` samples a pull.
  Next window, add: `stranded` notes by phase, and Flames and deaths on a bot within 5 s of its note.
- The Rapid Burst read is skipped while VX-001 rides the chassis: phase 4 casts Hand Pulse, and the read is
  a 100 yd grid search per bot pass.
- Left: a `stranded` waypoint can end within 30 yd of the slot with a burning second leg, and the bot then
  holds on the clean waypoint. On uld2's six stragglers every least-burn waypoint's second leg was clean.
- Checked: uld2's stragglers (six bots 51-54 yd out at phase 2, five dead 2:42.7-2:47.9, Uldyap's notes as
  cited, no arc spread act between its slot and phase 2, so an empty answer by elimination); Rapid Burst
  casts target Burst Targets and no roster aura row for 63382 exists in windows 13-15; 63382 puts effect 0
  on the target and effect 1 on VX-001 (Spell.dbc).

## Round 9 (build 2d7853f0e, round 8 built)

**Data:** window 16, `raidtest.py report --boss mimiron --raid uld --head 2d7853f0e --pulls 10`: one valid pull
per pool, no DC veto inside any. Baselines: windows 14 and 15 (`603_19/20/21_…_17954299xx`, `603_13/14/15_…_17954376xx`
/ `_1795437871`). Scripts in the lane scratchpad (`mim9/`: `p4.py`, `p4rate.py`, `p4spread.py`, `hand.py`,
`notes.py`, `bombs.py`, `bombaim.py`, `bombtrack.py`, `bomblegs.py`, `bomblegs2.py`, `collateral.py`,
`blastgeom.py`, `project.py`; round 8's `mim8/stuck.py`, `burstcone.py`, `botlog.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-135204-11` | `603_11_…_1795441975` | **kill**, parts down 9:52.4, hard mode | 10: P3 Water Spray 2 (melee, one spray); P4 Water Spray 2, ACU Plasma Ball 1, Shock Blast 1, Hand Pulse 4 (9:09-9:22) |
| uld2 | `tr-20261123-135204-12` | `603_12_…_1795441979` | wipe 8:56 in P3, raid dead | 31: P1 Flames 1 (hunter casting Revive Pet on the drop, 0:15.9), Shock Blast 1; Z2 Flames 1; P2 Laser Barrage 1, Rapid Burst 1, Flames 3 (melee after a Frost Bomb escape), Rocket Strike 1, Frost Bomb 1; P3 Bomb Bot 10, Assault Bot 6, Junk Bot 3, Water Spray 1, ACU Plasma Ball 1 |
| uld3 | `tr-20261123-135043-10` | `603_10_…_1795441886` | wipe 10:02 in P4, parts 28-33% | 31: P1 Flames 1 (after the MK II's opening swing, 14.7k on a ranged at 0:14); P2 Rapid Burst 4 (healers 3, one revived and dead again); P3 ACU Plasma Ball 1, Water Spray 1; P4 Hand Pulse 10 (six melee 7:41-7:44), ACU Plasma Ball 8 (ranged, 7:54-9:57), mines 2, MK II melee 1, Laser Barrage 1, Water Spray 1; Berserk 1 |

72 deaths: Hand Pulse 14, ACU Plasma Ball 11, Bomb Bot 10, Water Spray 7, Flames 6, Assault Bot 6, Rapid Burst 5,
Junk Bot 3, mines, Shock Blast and Laser Barrage 2 each, MK II melee, Rocket Strike, Frost Bomb and Berserk 1 each.
The uld1 kill was hard mode: Summon Flames Initial 7.1 s, Flames from 16 s, Emergency Mode at phase 2, no Berserk
cast (uld3's at 10:00.2).

**Stop rules:** one kill of three (10 deaths): not polished. No failure picked three times (Bomb Bots are new).

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 86.6 | 48.4 | 81.2 | 24.1 | 146.9 | 32.0 | 7:12.3 | 160.0 s, parts down 7.6 s before Berserk |
| uld2 | 100.2 | 48.2 | **126.3** | 24.1 | **224.4**, raid dead | | | |
| uld3 | 82.7 | 48.3 | 84.4 | 24.3 | 154.9 | 31.9 | 7:19.7 | 160 s left, raid dead by 10:00 |

uld2 entered phase 3 with 16 alive (6 ranged) and landed the unit once (5.5 points); uld3 entered phase 4 with 21 alive but two
healers, both wipes losing the raid in phase 2 first.

**Verdict on round 8.**

- **Fire bots kept (the user's experiment): helped in phase 3, hurt in phase 4.** `--firebots` against windows 14-15:

  | | P3 Flames k/s | P3 spray hits/dead | P3 siren raid-s | P4 fire bots open/mean | P4 Flames k/s | P4 spray hits/dead | P4 siren raid-s |
  |---|---|---|---|---|---|---|---|
  | w16 uld1 / uld2 / uld3 | 3.3 / 1.3 / 2.7 | 3/2, 4/1, 2/1 | 1017 / 456 / 746 | 4/2.6, -, 7/7.0 | 1.1, -, 0.3 | 9/2, -, 1/1 | 361, -, 199 |
  | w15 uld1 / uld2 / uld3 | 8.2 / 1.1 / 4.2 | 2/0, 7/2, 9/3 | 353 / 752 / 1190 | 0 | 2.8, -, 2.9 | 0 | 0 |
  | w14 uld2 / uld3 | 2.2 / 2.3 | 5/0, 4/0 | 791 / 410 | 0 | 1.4 (11 s), 1.7 | 0 | 0 |

  Aim at fire bots 0 bot-s in every phase (w14-15: P3 1-156, H3 49-237). Phase 3 stayed inside the earlier range on
  every count. Phase 4 Flames fell to 179k and 47k from 211-374k with no Flames death (w15 uld3: 2), but the kept
  bots sprayed 10 times for 3 deaths, silenced 560 raid-s, held splash 144 times, and ranged cast 39% and 36% of phase
  4 against 40-66% in nine earlier phase 4s (`p4rate.py`). The comparable pull, uld1 with 23+ alive in both
  windows, dealt 92.9k/s there against 108.7k/s and needed 160 s against 135 s for the same ~14.8M; it killed with
  7.6 s to spare. The fire they put out is healable, the time is not: plainly, keeping them into phase 4 hurt.
  Question Q4.
- **Stranded walk-in: held.** Bots over 30 yd out at phase 2: 1, 2, 0 (windows 13-15: 1-8), all three on a detour
  leg; on a phase 2 slot at phase 2 24/25, 20/23, 24/25 (w15 uld2 16/24); no phase 2 opening deaths; `stranded`
  notes in Z2 and H1 1/9, 4/20, 1/5, no death within 5 s of one. Handover Flames 35k/90k/9k (w15 8-31k), one
  handover death (uld2 Uldyat, Z2, 14 ticks after a fire dodge `arrived`, not stranded).
- **Rapid Burst read: held.** `burst` refusals in phase 2 `flee` notes 50/136/54 (none possible before), legs into a
  live cone 0/1/1 (w15: 10/4/19), walked-in ticks 91 for 158k (w15 171 for 306k), `--burst` 17/17, 17/17, 19/19
  casts with a carrier.
- **Round 7's checks:** no MK II rise, no `unreach` span, no reset, phase 1 82.7-100.2 s.

**Ranking.** Hand Pulse (14) and the ACU's Plasma Ball (11) are phase 4's, and both follow from raids reaching it
short: uld3 had two healers. Hand Pulse hit 22-33% of the raid a cast (`p4spread.py`), as in windows 10-15, the floor
the `p4melee` layout was measured to give, so not a bug. The ACU has no tank in phase 4 (`boss_mimiron.cpp`: `case
4` resets threat, then `DoSpellAttackIfReady(SPELL_PLASMA_BALL_P2)` on its victim), so its 65647 rides the top-threat
ranged: a plan change, Q5. Next, Bomb Bots (10): a bug.

**Failure picked: the Bomb Bot step-out runs 30 yd, along the chase.** `MimironBombBotAction` was the generic
`MoveAwayFromCreatureAction` (`UldActions_Mimiron.h:248` at `8bc2a82d3`; `MovementActions.cpp:3036`: eight compass
bearings, 3-30 yd, keep the spot farthest from the bomb, no hazard screen), fired by any bot within 8 yd of the bomb
(`UldTriggers_Mimiron.cpp:204`).

- Every leg is the full 30 yd: 628 of 628 in eight pulls of windows 14-16 (`bomblegs.py`), 52-157 a pull, 316 of them
  melee. 370 of 587 bystander legs began over 8 yd from the bot the bomb was chasing (`bomblegs2.py`), where the blast
  never reaches: it goes off on contact with that target, the bomb then 0.4-5.1 yd off it (median 2.5), hitting
  bystanders 0.4-5.7 yd from it (`blastgeom.py`, 60 blasts).
- Bots near the chase run its way. uld2 5:29-5:36 (`bombtrack.py`, `botlog.py`): the first bomb's target went Uldyac,
  Uldyap, Uldyaq in 3 s (threat); Uldyap (5:32.5), Uldyae (5:32.2) and Uldyaq itself (5:31.9, just before it was
  chased) all ran `mimiron bomb bot action` to (2779, 2548) within 2 yd, the bomb 2.2-3.4 yd behind the two bystanders
  all the way, and blew all three (Uldyae healer and Uldyap dead). In windows 14-16, 7 of 21 collateral hits came off
  this leg, 6 off the spray/siren fan, which had no blast screen either (`collateral.py`).
- The legs also cost the shooters: ranged on the bomb were moving 23-75% of each uld2 bomb's life (`bombaim.py`), the
  step a top mover, and uld2's bombs died once in 12 (uld3 4 of 6).

**Classification:** bug. The strategy means bystanders to step out of the blast ("everyone else inside the blast
steps out"); they sprint 30 yd from the bomb, mostly when out of it, and beside its victim when in it.

**Fix** (Mimiron files and reader only, every size and mode, with or without a player):

- `GetMimironMarkers` reads Bomb Bots with their chase target; `GetMimironBombBotBlast` gives the bot's blast: chased,
  or the nearest centre (the chase target, else the bomb) within a radius.
- `MimironBombBotTrigger`: a bystander within `ULDUAR_MIMIRON_BOMB_BOT_BLAST_CLEARANCE` (8) of a centre; a chased
  healer, melee or tank with the bomb within 8 yd as before; a chased ranged DPS never.
- `MimironBombBotAction` is a `MimironFleeAction`: a bystander steps through the bearing fan onto the clearance + 1
  (`bombbot`, unfiltered fallback), a chased bot kites 30 yd through it (`bombbot kite`, no fallback); both screened
  like every Mimiron flee.
- A blast centre fails `IsMimironSpotStandable` and the fan (new `bombbot` refusal count in `mimiron.flee`) for
  everyone but its victim; `mimiron bomb bot guard` holds `reach melee`, `reach spell`, heal reach, `set behind`,
  `follow` and the approach within the clearance + 4, as the rocket guard does.
- Reader `mimiron.py --bombbots` with tests: each bomb's life and end, chased and collateral victims (dead), step-out
  legs and median yards, `bombbot` outcomes, other dodges' blast refusals. Findings doc: "The blast goes off round the
  victim", the corrected Bomb Bot damage (63009 was the mine's), and the fire bot measurement.

Replayed on windows 14-16, 217 of the 587 bystander legs would fire, at 3.6 yd median (p90 7.2) instead of 30.

**Next window should show** (`--bombbots`, `--walk`, `--flips`):

- Bomb Bot step-outs a few yards (median well under 10) and fewer (~15-50 a pull against 52-157), `bombbot ok`
  notes, few `none`.
- Collateral blast victims near 0 (windows 14-16: 21 hits; w16 3 deaths), no bystander landing beside the chased bot.
- More Bomb Bots killed before contact (w16 1 of 12, 2 of 5, 4 of 6) and Bomb Bot deaths under 10; phase 3 moving
  shares down (w16 melee 46/51/45%, ranged 40/53/37%).
- No new A-B-A between `mimiron bomb bot action` and `reach melee` or `mimiron arc spread action`; `mimiron bomb bot
  guard` veto rows during bombs.

**Not picked.**

- uld2's hunter Uldyaj died casting Revive Pet on the drop in three nodes (0:15.9), as in window 7: no trigger moves a
  bot out of a cast it started there.
- uld3's three phase 2 healer deaths (Rapid Burst under Heat Wave at 56-60% raid health) and uld2's melee burning
  after the 3:29 Frost Bomb escape: phase 2 still cuts the raid both wipes lose later.
- Water Spray 7: mostly bots mid-move (`spray locked`) or walked in by other legs.
- The MK II's opening swing (uld3 0:14, 14.7k on a ranged on the drop), the findings doc's open item.
- A chased tank still kites 30 yd and drags the add pile; the kite was kept as it was.

**Questions for the user.**

- **Q4 (plan change, kill order): kill the fire bots in the phase 4 handover.** Kept into phase 4 they cost uld1 25 s
  of a clock it beat by 7.6 s, three spray deaths and 560 raid-s of silence, to save ~0.2-0.3M of healable fire.
  Recommendation: keep them through phase 3 (no sweep), and cull them in H3, 32 s in which nothing else is
  attackable (4-7 bots, ~63k each, a few seconds of raid output), so phase 4 starts without them.
- **Q5 (plan change, tank): an ACU tank in phase 4.** Its Plasma Ball (65647, 8-11k every ~4 s) rides the
  top-threat ranged: uld3 lost eight to it, uld1 one, and the findings doc has it open. Recommendation: the off-tank
  takes the ACU in phase 4 while the main tank keeps the MK II.

**Shared code:** none.

**Review.**

- The blast is round the bomb, not the victim: 63801 is `TARGET_SRC_CASTER` + `TARGET_UNIT_SRC_AREA_ENEMY`,
  5 yd (~6.5 with a player's combat reach), and the core casts it once the victim is within 3 yd
  (`SMART_EVENT_RANGE` 0-3, core update `2026_08_21_00`; the findings doc still said melee contact). Hit
  bystanders sat 1.2-6.2 yd from the bomb, as tight as the 0.4-5.7 from the victim, so the traces don't
  separate the two and the DBC decides. The victim-centred disc left the bomb's side open: a step-out there
  ended ~6.4 yd from a median detonation. Now the clearance runs from the line victim to
  `ULDUAR_MIMIRON_BOMB_BOT_DETONATION_REACH` (4) yd toward the bomb, and the step goes off that line's nearest
  point. Replayed on windows 14-16 with the step decided 0.5/1/2 s before each blast, step-outs landing within
  6.5 yd of where the bomb went off fell from 2/4/5 (of 59/49/66) to 0/2/3 (of 61/56/84).
- The ~15-50 step-outs a pull only replayed legs that fired under the old trigger. Every bot that comes within
  the clearance of a victim during a bomb's life gives 52-95 a pull (the plain disc 47-74), so expect about as
  many legs as before, a few yards each instead of 30.
- Bomb Bot deaths: 7 of uld2's 10 were the chased bot itself (windows 14-16: 15 chased against 7 collateral; chased
  ranged DPS 11 of 29 dead, chased healers 3 of 3). The step-out only reaches the collateral ones, so read the
  next window's `--bombbots` as chased against collateral, not as one total under 10.
- A bot a bomb chased ignored every other bomb's blast, even while it stood still (ranged, or its bomb over 8 yd
  off). Now only the kite skips them. Two bombs overlapped once in windows 14-16 (`603_20`, 5.5 s, one bomb
  living 20.7 s); the rest lived 0-11 s against one every 15 s.

## Round 10 (build c01caf9cc, round 9 built)

**Data:** window 18, `raidtest.py report --boss mimiron --raid uld --head c01caf9cc --pulls 10`: one valid pull
per pool, no DC veto inside any. Baseline: window 16 (`603_10/11/12_…_17954419xx`). Scripts in the lane scratchpad
(`mim10/`: `spraybar.py`, `deathacts.py`, `bombflips.py`, `p4flips.py`, `parts.py`; round 5's `mim5/spray.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-154723-7` | `603_7_…_1795448890` | **kill** 10:18.8, hard mode, parts down 9:52.0 / 9:56.6 / 10:06.8, under Berserk (10:00.2) | 11: P3 Water Spray 1; P4 Water Spray 4 (two inside a barrage window), mine 1, ACU Plasma Ball 1; P3b Water Spray 1 (the healer revived 0.9 s before, same lane); after Berserk Frost Bomb 1, ACU Plasma Ball 2 |
| uld2 | `tr-20261123-154743-9` | `603_9_…_1795448905` | wipe 10:22.5 in P4, parts 1.2/1.9/4.8% at 10:01 | 31: P1 mine 1; P3 Water Spray 3 (one healer twice); P4 ACU Plasma Ball 3, Hand Pulse 3, Flames 1; Berserk 20 |
| uld3 | `tr-20261123-154723-8` | `603_8_…_1795448895` | wipe 10:19.9 in P4, parts 23-28% at Berserk | 32: P2 Frost Bomb 1, Rapid Burst 2 (the same healer, revived, and a ranged), Heat Wave 1; P3 Water Spray 1, Bomb Bot 1 (chased ranged); P4 Water Spray 4 (two healers and two ranged, 8:03-8:08, all inside a barrage window), mine 1 (a healer, 8:06), ACU Plasma Ball 5, Hand Pulse 11 (8:26-9:52); Berserk 5 |

74 deaths: Berserk 28; before it Water Spray 14, Hand Pulse 14, ACU Plasma Ball 9, phase 2 4, mines 3, Flames 1,
Bomb Bot 1. Hard mode in all three: Summon Flames (Initial) at 7.1 s, Flames from 13-14 s, Emergency Mode at phase 2.

**Stop rules:** one kill of three, 11 deaths in it: not polished. No failure picked three times (round 5's spray
pick was the phase 3 lane crossing; this one is the barrage window).

**Verdict on round 9 (Bomb Bot step-out): held.** `--bombbots` against windows 14-16:

- Step-outs 116/75/104 legs at median 2.9/4.2/4.9 yd (before: every leg 30 yd); `bombbot` notes ok 85/59/91,
  locked 96/72/99, unsafe 6/3/1, fallback 4/4/1.
- Blast victims chased 3/2/2 (1 dead, uld3's ranged Uldzah), collateral 1/1/2 (none dead); Bomb Bot deaths 1
  (window 16: 10, 7 of them chased; windows 14-16: 21 collateral hits).
- Bombs killed or never reaching anyone 2 of 5, 3 of 5, 3 of 6 (window 16: 1 of 12, 2 of 5, 4 of 6).
- A-B-A on the step: with `reach melee` 26/8/12 (window 16: 10/4/12), the arc spread 3/3/10 (7/17/12), the fire
  bot step 1/1/3 (10/12/16); 30/17/25 in all against 28/34/41. uld1's `reach melee` pairs rose, with no death
  after them. `mimiron bomb bot guard` veto rows 0/0/11.
- Phase 3 moving: melee 47/43/52% (window 16: 46/51/45), ranged 33/32/30% (40/53/37).

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 89.2 | 48.3 | 89.5 | 24.3 | 144.3 | 32.0 | 7:20.7 | 166 s to the last part, 7 s past Berserk |
| uld2 | 98.9 | 48.3 | 86.7 | 24.2 | 147.2 | 31.9 | 7:30.3 | 150 s to Berserk, parts 1-5% short |
| uld3 | 84.4 | 48.0 | 89.9 | 24.4 | 160.0 | 32.1 | 7:32.0 | 148 s to Berserk, 21 dead in it |

Phases 1-3 now fit (P4 by 7:20-7:32 in all three); phase 4 needs ~165-170 s and gets ~150. Phase 4 is where the
clock and the raid go: kept fire bots (Q4), the ACU's Plasma Ball on ranged (Q5) and Hand Pulse.

**Ranking.** Water Spray and Hand Pulse 14 each. uld3's 11 Hand Pulse deaths followed its healer loss at 8:03-8:08
(spray took two healers and two ranged, a mine a third healer), and round 9 measured the pulse's 22-33% spread as
the `p4melee` layout's floor; ACU Plasma Ball is Q5. Water Spray is a bug: 9 of its 14
deaths came in phase 4, 7 of them inside a barrage window with no dodge at all.

**Failure picked: the spray dodge is off for the whole Laser Barrage window.** In windows 16 and 18, 25 of the 32
phase 4 Water Spray hits fell inside a barrage window (Spinning Up's cast plus 14.5 s, three a phase 4), 23 with no
`spray` flee note from the victim in the 3 s before, 9 dead; the 7 hits outside the windows all had notes
(`spraybar.py`).

- `MimironFireBotTrigger::IsActive` (`UldTriggers_Mimiron.cpp:287` at `c01caf9cc`) returned false while
  `MimironP3Wx2LaserBarrageTrigger` was active, for every bot, Spinning Up included. The barrage dodge returns
  false for a bot `clear` of the band or holding at its edge (`hold`, under a yard of arc left), so those bots got
  no dodge at all. uld1 7:58.4: one spray hit 11 of the melee stack (8 noted `hold 120`, 3 `clear 165`), and the
  death record of Uldxaf shows `mimiron p3wx2 laser barrage action` FAILED every tick for 4 s and no fire bot
  action queued (`deathacts.py`). uld3 8:08.5: Uldzal and Uldzad the same, `hold 135`.
- The barrage step's ring spots ignored spray lanes: their test was fire, bomb and rockets only
  (`UldActions_Mimiron.cpp:506`, `:535`, `:601` at `c01caf9cc`). uld3 8:03-8:06: the step walked healers Uldzae and
  Uldzac and ranged Uldzaq and Uldzal to one spot round (2759-2763, 2567-2569) on `ahead` steps; three died to
  spray within 5 s and the fourth to a mine. uld1 9:53: healer Uldxad on a `trailing` step, killed twice.
- The design meant otherwise: the fire dodge already "keeps running during a barrage for every bot the cone does
  not own", and the spray fan refuses the band at landing (`FleeFan`, `IsMimironSpotBarrageSafe` with the leg's
  travel), the fallback too. The gate predates fire bots reaching phase 4 (round 8 keeps them there).

**Classification:** bug. The strategy means every bot to leave a spray lane, phase 4 included (round 8: "the spray
and siren dodge ... now reach phase 4"); during each barrage they stood in it.

**Fix** (Mimiron files and reader only, every size and mode, with or without a player):

- `MimironFireBotTrigger` no longer stands down for the barrage. Rank does it: the barrage dodge (`+ 7`) takes the
  tick whenever it moves the bot, and the spray and siren fans keep refusing the band at landing.
- `MimironP3Wx2LaserBarrageAction`: a ring spot is clean only out of every spray lane at
  `ULDUAR_MIMIRON_FIREBOT_SPRAY_STAND_HALF_WIDTH` too (`isClean`, used by the step's radius pick, the clean-bearing
  probe and `stepin`), and the walk past an unclean edge runs when lanes exist, not only flames. With no clean
  radius the step still takes the plain one.
- Reader `--firebots`: per phase, the Water Spray hits inside a barrage window, their deaths, how many victims wrote
  no `spray` note in the 3 s before, and spray or siren steps there (tests). Findings doc: "The spray and siren
  dodge never defers to the barrage" and the clean test.

Normal mode and phase 2 are untouched: no fire bots, so no lanes and no fire bot trigger.

**Next window should show** (`--firebots`, `--spin`, `--flips`; `mim10/p4flips.py`):

- Phase 4 `in barrage windows`: Water Spray hits few and `no spray note` near 0 (this window uld1 13 hits / 2 dead /
  12 silent, P3b 1/1/1, uld3 4/4/4; window 16: 6/1/6 and 1/1/0), spray or siren steps there above 0 (0/0/0 now,
  see the review).
- No beam hits still (`--spin` beam ticks 0 in all three now), no barrage death.
- No new P4 A-B-A between `mimiron p3wx2 laser barrage action` and `mimiron fire bot action` (none now); arc spread
  ↔ barrage 22/12/11 and arc spread ↔ fire bot 186/71/87 about as now.
- Phase 4 Water Spray deaths well under this window's 9.

**Not picked.**

- Phase 4 Hand Pulse (14) and the ACU's Plasma Ball (9): Q5 and the layout's floor, above.
- Phase 3 Water Spray 5: uld2's three were `spray none`/`unsafe` with all eleven bearings refused for spray (two
  fire bots crossing near the healer), a dense-lane case, not the barrage.
- Phase 4 mines on barrage legs (19 hits, 2 dead): the step ranks mine-clear radii first but never refuses one.
- Phase 2: uld3 only (4).

**Questions for the user:** none new. Q4 (cull the fire bots in the phase 3 to 4 handover) and Q5 (an ACU tank in
phase 4) stand, not built. This window adds to Q4: kept fire bots sprayed 22 times in phase 4 for 9 deaths and
silenced 361/137/242 raid-s there, and uld1 and uld2 missed the clock by 7 and ~20 s. And to Q5: the ACU's Plasma
Ball killed 9 before Berserk, 7 of them ranged.

**Shared code:** none.

**Review.**

- The reader's barrage window ran 14.5 s from Spinning Up's cast, but the cone's `haz` `sweep` rows stop at
  +13.8-14.0 s (`603_7`: 470.6-484.4 s for the cast at 470.5). All 14/11 spray or siren steps it counted inside a
  window in uld1/uld2 fell at +14.1-14.3 s: the fire bot trigger firing the moment the barrage released it, not a
  dodge during the cone. A window now ends at its last `sweep` row (the 14.5 s only without them, test). Hits,
  deaths and silent counts are unchanged; steps inside are 0 in all six pulls of windows 16 and 18.
- Root cause checked: `603_7` 7:58.4, 11 hits from one spray, 8 victims on `hold 120`, 3 on `clear 165`, none
  with a fire bot `act` row in the 5 s before; Uldxaf's death record shows the barrage action `FAILED` every
  tick from 474.1 s to 478.3 s and no `mimiron fire bot action`. `603_8` 8:03.3/8:03.9 on `ahead` steps,
  8:08.5 two on `hold 135`. Window 16's `603_11`: 5 of its 6 hits on `clear` bots fresh off `refuge` or
  `ahead` steps, 1 on a `trailing` step.
- Left: a `hold` bot whose last move was a barrage step is `locked` for that step's expected time
  (`IsWaitingForLastMove`, FORCED against FORCED), so its spray flee can log `spray locked` and stay. The
  reader counts that as a note, not silent; if hits stay up next window, read the notes before the hits.

## Round 11 (build 99188e0f1, round 10 built)

**Data:** window 19, `raidtest.py report --boss mimiron --raid uld --head 99188e0f1 --pulls 10`: one valid pull
per pool, no DC veto inside any. Baselines: windows 16 and 18 (`603_10/11/12_…_17954419xx`,
`603_7/8/9_…_17954489xx`). Scripts in the lane scratchpad (`mim11/`: `deathmech.py`, `p2shape.py`, `p2rate.py`,
`healers.py`, `movers.py`, `barrage_scene.py`, `barrage_alt.py` (`--fire` for flames); round 10's `p4flips.py`,
`parts.py`; round 8's `stuck.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-165428-9` | `603_9_…_1795452910` | **kill** 10:03.5, hard mode, parts down 9:42.5 / 9:45.6 / 9:49.5, no Berserk cast | 8: P2 Rapid Burst 1 (ranged walking in); P3 Bomb Bot 2; P4 Frost Bomb 2 (melee on frost bomb legs, 7:29, 9:13), ACU Plasma Ball 1, mine 1 (ranged on a barrage leg, 7:50), Water Spray 1 |
| uld2 | `tr-20261123-165328-8` | `603_8_…_1795452850` | wipe 5:41.7 in P2, VX-001 at 12% | 31: P1 Flames 2 (both hunters casting Revive Pet on the drop, 0:15.9); P2 Heat Wave 11, Rapid Burst 12, Flames 6 (a holy paladin at 3:01; five bots at 2-15% on barrage legs, 4:18-4:28) |
| uld3 | `tr-20261123-165307-7` | `603_7_…_1795452829` | wipe 10:14 in P4 at Berserk (10:00.2), parts 15/15/19% | 31: P3 Water Spray 1, Bomb Bot 1; P4 mines 6 (4 ranged and healers on barrage legs 7:52.1-7:53.3, 2 melee on frost bomb legs 9:11-9:12), Water Spray 4, Hand Pulse 3, ACU Plasma Ball 2, Laser Barrage 1; Berserk 13 (Frost Bomb 3 at 10:01.7, two on barrage legs) |

70 deaths: P2 Heat Wave/Rapid Burst 24 (uld2 23), Berserk 13, Flames 8, mines 7, Water Spray 6, Bomb Bot 3, ACU
Plasma Ball 3, Hand Pulse 3, Frost Bomb 2 (3 more under Berserk), Laser Barrage 1. Hard mode in all three:
Summon Flames (Initial) at 7.1-7.2 s, Flames from 9.1-14.0 s, Emergency Mode at phase 2.

**Stop rules:** one kill of three, 8 deaths in it: not polished. No failure picked three times (round 10's was the
spray dodge deferring to the barrage; this one is the barrage step's own legs).

**Verdict on round 10 (spray dodge during the barrage): held.** `--firebots` phase 4 `in barrage windows`, uld1 /
uld3 (uld2 had no phase 4):

- Water Spray hits 0 / 3, dead 0 / 3, `no spray note` 0 / 0 (window 18: uld1 13 + P3b 1 hits, 2 + 1 dead, 12 + 1
  silent; uld3 4 / 4 / 4); spray or siren steps inside 0 / 9 (0 in every earlier pull).
- uld3's three (9:56.3, melee) were pinned, not silent: `spray none` / `unsafe` with 16 mine and 4-8 cone refusals and
  `frostbomb unsafe` (mine 6, cone 14), a fusing Frost Bomb, the cone, a fresh mine ring and a lane at once, 4 s
  before Berserk.
- Beam ticks 0 / 1: uld3 Uldzag (8:02.4, one tick at 94%), on an arc spread leg 0.5 s after `clear 105`, the cone's
  last ticks. Barrage ↔ fire bot A-B-A 0 / 3 (window 18 none); arc spread ↔ barrage 25 / 17 (22/12/11), arc spread ↔
  fire bot 97 / 113 (186/71/87).
- Phase 4 Water Spray deaths 5 (window 18: 9).

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 89.1 | 48.1 | 89.8 | 24.2 | 139.3 | 32.0 | 7:15.9 | parts down by 9:49.5, 10 s before Berserk |
| uld2 | 101.7 | 48.2 | **178.7**, raid dead | | | | | |
| uld3 | 85.8 | 48.2 | 90.5 | 24.3 | 145.1 | 32.2 | 7:19.2 | 161 s, parts 15-19% at Berserk |

Phases 1-3 fit where phase 2 holds (phase 4 by 7:16-7:19, window 18 7:20-7:32). uld3 lost 7 by 8:02, 5 of them in its
first phase 4 barrage window (7:48.9), and took the parts down at 0.21%/s against uld1's 0.33%/s.

**Why uld2 died at 5:46.**

1. Two DPS short from 0:15.9. Both hunters (Uldyaj, Uldyau) started Revive Pet (982, 8.8 s cast) at 0:09.8 on the
   drop, among the Summon Flames (Initial) nodes; once those lit, three overlapping nodes killed them in 2 s. A bot
   mid-cast runs no engine pass (`PlayerbotAI.cpp:340-418`, preparing cast → yield), so no fire dodge, not a single
   flee note. Same death in windows 7 and 16, always roster B. Uldyau was revived and died at 4:07.6, casting it again.
2. Phase 2 opened in fire: 28 nodes within 30 yd of the centre at its first sample (uld1 8, uld3 11), P2 Flames 599k
   (437k, 206k). One melee (Uldyak) stood 48 yd out at phase 2 on a `stranded` walk-in (12.9 yd of burn); healers went
   after it (`reach party member to heal` 70% of healer samples at 2:50), and healing in phase 2's second 10 s ran 26k/s
   against 39-43k/s in uld1 and uld3, under 47k/s of intake.
3. 3:01.4, 18 s in: the holy paladin Uldyac died in fire. Its flames rungs 3, 5 and 7 found nothing (7-10 bearings
   refused for fire), the 10 yd rung fell back unscreened onto another node (Flames 1.5 yd off at death), and the leg
   locked its next dodges (`flames locked` for 1.4 s) down to 8%.
4. Three healers for the rest of phase 2. The 3:13 barrage swept the healer wedge (healers moving 70-100% for 10 s,
   the dodge working); their mana went 54% (3:25), 26% (3:45), 15% (3:55), 2% (4:26). From 3:40 Heat Wave and Rapid
   Burst took the raid: four melee waiting out the 3:33 Frost Bomb's fuse 28-35 yd out, then two healers and two
   ranged at 3:54-3:55. The 4:16 barrage walked five bots at 2-15% through fire (4:18-4:28). VX-001 stood at 46% 52 s
   into phase 2 (uld1 36% at 54 s, uld3 38% at 58 s) and at 12% at the wipe.

**Ranking.** uld2's 23 Heat Wave and Rapid Burst deaths follow from the healer loss, uld3's 13 Berserk deaths from its
first phase 4 barrage. Bug-shaped, the barrage step's legs killed 10 before Berserk (mines 5: uld3 4, uld1 1; Flames
5: uld2's, at 2-15%) and 2 under it (Frost Bomb). Mine deaths on barrage legs: 2 in window 16, 2 in window 18, 5
now, all ranged or healers.

**Failure picked: the Laser Barrage step walks ranged over phase 4 mines.**

- Phase 4's Proximity Mines (65347, landing ~1.6 s later) fall on a 15.0 yd circle round the chassis: at 7:52 in uld3
  ten at exactly 15.0 from VX-001, plus nine of the previous cast at 9.5-25.4, eight of them 19-25 yd out (the chassis
  had moved). The phase 4 ranged ring is 13-24 yd from VX-001, so it runs through both.
- `stepRing` in `MimironP3Wx2LaserBarrageAction::Execute` (`UldActions_Mimiron.cpp:520-571` at `99188e0f1`) scored the
  radius shifts at one heading, the 40° arc, and with none mine-clear took the best crossing one, or with no clean
  endpoint the plain step with no mine test at all.
- uld3 7:50.9-7:53.6 (`barrage_scene.py`): ranged legs of 41-45° at r 15-18 passed 3-5 mines each (Uldzau 3, Uldzad 3,
  Uldzar 4, Uldzah 5, Uldzaq 4 then 2). Uldzah walked from 80% into two blasts (10.5k + 9.3k), Uldzar from 52%, Uldzau
  took two after Plasma Ball and Hand Pulse, Uldzad one, reincarnated at 20%.
- Replay (`barrage_alt.py`, the seven phase 4s of windows 16-19; rockets and spray lanes not modelled, every live
  flame counted burning): 132 of 715 phase 4 ring steps passed a live mine (2.5 yd off the leg or 3.5 off the end),
  76 of them ranged; at the step's heading every clean radius crossed one in 105, none was clean in 22. A 30°, 20° or
  10° arc over the same radii had a clean, mine-clear leg for 43 of the 76 ranged and 24 of the 56 melee; 5° steps
  from 35° to 5° reach 47, ranged out to 28 yd 6 more.

**Classification:** bug. The step ranks a mine-clear leg above every other (findings doc) but searched one arc, on the
premise that mines land inside 15 yd and healthy bots take two or three blasts; in phase 4 both are wrong.

**Fix** (Mimiron files only, every size and mode, with or without a player): `stepRing` picks over the 40° arc as
before; when no radius there gives a clean, mine-clear leg and a mine is on the floor, it tries
`ULDUAR_MIMIRON_BARRAGE_SHORT_STEPS` (30°, 20°, 10°) and takes the first arc with one, else the full step as before.
The next tick plans the rest. Phases 2 and 3 have no mines, so their steps are unchanged. Findings doc: "Phase 4
mines sit on the ranged ring, so a mined step shortens its arc", replacing the wrong premise.

**Next window should show** (`--mines`, `--spin`, `--firebots`; `mim11/barrage_alt.py`, `deathmech.py`):

- Phase 4 barrage legs passing a mine well under 17 of 86 (uld1) and 16 of 110 (uld3) (windows 16-18: 6-18 a pull),
  barrage-leg mine hits under 9 and 8 a pull, and no mine death on a barrage leg (5 now).
- 10-30° barrage legs where mines lie, with no beam hit (`--spin` beam ticks 0) and no barrage death from them.
- Phase 4 deaths in the first barrage window near uld1's 1 (uld3 5).
- Phase 2 barrage legs as before (`--walk` P2 barrage shares, `--fire` P2).
- Round 10's: no silent spray hit in a barrage window.

**Not picked.**

- uld2's holy paladin through the 10 yd flames fallback (1 death, the turn of that pull): the findings doc's open item,
  bots pinned between fire with every bearing refused.
- Hunters casting Revive Pet on the drop (2; windows 7, 16, 19, roster B): their pets are dead at a run's first pull,
  which is DC's pre-pull refresh (orchestrator). Strategy side, a Mimiron hold on `revive pet` in Firefighter would end
  the 8.8 s freeze, at the cost of the pet.
- Frost Bomb blast 2 (uld1 melee on frost bomb legs) and mines on frost bomb legs 2 (uld3 melee).
- uld3's beam death on an arc spread leg at the cone's tail, 1.
- Water Spray 6, Bomb Bot 3, ACU Plasma Ball 3 (Q5), Hand Pulse 3.

**Questions for the user:** none new; Q4 (cull the fire bots in the 3→4 handover) and Q5 (the off-tank tanks the ACU in
phase 4) stand, not built. This window adds to Q4: fire bots 1.9 and 1.7 alive on average in phase 4, Water Spray 1
and 4 hits there (5 dead), Deafening Siren 256 and 143 raid-s; to Q5: the ACU's Plasma Ball killed 3 ranged before
Berserk.

**Shared code:** none.

**Review.** A short arc searched the full ±8 yd radius shifts, so a 10° step could take an 8 yd shift and turn 8°/s
against the sweep's 10.64°/s; the simulation's "40° down to 10°" cleared constant-radius steps only. Replaying the
pick over windows 16-19 (`rv_mim11/short_pick.py` in the scratchpad), 4 of ~80 short picks for `inside` or `ahead`
bots turned below the sweep and slower than their full step. Short arcs now cap the shift at the arc's chord (12.7°/s
or more over 14-24 yd), keeping 40 of the 76 ranged and 22 of the 56 melee crossings (43 and 24 uncapped), and the
short search runs only when the move can issue. The next-window expectations above stand.

**User answers (2026-11-23).**

- **Q4: yes.** Keep the fire bots through phase 3 (no sweep) and kill them in the phase 3 to 4 handover, when nothing
  else can be attacked.
- **Q5: yes.** The off-tank tanks the ACU in phase 4 while the main tank keeps the MK II.

## Round 12 (build 90400b39c, round 11 built)

**Data:** window 21, `raidtest.py report --boss mimiron --raid uld --head 90400b39c --pulls 10`: one valid pull per
pool, no DC veto inside any. Baselines: windows 16-19. Scripts in the lane scratchpad (`mim12/`: `barrage_mines.py`,
`mine_scene.py`, `acu_p4.py`, `h3_units.py`, `opening.py`, `fallback.py`; round 11's `deathmech.py`,
`barrage_alt.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-185658-11` | `603_11_…_1795460261` | **kill** 9:25.7, hard mode, no Berserk cast | 2: P2 Rapid Burst 2 (one melee on an arc spread leg, revived, again) |
| uld2 | `tr-20261123-185919-12` | `603_12_…_1795460403` | wipe 10:09.7, P4 opened 9:56.7 | 30: P1 Flames 2 (both hunters casting Revive Pet on the drop, 0:14.9), Shock Blast 2 (0:38.3, one of them revived); P3 Bomb Bot 4, Water Spray 3, ACU Plasma Ball 1; Berserk 18 |
| uld3 | `tr-20261123-185618-10` | `603_10_…_1795460221` | wipe 9:32.1 in P3, raid dead | 31: P1 Shock Blast 1; P2 Rapid Burst 6, Heat Wave 3 (a healer twice, a ranged twice); P3 Bomb Bot 7, ACU Plasma Ball 4, Water Spray 3, Junk Bot 4, Assault Bot 1, Flames 2 |

63 deaths: Berserk 18, Bomb Bot 11 (9 of them the chased bot), phase 2 Rapid Burst and Heat Wave 11, Water Spray 6, phase
3 Plasma Ball 5, Junk and Assault Bots 5, Flames 4, Shock Blast 3. Hard mode in all three (Flames from the opening,
Emergency Mode at phase 2).

**Stop rules:** one kill of three (2 deaths): not polished. No failure picked three times.

**Verdict on round 11 (short barrage steps over mines): held for its target, on one phase 4.** Only uld1 reached a real
phase 4 (uld2's lasted 12.9 s into Berserk, uld3 died in phase 3). There no ranged or healer barrage leg passed a live
mine (0 of 24; window 19: uld1 17 of 63, uld3 11 of 53), none took a mine hit (9 and 8) and no mine killed anyone on a
barrage leg (5). Melee legs did: 12 of 64, all in the first barrage, where the chassis had moved the 8 yd melee ring
onto two mines of the 7:22 cast and one stack step at 7:29.9 took 9 hits (83k), no death; the ring's radius shifts
(5-8 yd) have no room round them. Beam ticks 0 in all three barrage windows, first phase 4 barrage window deaths 0
(window 19 uld3: 5), phase 2 barrage legs 47 (46). Round 10's check stays: no Water Spray hit in a phase 4 barrage window.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 84.3 | 48.3 | 84.9 | 24.2 | 131.9 | 32.0 | 6:58.7 | 130.1 s, then a 7 s Self Repair round; kill 9:25.7 |
| uld2 | 101.3 | 48.1 | 103.3 | 24.3 | **274.2** | 32.3 | 9:56.7 | 12.9 s, Berserk 10:00.2 |
| uld3 | 95.8 | 48.0 | 95.1 | 24.3 | **295.6**, raid dead | | | |

uld1 is the fastest phase 4 entry yet (window 19: 7:16-7:19). The two wipes lost phase 3: landings of 20/20/8/20/6 points
(uld2) and 12/9/8 (uld3, nine dead in phase 2 first) against uld1's 33/39/5, with fire bots at 4.9 and 7.9 alive on
average and Bomb Bots reaching their target 8 of 11 and 13 of 14 times.

**Built: the user's Q4 (fire bots killed in the phase 3 to 4 handover).** Every window since round 8 had 3-7 kept fire
bots through H3 with no aim at them (window 21: uld1 4, uld2 3) and into phase 4.

- `GetMimironKeptFireBots`' 250 ms fold splits the live ones: kept as before, except while a spent, unselectable ACU
  stands in the room (`NOT_SELECTABLE`, under `ULDUAR_MIMIRON_SPENT_HEALTH_PCT`; traced at 0.18-0.19% through every H3),
  when they go to the new `IsMimironFireBotCullActive` instead. Phases 3 and 4 are unchanged; a survivor into phase 4 is
  kept again.
- `mimiron target guard` also runs while the cull is on, and `MimironSetDpsPriorityTrigger` for non-healers;
  `BuildPriorityList` puts the fire bots after the leftover Bomb, Assault and Junk Bots (uld2 entered H3 with 4 Junk
  Bots and an Assault Bot). The splash guard and the strategy's target exclusions read the kept set, so they lift in H3.

**Built: the user's Q5 (the off-tank tanks the ACU in phase 4).** Untanked, the ACU's Plasma Ball (65647, single
target, range 50,000) rode its top-threat ranged: in eight phase 4s of windows 16-21 its target was a ranged 72-99% of
samples, 29-37 balls on ranged a phase 4, while the off-tank aimed at VX-001 88-99% from his `p4melee` slot.

- `GetMimironPhase4AcuTankFocus`: the first living assist tank (`IsAssistTankOfIndex(bot, 0, true)`, which counts real
  players, so a real off-tank does the job himself) gets the ACU while it is attackable, else the melee focus.
  `MimironPhase4FocusTrigger`/`Action` attack it; `mimiron phase 4 acu tank target guard` (`Role::Tank`) keeps `tank
  assist` off his target; his class `lose aggro` taunt (Growl, Dark Command, Righteous Defense) takes it back. No tank
  ever ran `p4hold`, so he never holds.
- **What moves: nothing.** The main tank keeps `p4tank` and its fire drag, the off-tank his `p4melee` slot on the melee
  arc. The three parts share one point, the ACU's combat reach is 0 (model 28979), so its 5 yd melee range lies within
  the slot's 5 yd tolerance, and the ball has no splash. Only the ball moves, onto him.

**Fixed: a bot mid-cast in fire (round 11's candidate; evidence holds).** uld2's hunters Uldyaj and Uldyau began Revive
Pet (982, 8.8 s) at 0:07.1-0:07.2 on the drop, took six Flames ticks each from 0:13.9 and died at 0:14.9 with no flee
note, while every other bot there dodged (`flames+3 ok`); windows 7, 16, 19 and 21, always roster B. `PlayerbotAI`
yields before the engine while a cast prepares (`PlayerbotAI.cpp:340-418`), so the dodge trigger never runs. Now the
encounter tick (`MimironEncounterTick`, on `MimironTick`'s 250 ms scan) runs `MimironDodgeFlamesTrigger` for every bot
casting with more than `ULDUAR_MIMIRON_FLAMES_CAST_FINISH_MS` (1 s) left and calls `RequestSpellInterrupt` where it
fires, noted `mimiron.castcut`; the bot's next update interrupts and the dodge runs. Real players are skipped.

**Fixed: the flames ladder's fallback landing in fire (round 11's candidate; evidence holds).** 47 `flames+10 fallback`
notes in window 21; 15 of the 32 legs they issued ended within 3.5 yd of a live node (uld2's H1: 6 of 6), and 15 notes
issued no leg at all (uld3's healer Uldzac wrote 12 in 8 s at 1:13-1:21, taking Flames throughout). For a
position flee without `allowFire` (flames, Bomb Bot, siren), `FleeFan`'s fallback now scores every fan bearing at the
full hop, collision-clamped, past the same hard screens (shock, bomb, rocket, barrage, spray lane, holder) and the
backtrack and progress tests: fewest burning nodes, then off mines, then farthest from a node up to 5 yd, then
straightest; it tries them in that order until one issues and notes the bearing taken. `unsafe` now means no bearing
passes. Unit flees (Frost Bomb, rocket, shock) and fire-allowed ones keep the straight fallback.

Reader: `--acutank` (phase 4: the ACU's target by off-tank, main tank or role, the off-tank's aim, Plasma Ball hits and
deaths by victim) and `--fire` (fallbacks and how many legs ended in a burn, casts cut), with tests. Findings doc: the
fire bot cull, the ACU tank, the cast cut, the least-burn fallback, the melee ring's mines.

**Next window should show** (`--firebots`, `--acutank`, `--fire`, `--mines`; `mim12/acu_p4.py`, `fallback.py`):

- H3: aim at fire bots above 0 bot-s (0 in every pull since round 8), 0 fire bots alive at H3's close and at phase 4's
  open, phase 4 Water Spray and siren near 0 (window 19: 1-4 spray hits, 143-256 raid-s), phase 4 shorter for the
  splash it gets back (uld1 130 s).
- Phase 4: the ACU on the off-tank most of the phase (window 21 uld1: 1%, ranged 98%), Plasma Ball on ranged near 0
  (30), the off-tank aiming at the ACU most samples, no ranged death to Plasma Ball (windows 18-19: 9 and 3), and no
  off-tank death to it.
- Opening: `castcut` notes for Revive Pet when fire lands on a reviving hunter, no hunter dead to Flames at 0:14-0:16
  (roster B).
- Fallback legs ending in a burn near 0 (15 of 32), `fallback` notes with a bearing, none repeating without a leg.
- Round 11's: no ranged or healer barrage leg past a mine.

**Not picked.**

- Phase 3 length (uld2 274 s, uld3 296 s) and its Bomb Bots (11; 9 chased victims, bombs reaching their target 21 of
  25): next round's candidate once the cull and the ACU tank are judged.
- Phase 2 Rapid Burst and Heat Wave (uld3 9, a healer and a ranged twice each).
- Melee barrage legs over mines (above): the ring's 5-8 yd shifts leave no room; a short arc cannot clear a mine on
  the ring itself.
- Shock Blast 3, the uld1 melee's two Rapid Burst deaths on an arc spread leg.

**Questions for the user:** none.

**Shared code:** none (Mimiron files and its reader; `MimironTick` now returns whether it scanned, Mimiron-only).

**Review.**

- The least-burn fallback also ran for the Bomb Bot and siren flees, whose hop reaches their clear radius
  (`clearRadius`, 9 and 19 yd) on the straight bearing only. A side bearing at that hop stopped short of the
  siren's 19 yd, or ran along a Bomb Bot's blast line and stayed inside the blast the fan had refused,
  whenever it burned less than the straight leg. Window 21 had 4 `bombbot fallback` and 1 `siren fallback`
  notes, each with 7-11 bearings refused for fire, so the case is live. Radius flees keep the straight leg
  now; only the flames dodge ranks bearings.
- The ranking ignored the fan's two lethal screens, so a flames fallback could trade a straight leg clear
  of a Bomb Bot blast or Rapid Burst for a side one inside it. Bearings clear of both rank first now, ahead
  of burning nodes.
- Checked and holding: the cited evidence (`603_12` Uldyau's Revive Pet from 0:07.1 with 8.86 s to go,
  Flames kill at 0:14.9; 47 `flames+10 fallback` notes, 15 of 32 legs in a burn; uld1's ACU on ranged 98%,
  the off-tank on VX-001 88%). The cull's `NOT_SELECTABLE` key cannot fire in phase 4, where a downed part
  only turns `NON_ATTACKABLE`, and Self Repair lifts the ACU only at phase 4's start, so it holds all of H3.
  One code path: the cut skips real players, `IsAssistTankOfIndex` counts them.
- Left: a bot whose dodge cannot issue (every bearing `unsafe`) gets each cast with over 1 s left cut on
  every 250 ms scan while it stands in fire, a healer too. The reader folds cuts under 1 s apart into one,
  so read the raw `castcut` notes: a run on one bot with no `flames` leg after it means the cut should wait
  for the last dodge to have issued.

## Round 13 (build a88ea2ade, round 12 built)

**Data:** window 22, `raidtest.py report --boss mimiron --raid uld --head a88ea2ade --pulls 10`: one valid pull per
pool, no DC veto inside any. Baselines: windows 16-21. Scripts in the lane scratchpad (`mim13/`: `p3line.py`,
`coreuse.py`, `carrier.py`, `p4pos.py`, `p4dps.py`, `p4bombs.py`, `bombscene.py`, `bombcross.py`, `bombcharge.py`,
`walkins.py`, `acupre.py`, `castcut.py`, `revtime.py`, `pets.py`, `hm.py`; round 10's `parts.py`, round 11's
`deathmech.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-200230-1` | `603_1_…_1795464213` | **kill** 9:45.6, hard mode, no Berserk cast | 7: P3 Bomb Bot 3 (two ranged in one blast at 4:51.4, one of them again at 5:09.2); P4 Frost Bomb 2 (a rogue's Killing Spree at 7:21.3 and a warrior's Intercept at 8:04.9 into a live bomb, 0.9 and 2.1 s before its blast), Rocket Strike 1 (ranged), Hand Pulse 1 (melee 9:04.2) |
| uld2 | `tr-20261123-200230-2` | `603_2_…_1795464213` | wipe 10:18 in P4 at Berserk (10:00.2), parts 21-26% | 31: P2 Rapid Burst 2 (a healer, a melee); P3 Water Spray 3 (a ranged twice, a melee), ACU Plasma Ball 1, Bomb Bot 1; Berserk 24 |
| uld3 | `tr-20261123-200230-3` | `603_3_…_1795464217` | wipe 10:12 in P4 at Berserk (10:00.2), parts 10/10/14% | 31: P2 Rapid Burst 1, Flames 2 (that melee revived, and a healer after a dodge arrived); P3 Water Spray 2, Bomb Bot 1; P4 Hand Pulse 7 (8:05-9:26, six within 15 s of a Frost Bomb); Berserk 18 |

69 deaths: Berserk 42; before it Hand Pulse 8, Bomb Bot 5, Water Spray 5, P2 Rapid Burst 3, Flames 2, Frost Bomb 2,
Rocket Strike 1, P3 ACU Plasma Ball 1. Hard mode in all three: Summon Flames (Initial) at 7.1-7.2 s, Flames from
13.2-15.9 s, Emergency Mode at phase 2.

**Stop rules:** one kill of three, 7 deaths in it: not polished. No failure picked three times (the Frost Bomb is new).

**Verdict on round 12.**

- **Fire bot cull in the 3→4 handover (Q4): held.** H3 aim at fire bots 52/72/97 bot-s (0 since round 8), fire bots
  4/7/4 at H3's open and 0 at its close and at phase 4's open in all three (window 21: 3-7 into phase 4); phase 4
  Water Spray 0 hits, siren 0 raid-s, splash holds 0 (window 19: 1-4 hits, 143-256 raid-s); no aim at a fire bot in
  phase 3. uld1's phase 4 ran 140.8 s at 105k/s with 22.7 alive (window 21's kill: 130.1 s, 113k/s, 25 alive).
- **The off-tank on the ACU (Q5): held, with a leak.** Before Berserk the ACU targeted the off-tank 99/58/81%
  (window 21: 1%), Plasma Ball hit ranged 0/7/6 times (29-37 a phase 4 before), no death to it before Berserk
  (windows 18-19: 9 and 3), the off-tank aimed at the ACU 99-100%. uld2's ranged Uldyap took it back for 18 s
  (8:57-9:15) and for 2-5 s four more times; the off-tank there is the roster B bear.
- **Cast cut in fire: held.** No hunter died at the opening (roster B lost one or both in windows 7, 16, 19 and 21); 66 `castcut` notes,
  10 without a flames leg within 1.5 s. Side effect: roster B's hunters, petless from the pull, lived and kept
  starting Revive Pet: 46 starts, none finished, 175-176 s each (29% of the fight, 25-43% of phases 1-2), the fire
  chains walking to the still caster and the cut ending it. Fixed below.
- **Fire dodge fallback: held.** 7/10/14 `flames` fallbacks, all with a bearing, 3 of 31 legs ending in a burn (window
  21: 15 of 32, 47 notes with 15 issuing no leg); `unsafe` 1 (55).
- Round 11's: no mine kill on a barrage leg; barrage-leg mine hits 0/2/1.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 90.8 | 48.3 | 81.8 | 24.2 | 138.6 | 32.0 | 7:08.8 | 140.8 s at 105k/s, then 13 s of Self Repair rounds; kill 9:45.6 |
| uld2 | 84.9 | 48.1 | 96.8 | 24.3 | **201.1** | 32.3 | 8:20.6 | 99.6 s to Berserk at 86k/s, parts 21-26% |
| uld3 | 83.3 | 48.0 | 93.3 | 23.9 | 137.0 | 31.8 | 7:10.7 | 169.5 s to Berserk at **69k/s**, parts 10-14% |

- **uld2 lost phase 3.** Its first core went down at 5:08.1 while the ACU chased a ranged: the core landed under the
  unit, which was 14 yd away when the core's 12 yd pull-down (64436, 3 s after the use) went out, so the first landing
  came at 5:36.4, ~25 s late, with every add timer behind it (1 miss in 62 uses over windows 14-22). Its landings then
  took 22.8/29.5/27.6 points (uld1 27.5/47.3/7.2, uld3 32.9/31.1/16.7) with three healers and both hunters casting
  Revive Pet 15% of the phase and 28-43% of phase 2 (uld2's phase 2 ran 97 s, 15 s over uld1).
- **uld3 lost phase 4.** It arrived 2 s behind uld1 but dealt 69k/s against 105k/s: 20 alive at the open, then the
  7:59 and 8:58 Frost Bombs split it (below), six dead to Hand Pulse inside those two windows and 1.04M lost there.

**Failure picked: in phase 4 the formation walks bots into the live Frost Bomb.** The 20 s from a phase 4 bomb's spawn
were 39% of twelve phase 4s (windows 16-22) and held 57 of their 97 deaths before Berserk, Hand Pulse 15.8k/s against
8.6k/s outside; the 13 bombs that moved the stack 20 yd or more cost a median 0.49M of raid damage each (up to
0.99M).

- The stack follows the main tank's escape, so slots round VX-001 end up across the bomb. uld3 7:59 (`bombscene.py`):
  bomb 13 yd from VX-001; Uldzaa fled, then his `p4tank` arc spread leg walked him back toward his spot
  17.5 yd from the bomb (8:01.3), the escape fired again (`frostbomb ok +113`, shock refusals) and took him to (2699,
  2574), 46 yd off centre; VX-001 followed to 43 yd. Melee ran the other way: Uldzag's escape to (2752, 2593), then
  `mimiron arc spread action` to its `p4melee` slot across the blast, the escape at 30 yd, the arc spread again, every
  ~280 ms for the whole fuse (11 escape legs). Ranged sat 55-63 yd from VX-001, healers 26-53.
- uld3 8:58: the stack went one way to 34 yd off centre, healers the other to 63-72 yd from it, and three melee walking
  back on arc spread legs died to three Hand Pulses at 9:04.2-9:07.8 at 6-16% health with no healer in range.
- `--bomb`'s new walk-in count gives 40/35/90 non-escape legs a pull into a live phase 4 bomb (full phase 4s of windows 16-21: 19-72;
  phase 2 0-4 in every pull), nearly all `mimiron arc spread action`; escape legs 136/84/144 a phase 4 (phase 2
  6-54). The main tank took 12-22 escape legs a bomb (Uldxaa 22 and 12, Uldzaa 13 and 12).
- Code: `MimironArcSpreadAction::Execute` (`UldActions_Mimiron.cpp:815` at `a88ea2ade`) sends the main tank to his
  anchor slot with no hazard test, and `MimironArcSpreadTrigger` skips the approach for him
  (`UldTriggers_Mimiron.cpp:125`); `GetMimironSlotApproaches` (`UldEncounter_Mimiron.cpp:930-948`) tests a leg against
  fire and mines but not a bomb, whose radius only the endpoints are screened for (`IsMimironSpotBombSafe`, 32 yd).
  In phase 2 VX-001 never moves, so slots stay on the bot's side and the gap never showed.
- Also: the charges and Killing Spree. `mimiron frost bomb guard` holds the walking movers within 38 yd of a live
  bomb, and `mimiron charge guard` holds charges only for a bot already inside one, so a gap-closer from outside lands
  in it: 49 in windows 16-22 (32 in phase 2), 7 killed by the blast, both of uld1's Frost Bomb deaths this window.

**Classification:** bug. The findings doc's frost bomb guard exists because "the generic movers walk bots back onto the
edge, and the flee ping-pongs there for the whole fuse"; the formation and the gap-closers do exactly that.

**Fix** (Mimiron files and reader only, every size and mode, with or without a player):

- `IsMimironLegBombSafe`: a leg is refused when it runs deeper inside `ULDUAR_MIMIRON_FROST_BOMB_STAND_RADIUS` (32)
  of a live bomb than the bot stands, so walking out passes. `GetMimironSlotApproaches` applies it to the direct leg,
  `cross`, both legs of every detour, the over-mines walk and `stranded`; with nothing left it notes `mimiron.approach
  none bomb` and the arc spread stands down until the blast. The main tank's anchor walk takes the same leg test in
  `MimironArcSpreadTrigger`, so he holds where his escape left him, the MK II and the stack with him; his spot stays
  exempt from every other screen.
- `mimiron frost bomb guard` also holds `Family::Charge` (Charge, Intercept, Feral Charge) and `killing spree`.

**Fixed, small and independent: `mimiron revive pet hold`** blocks `revive pet` while the hard-mode encounter is
engaged (`MimironFireFight`). Roster B's hunters have no pet in any Mimiron pull of windows 18-22 and started Revive
Pet 18+18, 1+13, 1+2 and 20+26 times; none finished. Before the engage they still try.

Reader: `--bomb` adds per bomb the walk-ins (accepted legs, any mover but the bomb's own escape, that ran deeper
inside 32 yd than the bot stood) by mover and how far VX-001 moved over the fuse, with a test. Findings doc: "In
phase 4 the formation walked bots through the fuse", the guard's new rows, the anchor's one exception, "A dead pet
stays dead under Firefighter", the `none bomb` note.

**Next window should show** (`--bomb`, `--acutank`, `--firebots`; `mim13/p4bombs.py`, `bombcharge.py`, `revtime.py`):

- Phase 4 `walks into the live bomb` near 0 and no `mimiron arc spread action` among them (40/35/90), escape legs far
  under 136/84/144 a phase 4, the main tank 1-3 escape legs a bomb (12-22), `none bomb` notes during fuses.
- VX-001 moved over a fuse at most ~25 yd (31 twice this window), no stack past ~35 yd off centre after a bomb (43).
- In the 20 s after a phase 4 bomb: Hand Pulse near the outside rate (15.8k/s against 8.6k/s), deaths well under
  this window's 6 (uld3), and a median loss well under 0.49M for a bomb that moves the stack.
- No gap-closer into a live bomb (`bombcharge.py`; 49 in windows 16-22) and no Frost Bomb death.
- Roster B hunters: no Revive Pet after the engage, `mimiron revive pet hold` veto rows, their Auto Shot and Steady
  Shot back (uld2: 175 s each on Revive Pet), uld2's phase 2 near 82-90 s.
- Round 12's checks hold: fire bots 0 at phase 4's open, the ACU on the off-tank, no opening hunter death.

**Not picked.**

- uld2's missed core (1 in 62 uses): a use while the ACU flies to a ranged target, which a stationary-unit gate on
  `IsMimironCoreUseReady` would catch at the cost of a later use; next if it repeats.
- The ACU leaking to ranged in uld2 (31% of its phase 4 before Berserk): the bear off-tank lost it for 18 s.
- Bomb Bots 5 (uld1's blast took two ranged at once), Water Spray 5, phase 2 Rapid Burst 3 and Flames 2.
- The raid still splits round a phase 4 bomb on the first escape: everyone flees straight away from it while the
  stack goes with the main tank. If deaths in bomb windows stay up once the walk-ins are gone, a plan question:
  bias every escape toward the main tank's side of the bomb.

**Questions for the user:** none.

**Shared code:** none (Mimiron files and its reader).

**Review.**

- Checked and holding: `--bomb` reproduces the phase 4 walk-ins 40/35/90, 140 of them `mimiron arc spread action`
  and 59 of those the main tank's (Uldxaa 23, Uldyaa 20, Uldzaa 16). uld3's 7:59 bomb: Uldzaa's arc spread leg ran from
  34 yd to his spot 17.3 yd off the bomb and alternated with the escape every ~270 ms from 8:05.8 to 8:09.0, the leg
  the trigger now refuses. uld1's Killing Spree (37 → 26 yd) and Intercept (34 → 24) began inside the guard's 38 yd,
  so `Family::Charge` and `killing spree` cover both deaths. uld2's hunters cast Revive Pet 46 times, `castcut 982`
  cut it, and no pet of theirs appears in the trace. Normal mode and 10-man run the same code (no bomb, so
  `hazards.bombs` is empty); a real player changes nothing. The pet hold keys on the config toggle like every
  Firefighter gate, so a normal-mode pull with the toggle on also holds Revive Pet (findings doc, "Firefighter").
- The next window's `walks into the live bomb` cannot reach 0: the fix leaves `combat formation move` (19 in
  window 22, 34 → 29-32 yd, the unstacker the guard leaves alone) and reach legs starting past the guard's 38 yd (6:
  `reach spell` 40 → 24, `reach party member to heal` 43 → 28, `reach melee`, the core carrier). Judge the fix by
  `mimiron arc spread action` walk-ins near 0 and the main tank's 1-3 escapes a bomb.
- `none bomb` cannot be counted: `NoteDerived` writes a `mimiron.approach` value only when it differs from the bot's
  last one, and a direct leg writes none, so most bots log it once a pull. The main tank's anchor hold writes no
  note at all. Read the hold from the walk-ins.
- Removed the fixture comment the round added to `test_mimiron.py` (no-comments rule).

## Round 14 (build 02de71ee6, round 13 built)

**Data:** window 24a, `raidtest.py report --boss mimiron --raid uld --head 02de71ee6 --pulls 10`: one valid pull per
pool, no DC veto inside any. Baselines: windows 16-22 (`mim13/traces.txt`). Scripts in the lane scratchpad (`mim14/`:
`mtesc.py`, `p2storm.py`, `bursts.py`, `burstcasts.py`, `p2cone.py`, `offslot.py`, `postbarrage.py`, `rhscene.py`,
`approach_replay.py`, `replay_batch.py`, `subst_replay.py`, `bombleg_replay.py`, `wedgefire.py`, `pulses.py`,
`healrange.py`, `track.py`, `revcasts.py`, `clock.py`, `alive.py`; round 13's `bombcharge.py`, `p4bombs.py`,
`walkins.py`, `revtime.py`, `hm.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-213557-1` | `603_1_…_1795469817` | wipe 6:19.3 in P3, raid dead | 32: P1 Napalm Shell 1; P2 Rapid Burst 9, Heat Wave 4, Flames 4 (three ranged in 0.1 s at 3:26.5, at 4-36% walking fire dodges); P3 (11 alive, one healer) Bomb Bot 4, Junk Bot 4, Assault Bot 3, ACU Plasma Ball 2, Water Spray 1 |
| uld2 | `tr-20261123-213557-2` | `603_2_…_1795469819` | **kill** 10:16.3, hard mode | 5: Flames 2 (two ranged at 6-8% walking the second barrage dodge on P2's last second, 3:58.6-3:59.6); P3 Bomb Bot 1; P4 Hand Pulse 2 (a battle-rezzed ranged at 36%, a melee after three straight pulses on the melee) |
| uld3 | `tr-20261123-213557-3` | `603_3_…_1795469820` | **kill** 9:34.5, hard mode, no Berserk cast | 5: P2 Heat Wave 1, Rapid Burst 1 (one ranged, revived between); P4 Hand Pulse 3 (two melee on one Shock Blast escape point at 8:51.4, one of them again at 8:58.8) |

42 deaths: phase 2 lost on healing 21 (uld1 17, uld2 2, uld3 2) and uld1's phase 3 after it 14, P4 Hand Pulse 5, Bomb
Bot 1, Napalm Shell 1. Hard mode in all three: Summon Flames (Initial) at 7.1 s, Flames from 8.2-16.2 s, Emergency Mode
at phase 2. The first window with two Mimiron kills.

**Stop rules:** two kills of three, 5 deaths in each: not polished. No failure picked three times (the phase 2 pile is
new).

**Verdict on round 13.**

- **Walks into a live phase 4 bomb: held.** Non-escape walk-ins 0/2/10 (uld2) and 6/1 (uld3) a bomb, against 40/35/90 a
  pull; `mimiron arc spread action` 1 and 1 (window 22: 140, 59 of them the main tank's). The 10 at uld2's 9:54.8 bomb
  are all the Laser Barrage dodge's plain-step fallback; the rest `reach party member to heal` 3 and `combat formation
  move` 4, as the review expected. Gap-closers into a live bomb 1 (an Intercept from 40 yd, outside the guard's 38,
  landing at 29; lived) against 10 in window 22; no Frost Bomb death (2).
- **The main tank's anchor hold: held.** 1/1/1 and 1/2 escape legs a phase 4 bomb (12-22).
- **VX-001 over a fuse: mostly held.** 4/34/0 and 12/22 yd (window 22: 14/31/6, 10/23, 1/31/23). uld2's 9:09.6 bomb, 13
  yd off VX-001, took the stack 21 → 42 yd off centre on the main tank's single escape and cost 0.94M.
- **Bomb windows:** no death in the 20 s after a phase 4 bomb (window 22: 6); all five phase 4 deaths fell outside them.
  Hand Pulse there still 19.7k/s against 12.6k/s outside.
- **Revive Pet: held while engaged, not in the handovers.** No start in P1, P2 or P4 and 35 hold vetoes, but roster B's
  hunters started it 9 times, at 0:00.1 before the first phase latch (2), Z1 (2, cut by fire), Z2 (2), H1 (1) and H2
  (2): 33 s (Uldyau) and 59 s (Uldyaj) on it against 175 s each; none finished. `MimironFireFight` needs a construct in
  combat, and none is in a handover. Fixed below. uld2's phase 2 ran 91.3 s (96.8).
- Round 12's hold: fire bots 0 at phase 4's open in both (the H3 cull took 7 and 4), the ACU on the off-tank 78% in both,
  Plasma Ball on ranged 3 and 4, no hunter death at the opening.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 84.9 | 48.2 | **119.9**, 17 dead | 24.2 | 88.7, raid dead (11 alive, one healer, at its open) | | | |
| uld2 | 84.3 | 47.9 | 91.3 | 24.4 | 149.5 | 32.0 | 7:22.9 | 155.3 s at 95k/s, 22 alive; Berserk cast at 10:00.2 in the Self Repair rounds (P4 ended 9:58.2), hit nobody; kill 10:16.3 |
| uld3 | 84.3 | 48.2 | 92.2 | 24.4 | 120.4 | 32.2 | **6:55.1** | 138.8 s at 105k/s, 25 alive; kill 9:34.5 |

uld3's is the fastest phase 4 entry yet (window 21's uld1: 6:58.7). uld2 had 4 s to spare: phase 3 ran 29 s over uld3's.

**Why uld1 wiped at 6:23: the ranged and healers piled in one Rapid Burst cone after the first barrage.**

- At Spinning Up (2:56.8) the wedge re-aimed 0° → 176°, onto the phase 1 field west (14 of 32 nodes inside it; window
  22-24a re-aimed to 132-176° in five of six phase 2s). The ranged and healers, standing at 300-60°, ran the `ahead`
  exit clockwise and stopped on the first clean bearing past the band edge: 12 of 14 at 222-244° by 3:04.8, most within
  ±2° in two rows (18 and 24 yd).
- Nothing spread them. At 3:12 (beams off) 8 of their 14 slots burned and 13 of 14 direct legs crossed 2-12 nodes
  (`approach_replay.py`); `GetMimironSlotApproaches` returns nothing under `ULDUAR_MIMIRON_SLOT_STRANDED_DISTANCE` (30)
  when fire refuses every leg, and writes no note. The three bots past 30 yd took `stranded` least-burn legs into the
  fire and the barrage `refuge` walked them back every ~0.5 s: 56 `arc spread <-> p3wx2 laser barrage` flips (uld2 5,
  uld3 3).
- The Frost Bomb (3:14.6, 31 yd from the pile) sent nine of them to one point (2731-2735, 2550-2554), and from 3:17 to
  the blast they wrote `none bomb`. The bomb rule held none of them alone: at 3:19 no off-slot ranged or healer had a
  fire-clean leg (`bombleg_replay.py`), so round 13 is not implicated; `none bomb` is written whenever the direct leg
  fails the bomb test, fire or not. The fire dodges at 3:22.5-3:23.6 then moved the pile as one, to (2723-2726,
  2546-2549).
- Cone-mates of a ranged or healer (others inside its 60° cone off VX-001, 2 s samples) ran 8.0-9.6 from 3:04.8 to
  3:13 and 6.9-8.3 to 3:24, against a phase 2 mean of 3.5-5.0 in every other pull of windows 19-24a. The first burst after the beams (3:11.4) hit 12 ranged and healers
  plus a tank for 100k, the 3:24.0 one 11 of them for 100k; Heat Waves at 3:21.5 and 3:26.5 then killed three ranged in
  fire at 3:26.5 and the healers fell to the next bursts (3:27.1, 3:29.6, 3:38.4, 3:40.7). Phase 2 ran 120 s with 17
  dead, and phase 3 opened with 11 alive and one healer.
- uld2 had the same re-aim (174°) with 11 nodes in it, but only 2 of 14 ranged and healers had no clean leg and they
  were on their slots by 3:08: 0 phase 2 deaths before its last second.

**Classification: plan change.** Every rule did what it intends: the barrage forces the wedge into the 117-126° safe
sector, the slot approach never walks a bot through fire, the refuge stops a bot on the first clean bearing. Getting the
ranged off a burning wedge needs a new position rule: Q6.

**Fixed, small and independent: `mimiron revive pet hold` covers the whole fight.** It now keys on
`MimironFirefighterLive` (the toggle and `BossStateGateLive(ULD_BOSS_MIMIRON)`, boss in progress) instead of
`MimironFireFight` (a construct in combat), so the opening and every handover hold too. One code path: the block runs in
bot engines only, 10 and 25 alike; as before, a normal-mode pull with the toggle on holds it as well.

Findings doc: the pet hold's new scope, the burning re-aimed wedge as an open item under "A burning band edge", and the
`none bomb` caveat in the trace key table.

**Next window should show** (`mim14/revcasts.py`, `mtesc.py`, `postbarrage.py`, `p2cone.py`; `--bomb`):

- No `revive pet` cast by roster B's hunters from the pull to its end, Z and H spans included (window 24a: 9), and
  `mimiron revive pet hold` vetoes in those spans.
- Round 13's checks still: phase 4 `mimiron arc spread action` walk-ins near 0, the main tank 1-2 escape legs a bomb, no
  Frost Bomb death.
- The phase 2 pile is untouched until Q6 is answered: expect cone-mates after a barrage of 4-6, and a pile like uld1's
  whenever the re-aimed wedge burns.

**Not picked.**

- P4 Hand Pulse 5, both kills: streaks of three pulses on the melee sector. uld3's two melee stood on one Shock Blast
  escape point 20 yd out, (2766, 2589), healers 29-46 yd off, and took 7-8k a pulse against 3.1k of healing between
  them; uld2's melee had healers 26-56 yd off and 1.6k of healing in its last 5 s. Next candidate: healer reach to the melee after a phase 4
  Shock Blast escape.
- uld2's 9:09.6 bomb moving the stack 34 yd; Bomb Bot 1; uld1's phase 3 deaths (11 alive at its open).

**Questions for the user.**

- **Q6 (plan change): where ranged stand when the barrage re-aims the wedge onto fire.** The re-aimed wedge stays put
  for the rest of phase 2, usually on the phase 1 field west. When its slots burn, the ranged and healers pile at the
  band edge in one burst cone and every dodge moves the pile, which lost uld1 its phase 2 (17 dead). Options: (a) once
  the beams stop, re-aim the wedge to the 120° whose slots hold the fewest burning nodes, ties nearest the current
  centreline, the handover band's pick: uld1 would have taken 285-300° (0 nodes, 52-67° from the pile); (b) keep the
  wedge and give a bot with no approach the nearest clean spot on its own bearing slice. Recommendation: (a). It reuses
  a tested pick and walks the pile ~20 yd, against a walk inside the post-barrage storm (Heat Wave, Rocket Strike and
  the Frost Bomb within 0.5-4 s) and fire chains drawn toward a second sector.

**Shared code:** none (Mimiron definition, findings doc, this log).

**Review.**

- Checked and holding: uld2's hunters started Revive Pet 9 times, none in P1, P2 or P4, all 35 hold vetoes in P1-P3,
  and no pet of either appears in the trace. The core sets Mimiron `IN_PROGRESS` in his `JustEngagedWith` and back to
  `NOT_STARTED` through `_Reset` on the evade, so the new gate covers the opening (both 0:00.1 starts follow the
  trace's `pull engage` row) and every handover, and lifts on a wipe, leaving the time between pulls to revive. Same
  predicate at 10 and 25; the block runs only in bot engines, so a real player changes nothing.
- The phase 2 pile reproduces: Spinning Up 2:56.8, `reaim 176` 2:56.9, the 3:12 burst on 9 ranged and 3 healers (a
  tank from 3:14), the 3:25.5 one on 8 and 3, 17 phase 2 deaths. `GetMimironWedgeCentreline` re-aims on the barrage
  only, never on fire, so Q6 is a new position rule: plan change holds.
- Fixed: the start count (7 → 9, the two at 0:00.1 were left out). Findings doc: a `none bomb` note can be followed by
  a `stranded` leg from the same call (`GetMimironSlotApproaches` writes the note before the stranded fallback; window
  24a: 2 in uld1 and 2 in uld3 within 1.5 s), and the 33-59 s are a hunter's whole pull, opening included.

## Round 15 (build 02de71ee6 again, round 14 merged on Custom as 2a2f7c3bb)

**Data:** window 24a, round 14's pulls and table: uld1 wipe 6:19.3 in P3 (32: P1 Napalm Shell 1; P2 Rapid Burst 9,
Heat Wave 4, Flames 4; P3 Bomb Bot 4, Junk Bot 4, Assault Bot 3, ACU Plasma Ball 2, Water Spray 1), uld2 kill 10:16.3
(5: P2 Flames 2; P3 Bomb Bot 1; P4 Hand Pulse 2), uld3 kill 9:34.5 (5: P2 Heat Wave 1, Rapid Burst 1; P4 Hand Pulse
3). Targeted round on phase 4 Hand Pulse, the top killer left in the kills; rates over the 21 phase 4s of windows
16-24a (`mim13/traces.txt` plus window 24a). Scripts in the lane scratchpad (`mim15/`: `healers.py`, `rows.py`,
`p4pulse.py`, `p4deaths.py`, `escrange.py`, `healslots.py`, `healhits.py`, `mana.py`).

**Stop rules:** two kills of three, 5 deaths each: not polished. Hand Pulse is picked for the first time.

**Verdict on round 14:** pending. Window 24a ran round 13's build; the next window judges round 14's Revive Pet hold
by its own entry's checks.

**The five Hand Pulse deaths** (`p4deaths.py`, `healers.py`):

- uld3 8:51.4, Uldzaj and Uldzax (melee). The MK II began Shock Blast at 8:47.9; both stood on bearing 74-75° off
  VX-001 (2760, 2570) and escaped straight out to one point 20 yd away, (2766, 2589). The healers stood 24-28 yd off
  VX-001 at 276-347°, 31, 37, 42 and 47 yd from them; the two priests (31 and 42) were at 0-3% mana, so the shaman at
  37 yd was the only healer with mana in reach, and it Chain Healed a lower melee at the chassis. Pulses at 8:47.8,
  8:49.6 and 8:51.4 hit the melee 7-8k each against 3.1k healed; the druid's Nourish on Uldzax (8:49.2) started at
  ~40 yd as he walked out and landed nothing, and `reach party member to heal` first fired at 8:50.1-8:50.6.
- uld3 8:58.8, Uldzaj again (Reincarnation at 8:51.7), back at the chassis, healers 31-33 yd off: in reach, two of
  four dry; three pulses.
- uld2 9:32.2, Uldyai (melee) at the chassis: three healers 29-35 yd off, but two were still walking back from 50-75
  yd after the 9:09.6 bomb split and the disc priest was at 0-4% mana; three pulses.
- uld2 8:46.4, Uldyau (ranged), battle-rezzed at 36%: one pulse.

**Why the healers did not reach them: the escape walks melee out of the outer row's reach.**

- Who Hand Pulse picks: `SelectTargetFromPlayerList(80.0f)` (`boss_mimiron.cpp:1430`), uniformly random; 43% of phase
  4 pulses land on the melee sector, and three in a row come up. Nothing to fix.
- The escape point: `MimironShockBlastAction` flees the MK II to 20 yd (`SHOCK_BLAST_SAFE_DIST` + `SHOCK_FLEE_MARGIN`),
  the fan's first bearing straight away, so melee on one bearing share a point. In phase 4 the MK II is the chassis
  and `p4melee` sits opposite the wedge, so straight away is away from the healers. A shared point costs nothing
  extra: the 60° cone already spans the sector.
- Healer positions: `hmwedge` fills in group order (`DeriveMimironSpreadSlot`, `UldEncounter_Mimiron.cpp:2769-2820`),
  which lists the latest-joined first, so the healers take the last indices: the outer 24 yd row in all six phase 4s
  checked (`healslots.py`, median 24-26 yd), in a ~70° arc (quartiles 57-91°), so a pulse that hits a healer hits 1.85
  of them (three or four in 98 of 479, `healhits.py`). From 24 yd on the wedge to 20 yd opposite is 38-44 yd.
- Healing then: past `Playerbots.HealDistance` (38.5 between the two bots' edges, `GetDistance2d`, so 41.5 yd centre
  to centre) `PartyMemberToHeal` scores a member 30 points healthier (shared), and the arc spread at `ACTION_RAID`
  keeps healers within 5 yd of their slots, above every heal and `reach party member to heal`.
- Rates: 541 melee escapes, 3.19 healers with mana each, 1.50 of them in heal reach, 105 escapes with none
  (`escrange.py`); a melee hit by a pulse inside a Shock Blast window had 1.57 healers with mana in reach against
  2.55 outside (`p4pulse.py`). 15 of 37 melee Hand Pulse deaths before Berserk came within 6 s of the victim's own
  escape, in about a fifth of phase 4's time.
- Replay: each healer moved to 18 yd on its own bearing puts all 3.19 in reach (2 of 541 escapes unreached), the
  nearest 34.7 → 27.5 yd. From the 18 yd row to 20 yd anywhere in the `p4melee` sector is 38 yd at most.

**Classification: plan change.** Every node does what it intends: the escape clears the blast, the wedge fills its
rows, the arc spread holds the slots. Keeping melee in reach after an escape needs a new rule for who stands where: Q7.

**Fix:** none. Reader: `--pulse`, per phase 4: Hand Pulses and healers hit per pulse that hit one; per Shock Blast,
melee escapes with the healers with mana in heal reach 3 s after the cast; Hand Pulse deaths split by an own escape
in the 6 s before. Window 24a reads uld2 1.09 in reach, 11 of 44 escapes with none; uld3 1.91, 1 of 34. Findings
doc: the open item under "Rapid Burst and Hand Pulse are 60° cones".

**Next window should show** (`--pulse`): no change in phase 4 (no strategy change): 1.1-1.9 healers in reach of an
escaped melee, up to a quarter of escapes with none, until Q7 is answered and built; then ~3 in reach, none
unreached, and a healer-hitting pulse hitting at most 2.

**Not picked.**

- Healer mana: healers under 10% for 26% (uld3) and 22% (uld2) of phase 4's healer time; the disc priest ran dry first
  in both (from ~5:30 and ~4:00). Shared class code.
- uld2's 9:09.6 bomb split: two healers 50-75 yd off for ~20 s, walking back on `detour +65` legs whose waypoint sat
  ~94 yd off the room centre (`0.5 · d / cos 65°` on an 86 yd leg, `GetMimironSlotApproaches`); nothing bounds a
  detour waypoint to the room. Next if it repeats.

**Questions for the user.**

- **Q7 (plan change): healers on the inner row of the phase 4 wedge.** Healers take the wedge's outer row by group
  order, and a melee Shock Blast escape lands 38-44 yd from them centre to centre, against a heal reach of 41.5: 1.50
  of 3.19 healers in reach, 105 of 541 escapes with none, 15 of 37 melee Hand Pulse deaths after one. Options: (a) in phase 4 healers take the
  inner row (18 yd off VX-001), spread across it, ranged DPS behind: every escape point is then within 38 yd of every
  healer (replay 3.19 of 3.19), and with four healers 40° apart a pulse hits at most two (1.85, three or four in 98 of
  479); (b) the melee's phase 4 escape bends round the MK II toward the wedge: at most ~66° of bearing for an 18 yd
  walk inside the 4 s cast (12 today), still 42-44 yd from the far flank's healers; (c) keep. Recommendation: (a),
  phase 4 only: phase 2 melee never escape and stand within 33 yd of the outer row already.

**Shared code:** none (findings doc, reader and its test, this log).

**Review.**

- Checked and holding: `boss_mimiron.cpp:1430` (uniform pick, a pulse every 1.75 s alternating arms, so the 400 ms
  grouping never merges two casts), the escape to 18 + 2 yd off the MK II, `hmwedge`'s group-order fill
  (`Group::LinkMember` inserts first), the `ACTION_RAID` arc spread with its 5 yd tolerance. No strategy change, so
  nothing differs at 10 or 25, normal or hard mode, or with a real player. Plan change holds.
- Fixed: heal reach. `PartyMemberToHeal` compares `GetDistance2d`, which takes both bots' 1.5 combat reach off, so its
  38.5 is 41.5 yd centre to centre; `--pulse` and `escrange.py` compared centres to 38.5. Re-read: 541 escapes 1.02 →
  1.50 in reach, none 208 → 105; window 24a uld2 0.77 → 1.09 (none 18 → 11), uld3 1.35 → 1.91 (none 9 → 1);
  `p4pulse.py` at 41.5: 1.57 in a Shock Blast window against 2.55 outside. Smaller than the round read, still a
  fifth of escapes with none; the inner row replay stays 3.19 of 3.19.

**User answers (2026-11-24).**

- **Q6: yes, (a).** When the Laser Barrage moves the phase 2 wedge onto fire, move the wedge once the beams stop to
  the 120° arc with the fewest fire nodes.
- **Q7: yes, (a), phase 4 only.** Healers take the front row (18 yd) of the phase 4 wedge, so they reach melee after a
  Shock Blast escape.

## Round 16 (Custom 6486414fc, rounds 14 and 15 merged)

**Data:** nothing new. Rounds 14 (Revive Pet held in the handovers) and 15 (reader `--pulse` only) are merged but no
window has pulled them; the newest Mimiron traces are still window 24a's (`603_1/2/3_…_17954698xx`, build `02de71ee6`:
uld2 kill 10:16 with 5 deaths, uld3 kill 9:35 with 5, uld1 wipe 6:23 with 32). Stop rules, verdict and ranking skipped;
this round builds the user's Q6 and Q7. Scripts in the lane scratchpad (`mim16/`: `wedgepick.py`, `pickcount.py`,
`p4index.py`).

**Built: Q6, the phase 2 wedge leaves fire once the beams stop.**

- `SettleMimironWedgeOffFire` (`UldEncounter_Mimiron.cpp`), from `GetMimironWedgeCentreline` while no barrage window
  is up: once per re-aim (`wedgeSettledAimMs` against `wedgeAimedMs`, per instance, so raid-wide), at least
  `ULDUAR_MIMIRON_BARRAGE_FIRE_SECONDS` (10 s) after it, so a gap between Spinning Up's channel and the barrage aura
  cannot pass for beams off, and only in phase 2 (`IsMimironPhase2`). Phase 4's wedge keeps the barrage re-aim alone.
- It counts burning nodes (`hazards.flames`) within `ULDUAR_MIMIRON_FLAMES_RADIUS` (5) of the hmwedge footprint (rows
  18 yd to the outer row off VX-001, ±60°) at 24 bearings and the current one; fewest wins, ties nearest the current
  centreline. The wedge moves when the current holds more than `ULDUAR_MIMIRON_WEDGE_FIRE_LIMIT` (3) and the pick at
  least `ULDUAR_MIMIRON_WEDGE_FIRE_MARGIN` (2) fewer: the user's "onto fire", without a whole-back-line walk for one
  or two nodes. The `p2melee` sector and the Rapid Burst group sectors follow the centreline as before.
- `mimiron.wedge` notes `fire N a>b` (moved to N) or `keep N a>b`, `a` the old centreline's burning nodes, `b` the best.
- Replay (`wedgepick.py`, every living node counted, windows 13-24a): every phase 2 barrage re-aimed (39); the re-aimed
  wedge held 0-23 nodes, and the rule moves 29 of 39, median turn 102°, max 168°. Window 24a: uld1 176° 14 → 285° 1
  (turn 109) and 260° 23 → 30° 0; uld2 174° 9 → 135° 2 (39) and 258° 16 → 0° 0 (beams ended with phase 2); uld3 159°
  4 → 315° 0 (156), 247° 1 kept.

**Built: Q7, healers on the phase 4 wedge's front row.** `MimironPhase4WedgeIndex`, in `DeriveMimironSpreadSlot`'s
`hmwedge` branch in phase 4 only: the first k living healers in group order take front-row slots ⌊(i + ½)·n / k⌋ of
its n, ranged DPS the rest in group order, front-row gaps first. Slot positions are unchanged, so the wedge's shape,
range and substitutes are as before; only who stands where moves. Checked over 2-17 members and 1-6 healers
(`p4index.py`): always a permutation, healers all at 18 yd; 25-man four healers 40° apart with 14 in the wedge, 34°
with 15-16; 10-man two healers 60-72° apart (5-6 in the wedge). A real healer keeps his slot index, empty wherever he stands. Phase 2 and
normal mode keep plain group order. The rows formula moved into `MimironRangedWedgeRows`, shared by `p3wedge` and
`hmwedge` unchanged.

**Reader.** `--wedge` (new): per phase 2 barrage the re-aim, the settle note, live Flames under the wedge it left and the
one it took at the settle and 10 s later, and ranged/healer cone-mates, Flames and deaths in the 25 s after the beams.
`--pulse` adds healers' median distance off VX-001, escaped melee's nearest and mean distance to healers with mana, and
Hand Pulse damage against effective healing, phase-wide and on escaped melee in the 6 s from the cast. Tests for both.
Window 24a reads:

| Pull | `--wedge` (re-aim: live Flames at the beams' end → +10 s; cone-mates; rh Flames; rh dead) | `--pulse` (healers off VX-001; nearest healer of an escaped melee; in reach; none; pulse on them / healed) |
|---|---|---|
| uld1 | 176: 14 → 17, 6.3, 112k, 6; 260: 23 → 26, 3.4, 14k, 1 | no phase 4 |
| uld2 | 174: 9 → 13, 5.0, 63k, 0; 258: 16, 2.6, 0, 0 | 24.8 yd; 34.3 yd; 1.09; 11 of 44; 132k / 169k |
| uld3 | 159: 4 → 10, 4.2, 42k, 1; 247: 1, 3.7, 0, 0 | 24.4 yd; 36.7 yd; 1.91; 1 of 34; 245k / 215k |

Findings doc: both open items became rules ("Once the beams stop, a phase 2 re-aim leaves fire" under "Phase 3 wants a
wedge", "In phase 4 healers take the wedge's front row" under the 60° cones), the `wedge` note values and the reader's
counting.

**Next window should show** (`--wedge`, `--pulse`, `--spin`, `--flips`):

- Q6: a `fire` or `keep` note 10-15 s after each phase 2 Spinning Up, about three in four of them `fire`; live Flames
  under the taken wedge at the settle near 0-3 (re-aimed 4-23); ranged/healer cone-mates in the 25 s after under ~4
  (uld1 6.3) and no pile like uld1's (6 dead). The cost to watch: the walk in the post-barrage storm, so Flames on
  ranged/healers and their deaths in those 25 s, and `--spin`'s 15 s after (healed against taken, healers moving), no
  worse than window 24a; no new `arc spread` A-B-A with the fire dodge or `reach party member to heal`.
- Q7: healers off VX-001 median ~18-20 yd in phase 4 (24.4-24.8); an escaped melee's nearest healer with mana well under
  41.5 (34.3-36.7), ~3 in heal reach (1.09/1.91) and none unreached near 0 (11 of 44, 1 of 34); a healer-hitting pulse
  hitting at most 2 healers in most pulses (3 in 7 and 11 now); Hand Pulse on escaped melee below the healing they get,
  and no melee Hand Pulse death after its own escape (uld3: 2). Watch healer mine hits in phase 4: the front row lies 3
  yd outside the 15 yd mine circle.
- Round 14's checks still (no `revive pet` from roster B's hunters at any point of the pull).

**Questions for the user:** none.

**Shared code:** none (Mimiron encounter, findings doc, reader and its test, this log).

**Review.**

- Checked and holding: a 24-bearing replay at each window 24a beams' end reproduces every pick above. The settle runs
  once per re-aim per instance, with the beams off and 10 s after the aim, in phase 2 and hard mode only (no wedge or
  Flames otherwise); 10 and 25 share the footprint (one 18 yd row up to 6 members). Only bot engines call it, so a real
  player changes nothing. `MimironPhase4WedgeIndex` always yields a permutation (healer slots n/k ≥ 1 apart); `IsHeal`
  reads a real player's spec, so a real healer keeps a front-row slot nobody fills. The rows refactor is identical; no
  comments.
- Fixed: `DeriveMimironSpreadSlot`'s ranged count uses `IsMimironWedgeMember`, the predicate
  `MimironPhase4WedgeIndex` recounts with, so the two cannot drift apart.
- Watch: uld3's 159° re-aim held 4 nodes and the rule turns it 156° to 315° (0), though 150° held 3: it takes the
  fewest, not the nearest bearing under the limit, as the answer reads.
- Watch: the phase 4 front row sits at `ULDUAR_MIMIRON_SHOCK_BLAST_SAFE_DIST` (18) off VX-001 and a bot holds its slot
  within 5 yd, so front-row members flee Shock Blast. Window 24a: 12 and 16 ranged DPS inside 18 yd of the MK II at
  the casts (uld2 5 casts, uld3 4) and 19 and 18 ranged escape legs, against 1 and 1 healers and 2 and 1 legs. Healers
  now inherit that. The escape ends 20 yd out, at most 40 yd from any melee escape point, so reach holds; the cost is
  healer casts lost in the cast window. Next window: healer `shock` legs per cast. If they climb and Hand Pulse on
  escaped melee does not fall, the question is a 20 yd phase 4 front row (plan change).

## Round 17 (build 3ce456519, rounds 14 and 16 built)

**Data:** window 25, `raidtest.py report --boss mimiron --raid uld --head 3ce456519 --pulls 10`: one valid pull per pool,
no DC veto inside any. Baselines: window 24a (`603_1/2/3_…_17954698xx`) and windows 21-22 for phase 4. Scripts in the lane
scratchpad (`mim17/`: `pets.py`, `petend.py`, `shockheal.py`, `row20.py`, `p4time.py`, `p4roles.py`, `p4heal.py`,
`p4mines.py`, `arclegs.py`, `microlegs.py`, `minepingpong.py`, `minedist.py`, `minestand.py`, `minecost.py`,
`minehitdist.py`, `healwin.py`, `mtrack.py`, `movers.py`, `acutgt.py`, `drinks.py`; round 14's `revcasts.py`, `alive.py`,
`clock.py`; round 15's `p4deaths.py`, `mana.py`; round 9's `bombaim.py`; round 10's `spraybar.py`; round 13's `hm.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261124-104504-15` | `603_15_…_1795517146` | **kill** 9:49.9, hard mode, no Berserk cast | 5: P1 Napalm Shell 1; P3 Bomb Bot 1 (chased ranged); P4 Hand Pulse 2 (a healer at 9% mana on a flames leg, a ranged after its own Shock Blast escape), Flames 1 |
| uld2 | `tr-20261124-104203-13` | `603_13_…_1795516964` | **kill** 9:21.7, hard mode, no Berserk cast | 7: H3 Water Spray 1 (melee); P4 mine 1 (a healer on a barrage leg), Frost Bomb 1, Hand Pulse 3 (three melee in one pulse at 8:54.1); P3b Hand Pulse 1 (healer) |
| uld3 | `tr-20261124-104223-14` | `603_14_…_1795516984` | wipe 10:05.3 in P4 at Berserk (10:00.3), parts 14/15/18% | 31: P3 Bomb Bot 2 (chased ranged), Water Spray 2 (the resto shaman, twice); P4 Hand Pulse 15, ACU Plasma Ball 3 (a ranged; the off-tank twice with no healer left), mines 3, Flames 2; Berserk 4 |

43 deaths, 39 before Berserk: Hand Pulse 21, mines 4, ACU Plasma Ball 3, Bomb Bot 3, Water Spray 3, Flames 3, Frost Bomb 1,
Napalm Shell 1. Hard mode in all three: Summon Flames (Initial) at 7.1-7.2 s, Flames from 18-25 s, Emergency Mode at phase 2.
Phase 2 lost nobody in any pull, a first.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 86.8 | 48.2 | 97.5 | 24.2 | 142.6 | 32.1 | 7:24.7 | 130.8 s at 113k/s, 25 alive; kill 9:49.9 |
| uld2 | 89.3 | 48.2 | 85.8 | 24.3 | 114.7 | 32.1 | 6:47.6 | 133.9 s at 109k/s, 25 alive; kill 9:21.7 |
| uld3 | 86.3 | 48.0 | 82.5 | 24.3 | 142.5 | 31.9 | 7:08.9 | 171 s to Berserk at **59k/s**, 24 alive, three healers |

**Stop rules:** two kills of three (5 and 7 deaths): not polished. No failure picked three times (the mine trigger is new).

**Verdict on round 14 (Revive Pet held all fight): held.** No `revive pet` cast in any pull, Z and H spans included (window
24a: 9 starts). The hold vetoed it 0/4/7 times, every one after a pet died mid-fight: uld2 Uldyaj's Wolf gone at 8:42.5 at
35% (P4, P3b, H4), uld3 Uldzak's Spider gone with him at 4:51.6 (one veto at 4:59.2, 0.2 s after his Call Pet brought a new
one) and that one gone at 7:47.3 at 12% (six in P4).

**The hunter pet fix (InitPet): held.** All six hunters had a pet in the first, pre-pull snapshot and kept it until it died:
Uldxaj Raptor, Uldxau Serpent, Uldyaj and Uldyau Wolves, Uldzak Spider, Uldzau Cat. Roster B's had none in windows 18-24a.

**Verdict on round 16.**

- **Q6, the phase 2 wedge off fire: held.** Each pull's first barrage settled `fire` (348 → 90, 11>0; 322 → 60, 9>0; 351 →
  60, 4>1); uld1's second barrage ran into phase 2's end, so no settle. Live Flames under the taken wedge at the settle and
  10 s later 0 → 1, 0 → 0, 1 → 6. In the 25 s after the beams ranged/healer cone-mates 3.6/4.6, 4.4, 4.5 (window 24a uld1
  6.3), Flames on them 10k, 30k, 27k (112k, 63k, 42k), none dead (6, 0, 1); phase 2 deaths 0/0/0 (17/2/2). Cost of the walk:
  in the 15 s after the first barrage healers moved 54/43/21% (25/29/48%) and the formation walked 407/682/165 yd (323/151/114)
  for the same raid health (94 → 65, 58, 85 against 89 → 52, 91 → 68, 95 → 68). P2 `arc spread <-> dodge flames` 16/29/67
  (51/44/25); no `reach party member to heal` A-B-A.
- **Q7, healers on the phase 4 front row: held for reach.** Healers off VX-001 median 20.1/20.6/21.7 yd (24.4-24.8); an
  escaped melee's nearest healer with mana 12.0/27.6/33.3 yd (34.3-36.7), in heal reach 2.80/2.91 of 3.49 and 1.17 of 1.56
  (1.09, 1.91), none unreached in 88 escapes (11 of 44, 1 of 34); pulses hitting 3+ healers 3 of 33, 7 of 34, 1 of 32
  (window 24a 7 and 11). Melee Hand Pulse deaths after their own escape 0/0/2, uld3's with one healer left with mana.
- **The 20 yd question** (`shockheal.py`, `row20.py`). Front-row healers do flee Shock Blast: 15 of 43 healer-casts stood
  inside 18 yd of the MK II and 14 fled, one leg each (windows 22-24a: 2 of 75 inside, 3 fled). They lose no casting:
  healers cast 24/25/26% inside the 5 s cast against 28/22/27% outside, and healed 14.6/17.3/10.9k/s inside against
  16.2/12.6/9.2k/s out (before the row: inside ran ~5 points above outside). A 20 yd row would cut the flights by about a
  quarter only (inside 16 yd now: 11 of 43; healers stand 13-29 yd off the MK II at the casts, quartiles), and cost a tenth of
  the reach: healer-with-mana and escaped-melee pairs in reach 221 → 198 of 272, one escape unreached. Recommendation: keep
  18 yd (Q8).

**Why uld3 wiped.**

1. **Bomb Bots** (4:37.5, 4:51.6): both chased ranged DPS, which stand and shoot by design, one-shot by the 24.5k blast at
   100% and 86%. The bombs reached them at 44% and 29% after 6 and 5 s (uld1's reached 13/11/1% before dying); on the first,
   28% of the ranged samples aimed at it came from past 30 yd and 24% were idle (`bombaim.py`). Both were battle-rezzed.
2. **Water Spray** (6:14.7, 6:15.3), the resto shaman Uldzad: six fire bots alive 9.5-20.7 yd off (4.1 alive on average in
   phase 3, kept by plan), `spray none` with all 11 bearings refused at 6:12.0, then `flames+5 ok` with 4 spray refusals at
   70%; the spray caught him on that leg for 19.8k. Reincarnation (21169, 6:15.0) stood him up in the same lane and the next
   spray killed him at 6:15.3. The raid entered phase 4 with 24 alive and three healers.
3. **Phase 4 ran on one healer.** Mana at its open: disc 42%, holy priest 29%, druid 65%; the holy priest touched 2% at 7:39
   and both priests sat under 10% from ~8:20 (Hymn and Shadowfiend spent in phases 2-3), so from then the druid healed alone
   (`p4time.py`, `mana.py`). No healer tried a drink in any H span (`drinks.py`). Raid damage ran 47-80k/s from 7:59 to 8:59
   with 19-21 alive: three ranged lost at 7:36-7:40 (Plasma Ball, Flames, a mine), melee moving 53-70% of
   7:48-8:28 (arc spread 28-35%, the 7:54.8 Frost Bomb's escape 16-22%, flames 29% at 8:18). The ACU sat on a ranged for
   11 s twice (8:00-8:11, 8:23-8:34; the bear's Growl at 8:03.8 did not take it).
4. **9:00-9:06**: after the 8:53.9 Frost Bomb and the 8:59.8 Shock Blast, six melee and the holy priest on frost bomb legs at
   39-62% took 2-4 pulses each with the druid (63%) 11-20 yd off and the priests at 1-8%: 8 dead in 6 s (`p4deaths.py`). The
   last 13 dealt 25-35k/s and Berserk found the parts at 14-18%.

**Ranking.** Hand Pulse (21) is the killer, and the pulse does what its script says (a uniform pick, a 60° cone); what feeds
it is healing in phase 4. Healers there cast 27/22/27% of the time and moved 47/46/42% (six earlier phase 4s: 25-32% and
31-39%, `p4heal.py`), the walking split across many movers (`arclegs.py`). The one that rose with the front row is a bug.

**Failure picked: the mine step fires 5.5 yd from a mine while every spot screen clears 3.5, so healers ping-pong.**

- Healer legs in phase 4 rose to 25.2 and 24.5 a bot-minute in uld1/uld2 (16.5-19.3 before), 66 and 74 of them under 3 yd
  (18-26), 45 and 41 of those `mimiron proximity mine action`; `arc spread <-> proximity mine` switches within 1.5 s 34 and
  51 (0-8 before) (`microlegs.py`). Mine steps and the arc spread legs right after them took 5.5% and 5.8% of healer phase 4
  time (`minecost.py`).
- uld2 Uldyac, holy paladin, 7:51.1-7:55.2 (`minepingpong.py`): the arc spread walks it to its `substitute r8` 4.9-5.3 yd from
  a mine, the mine step pushes it 1-2 yd out, the arc spread walks it back, every 250-500 ms. At 8:47-8:54 the same healer cast
  one heal in 7 s at 82% mana (`flash of light`/`holy light on party` IMPOSSIBLE while moving, `PlayerbotAI.cpp:3548`) and the
  shaman moved six times in 2 s (arc spread, frost bomb, mine, arc spread); one pulse at 8:54.1 then killed three melee.
- Cause: `MimironProximityMineTrigger` (`UldTriggers_Mimiron.cpp:198` at `3ce456519`) used `TooCloseToCreature`, and
  `MimironProximityMineAction` `FindNearestCreature`, with `ULDUAR_MIMIRON_MINE_TRIGGER_RADIUS` (3.0). That search is
  `IsWithinDist` (`GridNotifiers.h:1362`), 3D with both combat reaches added: the bot's 1.5 and the mine's 1.0 (model 6271,
  `creature_model_info`), so 5.5 yd. The destination screens (`IsMimironSpotStandable`, `IsMimironSpotMineSafe`) clear 3.5 yd
  of ground distance, so a slot or substitute 3.5-5.5 yd from a mine is both standable and a mine step. The step size, `3.5 + 1
  - distance` floored at `_MIN_STEP` (2), confirms the intent: a bot already past 4.5 yd gets the 2 yd floor.
- Measured (`minedist.py`, `minestand.py`, `--mines`): 365 of window 25's 402 mine steps began 3 yd or more from the nearest
  live mine (window 24a 264 of 292); of the 261 begun standing still in both windows, 188 began at 3.5-5.5 yd. Every phase and
  every ranged role, not only phase 4.
- Safe to narrow (`minehitdist.py`, nine traces): the mine fires on a player inside 1.9 yd, 3D centre to centre
  (`SelectTargetFromPlayerList(1.9f)`, `IsWithinDistInMap(.., false, false)`), and its blast is a creature's AoE, so no reach is
  added (`Spell.cpp:9511-9523`); all 46 standing mine hits sat within 3 yd of the mine.

**Classification:** bug. The findings doc says "trigger at 3.0 yd, clear to 3.5"; the trigger read 5.5.

**Fix** (Mimiron files and reader only, every size and mode, with or without a player): `GetMimironCloseMine` returns the
nearest live mine within `ULDUAR_MIMIRON_MINE_TRIGGER_RADIUS` of ground distance from the marker read the screens use
(`GetMimironMarkers`, cached per trigger pass); trigger and step both use it, the step flees that position. Reader `--mines`
adds per phase the mine steps and how many began 3 yd or more from the nearest live mine (test). Findings doc: the detonation
and blast distances and "Trigger, step and screen read one distance" under the adds; the front-row measurements under the 60°
cones.

**Next window should show** (`--mines`, `--flips`, `mim17/p4heal.py`, `microlegs.py`, `minecost.py`):

- Mine steps from 3 yd or farther near 0 (P4 98/75/37 of 102/78/40, P1 57/6/45 of 72/7/53) and far fewer mine steps.
- `arc spread <-> proximity mine` A-B-A near 0 (P4 68/66 in uld1/uld2), and P1's `combat formation move <-> proximity mine`
  (15 in uld1) gone.
- Mine hits no higher (P4 9/18/15, P1 11/19/11) and no standing hit 3 yd or more from its mine.
- Phase 4 healers: mine time ~0 (2.8/2.4/0.8%), moving toward the earlier 31-39% (47/46/42%), casting up (27/22/27%).
- Rounds 14 and 16 still: no `revive pet`, phase 2 deaths near 0, a settle note per phase 2 barrage, ~3 healers in reach.

**Not picked.**

- Healer mana in phase 4 (both priests dry in uld3, the holy priest at 29% on arrival): shared class code.
- Reincarnation into the lane that just killed the shaman (also rounds 5 and 10): the self-resurrection is shared code.
- Bomb Bots on chased ranged (3, all one-shot at 86-100%): a kill-speed question; the step and kite rules held.
- The bear off-tank losing the ACU to a ranged for 11 s twice (uld3), as roster B's bear in round 13.
- uld3's phase 4 melee time on the move (53-70% for 40 s) after a Frost Bomb landed among them.

**Questions for the user.**

- **Q8 (plan change): move the phase 4 healer row from 18 to 20 yd?** Front-row healers flee Shock Blast about once a cast but
  cast as much in the cast window as outside it; 20 yd would spare about a quarter of those flights and cost a tenth of the
  healer reach on escaped melee (221 → 198 of 272 pairs, one escape unreached). Recommendation: no, keep 18 yd.

**Shared code:** none (Mimiron encounter, trigger and action, findings doc, reader and its test, this log).

**User answer (2026-11-24).** Q8: no, keep the phase 4 healer row at 18 yd. Nothing to build.

## Round 18 (build e834a2708, round 17 built)

**Data:** window 26, `raidtest.py report --boss mimiron --raid uld --head e834a2708 --pulls 10`: one valid pull per pool,
no DC veto inside any. Baselines: window 25 (`603_13/14/15_…_17955169xx`, `…_1795517146`) and windows 13-24a for phase 2.
Scripts in the lane scratchpad (`mim18/`: `p2mines.py`, `wedgepick2.py`, `capstats.py`, `settlewalk.py`, `bombclear.py`,
`botlog.py`; round 14's `rhscene.py`, `clock.py`, `alive.py`, `revcasts.py`; round 17's `microlegs.py`, `minehitdist.py`,
`minecost.py`, `p4heal.py`, `movers.py`, `healwin.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261124-122833-11` | `603_11_…_1795523357` | wipe 7:59.7 in P3, raid dead | 32: P2 Rapid Burst 8, Heat Wave 7, Flames 2, Frost Bomb 2 (two mages whose Ice Block ran out before the blast); P3 (10 alive, three healers) Assault Bot 7, Bomb Bot 3, Junk Bot 2, ACU Plasma Ball 1 |
| uld2 | `tr-20261124-122711-10` | `603_10_…_1795523273` | wipe 10:24.2 at Berserk (10:00.3) | 31: P1 Plasma Blast 1 (main tank); P2 Rapid Burst 2, Flames 2, Heat Wave 1; P3 Bomb Bot 2, Water Spray 2; P4 Hand Pulse 1 (healer, 9:48.4); Berserk 20 |
| uld3 | `tr-20261124-122834-12` | `603_12_…_1795523365` | **kill** 9:11.9, hard mode, no Berserk cast | 4: P2 Flames 1 (melee); P3 Bomb Bot 1 (chased ranged); P4 mine 1 (melee on a barrage leg); P3b Hand Pulse 1 (melee) |

67 deaths, 47 before Berserk: Rapid Burst 10, Heat Wave 8, Assault Bot 7, Bomb Bot 6, Flames 5, Frost Bomb 2, Junk Bot 2,
Water Spray 2, Hand Pulse 2, ACU Plasma Ball 1, Plasma Blast 1, mine 1. Phase 2 lost 19/5/1 (window 25: none). Hard mode
in all three: Flames from phase 1 on (527k/325k/324k in P1).

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 96.3 | 48.2 | **172.4**, 19 dead | 24.1 | 125.3 from 10 alive, raid dead | | | |
| uld2 | 85.7 | 48.4 | 99.2, 5 dead | 24.3 | 153.9 | 32.0 | 7:36.8 | 167.4 s at 63k/s, 18 alive; Berserk 10:00.3, wipe 10:24.2 |
| uld3 | 81.6 | 48.0 | 90.3 | 24.3 | 118.2 | 32.1 | 6:47.9 | 124.3 s at 118k/s, 25 alive; kill 9:11.9 |

**Stop rules:** one kill of three: not polished. No failure picked three times (round 14's phase 2 pile was a plan change;
the settle walk is new).

**Round 17 or chance: chance in the fire, not a code change.**

- `3ce456519..e834a2708 -- src` changes Mimiron through round 17 alone. The rest is Thorim, Vezax and Yogg-Saron nodes,
  live only in their encounters, and `BurstAllowedOnAdd`, which lifts the burst hold only on 33988, 36064, 33966, 33985
  and 33983 (Yogg-Saron's Guardians and tentacles). No core `src` commit; DC's two are Freya and Yogg-Saron logistics.
- Round 17 cannot reach phase 2: `GetMimironCloseMine` returns false with no live mine within 3 yd, as the old
  `TooCloseToCreature` did, and no mine is alive in any P2 or H2 of windows 25-26 (`p2mines.py`; the last dies in H1 by
  1:59). Phase 2 opened alike: 24-25 bots on slots, healer mana 59-100% (window 25: 59-97%).
- What differed is the settle's turn: window 25 102/98/69°, window 26 140° (uld1), 131° (uld2) and a keep (uld3). Over 50
  replayed moves (windows 13-26, `wedgepick2.py`) the fewest-fire pick turns a median 102°, past 120° in 17: window 25
  drew the low half.
- Phase 2 deaths a pull: windows 16-24a 3.75 (8 of 32 pulls lost 5 or more), windows 25-26 4.2.

**Verdict on round 17 (mine trigger and step at 3 yd ground distance): held.**

- Mine steps from 3 yd or farther: P1 0/3/0 of 1/4/2 (window 25: 57/6/45 of 72/7/53), P4 1/0 of 1/3 (98/75/37 of
  102/78/40).
- Switches within 1.5 s: healer P4 `arc spread <-> proximity mine` 0/0 (34/51/4); ranged P1 `combat formation move <->
  proximity mine` 0/0/1 and `flee <-> proximity mine` 0 (uld1: 17 and 13). Healer P4 legs 13.7/14.1 a bot-minute
  (25.2/24.5/11.8), mine legs under 3 yd 0/1 (45/41/11).
- Mine hits: P1 19/7/7 (11/19/11), P4 7/25 (9/18/15); every standing hit within 3 yd of its mine (`minehitdist.py`).
  uld1's P1 rise is 14 hits on `mimiron approach target action` legs (30 of 79 crossed a mine; the node screens
  destinations only, by design), a fire-heavy phase 1 where window 25 had none of those legs; uld3's P4 rise is 15 on
  barrage dodge legs (23 of 126 passed a mine, windows 24a-25 7-13 of 100-161), where the mine trigger stands down.
  Neither is round 17's mover.
- Healer P4 mine time 0/0.7% (2.8/2.4/0.8), moving 48/32% (47/46/42), casting 21/28% (27/22/27); uld2's phase 4 ran on 18
  alive with VX-001 walked 191 yd.
- Rounds 14 and 16: no `revive pet` cast; a settle note for every phase 2 barrage that ended in phase 2 (3, 1, 1);
  escaped melee with a healer in reach 1.69 of 2.19 healers (uld2, 7 of 26 with none) and 3.09 of 3.38 (uld3, none of
  32). Phase 2 deaths near 0: no (below).

**Ranking.** The phase 2 storm after a barrage killed 25 and set up most of the rest: uld1 entered P3 with 10 alive and
lost them (13), uld2 entered P4 with 18 at 63k/s (uld3: 25 at 118k/s) and met Berserk (20). Then Bomb Bots 6, Water
Spray 2, Hand Pulse 2.

**Failure picked: the settle walk lands in the post-barrage storm, and its cost grows with the turn** (`settlewalk.py`;
healers moving and healing in the 15 s after the `mimiron.wedge` settle note):

| Pull | Note | Turn | Healers moving | Healed | Walk median ranged/healer | Dead in 25 s |
|---|---|---|---|---|---|---|
| w25 uld1 | `fire 90 11>0` | 102° | 55% | 332k | 42/47 yd | 0 |
| w25 uld2 | `fire 60 9>0` | 98° | 45% | 441k | 53/39 | 0 |
| w25 uld3 | `fire 60 4>1` | 69° | 23% | 488k | 30/24 | 0 |
| w26 uld1 | `fire 90 18>3` | 140° | 80% | 305k | 60/86 | 12 |
| w26 uld1, 2nd | `fire 15 14>5` | 94° | 63% | 191k (13 alive) | 30/66 | 7 |
| w26 uld2 | `fire 225 13>4` | 131° | 54% | 302k | 74/51 | 2 |
| w26 uld3 | `keep 309 0>0` | 0° | 4% | 505k | 0/0 | 1 |

`--spin`'s 15 s after the first barrage healed 314k and 316k in uld1/uld2, the lowest of every first barrage on disk
(windows 13-24a median ~460k).

- uld1, 3:22.2, 230 → 90: the ranged and healers stood at 242-277°, 16-28 yd off VX-001. The new wedge (30-150°) covers
  the old melee sector, so they walked across VX-001 (three healers 3-4 yd off it at 3:25-3:27) while the melee crossed
  to 225-315°. Healers moved 85-95% and cast 0-8% from 3:22.9 to 3:30.5 while 3:22.9's Heat Wave, Rapid Burst and Flames
  took 233k in 2.5 s (Uldxab 100 → 22%, Divine Shield; Uldxac Pain Suppression on himself). The storm's Frost Bomb, seen
  at 3:28.4 4 yd off VX-001, sent everyone 30+ yd out mid-walk; 12 died 3:27-3:47 and raid health fell 85 → 45.
- Uldxag and Uldxaq (mages) cast Ice Block at 31-33% (3:25.5, 3:26.6), before any bot saw the bomb, stood 10 s inside its
  30 yd and died to the blast at 3:38.4, 2.9 and 1.8 s after their blocks ran out (Uldxaq 9.5 yd from it).
- uld1's second settle (4:25.3, 281 → 15, 94°) with 13 alive: healers 100%/72% moving at 4:28-4:30 under a bomb 8 yd off
  VX-001, 7 dead 4:33-4:42.
- uld2, 3:11.8, 356 → 225: the same crossing (bots 1-10 yd off VX-001 at 3:13-3:19); the bomb from 3:18.5 at 29°/22 yd
  split the walk, six ranged and healers stood 35-57 yd out, two ranged died to Rapid Burst at 3:24-3:28.
- Window 25's settles crossed VX-001 too (1-3 ranged within 8 yd), at no more than 102°, and nobody died in the 25 s after.

**Classification: plan change.** The settle does what Q6's answer reads: the fewest burning nodes, ties nearest. Q6 counted
on a ~20 yd walk; its own replay turned a median 102°. Bounding the turn changes the user's rule: Q9.

**Fix:** none. Findings doc: the walk's cost by turn, as an open item under "Once the beams stop, a phase 2 re-aim leaves
fire".

**Next window should show** (`--spin`, `--wedge`, `mim18/settlewalk.py`): no strategy change, so phase 2 follows the turn
the fire hands out: a settle past ~120° with healers moving 50-80% and ~300k healed in the 15 s after, deaths likely; at
69-102° as in window 25. Round 17's checks as above.

**Not picked.**

- Bomb Bots (6, mostly chased ranged; uld1's three in a 10-alive P3, one bomb at 100% after 7.7 s): kill speed, as before.
- Water Spray (uld2, 2): Uldyap stood 2.4 s in a lane with all 11 bearings refused (`spray none`/`unsafe`, spray11) before
  the fallback, Life Tap having put it at 74%.
- Ice Block in a Frost Bomb fuse (uld1, 2): shared class code, and the blocks began before any bot saw the bomb.
- uld2's main tank at 1:17.4: window 3's Hand of Sacrifice took four ticks, then 22.6k and 25.1k landed unshared from 37%.
- uld3's P4 barrage-leg mine hits (15, one kill): watch.

**Questions for the user.**

- **Q9 (plan change): cap how far the phase 2 wedge turns when it moves off fire, at 90°.** When the beams stop, the wedge
  moves to the 120° arc with the fewest fire nodes, however far away. In window 26 it turned 131° and 140°: the ranged
  and healers walked across VX-001 to where the melee stood, during the Heat Wave, Rapid Burst and Frost Bomb that follow
  every barrage. At 140° healers spent 80% of the next 15 s walking, healed 305k and 12 died in the 25 s after; at 131°
  54%, 302k and 2 dead. Window 25's turns of 69-102° cost nobody at 23-55% and 332-488k (505k when the wedge stayed), and
  a 94° turn later in the 140° pull, on 13 alive, lost 7. Options: (a) the fewest-fire arc within 90° of where the
  barrage put the wedge: of 50 replayed moves (counting every live Flames), 28 of the 30 that turn past 90° would still
  move, a median 77°, and leave a median 4 under the wedge instead of 0, 18 of the 30 still over the limit of 3 (window
  26: uld1 85° to 4 instead of 140° to 3, uld2 26° to 10 instead of 131° to 3-4); (b) keep today's rule; (c) skip a
  move past 120°, leaving the wedge on its fire as before Q6. Recommendation: (a).

**Shared code:** none (findings doc, this log).

**Review.**

- Checked and holding: `settlewalk.py` rerun over windows 25-26 reproduces every row of the settle table; the deaths
  table sums to 67 (47 before Berserk, P2 19/5/1); `ReadMimironMarkers` keeps living mines only and none lives in a P2 or
  H2 of windows 25-26, so round 17 cannot reach phase 2; `3ce456519..e834a2708 -- src` is as listed. uld1: healers 2-4 yd
  off VX-001 at 3:25-3:27, 92% moving and 2% casting over 3:22.9-3:30.5, 233k taken in 2.5 s from 3:22.9, the bomb first
  sampled at 3:28.5 4 yd off VX-001, Ice Block 3:25.5 and 3:26.6 against the first bomb action at 3:28.4, blocks out
  2.9 and 1.8 s before the 3:38.4 blast. uld2: bomb at 3:18.6, 29°/22 yd; ranged deaths at 3:24.0 and 3:28.2. `--spin`'s
  first-barrage 314k and 316k are the lowest of all 44 traces. Plan change holds: the user's Q6 answer names the
  fewest-fire arc with no bound on the turn, and nothing was implemented.
- Weaker than written: the turn's cost rests on one pull. At 131° (uld2) healers moved 54% and healed 302k, at 102°
  (window 25 uld1) 55% and 332k, the same walk with 2 dead against 0; uld1's 140° stands alone, with 18 burning nodes
  under the re-aimed wedge, 233k in 2.5 s and the bomb on the crossing. Window 25's 69° settle also put 3 ranged within
  8 yd of VX-001, and its uld1/uld2 bombs landed 12-13 yd off VX-001 with 19-23 inside 30 yd, so neither the crossing
  nor the bomb alone tells the windows apart.
- Fixed: Q9 and the findings doc's open item left out uld1's 94° settle (7 dead on 13 alive) and the 332k healed at 102°,
  and called the replay's counts burning nodes: the replay counts every living Flames, the settle only those with the
  aura (uld1 5:27: replay 9 under 338°, note `keep 338 1>0`). Both now carry those, plus 28 of the 30 still moving under
  a 90° cap and 18 of them left over the limit; the open item's title no longer asserts the turn as the cost.
- Not weighed in Q9: the post-barrage Frost Bomb lands 6-7 s after the beams in 5 of the 6 window 25-26 first barrages
  and blows 10 s later, so a settle held until the blast walks outside the storm at the price of ~17 s more on fire, the
  pile Q6 removed.
- pb-check: nothing to check (docs only).

**User answer (2026-11-24).** Q9: (a), yes. When the beams stop, the phase 2 wedge takes the fewest-fire arc within
90° of where the barrage left it.

## Round 19 (build 0687fa6a4, no Mimiron code change since round 17)

**Data:** window 27, `raidtest.py report --boss mimiron --raid uld --head 0687fa6a4 --pulls 10`: one valid pull per pool,
no DC veto inside any. Baselines: windows 25-26 (`603_13/14/15_…_17955169xx`, `…_1795517146`; `603_10/11/12_…_17955232xx`,
`…_1795523365`) and window 24a for the settle. Scripts in the lane scratchpad (`mim19/`: `sprayscene.py`, `sirenlegs.py`;
round 18's `settlewalk.py`, `wedgepick2.py`, `botlog.py`; round 17's `p4time.py`; round 15's `mana.py`; round 14's
`revcasts.py`, `alive.py`, `clock.py`; round 13's `hm.py`; round 12's `barrage_mines.py`, `mine_scene.py`; round 10's
`parts.py`).

| Pool | Run | Trace | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261124-135907-10` | `603_10_…_1795528789` | **kill** 10:14.0, hard mode, parts down 9:53.3 / 9:57.5 / 10:01.8 across Berserk (10:00.2), nobody dead to it | 5: P3 Bomb Bot 2 (a melee, the bomb blowing 0.2 s after it was first seen; a chased ranged), Flames 1 (a melee 0.2 s after that blast); P4 mine 1 (melee on a barrage leg), Laser Barrage 1 (a ranged 30 yd out, the step flipping cw/ccw) |
| uld2 | `tr-20261124-140310-12` | `603_12_…_1795529031` | **kill** 9:55.1, hard mode, no Berserk cast | 6: P1 Plasma Blast 1 (main tank 1:39.1); P3 Water Spray 2 (a melee pinned `spray none`/`unsafe` 2.5 s, a ranged on a siren leg across a lane), Bomb Bot 2 (two melee in one blast, 5:31.4); P4 mine 1 (melee on a `reach melee` leg) |
| uld3 | `tr-20261124-140049-11` | `603_11_…_1795528890` | wipe 10:09.7 in P4 at Berserk (10:00.3), parts 15/16/19% | 32: P1 Plasma Blast 1 (main tank 1:14.3); P2 one melee three times (Rapid Burst 2, Flames 1, 3:24-3:33); P3 Bomb Bot 1 (chased ranged), Water Spray 2 (the disc priest, a ranged); H3 Water Spray 1 (the holy priest); P4 Hand Pulse 10, mines 4, ACU Plasma Ball 4, Flames 3; Berserk 3 |

43 deaths, 40 before Berserk: Hand Pulse 10, mines 6, Water Spray 5, Bomb Bot 5, Flames 5, ACU Plasma Ball 4, Rapid Burst 2,
Plasma Blast 2, Laser Barrage 1. Hard mode in all three: Summon Flames (Initial) at 7.1-7.2 s, Flames from 13.2-14.2 s,
Emergency Mode at phase 2.

**Stop rules:** two kills of three (5 and 6 deaths): not polished. No failure picked three times (round 18's settle walk was
a plan change, built now).

**Verdict:** round 18 changed no code. Round 17's mine trigger holds: mine steps begun 3 yd or more from a live mine 2 of 23
(window 25: 365 of 402). Round 14's: no `revive pet` cast. Round 16's: a settle note for every phase 2 barrage; escaped melee
with a healer in reach 2.54 of 3.14, 1.96 of 2.62 (4 of 26 with none), 1.37 of 1.78.

**The clock** (Berserk at 10:00):

| Pull | P1 | Z2+H1 | P2 | H2 | P3 | H3 | P4 reached | P4 |
|---|---|---|---|---|---|---|---|---|
| uld1 | 91.5 | 48.0 | 88.3 | 24.3 | 139.3 | 32.0 | 7:16.5 | 158.2 s at 93k/s, 24 alive; last part 1.8 s past Berserk |
| uld2 | 88.1 | 48.3 | 87.5 | 24.3 | 143.0 | 31.8 | 7:16.2 | 145.3 s at 102k/s, 23 alive; kill 9:55.1 |
| uld3 | 89.6 | 48.1 | 91.9 | 24.1 | 139.5 | 31.9 | 7:18.6 | 171 s to Berserk at **60k/s**, 22 alive, two healers |

**The settle's turn against what followed** (new `--wedge` line: the 25 s after the beams):

| Pull | Note | Turn | Healers moving | Healed | Raid dead |
|---|---|---|---|---|---|
| w25 uld1 | `fire 90 11>0` | 102° | 40% | 703k | 0 |
| w25 uld2 | `fire 60 9>0` | 98° | 28% | 998k | 0 |
| w25 uld3 | `fire 60 4>1` | 69° | 17% | 803k | 0 |
| w26 uld1 | `fire 90 18>3` | 140° | 68% | 540k | 12 |
| w26 uld1, 2nd | `fire 15 14>5` | 94° | 61% | 349k (13 alive) | 7 |
| w26 uld2 | `fire 225 13>4` | 131° | 43% | 700k | 2 |
| w26 uld3 | `keep 309 0>0` | 0° | 4% | 917k | 1 |
| w27 uld1 | `fire 180 7>0` | 126° | 49% | 868k | 0 |
| w27 uld2 | `fire 285 10>4` | 52° | 19% | 851k | 0 |
| w27 uld3 | `fire 90 17>0` | 129° | 36% | 776k | 3 (one melee) |

Turns of 52-102° on a full raid cost nobody; 126-140° cost 0-12 at 36-68% moving. Window 27's two turns past 120° were milder than window
26's: 868k and 776k healed against 540k and 700k. Capped at 90°, uld1 would have taken 30° (84°, 2 live Flames against 0)
and uld3 45° (84°, 4 against 0); uld2 is unchanged.

- uld3's three deaths are one melee, the enhancement shaman Uldzaj (`botlog.py`). The settle (3:15.4, 321 → 90) moved his
  `p2melee` slot ~9 yd; a flames dodge, then a `flames+10 fallback` (11 bearings refused for fire) locked his next move as
  the storm's Frost Bomb landed 3.8 yd off him (3:21.6, `frostbomb locked`); the escape (3:23.0, `frostbomb ok -90`, 8
  bearings refused for the burst) crossed two burning nodes under a Rapid Burst: dead at 3:24.4, Reincarnation in the
  same fire, dead at 3:25.4, revived at the rezzer's spot 28 yd off VX-001 at 39% and dead to Heat Wave and Rapid Burst at
  3:33.0. The ranged and healers lost nobody (cone-mates 3.2, Flames on them 10k). The turn moved him 9 yd; the bomb
  landing while a fallback leg locked him, and the escape through fire, killed him.

**Why uld3 wiped: Water Spray took both priests before phase 4.**

1. 5:35.6, the disc priest Uldzac (`sprayscene.py`): a `spray ok` step, then a 16.7 yd `siren ok -90` leg that crossed a
   lane; the spray hit him on it (10.7k) and knocked him back, the next spray killed him (19.5k) while the leg still
   locked his dodge (`spray locked`).
2. 6:51.9 in H3, the holy priest Uldzae, at 1-14% mana from 5:30: `reach spell` walked him into a lane twice
   (6:50.0, 6:50.7), the dodge stepped out each time, the last 8.3 yd step left him in a lane and one spray killed him
   from 100% (23.3k).
3. Phase 4 opened with 22 alive and two healers (shaman 67%, druid 56%), the off-tank losing the ACU to ranged 26% of the
   phase. By 7:51 five more were dead: Flames, Hand Pulse, an ACU Plasma Ball, and two on barrage legs over mines in the
   first barrage. The druid died to a mine at 8:54.4, and the shaman healed alone from there. Hand Pulse took 10 at 1-2
   healers, raid damage ran 60k/s over the phase, parts 15/16/19% at Berserk.

**Ranking.** Hand Pulse (10, all uld3) follows the healer loss. Then mines 6 (four on phase 4 barrage legs: uld3 3, uld1
1), Water Spray 5 (both uld3 priests), Bomb Bots 5, Flames 5.

**Built: Q9, the phase 2 settle turns at most 90°.** `SettleMimironWedgeOffFire` skips every bearing more than
`ULDUAR_MIMIRON_WEDGE_MAX_TURN` (90°) off the re-aimed centreline; fewest burning nodes, ties nearest, and the move gate
(more than 3, at least 2 fewer) are as before. Every size and mode: normal mode has no Flames, so the current wedge always
reads 0 and keeps; only bot engines call it, so a real player changes nothing. Reader `--wedge` adds, for the 25 s after
the beams, healers moving, effective healing on the raid and raid deaths by role (test). Findings doc: the rule and its
measurements replace the open item.

**Next window should show** (`--wedge`, `--spin`, `--flips`, `mim18/settlewalk.py`):

- Every `fire` settle 90° or less (windows 25-27: 7 of 9 moves past 90°, so most land at 75-90° now), with more live
  Flames under the taken wedge at the settle than the 0-4 today (the replay: a median 4).
- In the 25 s after the beams: healers moving about 17-40% and healed about 700k or more, as at 52-102°, and raid deaths
  near 0 (126-140°: 36-68%, 540-868k, 0-12 dead).
- The cost: Flames on ranged and healers in those 25 s (10-64k now), fire dodges on the new wedge (P2 `arc spread <->
  dodge flames` A-B-A, window 27: 39 in uld3), and no rise in phase 2 Flames deaths.
- Round 17's checks still: mine steps begun 3 yd or more from a live mine near 0.

**Not picked.**

- Siren legs across a spray lane (2 deaths, both window 27). Over windows 25-27, 42 of 575 accepted siren legs crossed a
  lane they began outside (`sirenlegs.py`, lanes as the reader builds them); 3 of the 42 took a spray on the leg, 2 died;
  none of the other 533 was hit. `FleeFan` screens a spray lane at the destination only. A leg test would be the third
  Water Spray pick (rounds 5 and 10), so it waits for the next round with this evidence.
- Barrage legs over phase 4 mines (4 kills): two from bots about 30 yd out that the ring step pulls in to its radius
  (uld3 Uldzak r30.8 → 24 past a 7:41 mine 1.9 yd off, Uldzax melee r30.4 → 8, 0.4 yd); two on the ring (Uldzaq r18
  with a mine 1.4 yd off, uld1 melee r1.4 → 8, 1.1 yd). uld1's beam death is the same far-out case (30.6 yd, `inside cw
  30` then `inside ccw 30` within 200 ms).
- Water Spray pins (uld2 melee, uld3 ranged: all 11 bearings refused for spray) and `reach spell`/`reach melee` walking
  bots into a lane (uld3's holy priest, uld3's P3 `fire bot <-> reach melee` 173): round 5's lane timing note.
- Bomb Bots 5, main tank Plasma Blast in phase 1 2, Hand Pulse with two healers (uld3).

**Questions for the user:** none.

**Shared code:** none (Mimiron encounter, findings doc, reader and its test, this log).

## Round 20 (build 897faf0d8, round 19 built)

**Data:** window 30 (`window30-mimiron.md`, `--head 897faf0d8 --pulls 1`), one pull per pool, no DC
veto. Traces `603_<inst>_mimiron_<epoch>`: uld4 `20_…381`, uld1 `16_…397`, uld2 `17_…401`, uld5
`19_…384`, uld3 `18_…396`, uld6 `21_…390` (epochs 17955393xx); windows 22-30 (21 traces) for the Bomb Bot
and spray rates. Scratch `mim20/`.

| Pool | Out | P1/P2/P3 s | P4 | Deaths before Berserk |
|---|---|---|---|---|
| uld4 A | **kill** 9:11 | 85/85/117 | 6:44, 89k/s, 25 alive | 3: mine, Heat Wave, Bomb Bot |
| uld1 A | **kill** 9:48 | 86/85/145 | 7:13, 85k/s | 5: Bomb Bot (gripped), Water Spray 2, Hand Pulse 2 |
| uld2 B | wipe | 83/96/150 | 7:27, 70k/s, 19.5, parts 5-7% | 14: P2 Rapid Burst 3; P3 ACU 1, Bomb Bot 1; P4 Hand Pulse 5 (9:49-9:53), Frost Bomb, Flames, mine, ACU |
| uld5 B | wipe | 82/83/**264** | 9:06, 15 alive | 11: P1 Napalm; P2-H2 3; P3 Bomb Bot 3, Water Spray 2, Assault Bot; H3 Water Spray |
| uld3 C | wipe | 83/90/145 | 7:16, 69k/s, 21.7, parts 2-5% | 10: P2 3; P3 Bomb Bot; P4 Hand Pulse, Flames, Frost Bomb 4 (9:57) |
| uld6 C | wipe | 83/86/149 | 7:14, 59k/s, 20.1, parts 9-12% | 21: P1 Flames; P3 Bomb Bot 5 (a spawn blast 4); P4 mines 2, Hand Pulse 2, Rocket, Flames 7, Frost Bomb 3 (9:46-9:56) |

**Stop rules:** A met the done rule (uld4, 3 deaths, hard mode); B and C have no kill. Not polished. Not
stuck: Bomb Bots were picked once (round 9, the step-out), and this round asks rather than repeats.

**Verdict on round 19 (settle turn capped at 90°): held.** Every settle 90° or less: `fire` 75° (uld4),
35° (uld1), 80° (uld2), 84° (uld3), 68° (uld6), `keep` (uld5); window 27 turned 126° and 129°. In the 25 s
after the beams healers moved 15-35% and healed 688-933k, raid deaths 1/0/3/0/1/0 (126-140° turns: 0-12).
uld2's three died to Rapid Burst on the escape from the Frost Bomb that landed 3.8 s after its settle, 21
inside its 30 yd; the storm, not the turn.

**Failure picked: Bomb Bots (12, all six pulls). Plan change.**

- Bombs spawn on the ACU's ground point (z 364.34) with a victim already picked (uld6 4:45.730: victim
  Uldwax 4.2 yd off, blast 208 ms later). The ACU hovers ~16 yd up with a 3D 30 yd chase, so it parks over
  its victim: the main tank, pinned to the room centre by `p3tank`, in 73 of 109 bombs (windows 22-30).
  The findings doc's "30 yd standoff, 3.7 s of free fire" never held: chased ranged began 9-22 yd off.
- The 109 bombs: 50 killed; 52 chases, a chased ranged DPS dead in 21 of 33, a tank in 2 of 13; 7 spawn
  blasts (victim within 5.5 yd), 25 hits, 6 dead. uld6's hit ten melee and a ranged on a Junk Bot beside
  the main tank: 4 dead, and P4 opened with 23 at 59k/s.
- The tank `lose aggro` taunt took 23 bombs (Dark Command, else Death Grip; Growl; Feral Charge); the tank
  always lived, and others were hit only where he stood in the pile (uld1 4:34.4, Uldxam's Death Grip, a
  melee dead; 3 dead in 21 pulls).
- Classification: every rule does what it intends (ranged stand and shoot; no step answers a 0.2 s blast);
  a fix is a new assignment or position: Q10.

**Second, independent and small: the spray step is walked straight back (bug, fixed).**

- `mimiron fire hold guard` holds `reach melee`, `reach spell`, heal reach, `set behind`, `follow` and the
  target approach 2.5 s after a flames dodge, but after a spray step only while the bot is inside a lane
  (3.5 yd); the step lands it 5.0 off (`MimironFireBotAction::Execute` never called
  `NoteMimironFireDodge`), so the next tick's mover walks it back.
- Window 30: 3,327 walk-backs within 2.5 s of the bot's own spray step in P3 and H3, 46% ending in a lane
  (other reach legs 18%); P3 `fire bot <-> reach melee` A-B-A 328/887/396 (uld1/uld5/uld6). 19 of 32 P3
  spray hits and 4 of 5 spray deaths came within 3 s of one (uld1 Uldxay and Uldxai, uld5 Uldvay and
  Uldvag); windows 22-30: 10 of 21 P3 and H3 spray deaths.
- Fix (Mimiron only, every size and mode, with or without a player): a spray step that issues calls
  `NoteMimironFireDodge`. Cost: that hold would have covered 13-24% of melee P3 time in window 30.
- Reader `--firebots`: walk-backs after a spray step and the spray hits within 3 s of one (test). A step
  is an accepted fire bot leg whose last flee note reads `spray ok` or `spray fallback`: `NoteDerived`
  skips a repeated note, so the notes alone missed 41% of them (review). Findings doc: the hold, the
  Bomb Bot spawn geometry (ACU a median 7-9 yd off its victim in five pulls) and its open item.

**Next window should show** (`--firebots`, `--flips`, `--walk`, `--bombbots`):

- P3 walk-backs after a spray step near 0 (126-861 a pull now), `fire bot <-> reach melee`/`set behind`/
  target approach A-B-A far under 328/887/396, spray hits after a walk-back near 0 (19 of 32).
- Water Spray deaths under 5; melee P3 moving share under 43-52% and P3 length no longer (115-150 s with
  no early losses). If melee output on adds falls, shorten the hold for spray steps.
- Bomb Bots unchanged until Q10 is answered; round 19's settle checks as above.

**Not picked.** P2 storm (10): no single mover. The late P4 barrage over a live Frost Bomb (12 dead in two
pulls at ~9:44-9:57; the parts were 2-12% at Berserk either way; choosing between beam and bomb is not
small). P4 Hand Pulse (10) with 1-3 healers. The bear off-tank losing the ACU (B, C).

**Questions for the user.**

- **Q10 (plan change): who takes the Bomb Bots in phase 3.** A Bomb Bot spawns under the ACU, which
  hovers over the main tank at the room centre, and runs at whoever it picks at 8 yd/s; its blast
  (19.7-25.5k) one-shots a caster, not a tank. Ranged stand and shoot by design and die in 21 of 33 chases;
  a tank dies in 2 of 13; and a bomb that picks someone standing at the centre blows at once on everyone
  there (uld6: 11 hit, 4 dead). It was the top killer in window 30 (12) and costs B and C the bodies that
  set their P4 clock. Options: (a) the off-tank takes every Bomb Bot: he stands 10-12 yd off the ACU's
  ground point, clear of the melee and the wedge, taunts each bomb as it spawns (Growl, Dark Command,
  Righteous Defense, Hand of Reckoning or Taunt, all 8 s against one bomb every 15 s or more) and takes the
  blast alone while ranged keep shooting it; (b) a chased ranged uses its own immunity or defensive (Ice
  Block, Dispersion, Divine Shield, Barkskin), which covers 3-4 of ~10 ranged; (c) keep. Recommendation:
  (a). Neither option stops a spawn blast on the centre pile (6 dead in 21 pulls); that needs melee to
  kill adds away from the main tank, which I would ask about only if spawn blasts stay after (a).

**Shared code:** none (Mimiron action, findings doc, reader and its test, this log).

## Round 21 (build 36d7f19b9, round 20 built)

**Data:** window 32 (`window32-mimiron.md`, `--head 36d7f19b9 --pulls 1`), one pull per pool, no DC
veto. Traces `603_<inst>_mimiron_<epoch>`: uld4 `4_…412`, uld1 `1_…416`, uld2 `2_…420`, uld5 `5_…419`,
uld3 `3_…415`, uld6 `6_…396` (epochs 17955443xx-44xx); window 30 (`16-21_…17955393xx`) to compare;
windows 22-32 (40 traces) for the floor scan. Scratch `mim21/`.

| Pool | Out | P4 at | Deaths before Berserk | Two healers out |
|---|---|---|---|---|
| uld4 A | **kill** 8:37 | 6:40 | 2: P4 mines (barrage legs) | never |
| uld1 A | wipe | 7:14 | 13: P2 Rapid Burst; P3 Water Spray; P4 mines 2, Hand Pulse 9 (9:07-9:35) | 8:31 |
| uld2 B | wipe | 7:36 | 13: P2 Rapid Burst 3, Frost Bomb; P3 Water Spray; P4 Hand Pulse 8 | 8:53 |
| uld5 B | **kill** 10:12 | 7:09 | 7: P2 Heat Wave 2, Rapid Burst; P3 Bomb Bot; P4 mines 2, Plasma Ball | 8:29 |
| uld3 C | wipe | 7:06 | 22: P2 barrage 2 (main tank twice); P3 Water Spray; P4 Hand Pulse 13, Plasma Ball 3, mines 2, Frost Bomb | 8:21 |
| uld6 C | **kill** 9:58 | 7:04 | 21: P2 Rapid Burst 3; P3 Bomb Bot; P4 Hand Pulse 13 (8:58-9:36), mines 2, Plasma Ball 2 | 8:08 |

**Stop rules:** A met the done rule (uld4, 2 deaths, hard mode); B (uld5, 8) and C (uld6, 21) not. Not
polished. Not stuck (above).

**Verdict on round 20 (a spray step starts the 2.5 s fire hold): held in A, B and C.** `--firebots`:
walk-backs after a spray step 0-1 a pull (126-861), spray hits after one 0 (19 of 32); Water Spray 3
deaths (5), none after a walk-back; melee P3 moving 28-38% (43-52%), `fire bot <-> reach melee` A-B-A
28-66 (328/887/396); P3 117-148 s (115-150).

**Failure picked: P4 Hand Pulse (43 of 78).** It kills once healing runs out, and the healers went out
three ways.

- `--pulse` (new line): 36 of 43 came after the second of four healers was dead or under 10% mana
  (window 30: 6 of 10, that point at 7:55-10:02 or never). uld5 crossed it at 8:29 and lost nobody to
  Hand Pulse, so it sets the odds, not the outcome.
- Dry priests (uld1, uld2, uld6): Shadowfiend at ~1:05-1:30 and ~6:05-6:35, Hymn of Hope at 3:34-4:11 in
  every pull, so neither reaches P4; P3's 6.1-6.4k/s healed at 55-87% overheal. uld6's disc and holy
  priests sat at 2-7% from ~8:00-8:45. uld4, the one pull never short, cast its second Shadowfiend at 7:21
  and Mana Tide at 7:52. Plan change: Q11.
- Dead healers: uld1 Uldxae, a mine on a Frost Bomb leg (8:06.7); uld2 Uldyaf, P2 Rapid Burst; uld6
  Uldwaf, a mine (9:03.9). Mixed movers, not picked.
- **Off the floor (uld3, bug).** At 7:54.906 Uldzac's `frostbomb ok` leg went to (2700.9, 2610.4,
  **803.11**); he rose to Z 451 for 24 s and died walking back (8:20.6). Uldzaf, the druid with 56-60%
  mana, walked a `detour +65` leg off the room at 7:56.8 (Watch), then a rocket flee at 8:30.6 to Z
  803.11 flew him to 441 until 8:52. With Uldzae dry (8%), uld3 healed on the shaman alone 8:02-8:20 and
  lost 9 in 8:15-8:31. The off-tank Uldzab's bomb leg to Z 803.11 (8:01.5) never moved him; the blast
  killed him (8:04.8). Also uld3 Uldzar 20 s, uld5 Uldvau 23 s, uld6 Uldwac 3 s.
- Code: `FleeFan` (`UldActions_Mimiron.cpp:172`, `:357`) takes `Map::CheckCollisionAndGetValidCoords`'
  answer as an exact leg. Past the room's edge a player's check finds no vmap ground and returns true at
  `GetGridHeight`, 803.11, the terrain above the instance; the exact `MoveTo` then flies a straight
  spline. Z 803 legs, all from the flee actions: 13 in windows 22-32's 40 pulls, 8 in window 32.

**Fix** (Mimiron only, every size and mode, with or without a player): `IsMimironSpotOnFloor` refuses a
point more than `ULDUAR_MIMIRON_FLOOR_TOLERANCE` (3) off the room centre's Z (364.32; standing samples
364.3, up to 366.3 at 75 yd west); the fan and the least-burn fallback skip an exact candidate failing it as `move`. A
failed check keeps the bot's Z and the path search, as before. Review: the unit flee's last resort
swapped the generic `MoveAway` for a copy that skips such a point too. uld3's Uldzap (7:57.254) and
Uldzab (8:01.544) took `frostbomb ok -90` to Z 803 after `frostbomb fallback (move22)`, every path
`nopath`; with the fan refusing it, `MoveAway`'s own -90 bearing would have flown them up. Reader
`--floor` (moves sent off the floor, bot-seconds above it, each stretch over 3 s with the move before
it) and `--pulse`'s two-healers-out time with the Hand Pulse deaths after it; tests for both. Findings doc: the fan's floor trap and
the P4 mana race; `pitfalls.md`: the off-mesh check can also rise to the grid height.

**Next window should show** (`--floor`, `--pulse`):

- No accepted move at Z 803 (`moves sent off the floor` only knockback follow-ons at 368-379) and no
  stretch above the floor longer than a knockback, except a walk off the room (uld3: 20-50 s, uld5 23 s).
- Hand Pulse unchanged until Q11 is built; the two-healers-out time and deaths after it are the baseline
  (36 of 43). Round 20's walk-backs still ~0.

**Not picked.** P2 storm 13 (no single mover). P4 mines 10 (mixed movers). The off-room detour and the
P4 disperse (Watch). ACU Plasma Ball 6.

**Questions for the user.**

- **Q11 (plan change): phase 4 runs out of healer mana.** Hand Pulse hits the raid for 11-18k a second
  through phase 4's 100-160 s, and once two of the four healers are dead or under 10% mana it kills: 36
  of window 32's 43 Hand Pulse deaths (of 78 before Berserk) came after that point, which fell at
  8:08-8:53 in five of six pulls. The priests run dry first: they cast Shadowfiend at ~1:10 and ~6:15
  and Hymn of Hope at ~3:50, so phase 4 gets neither. Options: (a) under Firefighter, bot priests hold
  Hymn of Hope and their second Shadowfiend (back at ~6:05-6:35) until phase 4 opens (6:40-7:35): about
  two fifths of a priest's mana each in phase 4, no DPS lost (uld4, the only pull never short, had its
  second Shadowfiend at 7:21); (b) the scenario takes a fifth healer at 25 (the roster drafts allow 5):
  a quarter more healing in phases 2 and 4, one DPS fewer, ~6% of phase 4's output, ~9 s on a clock B
  and C already lose by seconds; (c) keep. Recommendation: (a), then (b) if two healers still drop out
  before ~9:15.

**Shared code:** none (Mimiron flee fan and spot helper, findings doc, the `pitfalls.md` entry, reader and
its test, this log).

## Round 22 (build 6464b824a, round 21 built)

**Data:** window 34 (`window34-mimiron.md`, `--head 6464b824a`, one pull per pool, no DC veto), the
first on the profession rosters. Traces `603_<pool>_mimiron_<epoch>`: uld1 `…548883`, uld4 `…548880`,
uld5 `…548883`, uld6 `…548888`, uld2 `…548878`, uld3 `…548869` (epochs 17955488xx); windows 30 and 32
(`17955393xx`, `17955443xx-44xx`) for the Bomb Bot, taunt and pad baselines. Scratch `mim22/`.

| Pool | Out | P4 at | Deaths before Berserk |
|---|---|---|---|
| uld1 A | **kill** 9:10 | 6:51 | 3: P3 Flames; P4 mines 2 |
| uld4 A | **kill** 9:13 | 6:41 | 3: P2 Heat Wave; P4 Hand Pulse, mine |
| uld5 B | **kill** 9:05 | 6:31 | 4: P4 Plasma Ball, Shock Blast, Hand Pulse, mine |
| uld2 B | wipe 10:12 | 7:09 | 7: P3 Plasma Ball, Assault Bot; P4 mine, Frost Bomb 4 (9:53) |
| uld6 C | **kill** 9:51 | 7:12 | 6: P3 Water Spray 2, Bomb Bot; P4 mines 2, Hand Pulse |
| uld3 C | wipe 10:23 | 7:43 | 9: P2 Rapid Burst and Heat Wave 6 (5 melee, 3:26-3:31); P4 Water Spray 2, mine |

**Stop rules:** A (uld1 3, uld4 3) and B (uld5 4) met the done rule with hard mode real (64563 at
7.1-7.2 s, Emergency Mode at 2:23-2:27); C did not (uld6 6). Not polished. Bomb Bots were picked in
rounds 9 and 20 (the question); this round builds the user's Q10 answer, which State directs.

**Verdict on round 21 (flee legs refuse a spot off the floor): held in A, B and C.** `--floor`: no flee
leg at Z 803 (window 32: 8 in six pulls); moves sent off the floor are knockback follow-ons at Z 368-391,
and one P4 `combat formation move` to Z 803.11 (uld4 Ulduad, 7:35, 11 s up to Z 399.5), the generic
disperse the fan never screened (Watch). Hand Pulse baseline per `--pulse`: two healers out at 8:00
(uld6), 8:27 (uld2), 8:32 (uld5), 9:16 (uld3), never in uld1 and uld4; 3 Hand Pulse deaths before
Berserk, the 30 after it in uld2 and uld3 are Berserk.

**Change: Q10 (a), the off-tank takes the phase 3 Bomb Bots.** Not the worst failure (Bomb Bot 1 death;
window 32: 2, window 30: 12); the user's answer, built as directed.

- Baseline, `--bombbots` and the scratch: 28 bombs in window 34, 13 blew (chased 13, uld6's Uldwak dead;
  collateral 10, none dead), 0-2 taunted a pull, none on purpose. The victim a bomb spawns with sat
  10-23 yd off the spawn in 25 of 28 (3.7-9.8 in the rest), a ranged or healer in 19; the spawn is the
  ACU's ground point, within 2 yd of the room centre in uld1, uld3 and uld5, up to 5-6 in uld4 and uld6,
  6.5-18 in uld2.
- Taunts on bombs in windows 30-34 switched the chase within 250 ms: Growl 7 of 7, Death Grip 3 of 4,
  Righteous Defense 1 of 1 (Feral Charge only on arrival). All four class taunts are 30 yd, 8 s and off
  the global cooldown (DBC 355, 6795, 56222, 62124), against one bomb every 15 s.
- Pads, from adds' first sight: Junk and Assault Bots and fire bots come from the arms at ±60° and 180°,
  so the gaps centre on ±120°. Bystanders within 7 yd of a blast 9.5 yd out at +120° and -120° averaged
  1.25 and 1.24 over 18 pulls, no side better.
- Code (Mimiron only, both sizes and modes, with or without a player; a player as that tank does the job
  himself): `IsMimironBombTank` (`UldEncounter_Mimiron.cpp`) is the first living assist tank while only
  the ACU is up and not riding. `DeriveMimironSpreadSlot` gives him `p3bomb`: the ACU's ground point plus
  `ULDUAR_MIMIRON_BOMB_TANK_DISTANCE` 12 at 120° off the P3 centreline, clamped to the room; the arc
  spread walks him there with its hazard screens. `mimiron bomb bot taunt` (ACTION_RAID + 5) casts the
  class taunt on the live bomb not on him within 30 yd that is nearest its victim, then attacks it.
  `GetMimironBombBotBlast` lets him stand in his own bomb's blast instead of kiting. `mimiron bomb tank
  hold` zeroes reach, charge, tank face, set behind, follow, disperse and the generic taunts; his target
  guard zeroes the pickers; `mimiron bomb tank hold action` drops a non-bomb target so no ranged threat
  pulls adds and their melee onto the spot.
- Cost: he no longer picks up P3 adds; they dealt him 10-30k of their 100-410k a phase.
- Reader `--bombbots`: the first roster taunt per bomb, by whom and how long after first sight; blasts on
  the bomb tank (whoever held `p3bomb`); his distance off the ACU through P3 and from each of his bombs'
  spawn; his target drops. Test `BombTankPull`. Findings doc: the Bomb Bot section, the P3 tank slots,
  `slot` and `--bombbots` in "What a trace answers".

**Next window should show** (`--bombbots`, `--slots`, `--p3`):

- `p3bomb` held by the off-tank, median ~12 yd off the ACU and within 2 yd of it most of P3; target drops
  a handful, not one a tick.
- Most bombs taunted by him within ~0.5 s of first sight and blowing on him; chased ranged and healers
  near 0 except spawn blasts; collateral at or under 10 hits a window with nobody dead; the bomb tank
  never dead to a blast.
- No longer P3 (117-171 s) and no rise in Assault and Junk Bot damage on ranged and healers or in their
  kills. If melee stand in his blasts, the spot or its distance needs revisiting.

**Not picked.** P4 mines 8 (mixed movers; the disperse in Watch). The P2 storm 7: uld3's melee sector
lost 5 bots to Rapid Burst and Heat Wave 15-20 s after barrage 1 (`--spin`: raid health 94 to 72 in the
15 s after, `--wedge`: keep 33, 6 melee dead), a candidate for the next round. Water Spray 4 and the late
Frost Bomb 4, single pulls each.

**Questions for the user.** None new; Q11 stands as asked in round 21.

**Shared code:** none (Mimiron encounter, findings doc, reader and its test, this log).

## Round 23 (build 37cc72a94, round 22 built, stock spawn)

**Data:** window 46, the first on the stock spawn and the first 10n hard mode. `window46-mimiron-25n-job5.md`
and `window46-mimiron-10n-job4.md`, one pull per pool; window 36 (`--head 42bff9a03 --diff 25n`, epochs
17955547xx) for round 22's verdict and the spawn comparison. Traces `603_<inst>_mimiron_<epoch>`: 25n uld4
`23_1795604540`, uld5 `21_1795604468`, uld6 `24_1795604742`; 10n uld1 `19_1795604358`, uld2
`20_1795604391`, uld3 `22_1795604502`. Scratch `mim23/`. Hard mode real in all six (64563 at 6.96-7.19 s,
64582 at 2:10-2:21).

| Pool | Out | Deaths |
|---|---|---|
| 25n uld4 A | **kill** 9:10 | 1: P3 Water Spray |
| 25n uld5 B | **kill** 9:19 | 10: P2 Heat Wave 2 (3:18); P4 Hand Pulse 7 (7:45, 8:47-8:55), mine |
| 25n uld6 C | **kill** 9:45 | 6: P2 Rapid Burst 5 (3:23-3:28); P3 Water Spray |
| 10n uld1 A | wipe 5:46 | 11: P2 Heat Wave, Rapid Burst 2; P3 Water Spray 2, Junk Bot 2, Plasma Ball 2, Bomb Bot, Assault Bot |
| 10n uld2 B | wipe 5:47 | 11: P1 mine (healer); P2 Heat Wave; P3 Junk Bot 6, Bomb Bot, Assault Bot, Plasma Ball |
| 10n uld3 C | wipe 8:36 | 12: P3 (287 s) Bomb Bot 5, Assault Bot 3, Junk Bot 3, Water Spray |

**Stop rules:** 25n A met, B and C not; 10n none. Bomb Bots were picked in rounds 9, 20 (Q10) and 22; not
stuck, since round 22's design held where it ran (A) and never ran in B and C (below), and Q10 directs it.

**Spawn:** it does not explain the 25n difference (State, Spawn). uld5's 10 are the P4 mana race (two
healers out by ~8:45, Hand Pulse 7) and uld6's 6 the P2 storm uld3 also had in window 34; window 36's own
uld1 A wiped at Berserk with 30.

**Verdict on round 22 (off-tank takes the P3 Bomb Bots): held in A, never ran in B and C.** `--bombbots`:
A's DK taunted 2/4, 4/4 (window 36), 3/3 (46) at 25n and 2/4 at 10n, every blast on him, no 25n Bomb
Bot death in A. The bear bomb tank in B and C taunted 0 bombs in all eight pulls of windows 36 and 46
at both sizes (taunt action FAILED 4-9 a pull); Bomb Bot deaths there 5 in window 36, 6 at 10n.

**Failure picked: the bear bomb tank never in bear form (bug).** Not the worst by count (the 10n P3 adds
16, the P2 storm 11, below), but its root in C and part of B, and independent and small.

- Every bear dropped Dire Bear Form (aura 9634 removed) 22-24 s before P3, when VX-001's death fired `drop
  target` (`ChooseTargetActions.cpp:78`, non-combat engine). There his party heals take `caster form` as
  prerequisite (uld5: `drop target` 228.8 s, `caster form` 229.9 s, `rejuvenation on party`), and the bomb
  tank target guard zeroes every picker, so nothing selects a target or re-enters combat: 14-37 party
  heals from P3 on, 0% of P3 in bear form in all eight pulls.
- `ClassTauntReady` checks only the cooldown and `CanCastSpell` passes `SPELL_FAILED_NOT_SHAPESHIFT`
  (`PlayerbotAI.cpp:3616`), so `mimiron bomb bot taunt` fired on each bomb and Growl failed. The DK's
  Dark Command needs no form, which is why A worked.
- 10n uld3 C lost 2 ranged to bombs at 4:26 and 5:05, then P3 ran 287 s with the adds piling (Assault
  Bot alive up to 193 s, 3 landings for 78 points); 25n window 36 uld3 and uld6 lost 2 each.

**Fix** (Mimiron only, 10 and 25, both modes; a real player as bomb tank does his own form):
`MimironBombTankFormTrigger` / `Action` (`ACTION_RAID` + 5.5, above the taunt) cast Dire Bear Form, else
Bear Form, on a druid bomb tank out of them; the `mimiron bomb tank hold` block also zeroes `caster form`,
so the party heals' prerequisite never shifts him back (the heals then fail in form, harmlessly). Reader:
`--bombbots` prints the bomb tank's taunt action verdicts and a druid's share of P3 in a bear form (window
46: uld5 FAILED 4, 0%; uld3 FAILED 9, 0%; uld4 FAILED 1, OK 3). Test `BombTankPull`. Findings doc: the Bomb
Bot section and "What a trace answers".

**Next window should show** (`--bombbots`, `--p3`):

- B and C: the bear in a bear form ~100% of P3, taunt action mostly OK, most bombs taunted within ~0.5 s
  of first sight and blowing on him, Bomb Bot deaths near 0 at both sizes, the bomb tank never dead to a
  blast.
- 10n C keeps its ranged through P3's first minute and P3 shortens; if 10n still wipes in P3 with bombs
  taunted, the add pile is next (Watch).

**Not picked.**

- 10n P3 adds 16: downstream. A and B entered P3 3 and 2 down, a healer each (uld1 3:14, uld2 1:05), C lost
  two ranged to bombs; the main tank stays pinned and the off-tank on bombs, so Junk Bots did 241k into
  uld3's healers.
- P2 storm 11: mixed. uld6: the second Frost Bomb landed 17.9 yd off VX-001 (3:12.6, fuse to 3:24.5); all
  10 melee and 2 tanks fled into one 24° arc 28-37 yd south, `mimiron frost bomb guard` held their reach,
  and bursts carried by the clump hit all 12 a tick while Heat Wave landed (raid 91 to 62%). uld5's 2 melee
  died to Heat Wave just after that bomb's blast; 10n uld1 had no bomb then. A spread melee escape would be
  a positions question; one pull of evidence, not raised yet.
- Hand Pulse 7 (uld5, Q11 dropped); Water Spray 5; mines 2.

**Questions for the user.** None.

**Shared code:** none (Mimiron definition, trigger and action, reader and its test, findings doc, this log).

## Round 24 (build 06854755f, round 23 built, stock spawn)

**Data:** window 49 (`window49-mimiron-10n-job4.md`, six pulls; `window49-mimiron-25n-job3.md`, one) and
filler 47 on round 22's build (`filler47-mimiron-10n-job1.md`, `filler47-mimiron-25n-job2.md`). Traces
`603_<inst>_mimiron_<epoch>`: window 49 10n uld1 `18_1795611027`, uld2 `16_1795610997`, uld3
`17_1795611002`, uld4 `15_1795610986`, uld5 `21_1795611503`, uld6 `14_1795610924`, 25n uld5
`13_1795610900`; filler 47 10n uld4-6 `28_1795605526`, `29_1795605527`, `30_1795605512`, 25n uld1-3
`31_1795605531`, `32_1795605540`, `33_1795605546`. Hard mode real in all thirteen. Scratch `mim24/`.

| Pool | Out | Deaths |
|---|---|---|
| 10n uld1 A | wipe 4:34 | 11: P1 mine (healer, 0:25), Napalm Shell; P2 Rapid Burst 4, Heat Wave 5 |
| 10n uld2 B | wipe 7:20 | 11: P2 Rapid Burst; P3 Water Spray 5, Junk Bot 3, Assault Bot, ACU |
| 10n uld3 C | Berserk | 11: P2 Heat Wave (hunter); P4 Hand Pulse; Berserk 9 |
| 10n uld4 A | **kill** 9:08 | 1: P4 Rocket Strike |
| 10n uld5 B | Berserk | 10: P1 Plasma Blast (tank), Napalm Shell (mage); P4 Hand Pulse; Berserk 7 |
| 10n uld6 C | Berserk | 11: P2 Frost Bomb (hunter); P3 Bomb Bot; P4 Water Spray 2 (mage, shaman); Berserk 7 |
| 25n uld5 B | **kill** 9:15 | 11: P2 Rapid Burst 2; P4 Hand Pulse 6, Laser Barrage, mine |

**Stop rules:** not polished (25n has only B on this build; 10n B and C open). Not stuck: this round's
failure is new.

**Verdict on round 23 (bear bomb tank in bear form): held.** `--bombbots` on all five B and C pulls (10n
uld2, uld3, uld5, uld6, 25n uld5): the bear in a bear form 100% of P3, taunt action OK 4-5 and FAILED 0 a
pull (window 46: FAILED 4-9, 0%), 4-5 bombs taunted each (median 40-1206 ms after first sight), every
blast on him but one; Bomb Bot deaths 1 (uld6 collateral, 5:10) against 6 at 10n in window 46 and 10 in
filler 47.

**Not picked first: 10n P4 runs out the clock (plan question Q12).** `--p4pace`: the ACU sits 15.0 yd
above the chassis through every P4 (z 379.3/364.3, five pulls, both sizes); `IsWithinMeleeRange` is 3D
(`Unit.cpp:790`) and its reach 0 gives 5 yd. Melee aimed at it dealt their ranged spells only (bear
0.1-0.2k/s, rogue 0.4-1.0k/s; 174 `arc spread <-> reach melee` A-B-A in uld3). The ACU lost 0.33%/s with
both ranged alive (uld4, 134 s), 0.19% with one (uld3, ACU 8% at Berserk), 0.13% (uld5) and 0.11% (uld6,
none left from 7:23). The pair waits at the floor, so P4 lasts the ACU's HP over ranged damage.

**Failure picked: fire bots left by H3 are kept in P4 (bug).** Q4 culls them in H3 "so phase 4 starts
without them"; `ScanMimironFireBots` (`UldEncounter_Mimiron.cpp:2210`) folds live ones to the cull only
while `IsMimironPhase4Handover` reads a spent, unselectable ACU, so once P4 makes it selectable survivors
are kept again: excluded as targets, behind the splash guard.

- 2 of 11 H3s read opened with nine fire bots (10n uld6, filler 47 25n uld2). DPS spent the handover on
  leftover adds: uld6 melee on a Junk Bot then the Assault Bot 6:16-6:47, uld2 all 15 DPS on one Assault
  Bot 6:41-7:10; only the tanks hit fire bots.
- uld6: four into P4 at 36-56%, two alive at the end; Water Spray killed the mage at 7:23 (its last
  ranged DPS) and the shaman at 8:08, splash holds 41; the ACU then lost 0.11%/s, Berserk at 28%.
- 25n uld2: six into P4, one at 1-6% alive 7:50-10:00; Deafening Siren through P4, 184 raid-s silenced,
  splash holds 62; Berserk with the ACU at 2.5%, 30 dead.
- The other nine H3s ended with none (`--firebots`).

**Fix** (Mimiron only, hard mode, 10 and 25; a real player kills or ignores them as he likes): the fold
culls in P4 too (`IsMimironPhase4`), so a survivor stays a DPS priority target after leftover adds, off
the target exclusions and the splash guard. Healers run `mimiron set dps priority` in P4, so its fire bot
entry skips them as H3's trigger gate does, and they keep their part (`UldActions_Mimiron.cpp:1300`, review
fix; else a far fire bot would pull them off the row by `reach spell`). Nothing summons more in P4 (`SetData(1, 4)` resets the ACU's
events). Reader: `--p4pace` (parts every 30 s, loss rates, the ACU's height, aim and damage by role), test
`PacePull`. Findings doc: the ACU's height and what it means for melee, the off-tank and the pace; the
cull in P4.

**Next window should show** (`--firebots`, `--p4pace`): after an H3 that leaves fire bots, P4 closes
with none (gone = open within ~15 s), P4 Water Spray, siren and splash holds near 0, no healer aimed at
a fire bot; H3 and P3 unchanged.
With none left (most pulls) the fix is not exercised.

**Questions for the user.**

- **Q12 (plan change, roster): 10-man ranged damage on the P4 ACU.** The ACU hovers out of melee reach in
  P4, so only ranged attacks bring it down, and the other two parts must wait for it. 10-man brings two
  ranged DPS; with both alive P4 took 134 s and the kill came at 9:08, with one lost before or early in P4
  it ran past Berserk in three of six window 49 pulls. Options: (a) put a third ranged DPS among each
  design's first six (for example a warlock for the rogue), which changes every 10-man pull of every
  boss; (b) 10-man healers also hit the ACU in P4 while the raid is healthy (~1-2k/s, risks the Hand Pulse
  race); (c) leave it and waive the 10n stop rule for Mimiron. Recommendation: (a).

**Shared code:** none (Mimiron fire bot fold, reader and its test, findings doc, this log).

## Round 25 (build 0200b8827, round 23's code, stock spawn)

**Data:** window 50 (`window50-mimiron.md`, 25n, one pull per pool). Traces `603_<inst>_mimiron_<epoch>`:
uld1 `25_1795615039`, uld2 `26_1795615062`, uld3 `27_1795615070`, uld4 `28_1795615233`, uld5
`29_1795615273`, uld6 `30_1795615427`. Hard mode real in all six (64563 at 7.08-7.14 s, 64582 cast).
Scratch `mim25/` (bomb hits over 99 traces, spray stats and a ladder replay over the last 40).

| Pool | Out | Deaths |
|---|---|---|
| uld1 A | wipe 10:24 | 32: P4 Frost Bomb (healer 6:41), Hand Pulse 18 from 7:17, mines 2, then Self Repair: Plasma Ball 5, MK II 5, Flames 2 |
| uld2 B | **kill** 9:35 | 3: P3 Water Spray 2 (6:16); P4 Flames |
| uld3 C | **kill** 9:09 | 2: mines (P1, P4) |
| uld4 A | **kill** 9:34 | 8: P2 Rapid Burst; P3 Water Spray 4, Bomb Bot; P4 Frost Bomb (healer 7:15), Hand Pulse |
| uld5 B | **kill** 9:28 | 12: P2 Rapid Burst; P3 Bomb Bot 3; P4 Hand Pulse 8 (after 8:43) |
| uld6 C | **kill** 8:44 | 1: P2 Rapid Burst |

**Stop rules:** not polished (A open on this build; 10n B and C open on window 49's). Not stuck: `spray
unsafe` was picked once before (r5), the Frost Bomb escape bearing never.

**Verdict on round 24:** none, its build has no pulls. Round 23 (bear bomb tank) held again: every B and C
bomb tank in a bear form, uld2 and uld6 5 of 5 and 4 of 4 taunted on him; uld5 taunted 2 of 4.

**Failure picked: Water Spray escapes refused on every step (bug).** `MimironFireBotAction`
(`UldActions_Mimiron.cpp:1171`) tried the lane edge (5 yd less the bot's offset) and the far side (5
plus it); with six fire bots round the melee (12 lanes) both land in other lanes, so the fan logged
`spray none` and `spray unsafe` every tick and the bot stood in its line until the spray came. uld2
6:12.7-6:16.7: Uldyar, Uldyag and the tank Uldyaa 4 s in a lane, two dead; uld4 6:13.9-6:17.2 Ulduax 3 s,
dead. Last 40 traces: 142 hits, 30 dead, 10 of them within 3.5 s of a `spray unsafe` (37 hits). Replay of
the 170 stuck moments (lanes rebuilt as the C++ does): 25 not in a lane by the model, 40 cleared at the
edge step (the model's lanes differ), 80 at 8 yd, 25 at 12, none unresolved; out of every lane in a
median 0.8 s, at most 1.6.

**Second, independent and small: the Frost Bomb escape's 112.5° bearings (bug).** The fan takes the hop
onto 34 yd at any bearing to ±112.5°; past 90° the leg passes closer to the bomb than it starts, at
112.5° from 31 yd down to 28.6 over 30 yd. Over 60 traces the ±112.5° legs were 158 of 5,053 escapes and
the last leg before 11 of 20 blast hits on an escaping bot (9 dead); ±22.5-45° 1,020 legs, none. uld4
7:13.7: `combat formation move` took Ulduab 32.7→31 yd, the escape went `ok +113` (bearings to 90°
refused for mines and fire), hit at 29.2 yd.

**Fix** (Mimiron only, hard mode, 10 and 25, with or without a player):

- After the edge step both sides repeat at 8 and 12 yd (`ULDUAR_MIMIRON_FIREBOT_SPRAY_ESCAPE_LADDER`,
  notes `spray+8`, `spray+12`); only the last rung's far side takes the unscreened fallback.
- The Frost Bomb escape fan refuses a bearing past 90° (`ULDUAR_MIMIRON_FROST_BOMB_FAN_MAX`, counted as
  `bomb`); with all to 90° refused, the unit flee's fallback walks straight away.
- Reader: `--firebots` adds the `spray unsafe` notes, the Water Spray hits and deaths within 3 s of one,
  and ladder legs by rung, and counts a ladder leg as a spray step for walk-backs; `--bomb` adds escape
  legs past 90° and the blast hits whose victim's last escape was one. Tests for both. Findings doc:
  both fixes and the reader lines.

**Next window should show** (`--firebots`, `--bomb`): P3 `spray escapes refused on every rung` near 0
(window 50: uld2 133, uld4 20) with `ladder legs +8`/`+12` in their place, Water Spray deaths at 1 or
fewer a pull; `escape legs past 90 deg` 0 and no blast hit after an escape. Round 24's check stands: after
an H3 that leaves fire bots, P4 closes with none.

**Not picked.**

- uld1's stranded healer: needs navprobe of the east edge before a detour bound (State, failure 1).
- The `combat formation move` walk-in into the P4 bomb (Watch); the bearing fix covers uld4's death.
- uld5's Bomb Bots: 2 of 4 taunted, one on the pile at its first sample.
- The P4 tank-spot drag under Hand Pulse (uld1 7:11, 39 yd); Hand Pulse in the mana race (Q11 dropped).

**Questions for the user.** None.

**Shared code:** none (Mimiron action and constants, reader and its test, findings doc, this log).

## Round 26 (build 82c682723, refactor retest, rounds 24-25's code)

**Data:** window 55d (`window55d-mimiron.md`, 30 valid pulls, uld2 and uld4 also ran a frozen pull each)
and window 54 (`window54-mimiron.md`, `90d00fe28`, 30 valid plus 7 frozen). Traces `603_<inst>_mimiron_*`
from both reports; window 50's six for the before-r25 baseline. Scratch `mim26/` (phase spans, deaths by
phase and mechanic, landing DPS, ACU position, P2 burst carriers, taunt verdicts against the siren).

| Pool (55d) | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 10 | P2 Heat Wave and Rapid Burst 4 (3:20); P4 6 |
| uld4 A | kill 6 | P3 Water Spray 4, Bomb Bot; P4 Plasma Ball |
| uld19 A | kill 8 | P2 Rapid Burst 5 melee (3:21); P3 Bomb Bot 3 |
| uld11 B | kill 18 | P4 Hand Pulse and Flames (P3 158 s, P4 164 s) |
| uld26 B | wipe 31 | P1 mine; P2 7 (3:35-4:13); P3 244 s, P4 at 9:17 |
| uld29 B | kill 22 | P2 6 (3:31); P4 13 |
| uld3 C | kill 8 | P4 Hand Pulse and mines |
| uld21 C | wipe 32 | P1 mines 4; P2 2; P3 Bomb Bot 2, Junk Bot; P4 at 7:43, Berserk |
| uld24 C | wipe 32 | P2 Rapid Burst 7 (3:19-3:29); P3 210 s, P4 at 8:28 |
| uld27 C | wipe 32 | P1 4; P3 342 s, 18 fire bots, 17 Bomb Bots, adds 16 |

The other 20 pulls were clean (0-5). Before Berserk: P2 storm 39, P3 Bomb Bot 20, P3 Water Spray 16,
P3 adds 16 (uld27), P4 Hand Pulse 22, P4 mines 14, P1 16.

**Stop rules:** not polished (A 7, B 7, C 6 of 10). Not stuck: Bomb Bots were picked in r9, r21 and r23,
each for another cause (step length, the bomb tank plan, bear form; both later fixes held); the siren
never. The P2 melee arc was never picked.

**Verdicts.** r25 held in A, B and C: no escape refused on every rung in 60 pulls (window 50: 133 and
20), 95 and 24 ladder legs at +8 and +12 in 55d; Water Spray P3 deaths 0.3 a pull in 54 (A 2, B 4, C 3),
0.5 in 55d (A 4, B 3, C 9, uld27 6) against 1.0 in window 50; no Frost Bomb leg past 90° and no hit after
one, 4 blast hits a window. r24 held on its one case (uld21: 6 fire bots into P4, 0 at its end, 322 bot-s
aimed). Refactor retest: by mechanic the same as window 54 except the P2 melee deaths (below) and P3's
pace (State, Watch); cooldown timing, Rapid Burst exposure (cone 4.5 ticks a bot-cast) and the storm's
intake (480-750k in the 15 s after barrage 1) match window 54.

**Failure picked: the P2 storm, melee killed by bursts a melee carries (plan change, Q14).** Rapid Burst
aims at a random player and hits the 60° cone off VX-001 (findings § "Rapid Burst and Hand Pulse are 60°
cones"). `p2melee` holds every melee and tank on one arc, ±45° off VX-001's back on the 9 yd ring, 5 yd
(~32°) slot tolerance (`ULDUAR_MIMIRON_PHASE2_MELEE_HALF_ANGLE`), so a burst on one melee hits a median
7 of them (58% of the living melee and tanks in 54, 64% in 55d; a ranged carrier hits a median 0). Of
55d's 40 P2 deaths, 19 were melee or tanks under a melee-carried burst (uld19 5 at 3:21-3:25, uld26 3,
uld1 3, uld8 2, uld29 2, uld24 2); window 54 had 7 of 16. Bots do what the plan says; only a new layout
cuts it.

**Second, independent and small: Deafening Siren silences the bomb tank's taunt (bug).** Over 60 pulls
every failed `mimiron bomb bot taunt action` (49 and 63) came while the bomb tank carried 64616, and none
of 211 that landed: Growl and Dark Command fail silenced. The screen in `IsMimironSpotFireBotSafe`
(`Jobs/MimironHazards.cpp`) kept only casters and healers out of the siren, so the bomb tank, standing
12 yd off the ACU's ground point where fire bots pass, was silenced a median ~38% of P3 (16-87%; uld20
87%: 0 of 4 bombs taunted, 3 dead). In 55d 43 bombs went untaunted after such a failure: 36 blast
victims besides a tank and 17 of the 20 Bomb Bot deaths (A 6, B 5, C 6), against 8 victims and 1 dead
for the 116 taunted bombs. Window 54: 36 such bombs, 6 dead.

**Fix** (Mimiron only, 25-man hard mode; 10-man has no siren and keeps every path):

- `IsMimironSirenScreened` adds the bomb tank (`IsMimironBombTank`, the first living assist tank in P3)
  to the casters and healers: his own spot is judged at 13 yd, his slot and every destination clear 17,
  and `mimiron fire bot action` hops him to 19. A player in that job is never moved; the same code runs
  with or without one.
- Reader: `--bombbots` adds the bomb tank's share of P3 under any fire bot's siren (overlapping sirens
  held until the last lifts), the taunts that failed under it, and the bombs no bomb tank taunted after
  one with their kills and victims besides a tank. Tests for both. Findings doc: the siren paragraph,
  the screen's roles, the reader line.

**Next window should show** (`--bombbots`): taunts failed under the siren near 0 (55d: 63), the bomb
tank silenced well under the 55d median ~38%, bombs left untaunted after one near 0 and P3 Bomb Bot
deaths 5 or fewer over 30 pulls (55d 20). Cost to watch: his "within 2 yd of 12" share (55d median 50%,
13-83%) and victims of taunted bombs (55d 8, 1 dead) must not rise; a siren hop toward the melee pile
would put his blast on them.

**Not picked.**

- P3 pace after the refactor (State, Watch): one build, and the main tank's late `p3tank` arrival is
  there in window 54 too; its approach waits for a fire-free leg by design.
- Water Spray 16: uld27's meltdown 6; uld9's 3 melee in one lane at 5:53.
- P4 Hand Pulse (mana race, Q11 dropped) and mines (mixed movers).
- P1: uld21's 35 mine hits (`set behind` 11, target approach 8) and uld27's Shock Blast, one pull each.

**Questions for the user.**

- **Q14 (P2 melee layout).** In phase 2 every melee and tank stands on one arc behind VX-001. Rapid
  Burst picks a random player and hits everyone in a 60° cone toward them, so when it picks a melee it
  hits about 7 of the 12 melee and tanks. That killed 19 of the 40 bots lost in phase 2 in the newest
  window, and two of its four wipes started there. Choice: (a) split melee and tanks into two clumps 90°
  apart behind VX-001 (its back ±45°), half each, slots held within ±15° so a burst on one clump never
  reaches the other or the ranged: about half the melee a burst instead of ~60%; (b) three clumps (back
  and ±60°), a third each, but the outer clumps sit 30° from the ranged cones, so slots within ±10°
  (~1.5 yd) and more walking under the barrage; (c) keep one arc. Recommendation: (a), the only split
  that keeps a 30° margin on every side.

**Shared code:** none (Mimiron hazard screen, reader and its test, findings doc, this log).

## Round 27 (build 6d49b57ea, r26 built)

**Data:** window 56 (`window56-mimiron.md`, 30 valid pulls, one per pool, no freeze). Traces
`603_150`-`603_180_mimiron_*` from its pulls table. Scratch `mim27/` (deaths by phase and mechanic,
healer mana at the P3 and P4 opens, priest mana cooldown casts); the reader's `--bombbots`, `--burst`,
`--pulse` and `--walk` on all 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 8 | P1 Flames; P4 Hand Pulse 4, mines 3 |
| uld13 A | kill 11 | P2 Heat Wave 4, Rapid Burst 3 (3:15-3:44); P4 mines 2 |
| uld22 A | kill 7 | P2 3 (3:16-3:27); P3 Bomb Bot; P4 mines 2 |
| uld5 B | wipe 31 | P4 Hand Pulse 22, Plasma Ball 5 (two healers out 7 s into P4) |
| uld11 B | wipe 30 | P2 5 (3:28-3:33); P4 3, then Berserk 22 |
| uld17 B | wipe 31 | P3 3; P4 Hand Pulse 12 (8:22-8:41), then Berserk 12 |
| uld20 B | wipe 30 | P2 2; P4 Hand Pulse 7, mines 3, then Berserk 15 |
| uld23 B | wipe 30 | P2b Frost Bomb 3; P3b Hand Pulse 5; P4 4, then Berserk 14 |
| uld14 B | kill 6 | P2 Frost Bomb; P4 Hand Pulse 2 |
| uld18 C | kill 8 | P1 mine; P3 Junk Bot; P4 Hand Pulse 4 |

The other 20 pulls were clean (0-5). Before Berserk: P4 Hand Pulse 69 (B 53), P2 25, P4 mines 21 (A 16),
Plasma Ball 14 (B 10), P3 Water Spray 10, P4 Flames 6, P3 Bomb Bots 5, P1 5.

**Stop rules:** not polished (A 7, B 4, C 9 of 10). Not stuck: the P2 melee arc was picked once (r26, a
question); Hand Pulse was last asked in r21 (Q11), never built.

**Verdict on r26 (bomb tank siren screen): held in A, B and C.** `--bombbots` over 30 pulls: taunts
failed under the siren 1 (55d 63), the bomb tank silenced a median 2% of P3 (55d ~38%), bombs left
untaunted after a failure 1 with no victim (55d 43, 36 victims), 130 of 140 bombs taunted, P3 Bomb Bot
deaths 5 (A 3, C 2, B 0; 55d 20). Cost: his "within 2 yd of 12" share fell to a median 29% (55d 50%) and
taunted bombs hit 17 bystanders, 3 dead (55d 8, 1): watch, not worth undoing at 15 fewer deaths.

**B's five wipes.** Not r26: B's bomb tank lost no bombs (0 Bomb Bot deaths) and its P3 ran 117-157 s.
They are Q11's mana race: two of four healers out in P4 in 7 of 10 B pulls (uld5 6:38, uld17 7:55, uld20
7:50, uld11 8:41, uld23 9:18), A 3 and C 4, all late. B's holy priest entered P4 at 11-37% mana in 6 of
10 (C's priests 21-84%). B's two healing priests cast Hymn of Hope at 3:37-5:58 in 17 of 18 (uld2's
holy priest held his to 7:59: no healer out there) and their second Shadowfiend before P4 opened in 11
of 18, every one in the three B pulls that wiped at Berserk with healers out (uld11, uld17, uld20). One
build, so no regression called on B; Q11 was dropped only because Mimiron met the done rule, so it goes
back to the user as Q15.

**Built: Q14, the user's answer (2026-11-26).** Rapid Burst hits the 60° cone off VX-001 toward a random
player; `p2melee` spread every melee and tank over ±45° of VX-001's back, so a burst on a melee hit a
median 6 of 11 (`--burst`, per pull 36-82%) and both halves of the arc in 184 of 243 melee-carried casts.

**Fix** (Mimiron only; hard-mode P2, 10 and 25; P4's `p4melee` arc and normal mode unchanged):

- `MimironMeleeArcIndex` (`Jobs/MimironWedge.cpp`) counts the arc as before; `MimironPhase2ClumpOffset`
  puts the first half in group order at back −45°, the rest at +45°, each on one point of the 9 yd ring
  (`Jobs/MimironSpread.cpp`). A death moves at most the boundary bot across.
- `GetMimironSpreadSlot` gains a tolerance out: 2 yd for `p2melee` (`ULDUAR_MIMIRON_PHASE2_CLUMP_TOLERANCE`,
  13° on the ring, inside `_CLUMP_HALF_ANGLE` 15°), 5 elsewhere; the arc spread walk, the formation guard
  (`MimironDefinition.cpp`) and the fire dodge's "toward the slot" read it.
- `GetMimironOtherClumpSector`: melee P2 slot substitutes (`Jobs/MimironApproach.cpp`) and the Frost Bomb
  fan (`Classes/MimironActions.cpp`) also refuse the other clump ±45°; ranged refuse the back ±90° (was
  ±75°). An emptied fan still sweeps unscreened.
- A real player in the melee keeps his index, so the bots' clumps are the same with or without one.
- Reader: `--burst` adds the melee-carried casts, the melee and tanks hit (median and share) and how many
  hit both clumps by the `p2melee` slot index; test. Findings doc: the P2 melee paragraph, the Frost
  Bomb screen, the formation guard, the reader lines.

**Next window should show** (`--burst`): melee-carried casts hitting both clumps near 0 (56: 184 of
243), the melee and tanks hit at most the carrier's clump, 6 of 11-12 (56: median 6 of 11, a pull's
median up to 9, so the median itself barely moves), P2 Rapid Burst deaths of melee and tanks down. Costs
to watch: melee P2 walking (`--walk`, 56 median 19.3%, arc spread 8%), P2 length (56 median 81 s), melee
Frost Bomb flee `none`/`fallback` notes.

**Not picked.** P4 mines 21 (A 16) and Plasma Ball 14: both mixed movers, one composition each. P3
Water Spray 10 (uld30 3 in one lane at 5:31). P1 5.

**Questions for the user.**

- **Q15 (P4 healer mana, Q11 asked again).** B lost five of ten pulls in phase 4: Hand Pulse hits the
  whole raid, and once two of four healers are dead or out of mana it kills. That happened in 7 of 10 B
  pulls, once 7 s into phase 4. B's holy priest started phase 4 with 11-37% mana in 6 of 10, because
  both priests spend Hymn of Hope near the end of phase 2 and their second Shadowfiend near the end of
  phase 3. Choice: (a) under Firefighter, bot priests hold Hymn of Hope and the second Shadowfiend until
  phase 4 opens (Q11 (a), no DPS lost); (b) a fifth healer at 25 (one DPS fewer, ~6% of phase 4's
  output); (c) keep. Recommendation: (a), then (b) if B still loses two healers before ~9:00.

**Shared code:** none (Mimiron slots, screens and tolerance, reader and its test, findings doc, this
log).

## Round 28 (build 42db19dba, r27 built)

**Data:** window 57 (`window57-mimiron.md`, 30 valid pulls, one per pool, no freeze, hard mode real in
all 30), against window 56 (r26). Traces `603_125`-`603_161_mimiron_*` from its pulls table. Scratch
`mim28/` (deaths by phase and mechanic, P2 deaths located, Rapid Burst cross ticks by carrier spot, P2
leg landings, P2 intake by source); the reader's `--burst`, `--walk`, `--fire`, `--bomb`, `--p4pace`,
`--phases` and the new `--mana` on all 60.

| Pool | Out | Deaths |
|---|---|---|
| uld7 A | kill 11 | P2 Heat Wave 2; P4 mines 2, Hand Pulse 2, Flames, Frost Bomb; P3b 3 |
| uld19 A | kill 6 | P4 mines 3, Hand Pulse, Rocket Strike; P3b mine |
| uld22 A | wipe 33 | P2 3; P3 5 (Bomb Bots 3) over 201 s, P4 from 8:07; Berserk 25 |
| uld25 A | wipe 33 | P2 melee 4 (Rapid Burst 3, 3:21-3:27); P4 169 s, done 9:55; Berserk 26 |
| uld28 A | reset 1 | P2 Rapid Burst |
| uld8 B | wipe 30 | P2 2; P4 Hand Pulse 16 from 7:52; Berserk 11 |
| uld11 B | wipe 31 | P2 8 (Heat Wave 4, Rapid Burst 3); P3 7 over 207 s; P4 from 8:25 |
| uld23 B | wipe 30 | P2 2; ACU down first at 8:43, Self Repair; Berserk 27 |
| uld29 B | wipe 30 | P2 11 (Rapid Burst 6, Heat Wave 4); P3 17 (adds 15) over 324 s, no P4 |
| uld3, 6, 9, 15, 30 C | kill 6-9 | P3 Water Spray 8; P4 mines 7, Plasma Ball 2; P2 4; Berserk 4 |
| uld18 C | wipe 32 | P4 Flames 5; MK II Self Repair 9:34 with the ACU at 6.4%; Berserk 25 |
| uld27 C | wipe 32 | P4 from 7:41, done 10:02; Berserk 27 |

The other 14 were clean (0-5). Before Berserk: P2 43 (window 56 22 + P2b 5), P4 Hand Pulse 41 (B 27),
mines 27, P3 Water Spray 25, P3 adds 25, Plasma Ball 12, P4 Flames 10.

**Stop rules:** not polished (A 5, B 6, C 3). Not stuck: the P2 storm was picked in r27 (a question
built) and now; Hand Pulse was never fixed in code.

**Verdict on r27 (two clumps): not held; kept and fixed.** Its own checks: bursts reaching both clumps
59 of 235 melee-carried casts (56: 184 of 243; A 20/78, B 19/74, C 20/83); melee and tanks hit a median
6 of 11 a cast (as expected); melee P2 walking 19.6% (19.4), arc spread 8% (8.5); P2 a median 83 s (81).
But the deaths it targeted rose: P2 Rapid Burst on melee and tanks 2 → 13 (A 1 → 4, B 1 → 7, C 0 → 2),
all P2 deaths A 11 → 13, B 9 + 5 → 26 (uld29 11, uld11 8), C 2 → 4.

**Root cause: melee leave the clumps for the wedge's half.** Melee-to-melee burst ticks fell 7,085 →
5,729, but cross ticks doubled (melee>ranged 589 → 1,264, ranged>melee 601 → 1,205), ranged Rapid Burst
intake +1.8M, melee flat. Melee-carried casts from the wedge's half of VX-001 rose 18 → 43, their ticks
on ranged 405 → 1,078; 30 of those carriers stood within 13 yd of VX-001 (56: 13), 8 still under it.

- Flames dodge (`Classes/MimironActions.cpp` `MimironDodgeFlamesAction::Execute`): a bot on its slot
  aims the fan at its current target, VX-001 for melee, with an 8-12 yd hop from the 9 yd ring, and
  `FleeFan` gets no sector screen: 518 of 920 P2 melee dodges ended on the wedge's half (56), 693 of
  1,249 (57). A clump is one fire target: melee and tank P2 Flames 3.2M → 4.5M (+39%), dodges +37%.
- Frost Bomb flee: the clump screen leaves each clump 90° of the fan, an empty fan swept unscreened next,
  and melee escapes ending on the wedge's half went 6% → 26%.

**Fix** (Mimiron only; hard-mode P2 only, where `GetMimironOtherGroupSector` is valid; 10 and 25):

- `FleeFan` sweeps clump+wedge screened, then wedge only (`clumpScreen` false), then unscreened, then the
  fallback; ranged have no clump sector, so theirs is unchanged.
- The flames dodge passes `sectorScreen` through the position overload of `MoveAwayClearOfMines`, so
  every rung runs the three sweeps.
- Q15 (`MimironDefinition.cpp`): `mimiron hymn of hope hold` zeroes `hymn of hope` for healer priests
  while Firefighter is live and P4 has not opened; `mimiron shadowfiend hold` zeroes `shadowfiend` in P3
  and the handovers whose staging unit is the ACU or a riding VX-001. Bots only by nature, so a real
  priest is untouched.
- Reader: `--burst` adds melee-carried casts from the wedge's half and their ranged ticks; `--fire` the
  P2 melee and tank dodges ending there; new `--mana` (healer mana at P2/P3/P4 open, Hymn of Hope and
  Shadowfiend casts by phase); tests. Findings doc: the bomb flee screen, the flames dodge, the clump
  paragraph, the P4 mana paragraph, the reader lines.

**Next window should show:** `--fire` P2 melee dodges on the wedge's half well under half (57: 693 of
1,249); `--burst` melee-carried casts from that half under 18 (57: 43) and cross ticks back near 600
each way, both clumps still ~25%; P2 deaths near 22 and melee Rapid Burst deaths 2-4. Q15 in `--mana`:
healer priests' Hymn of Hope and second Shadowfiend in P4 (57: 43 of 46 and 35 of 44 before), B's
priests at P4 open above a median 33%, two healers out later in `--pulse`, B's P4 Hand Pulse deaths
under 27. Costs: melee P2 uptime (screened dodges land 13-16 yd out), P2 length, flames `none` notes;
Q15 gives up a late second Hymn inside P4 (57: 6 of 47 priests, 8:16-9:47, after a first by 3:47).

**Not picked.** The P4 rendezvous (two a window in 56 and 57; uld18's melee took the pair to 0.2/1.3%
with the ACU at 6.4%): next candidate. Mines 27 and Water Spray 25: mixed movers. Long P3s: one build.

**Questions for the user.** None.

**Shared code:** none (Mimiron's own flee fan and blocks, reader and its test, findings doc, this log).

## Round 29 (build 9dcd80ed2, r28 built)

**Data:** window 59 (`window59-mimiron.md`, 30 valid pulls, one per pool, no freeze; Summon Flames
(Initial) and Emergency Mode cast in all 30). Traces `603_61`-`603_90_mimiron_*` from its pulls table.
Scratch `mim29/` (deaths by phase and mechanic, P2 deaths by time into P2, P2 intake by source, rocket
deaths with marker reads and flee notes); the reader's `--fire`, `--burst`, `--mana`, `--pulse`,
`--mines`, `--wedge`, `--spin`, `--heal`, `--flips` on all 30, `--mines`, `--wedge`, `--flips` on
window 57's 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld4 A | kill 9 | P2 Rapid Burst 2; P4 mines 3, Hand Pulse 3, Flames |
| uld25 A | wipe 33 | P2 8 (3:23-3:57, 4 melee in 0.4 s); P4 mines 2, Shock Blast; Berserk 22 |
| uld2 B | kill 7 | P1 Plasma Blast; P4 Rocket Strike 3, Hand Pulse 2, Laser Barrage |
| uld14 B | kill 7 | P1 MK II melee; P4 mines 3, Hand Pulse, Flames; H4 mine |
| uld17 B | kill 8 | P2 Flames; P4 Hand Pulse 2, Flames 2, Shock Blast; P3b Hand Pulse; H4 mine |
| uld26 B | kill 9 | P2 Rapid Burst; H2 Rocket Strike; P4 Hand Pulse 4, Plasma Ball, Flames, mine |
| uld3 C | kill 6 | P1 mines 2; P3 Bomb Bots 2; P4 mine, Flames |
| uld6 C | kill 6 | P2 Frost Bomb, Heat Wave; P3 Water Spray; P4 mines 2, Shock Blast |
| uld9 C | wipe 31 | P2 13 (3:12-3:19); P3 Assault Bots 11, Water Spray 3, Bomb Bots 2, 2 more |
| uld27 C | kill 11 | P2 Heat Wave; P4 Hand Pulse 5, mines 3, Shock Blast 2 |

The other 20 were clean (1-5).

**Stop rules:** not polished (A 8, B 6, C 6). Not stuck: the P2 storm was picked in r26 and r28 (r27
built Q14) and is not picked now; Rocket Strike was never picked.

**Verdict on r28: held by its checks, P2 deaths flat; Q15 held.**

- `--fire`: P2 melee and tank dodges ending on the wedge's half 322 of 1,299 (57: 693 of 1,249); A 55/307,
  B 124/479, C 143/513.
- `--burst`: melee-carried casts from the wedge's half 25 (57: 43; A 4, B 7, C 14), their ranged ticks
  468 (1,078); cross ticks 596 and 619 each way (1,264, 1,205); both clumps hit in 75 of 254 (30%).
- P2 deaths 45 (43): A 13 → 16, B 26 → 9, C 4 → 20; melee Rapid Burst 15 (13). 26 of them in uld9,
  uld25 and uld28.
- `--mana`: Hymn of Hope 39 of 43 casts in P4 (one P3b), the second Shadowfiend 46 of 47. B's priests open
  P4 at a median 14% (the r28 forecast of "above 33%" was wrong: the held cooldowns land after the open),
  B's P4 Hand Pulse deaths 27 → 14, two healers out in 6 of 10 B pulls, from 8:08 on except uld2 (two
  priests under 10% mana at the open, back after Shadowfiend and Hymn at 6:52-6:54). B wipes 4 → 0.

**Not picked: the P2 storm (45).** Every cascade is 57-67 s into P2: the first barrage, its settle walk,
Heat Wave and Rocket Strike, then the second Frost Bomb lands among 13-23 bots and healers flee (`--heal`
uld9: healers moving 75-100% 3:00-3:08, raid 88% → 47%). Melee P2 intake by source against window 56:
Rapid Burst 13.5M (13.8M), Heat Wave 17.5M (16.5M), Flames 5.1M (3.2M). The settle turn (`--wedge`) fits
window 59 (≥70°: 29 dead in 14 pulls, else 6 in 16) but not window 57 (≥70°: 2 dead in 6, keep: 10 in
11), so no question on one build. Mines (27): mixed movers; the barrage dodge's 8 come from a ring step that
already prefers a mine-clear spot and crosses mines only when none is left. Hand Pulse (26): Q15's first window.

**Failure picked: Rocket Strike dodges that never ran or stood still (8 deaths, bug).** The trace has no
marker position (34047 appears only as the damage source), so each death is read off the victim's notes
and legs (`--rockets`, new):

- uld26 H2 3:55.0, uld22 P3b 8:23.1, uld12 H4 8:56.9: no rocket note at all. `IsMimironRocketDodgeDue`
  (`Jobs/MimironDodges.cpp`) returned false unless VX-001 was alive in `possible targets no los`
  (`GetUldUnitByEntry`, `Shared/UldTargets.cpp:15`): not in the handover, not during Self Repair.
- uld2 P4 8:16.7 Uldyap: `rocket unsafe (fire14 rocket8)` at 8:12.657 (a second marker near), stood 4 s.
- uld2 P4 8:39.18 Uldyaw and Uldyan: `MimironShockBlastAction::Execute` returned `IsMelee` for melee
  already clear (OK 8:38.51, 8:38.67) while arc spread legs (`detour +35`, `+50`) carried both across
  the marker; Uldyaw had fled it at 8:37.793 (`rocket ok`) and was walked back 0.6 s later.
- uld7 P4 7:11.97: a Frost Bomb escape leg (7:11.308) ran into a marker; `rocket locked` behind it.
- uld29 P4 7:29.62: `rocket fallback (move22)` at the east edge (2796, 2571), stood 5 s: not covered.

**Fix** (Mimiron only; every phase, 10 and 25, normal and hard; no player branch):

- `IsMimironRocketDodgeDue` reads the marker alone, in the room.
- The Shock Blast action's melee hold returns false when a rocket dodge is due.
- `MimironRocketStrikeAction` sweeps without fire, then with fire allowed (`rocket fire`) before the
  fallback.
- `IsMimironLegRocketSafe` (`Jobs/MimironHazards.cpp`, run radius 5 yd, markers the bot starts inside
  skipped): the flee fan counts a crossing leg as `rocket`; the slot approach's direct leg, detours,
  cross and stranded legs refuse it, `approach none rocket` when nothing passes; the main tank's anchor
  walk (`IsMimironSpreadWalkDue`, the drag that moves the P4 stack) holds on it as on a bomb leg
  (review).
- Reader `--rockets` (per-phase rocket flee outcomes; each Rocket Strike death with its last rocket note
  and leg) and its test; findings doc paragraph, `flee` and `approach` rows, reader line.

**Next window should show** (`--rockets`): Rocket Strike deaths at most 2 (59: 8, 57: 3, 56: 7), none in
H2, P3b or H4, none after `rocket unsafe`, `rocket fire` notes where P2 ran `rocket fallback` (59: 66).
Costs: more `approach none rocket` and detours in P4, Shock Blast melee walking back during a rocket.

**Questions for the user.** None.

**Shared code:** none (Mimiron's dodges, flee fan and approach, reader and its test, findings doc, this
log).

## Round 30 (build 26ff1522a, r29 built)

**Data:** window 61 (`window61-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30). Traces `603_91`-`603_120_mimiron_*` from its pulls table; windows 56, 57, 59 (builds 11-26 17:13,
19:52, 23:19) for the bomb baseline. Scratch `mim30/` (deaths by phase and mechanic with Berserk split,
P2 deaths with 8 s intake, burst timelines and positions, P2 bomb windows: deaths, cone population and
Rapid Burst intake, an offline rebuild of the bomb flee fan per escape note); the reader's `--phases`,
`--rockets`, `--spin`, `--burst`, `--wedge`, `--p3`, `--bomb`, `--pulse`, `--mana` on all 30.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld4 A | wipe 31 | P1 mine; P2 19 (10 in the 16 s after the 3:07 bomb); P3 Assault 6, Junk 5 |
| uld5 B | wipe 31 | P1 Shock Blast; P2 5, H2 1; P3 7 over 339 s; Berserk 16 |
| uld20 B | wipe 30 | P2 Heat Wave; P3 3 over 212 s; P4 Laser Barrage 2; Berserk 24 |
| uld29 B | kill 14 | P2 4; P4 Hand Pulse 7, mines 3 (two healers out from 7:21) |
| uld3 C | kill 9 | P2 4 melee (one 12-melee pile after the bomb); P3 2; P4 Shock Blast; Berserk 2 |
| uld12 C | wipe 31 | P3 Bomb Bot; P4 Hand Pulse 14 (8:59-9:17), Plasma Ball 3, Rocket Strike; Berserk 12 |
| uld27 C | wipe 31 | P2 4 melee (a pile); P3 2; P4 176 s: Hand Pulse 3, mines 3, Plasma Ball 2; Berserk 16 |

The other 23 were clean (0-5).

**Stop rules:** not polished (A 9, B 7, C 7). Not stuck: the P2 storm was picked in r26 and r28; this is
its third pick (Stuck watch).

**Verdict on r29 (Rocket Strike): held in A, B and C.** `--rockets`: Rocket Strike deaths 1 (59: 8, 57:
3, 56: 7), uld12 P4 8:55 after `rocket fire fallback`, during its Hand Pulse collapse; none in H2, P3b or
H4; no `rocket unsafe`; `rocket fire` sweeps where P2 ran out (`rocket fire fallback` 2-14 a pull). Cost:
392 `approach none rocket` notes over 30 pulls.

**Failure picked: melee bomb escapes merge the clumps or cross onto the wedge (bug against Q14).**
Each of the 16 pulls with P2 deaths lost bots 52-72 s into P2, the fuse and blast of the bomb summoned
~51 s in (spawn 3:07-3:22). That bomb lands on a burning node near VX-001 and catches 10-12 melee.
uld4: bomb 13.6 yd off VX-001 on clump a (`frostbomb ok +0`, no refusal counted: the note is the last
pass's), the melee fled through the boss to 23-36 yd at 0-15° off the wedge's centre (positions at
3:16), and 10 died 3:20-3:23 with 15-31k of Rapid Burst each in 8 s. uld27 and uld3: both clumps'
escapes ended in one 12-melee pile 26-29 yd out (uld3: clump a `-68`, clump b `-90`, destinations 5 yd
apart; 11 melee in one burst at 3:19.3).

- `FleeFan` (`Classes/MimironActions.cpp`) sweeps clump+wedge screened, then wedge only, then
  unscreened; each pass keeps the 5 yd fire screen and the live Rapid Burst cone. The fuse outlives a
  fire tick and the 3 s cone, yet those refusals dropped the sector screens first.
- New reader sorting (`--bomb`): melee and tank escape legs after the second bomb on the wedge's half 53
  of 261 (20%), in the other clump's 45° 39 (15%); window 59 29 of 265 and 49, 57 55 of 249 and 16, 56
  (one arc) 19 of 315.
- Offline rebuild of the fan per escape note (fire nodes, the live cone, floor at 44 yd): of 74 escapes
  landing in the other clump or the wedge, 15 lost the own side only to the live cone, 11 only to fire,
  40 had no own-side bearing at all; the unscreened pass took the bearing nearest straight away, the
  wedge's centre, where a bearing 86-178° off it was open in most.
- Effect: Rapid Burst intake in the 16 s after the second bomb a median 1.29× the rest of P2 (59 1.11, 57
  1.27, 56 1.14); bombs at ≥1.6× killed 2.1 a bomb against 0.93.

**Fix** (Mimiron only; hard-mode P2, where the sectors are valid, 10 and 25; P4 and normal mode keep
every path; no player branch):

- Before the bomb flee drops a sector screen it resweeps with the same screens, refusing only a burning
  spot (3.5 yd) and skipping the live cone on a leg of 3 s or more (`ULDUAR_MIMIRON_RAPID_BURST_SECONDS`),
  noted `frostbomb fire ok`.
- The unscreened pass starts from the bot's own side (`toward` = the other group's sector centre + 180°).
- Reader: `BOMB_FLEE` reads `frostbomb fire`; `--bomb` sorts P2 melee and tank escape legs (own side,
  other clump, wedge) and counts fire sweeps; test. Findings doc: "A bomb escape gives up fire before a
  sector", the `flee` row and the `--bomb` line.

The model forecasts wedge landings 44 → 24 of 185 escape notes (59: 23 → 1, 57: 38 → 4).

**Next window should show** (`--bomb`, second bomb on): melee escape legs on the wedge's half under 10%
(61: 20%), other clump at most ~18% (61: 15%), `frostbomb fire` sweeps in most pulls; P2 deaths in the
16 s after that bomb well under 38, P2 deaths under 45, melee P2 Rapid Burst deaths under 22. Costs: melee
P2 Flames intake (59: 5.1M) and fire ticks right after an escape.

**Not picked.** P4 Hand Pulse 28: Q15 holds; uld12's collapse came with healers in, the rest after long
P3s drained B's priests. P3 adds 26: uld4's 11 followed 18 P2 deaths. Long P3s (uld5, uld20): one build.
Mines 16: mixed movers.

**Questions for the user.** None.

**Shared code:** none (Mimiron's flee fan and a constant, reader and its test, findings doc, this log).

## Round 31 (build after 0241babb6, r30 built)

**Data:** window 62 (`window62-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), window 61 (`window61-mimiron.md`) for the before side. Traces `603_61`-`603_90_mimiron_*` from its
pulls table (61: `603_91`-`603_120`). Scratch `mim31/`: deaths by phase and spell with Berserk split, the
16 s from the second bomb by role and spell, each Rapid Burst there with carrier and victims' range off
VX-001, the clumps' escape bearings, an own-quarter escape model. Reader `--bomb` (this round's lines)
and `--burst` on all 60; `--pulse`, `--mana` on uld2, uld20, uld12, uld23.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 6 | P2 2 (healer burst 3:39, Heat Wave); H2 burst; H3 spray; P4 mine, Hand Pulse |
| uld10 A | kill 11 | P2 4 (3:21-3:47); P3 Bomb Bot, fire bot; P4 3 + P3b 2 Hand Pulse |
| uld13 A | kill 7 | P2 5 at 3:21-3:25 (Heat Wave 3, bursts 2); P4 Shock Blast 2 |
| uld28 A | kill 9 | P2 7 at 3:18-3:20 (6 melee under one burst); P3 Plasma Ball; P4 Hand Pulse |
| uld2 B | wipe 29 | P2 6 (3 melee after the bomb, 3 ranged Flames 3:52); H2 2; P3 1; P4 16; Berserk 4 |
| uld20 B | kill 12 | P1 Flames; P4 9 Hand Pulse, two healers out from 6:43; P3b 2 |
| uld23 B | wipe 30 | P2 7 (5 melee 3:17-3:21); P3 169 s; Berserk 23 |
| uld12 C | wipe 31 | P2 2 ranged; P4 9 Hand Pulse 8:00-8:05, healers in; Berserk 20 |
| uld24 C | kill 6 | P2 3 (first bomb's blast 2 melee at 2:31, Heat Wave); H2 Rocket Strike; P3 2 |
| uld30 C | kill 7 | P2 2 Heat Wave; P3 Bomb Bot; P4 3; P3b Rocket Strike |

The other 20 were clean (1-5).

**Stop rules:** not polished (A 6, B 7, C 7). **Stuck:** the P2 storm was picked in r26, r28 and r30 and
is still first (55 before Berserk, Hand Pulse 48 next). No strategy change; Q16 below.

**Verdict on r30 (bomb flee resweep): sorting held, deaths not, in A, B and C.** `--bomb`, second bomb:
melee and tank escape legs on the wedge's half 5 of 316 (61: 53 of 261, 20%), other clump 56 (18%; 61
15%), `frostbomb fire` sweeps 27 in 8 pulls. Deaths in the 16 s from it 43 (61: 36): A 18 (15), B 14
(11), C 11 (10); P2 deaths 55 (57): A 23 (26), B 17 (19), C 15 (12); melee and tank P2 Rapid Burst deaths
24 (A 10, B 11, C 3), target was under 22.

**Failure (stuck): both clumps' bomb escapes land on one bearing.** The new `--bomb` line gives each
clump's circular mean escape bearing off VX-001's back. After the second bomb the two sat under 60° apart
(inside one Rapid Burst cone) in 21 of 28 pulls (61: 11 of 21), median gap 33° (61: 47°; A 66 → 29, B
56 → 33, C 33 → 59). A melee-carried burst in the 16 s reached both clumps in 28 of 49 casts (61: 20 of
41) and then hit a median 8 melee, one clump's 5 (61: 9, 5). Melee Rapid Burst deaths in the 16 s ran 20
in those 21 pulls, 3 in the other 7 (61: 15 in 11, 5 in 10); all deaths there barely separate (33 in 21,
10 in 7; 61: 24 in 11, 12 in 10). Of the 25 killed by a burst there, 22 died to one a melee carried,
none on the 9 yd ring (all 14-40 yd off VX-001, at or walking to their escape spot): uld28 3:17.1 a
carrier 25 yd out and 34 yd off the bomb hit 9 melee, 6 died at 23-25 yd (clumps −8°, +18°); uld23 3:16.3
8 hit, 4 dead (−10°, +16°); uld8 3:21.9 9 hit, 4 dead at 29-32 yd (+8°, +22°).

- `GetMimironOtherClumpSector` (`Jobs/MimironWedge.cpp:620-637`) screens the other clump's slot bearing
  ±45° (15 + 30), and with the wedge's ±90° that leaves each clump the quarter between its flank and the
  back centreline. Both clumps flee at once, so both can land at the centreline from either side (uld23).
- When that screened pass and the fire resweep find nothing, `FleeFan` (`Classes/MimironActions.cpp:319-
  330`) drops the clump screen, so a clump can cross onto the other (uld9: a −79°, b −80°, b's slot +45°).
- Model (no fire, floor as a 40-44 yd disc): an escape spot 34 yd off the bomb 30-90° off VX-001's back
  on the clump's own side exists for 225 of 316 second-bomb melee escapes (71%; window 61 66%).

**Reader:** `--bomb` prints per phase 2 bomb the clumps' mean escape bearings and gap, and the
melee-carried bursts in the 16 s from it with those reaching both clumps (`clump_spread`, `BOMB_STORM_MS`);
two tests. Findings doc: "Open: both clumps' bomb escapes land on one bearing" and the `--bomb` line.

**Next window:** r30's strategy code again (this round changed the reader and docs only): a second
build for the P2 trend and B's Hand Pulse.

**Questions for the user.** Q16: the P2 storm is stuck after three rounds (r26 Q14's clumps; r28 the
dodge and flee sector screens; r30 the fire resweep). Its remaining cause is new and measurable: the two
clumps' bomb escapes meet on one bearing, where one Rapid Burst on a melee hits 8-10. Choice: (a) waive
the stuck rule for one round: r32 holds each clump's bomb escape 30-90° off VX-001's back on its own side
(a 60° gap, one cone), keeps that through the fire resweep, and where no such spot exists takes the
spot farthest in bearing from the other clump instead of dropping the screen; (b) leave P2 and pick P4
Hand Pulse next (48 deaths, B 27, after B's priests open P4 at 3-18% mana). Recommended (a): the merged
clumps' bursts cost A two clean pulls (uld28 6 melee, uld13 2; both clean without them), which would take
A to 8 of 10, Q14 asks to fix the clumps rather than drop them, and the reader now measures the gap
directly. A's uld1 and C's uld24 and uld30 lost theirs to Heat Wave, the first bomb's blast and a
healer's burst, which (a) leaves alone. B's misses are Hand Pulse, so (b) stays the next pick either way.

**Not picked.** P4 Hand Pulse 48: stuck rule, and Q15's priest drain is a plan question once P2 settles.
P3 adds 19, mines 9, Shock Blast 9: spread over many pulls.

**Shared code:** none (Mimiron's reader and its test, findings doc, this log).

## Round 32 (build after e976e0bd8, r30's code again)

**Data:** window 63 (`window63-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), window 62 (`window62-mimiron.md`) for the before side. Traces `603_182`-`603_211_mimiron_*` from its
pulls table (62: `603_61`-`603_90`). Scratch `mim32/`: deaths by phase and killer for both windows, each
second bomb's clump gap, legs and 16 s deaths, P1 mine hits, the first plasma defensives per pull.
Reader `--phases`, `--bomb`, `--mines` on all 60; `--p3`, `--firebots` on uld5, uld2, uld11; postmortem
`--bot`, `--notes` on uld2's tank.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 8 | P1 5 (4 melee on mines at 0:49, tank Plasma Blast 0:53); P3 2; P4 mine |
| uld4 A | kill 7 | P2 3 (bursts 2 at 3:21-3:23, Heat Wave); P3 Bomb Bot; P4 3 (mine, Flames, Hand Pulse) |
| uld10 A | kill 8 | P1 Shock Blast; P2 3 (bursts 2, Heat Wave); P3 Bomb Bot; P4 3 (Flames 2, Hand Pulse) |
| uld25 A | wipe 31 | P4 119 s, then P3b, P1b, P2b, P4b: the parts never died in one Self Repair window |
| uld2 B | wipe 29 | P1 3 (tank Plasma Blast 0:30, ranged 0:51, mine); P2 8 ranged (bursts 3, Flames 5); P3 301 s, 18 |
| uld5 B | wipe 30 | P2 6 (4 melee to Flames 3:28-3:30, 2 bursts); P3 330 s, 24 (Junk and Assault Bots) |
| uld3 C | kill 9 | P2 5 (a healer's burst 3:28, Flames, Heat Wave); P4 4 (Hand Pulse 3, Frost Bomb) |
| uld6 C | kill 7 | P1 2 melee on mines 1:16; P2 3 Frost Bomb blast; P4 2 Laser Barrage |
| uld12 C | wipe 31 | P2 7 melee 3:17-3:22 (clumps 2° apart); P4 186 s, Berserk |
| uld15 C | kill 10 | P2 Laser Barrage; P4 9 (Hand Pulse 7 at 7:59-9:14, mine) |
| uld18 C | kill 8 | P2 tank to the Frost Bomb 3:21; P3 2 sprays; P4 5 (mines 2, Hand Pulse 3) |

The other 19 were clean (0-5). By phase before Berserk: P3 55 (B 47), P2 51 (A 12, B 19, C 20), P4 49
(C 32), P1 13, other 3.

**Stop rules:** not polished (A 6, B 8, C 5). Stuck: waived for this round (Q16 yes).

**Shared gate (`e976e0bd8`).** `BossStateGateOpen` now calls `FightLive`: the default rows run only while
the boss is in progress. The button's `AttackStart` sets that through `JustEngagedWith`
(`boss_mimiron.cpp:396-397`, `2244-2251`), so the whole fight runs as before; the tick's `mimiron.phase`,
`core`, `carrier` notes now appear at 0:00.005, and P1's slots (`p1tank` 15.4 s) and plasma defensives
(23.0-23.4 s) match window 62 pull for pull. It did not touch Mimiron's fight.

**Verdict on r30, second build: sorting held, deaths not, in A, B and C.** Second-bomb melee and tank legs
on the wedge's half 26 of 241 (11%; 62: 5 of 316), other clump 57 (24%; 18%), own band 106 (44%; 43%);
the bomb caught the melee in 20 of 30 pulls (62: 28). Clump gap under 60° in 13 of 20 (21 of 28), median
40° (33°); melee-carried bursts reaching both clumps 24 of 41 (28 of 49). Deaths in the 16 s: 24, A 6, B
4, C 14 (62: 42, 18, 13, 11). Melee Rapid Burst deaths there 11 in the 13 near-merged bombs, 2 in the
other 7 (62: 19 in 21, 3 in 7); all deaths 21 in 13, 3 in 7 (62: 32 in 21, 10 in 7, barely apart).

**Failure: both clumps' bomb escapes land on one bearing** (round 31's root cause, confirmed on a second
build). The clump screen (`GetMimironOtherClumpSector`, `Jobs/MimironWedge.cpp:620-637`) covers only the
other clump's slot ±45°, leaving each clump the quarter from its flank to the back centreline, which both
reach from either side; an empty fan then dropped it (`Classes/MimironActions.cpp:319-321` before this
round). uld12 3:08: clumps −24°, −26°, 4 melee-carried bursts all reaching both, 7 dead.

**Fix (Q16).** `GetMimironClumpBandSector` (`Jobs/MimironWedge.cpp`) screens all of a P2 melee's back
half but its band, 30-90° off VX-001's back on its own side (inner edge one cone half-width, outer the
wedge screen's), for the Frost Bomb flee only; the fire resweep keeps it. When both find nothing,
`FleeFan` runs a farthest pass, strict then fire-relaxed, wedge screen kept: it gathers every passing
spot and takes the one farthest in bearing from the other clump's slot, noted `frostbomb far`, then the
unscreened own-side sweep as before. Every phase 2 bomb takes it (the first rarely reaches the melee); the
flames dodge keeps the slot screen. Same code at 10 and 25 and with a player (clumps need two melee; a
player melee counts in the split).

**Reader:** `--bomb` adds `own band` to the escape legs line and `far sweeps` (`frostbomb far ok`); two
tests. Findings doc: § "Each clump escapes into its own band" replaces the open note; `flee` and `--bomb`
rows updated.

**Next window:** second bomb, melee and tank legs in their own band well above 44% (model ~70%), `far
sweeps` a minority, clump gap under 60° in far fewer than 13 of 20, bursts reaching both clumps under a
third; melee Rapid Burst deaths in the 16 s from the second bomb down (62: 22, 63: 13), and with them
that window's deaths and P2's per composition (63: 24 and 51). No rise in P2 Frost Bomb blast deaths
(62: 3, 63: 4) or wedge-half legs.

**Questions for the user.** None.

**Not picked.** B's long P3s (42, both B wipes) and C's P4 Hand Pulse: r33's candidates if the storm
falls or stays. P1 13: one build.

**Shared code:** none (Mimiron's flee fan and wedge sectors, reader and its test, findings doc, this log).

## Round 33 (build after 75bd5a0f4, r32's code on core 36aa5ea3b)

**Data:** window 64 (`window64-mimiron.md`, 30 valid pulls, one per pool; 64563, 64582 and opening
Flames in all 30), windows 63 and 62 for the before side; traces `603_230`, `603_292`-`603_330` from its
pulls table. Scratch `mim33/`: deaths by phase and mechanic, second-bomb escapes per composition, P4
healers and Hand Pulse deaths, P4 mine kills by mover, each P4 bomb's split, a flee model of the lean
variants. Reader `--bomb`, `--pulse`, `--mana`, `--p4pace`, `--mines`; postmortem `--bot`, `--track` on
uld26 Ulebar, uld12 Uldgaa and Uldgaf.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld10 A | kill 6 | P2 burst; P3 2 sprays; P4 3 Hand Pulse 7:51-7:53, melee 45-52 yd off the chassis, no healer in reach |
| uld16 A | kill 6 | P3 Flames; P4 mine, Shock Blast, 3 Hand Pulse 8:57 at 58-62 yd after the 8:43 bomb |
| uld19 A | wipe 33 | P1 Shock Blast; P2 7 bursts 3:18-3:25; P4 180 s, mine; Berserk 24 |
| uld14 B | wipe 31 | P2 3 (two healers Heat Wave 3:45); P3 4; P4 on 3 healers, two out 8:29, Hand Pulse 15 from 9:18 |
| uld23 B | wipe 30 | P2 18 (a healer Flames 3:08, bursts 11, Heat Wave 4); P3 12 adds |
| uld3 C | wipe 30 | P2 30 in 177 s: melee bursts and Flames 2:46-3:23, then healers and ranged 3:56-4:43 |
| uld6 C | kill 10 | P2 healer burst; P3 3 Bomb Bots; P4 3 Hand Pulse melee, Shock Blast, Flames; P3b Flames |
| uld12 C | kill 15 | P2 2; P4 13: a healer to a mine 8:03 (two out), the 8:43 bomb took the chassis 30 yd, 7 melee 9:00-9:04 with no healer in reach |
| uld18 C | kill 6 | P1 Shock Blast; P4 bomb blast, 4 Hand Pulse melee 8:56-8:59 |
| uld21 C | kill 9 | P1 Shock Blast; P2 2; P3 Junk Bot; P4 3 Hand Pulse melee 35-57 yd off the chassis, 2 Flames |

The other 20 were clean (0-5). By phase before Berserk: P2 79 (A 19, B 22, C 38), P4 78 (A 10, B 34, C
34), P3 34 (B 20), P1 5, H4 1.

**Stop rules:** not polished (A 7, B 8, C 5). The P2 storm is stuck (r26, r28, r30, r32 under Q16, still
first): left alone, no P2 code. Hand Pulse is not stuck (r21, here).

**Verdict on r32: sorting held in B, partly in A, not in C; deaths did not fall.** Second bomb, melee
and tank legs in their own band 63% (63: 41%; A 52 → 64%, B 27 → 70%, C 42 → 54%), `far` sweeps 98 of
312. Clump gap under 60° in 11 of 26 bombs on the melee (13 of 20), median 70° (40°): A 4 of 8, B 1 of
10, C 6 of 8 (median 24°: its far sweeps land inside the other clump's screen, 25 legs). Melee-carried
bursts reaching both clumps 16 of 49 (29 of 48; B 0 of 14). Melee Rapid Burst deaths in the 16 s 11 (63:
13, 62: 22; A 4, B 2, C 5), all deaths there 41 (25; A 15, B 12, C 14), the rise ranged and healers in
uld3, uld19, uld23. P2 79 (51) with two P2 wipes: one build, no regression called.

**Failure picked: a P4 Frost Bomb splits the raid from the walking chassis (bug).** P4 Hand Pulse 51
before Berserk (63: 24); 29 came in the 20 s from a P4 bomb's cast (63: 14, 62: 26).

- The MK II chases its target; VX-001 and the ACU ride it. A bomb within ~12 yd of the chassis catches
  the tank, melee and front row; each flees straight away (`MimironFrostBombAction`,
  `Classes/MimironActions.cpp:1332-1343`, no `toward`), so a bomb under the chassis sends them three
  ways, and the chassis walks with the tank. The frost bomb guard and `none bomb` then hold the rest
  where their escape left them until the blast (r13's design).
- uld10 7:39 (bomb 9.3 yd off the chassis): tank north, chassis 47 yd north by 7:50; melee 40-56 yd off
  it to the south-east; two healers with the chassis, two 46-49 yd off at −150°; 3 melee died 7:51-7:53
  to Hand Pulse with no healer in reach. uld12 8:43: the tank's bomb leg (2774,2565) and Shock Blast leg
  (2786,2571) took the chassis 30 yd east; healer Uldgaf's escape went west, then `frost bomb guard
  killed reach spell` until 8:58; 7 melee died 9:00-9:04 with healers 41-49 yd away. uld26 7:56: Ulebar's
  escape to (2727,2569) left him 46 yd off the chassis for 4 s, dead 8:02.
- Per P4 bomb at the blast (`--bomb`, 67 bombs): 52 melee or tanks and 54 others out of every healer's
  reach (63: 31 and 60; 62: 39 and 47); chassis over 20 yd in 17. Hand Pulse over the fuses 6.48 hit a
  cast (63: 6.41).

**Fix.** `GetMimironPhase4BombLean` (`Jobs/MimironDodges.cpp`): in P4, with the MK II alive, not
repairing (`UNIT_FLAG_NON_ATTACKABLE`) and not rooted (the barrage), every bot but the MK II's target
centres its bomb flee fan on the bearing from the bomb to that target; noted `frostbomb lean`. Same
screens, the 90° cut and the fallbacks; P2 untouched. The MK II's target is whoever tanks it, a player
included, so the code is the same with one; 10 and 25 alike; normal mode has no P4 bomb. Model (window
64 positions, floor a 44 yd disc, no screens): out of reach at the blast 52 → 13 and 54 → 22, against
6.4 → 8.3 bots inside a random Hand Pulse cone at the blast.

**Reader:** `--bomb` adds a phase 4 line per P4 bomb: `frostbomb lean` escapes, out of every healer's
reach at the blast (melee and tanks, the rest), Hand Pulse casts over the fuse and hits a cast, Hand
Pulse deaths in the 20 s from the cast; four tests. Findings doc: "So a phase 4 bomb escape leans the
way the chassis goes", the `flee` row and the `--bomb` paragraph.

**Next window:** `frostbomb lean` notes on P4 bombs that catch the raid; at the blast melee and tanks out
of reach well under 31-52 (model 13) and the rest under 47-60 (model 22); Hand Pulse deaths in the 20 s
from a P4 bomb under 14-29, and P4 Hand Pulse before Berserk under 51 (63: 24), A's and C's kills with
6-15 deaths clean. Costs to watch: hits a Hand Pulse cast over the fuse up from 6.4-6.5 (model ~8 at the
blast), P4 mines (12) and Frost Bomb blasts (1) not up.

**Questions for the user.** None.

**Not picked.** P2: stuck. P4 mines 12 (Laser Barrage legs 6 of 12 kills): next if Hand Pulse falls.

**Shared code:** none (Mimiron's dodges job, its frost bomb action and flee overload, reader and its
test, findings doc, this log).

## Round 34 (build after 3309198bf, r33's code on core 36aa5ea3b)

**Data:** window 65 (`window65-mimiron.md`, 30 valid pulls, one per pool; 64563 and 64582 cast in all
30), windows 61-64 for the before side; traces `603_152`-`603_181`. Scratch `mim34/`: deaths by phase
and mechanic before Berserk, P3 landings by melee alive, P4 bomb lines per composition, P4 mine kills by
mover, P4 Shock Blast deaths' legs. Reader `--bomb`, `--pulse`, `--mines`, `--p4pace`, `--p3`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld1 A | kill 6 | P2 1; P3 2 Bomb Bots; P4 3 mines (ranged) |
| uld7 A | kill 8 | P2 5; P4 Hand Pulse 2, mine |
| uld10 A | wipe 31 | P2 8 (7 melee 3:19-3:31); P3 167 s on 5 melee; P4 from 7:43; Berserk 22 |
| uld19 A | kill 9 | P2 2; P3 2; P4 Hand Pulse 3, mine, Rocket Strike |
| uld28 A | wipe 32 | P2 2, P3 1; P4 fast, but the ACU died 7:59 with MK II 15.9, VX 17.0: Self Repair rounds; Berserk 28 |
| uld2 B | wipe 29 | P1 mine; P2 7 (6 melee 3:23-3:27), H2 4; P3 178 s on 4 melee; P4 from 7:50; Berserk 16 |
| uld8 B | kill 11 | P2 5, P3 3, H3 1; 2 at Berserk (kill 10:18) |
| uld11 B | kill 6 | P2 4 melee; P4 mine, Hand Pulse |
| uld17 B | wipe 30 | P1 Shock Blast; P2 5 melee; P3 3, 210 s on 4-5 melee; P4 from 8:19; Berserk 21 |
| uld20 B | kill 7 | P1 tank Plasma Blast; P4 2 healers to mines 6:55, Plasma Ball, Hand Pulse 3 |
| uld29 B | wipe 31 | P1 3 (tank Plasma Blast 1:17, two healers); P2 4; P4 two healers out from its start: Hand Pulse 14, mines 3 |
| uld3 C | kill 9 | P3 3 Bomb Bots; P4 Laser Barrage 4 melee 8:22, Hand Pulse, mine |
| uld9 C | kill 8 | P1 tank Plasma Blast; P2 2, H2 1, P3 1; P4 Flames 2, Plasma Ball |
| uld12 C | wipe 32 | P1 Shock Blast; P2 4 (a healer, 2 ranged, a melee); P3 2, 171 s on 5-6 ranged; P4 from 7:50; Berserk 22 |
| uld15 C | wipe 31 | P2 10 (ranged and healers 3:10-3:53), H2 1; P3 20 (adds 12) |
| uld27 C | kill 6 | P1 Napalm Shell; P4 Shock Blast 2 (ranged on lean legs), mines 2, Hand Pulse |

The other 14 were clean (1-5). Before Berserk: P4 75 (A 20, B 36, C 19), P2 67 (A 25, B 26, C 16), P3
48 (C 30), P1 10, H2 6, H3 3; Berserk 115 in six wipes.

**Stop rules:** not polished (A 5, B 4, C 5). P2 stuck, left alone.

**Verdict on r33: held on its mechanic, not the drop's cause; kept.** At a P4 bomb's blast (bombs with a
sample, 56 of 84; window 64: 67 of 81) melee and tanks out of every healer's reach 52 → 7, the rest 54
→ 22 (model 13, 22); Hand Pulse hits a cast over the fuse 6.48 → 6.25; P4 Hand Pulse before Berserk 52 →
32 (A 6 → 8, B 24 → 22, C 22 → 2), 14 of B's in uld29 with two healers out from P4's start. Mine hits
flat (437 → 421, bomb legs 13 → 14), kills 12 → 18 (Laser Barrage legs 8). P4 kill pace unchanged
(median 140 s both windows). The drop is Berserk wipes 2 → 6: four after P3s of 167-210 s (window medians
133-138) on 4-6 melee or 5 ranged left by P2, uld28's desync, uld29's P1 losses; r33 touches only P4 bomb
escapes. Its one cost is below.

**Failure picked: P4 bomb escapes walk ranged and healers through the MK II's Shock Blast (bug, r33's
cost).** All 7 P4 Shock Blast deaths were ranged bots on a `frostbomb lean ok` leg (window 64: 3, both
non-melee on bomb legs; 62: 4 non-melee, all on bomb legs).

- The lean aims at the MK II's target, who stands at the chassis, so a ranged bot 24-31 yd off the MK II
  with the bomb beside it runs ~30 yd across the chassis: uld22 Uldqap 7:19 lean +90 to (2733,2583),
  6.5 yd off the MK II at 7:23, dead 7:24; uld4 Ulduas 7:55 lean -72 to (2750,2577), 2.8 yd at 7:59.9;
  uld13 Uldhas and Uldhaq 7:49-7:50 +85/+86, 6.3 and 2.8 yd; uld27 Ulecak and Ulecal 7:32 +29/-83, 1.8
  and 4.3 yd; uld14 Ulegas 7:40.9 -80, 1.9 yd.
- The cast-only screen (`IsMimironSpotShockSafe`, `Jobs/MimironHazards.cpp:365`) passed each leg: it was
  picked before the 4 s cast, and from the cast the shock escape logged `shock locked` (move1) behind the
  forced bomb leg (`FleeFan`, `Classes/MimironActions.cpp:114-118`).
- P4 bomb legs from 18 yd or more off the MK II that pass within it: 158, 154 of them leans (64: 60, 63:
  44); Shock Blast hits on them in 6 s 7, all deaths (64: 2, 63: 0); legs that stayed out took none.

**Fix.** `GetMimironPhase4MkII` (`Jobs/MimironDodges.cpp`): the MK II in P4, alive and not repairing;
r33's lean reuses it and adds its root test. `IsMimironLegShockSafe` (`Jobs/MimironHazards.cpp`): a leg
from outside 18 yd of the MK II that passes within it fails, as the mine and rocket leg screens measure.
`FleeFan` refuses such a bearing on the Frost Bomb flee, counted as `shock`; a bot starting inside (melee,
the tank) flees as before, and the fallbacks are unchanged. P2 has no MK II, so nothing changes there. The
code is the same with a player in the raid; 10 and 25 alike; normal mode has no P4 bomb.

**Reader:** the `--bomb` phase 4 line adds the escape legs into the MK II's Shock Blast reach and the
Shock Blast hits in the 6 s after each, keyed off the cast so a bomb with no snapshot counts too (printed
under its "no bomb sampled" line); two tests. Findings doc: Shock Blast's "Nothing may walk into the
circle", the lean paragraph, the `flee` row and the `--bomb` paragraph.

**Next window:** `--bomb` legs into the reach near 0 (158) with 0 hits (7); P4 Shock Blast deaths of
ranged and healers 0-1. The lean still holds: out of reach at the blast near 7 and 22, `frostbomb lean
ok` ~2,000 notes, `lean fallback` 54 and `lean unsafe` 41 not far up. Costs: P4 mine kills (18-20) and
bomb-leg mine hits (14) not up.

**Questions for the user.**

- **Q17 (one more P2 round?).** Phase 2 is under the stuck rule (picked in r26, r28, r30 and r32 and
  still the top killer), so no P2 code changes without your waiver. Its melee deaths now also cost the
  clock: four of the six window 65 pulls that left P2 with 4-6 of their 9-10 melee ran P3 for 164-210 s
  (98-147 s with the melee whole), reached P4 at 7:25-8:19, and three hit Berserk, half of the window's
  six Berserk wipes. Choice: (a) waive the stuck rule for one round aimed only at the melee clumps'
  Rapid Burst and Heat Wave deaths after the second Frost Bomb (36 of P2's 67 deaths were melee), or
  (b) keep P2 frozen. Recommendation: (a), since no other open failure costs as many clean pulls.

**Not picked.** P4 mines 20 (Laser Barrage legs 8 of 18 kills): next. uld28's desync: one pull. P1
Plasma Blast on the main tank 3.

**Shared code:** none (Mimiron's dodges and hazards jobs, its flee fan, reader and its test, findings
doc, this log).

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

## Round 36 (build after e2c25d67a, r35's code)

**Data:** window 67 (`window67-mimiron.md`, 30 valid pulls; 64563 and 64582 in all 30); traces from its
pulls table. Scratch `mim36/`: deaths by phase, mechanic and role before Berserk; per pull the second
bomb's (cast 48 s into P2, sampled in 25 pulls) melee and tanks inside 30 yd, out of reach at the blast,
lean escapes, healer seats off the wedge centre, and the same melee against healers on front-row slots.
Reader `--bomb`, `--phases`, `--pulse`.

| Pool | Out | Deaths before Berserk |
|---|---|---|
| uld20 B | wipe 30 | P2 4 (two healers, Rapid Burst 3:34-3:42); P4 from its start on two healers, 26 |
| uld5 B | wipe 31 | P2 1 healer; P3 163 s, 1; P4 170 s, 11 (Hand Pulse, mines) |
| uld23 B | wipe 28 | P2 9 (melee bursts 3:14-3:19); P3 353 s, 7 (adds, spray, Bomb Bots) |
| uld2 B | wipe 31 | P1 1 (tank Plasma Blast); P3 2; P4 3; Self Repair rounds 8:21 on, 5 more |
| uld22 A | wipe 32 | P3 2; P4 3; Self Repair rounds 8:55 on, P4b 1 |
| uld25 A | kill 10 | P2 1; P4 9 (Hand Pulse 7) |
| uld30 C | kill 10 | P2 2 (Flames); P3 1; P4 5 (one mine, three ranged at 8:34) |
| uld1 A | kill 8 | P2 5 (melee bursts 3:25-3:27); P4 2 |
| uld8 B | kill 8 | P2 4 (melee bursts 3:18-3:19); P4 4 |

The other 21 were 0-7. Before Berserk: P4 92 (A 25, B 51, C 16), P2 51 (A 10, B 21, C 20), P3 32, P3b/P4b
10, H3 4, P1 1.

**Stop rules:** not polished (hard-mode kills A 9, B 6, C 10). P2 stuck, waived for this round (Q18).

**Verdict on r35: ran, no effect; kept under Q18.** 139 `frostbomb lean ok` escapes over 25 second bombs.
Melee and tanks out of every healer's reach at the blast 102 (A 40, B 29, C 33), against 99 in 66 (A
25, B 29, C 45), short of the ~85 modelled; inside 30 yd 244 (A 77, B 77, C 90) against 211. Melee and tank
deaths in the 16 s from it 17 → 20 (A 11 → 6, B 4 → 4, C 2 → 10; Rapid Burst 15, Heat Wave 3, Frost Bomb
2); P2 melee Rapid Burst 19 → 19. Costs: `frostbomb far` sweeps 75 → 83, other-clump legs 31 → 33, clump
gap under 60° 6/19 → 10/22, blast hits 2 (uld27, see Watch).

**Failure picked: the healers' P2 seats cap heal reach over the second bomb (plan change, Q18 yes).**
At its blast the healers stood a summed 70 of 100 healer-samples right of the wedge centre (+10° or
more), 9 left; typical seats 0, +20, +40, +60° at 24 yd (uld17, uld4, uld14). Cause:
`DeriveMimironSpreadSlot`'s `hmwedge` (`Jobs/MimironSpread.cpp:347-367`) took group order outside phase
4, and every roster lists its healers last (indices 10-13 of 14, back row slots 3-6 of 7). On the same
280 melee and tanks within 50 yd of VX-001 at the blast, healers on front-row slots at −60, −20, +20,
+60° leave 31 out of reach against the 102 that were. The same seats put four healers within one 60°
Rapid Burst cone; 40° apart a cone holds two at most (P2 healer deaths 12, Rapid Burst 7; uld20 lost
two, then P4 on two).

**Fix.** `hmwedge` takes `MimironHardModeWedgeIndex` (renamed from `MimironPhase4WedgeIndex`,
`Jobs/MimironWedge.cpp`) in P2 and its walk-in as in P4: the first k living healers in group order on
front-row slots ⌊(i + ½)·n / k⌋, ranged DPS filling the rest in group order. Slots, rows, the settle and
every screen are unchanged. A real healer gets a seat like a bot; 10 and 25 alike (10-man's one-row
wedge spreads its healers the same way); normal mode keeps its `ring`.

**Reader:** `--bomb`'s phase 2 line prints each living healer's seat at the blast, bearing off the
`hmwedge` slots' mean bearing @ yards off VX-001 (uld1: −81@15, −3@29, +23@42, +60@51); a test. Findings
doc: § "Healers take the wedge's front row, spread across it", the lean's measured result, `--bomb`.

**Next window:** second-bomb healer seats near −60, −20, +20, +60 at 18-19 yd; melee and tanks out of
every healer's reach at the blast under 102 of ~280 (model 31 with healers on their slots; expect
40-60); melee and tank deaths in the 16 s from it under 20; P2 melee Rapid Burst under 19; P2 healer
deaths under 12 (Rapid Burst 7). Costs to watch: Frost Bomb blast hits on healers (now 6 yd nearer
VX-001), P2 healer Flames deaths (3), ranged out of VX-001's reach at the blast.

**Questions for the user.** None.

**Not picked.** P4 92 (first by deaths): Hand Pulse 48 follows healers lost earlier (uld20), and mines
28 (13 in 66) is one build's rise. Self Repair desync (uld2, uld22): next. uld23's 353 s P3: one pull.

**Shared code:** none (Mimiron's wedge and spread jobs, reader and its test, findings doc, this log).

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
