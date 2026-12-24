# Polish log: Auriaya (25-man normal, no hard mode)

Trace slug `auriaya`, raid `uld`, DC scenario `uld-auriaya`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226, 2 tanks and 4 healers at 25. Reader `tools/botobs/bosses/auriaya.py` (`--help`; for this round `--floor`),
tests in `tools/botobs/tests/test_auriaya.py`. Mechanics and decisions: `docs/raids/ulduar/auriaya.md`. Older rounds:
`history/auriaya.md`.

## State

**Fight model.** The harness engages her alone, wherever her patrol has her. Her four Sanctum Sentries (two at 10) trail in and
reach the off-tank 13.0-14.5 s after the engage. Stacked, each gives the others +30% damage. They are dead by ~33 s.
Then the Feral Defender, up to 9 lives, each leaving a permanent pool. Sonic Screech is shared by standing in it,
Terrifying Screech every 35 s. Sentinel Blast ticks 5.8K, 11.6K, 17.5K: a third tick in a row kills.

**Status on `f43c5bc90`** (window 214, 58 pulls; round 5 not in it): 58 kills, all clean in every design, Sentries at the
off-tank at 13.9 s. Sentry melee killed 34. Before: `9c5770c57` 30 of 30, median 3:07, 7 deaths (6 to Sentry melee);
`9aed8c1b4` 29 of 30, median 3:08, 45 deaths (16), the wipe a Sentry nobody could reach for 241 s.

**Open failures, ranked**

1. Sentry melee on non-tanks: 34 dead in 58 pulls, half of the turns by AoE and splash (round 5 shortens the Sentries).
2. Bots under the floor: 2 dealers in 1 of 58 pulls (round 5's fix). Left: a fallen melee or off-tank is sent to the raid
   leader, nowhere if that is itself or fell too; pets are not fetched (a Spirit Wolf in `603_322`, 0:47-1:32; a Treant in
   `603_329`, 0:26-0:56).
3. A Sentry that loses its target after the off-tank's death sinks through the floor and holds the whole raid: 241 s and
   154 s on `9aed8c1b4`. Not seen since r3 keeps the off-tank alive in the opening.
4. A bear casts Nature's Grasp in form too, off the generic `being attacked` row (16 of 20 pulls).

**Fixes in place**

| Round | Fix | Verdict |
|---|---|---|
| 1 | DPS wait for the pack to be engaged; the off-tank walks to the nearest loose Sentry | Held: Sentry deaths 15 in 3 pulls, then 4 |
| 2 (`61011f323`) | DPS take the off-tank's Sentry; he keeps one until it dies; the main tank takes two when he is dead | Holds: 4 Sentry deaths in 3 pulls, then 16 in 30 |
| 3 | Bear form before the pull, a big defensive before the pack arrives | Holds on `9c5770c57` (window 212) |
| 4 | The off-tank's walk to a loose Sentry follows the navmesh | Holds on `f43c5bc90`: no off-tank under the floor, 2 low walk rows in 58 pulls (24%) |
| 5 | Six cooldowns on the Sentries by a row of their own; no reach or taunt walk aimed under the floor; the rescue finds her in 2D | Not judged yet |

**Window 214** (`f43c5bc90`, 58 pulls): 58 kills, all clean, Sentries at the off-tank at 13.9 s (13.7).

- Sentry melee killed 34, 17.6 in 30 pulls: over round 4's back-out of 10 (6 in window 212, 16 in 30 on `9aed8c1b4`). The
  walk is not the cause and stays: Sentries stand on non-tanks 5.3 s a pull (5.0). They live 0.6-1.4 s longer at 5% less
  raid damage, as `9481747bb` and `262fc32ad` hold the six cooldowns until a tank has held the Sentry. Whether that explains
  all of the deaths is not shown.

**User answers in force.** If the off-tank dies, the main tank takes up to two loose Sentries; no third tank. DPS take
the off-tank's Sentry. The harness keeps engaging her, not a Sentry. Proposal 4 of the Ulduar speedrun study
(2026-12-23): the off-tank has a big defensive up before the Sentries reach him, and a bear is in Dire Bear Form before
the pull with no Nature's Grasp ahead of the shift, in Auriaya's own code. **Not agreed: a limit on how long the raid
waits for an idle Sentry.**

ICC plan decision 404 (2026-12-23): fix the fall in Auriaya's own taunt walk, not in the shared `MoveTo`. Decision 409
(2026-12-24): (a) Bladestorm, Starfall, Cold Blood, Kill Command, Feral Spirit and Empower Rune Weapon, only these six,
are used on the Sentries by a row in Auriaya's code, no wait for a tank; (f) reach walks held while the floor lookup at the
target lands under the room, the taunt walk refuses such an end, the rescue looks for her without the height.

**Done** by the 8 of 10 rule since `61011f323`; reopened for the wipe, for the fall, then for 409.

**Open questions.** None.

## Round 5 (decision 409 a and f, on `3cb359172`, judged on `f43c5bc90`)

**Read.** `w214-auriaya.md` and its 58 traces, by script; `603_312` singly. Round 4's verdict: State, window 214. Deaths:
Sentry melee 34, no wipe, every pull 5 or fewer.

**Root causes.**

1. **Fewer cooldowns on the Sentries.** A Sentry ranks as a boss, so `raid tank hold` vetoes the six named in 409 a on
   it: a pull, Kill Command 4.3 times, Bladestorm 3.7, Feral Spirit 2.0, Empower Rune Weapon 1.8, Starfall 1.1. Still used
   a pull: Empower Rune Weapon 1.09, Kill Command 0.60, Bladestorm 0.57, Starfall 0.26, Cold Blood 0.02. The Sentries last
   21.2 s from first hit to last death at 173,000 raid damage a second.
2. **The fall in `603_312`.** At 0:13 a Sentry runs up the slope in the room's middle: (1968.9, 47.4), server height 415.6,
   over 2 yd under the floor there. The lookup at its spot returns -27.7, and the generic reach walk goes to just that spot.
   Both dealers were still out of combat, so `DispatchMovement` teleported them. In 58 pulls 2 of ~39,000 reach walks and
   2 of 778 taunt walks aimed down there. Nobody stood below z 411 in the room by rights.
3. **No rescue.** `GetAuriaya` searched in 3D, she was ~440 yd above them.

**The fix** (Auriaya's folder only).

- **409 a:** `auriaya sentry cooldown trigger` / `action` (`Jobs/AuriayaCooldowns.cpp`) at `ACTION_MOVE - 1`, under every
  mover, taunt and target row. A living damage dealer whose target is a Sentry in combat and in reach casts its class's one
  of the six through `DoSpecificAction`. That passes every multiplier, so the row asks for the raid's own go itself
  (`IsAuriayaSetDpsPriorityDue`) and for the class rotation's condition. No wait for a tank. Note `auriaya.burst`.
- **409 f:** `auriaya floor reach hold` on `Family::Reach | ReachHeal`: no walk while the floor lookup at the action's
  target lands under z 410. The off-tank's taunt walk refuses such an end. A bot under z 410 finds her in 2D, only while
  she fights, because Vezax's room (z 342) lies right below hers.

**Reader.** `--floor` counts every walk aimed under the floor and the reach walks held; `--sentries` lists the cooldowns the
row cast.

**Next window should show** (30 pulls; `f43c5bc90`'s 58 in brackets)

- Sentry melee deaths 10 or fewer (17.6 in 30; 6 on `9c5770c57`), Sentries dead within ~20 s of the first hit (21.2).
- `cooldowns on them`: most pulls name Bladestorm, Kill Command and Empower Rune Weapon.
- `--floor`: 0 bots down, 0 walks aimed there, a few reach walks held.
- 30 kills, every pull clean.

**Back out**

- The cooldown row if Sentries stand on non-tanks over 7 s a pull (5.3) or their melee kills more than 17 in 30.
- The floor hold if a dealer stands held for over 3 s with its Sentry on the floor.

**Places for navprobe:** no new coordinate. Worth a look: the slope at (1968.9, 47.4), floor expected above 417.6.
