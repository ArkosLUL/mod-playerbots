# Polish log: Lady Deathwhisper (25N, 25H)

Trace slug `lady-deathwhisper`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-deathwhisper`: Marrowgar set done, dropped on the stairs at (-540, 2211,
57.05); DC engages her on the main tank, cutting her intro; her room's
Deathspeakers despawned; the ICC zone buff is off. Comps: 25 2 tanks, 4 healers;
10 2 tanks, 2 healers. Reader `tools/botobs/bosses/lady_deathwhisper.py`
(`--summary` runs `--adds`), tests in `tools/botobs/tests/test_lady_deathwhisper.py`.
Mechanics and decisions: `docs/raids/icecrown-citadel/lady-deathwhisper.md`.

## State

**Fight model.** Phase 1: Mana Barrier keeps her health full out of her mana
(25N x1200, 25H x1500 mana modifier); phase 2 starts on the first hit at least
her remaining mana. Phase 1 waves of 7 at 25 (3 per door, alternating 2+1
fanatic/adherent, 1 at the entrance at x -524 on the stairs behind the raid)
from 5 s, every 60 s (N) or 45 s (H); heroic phase 2 adds 3 from one door every
45 s. 25H Cult Fanatic damage modifier 80.5 (25N 56.3), Deformed 241.5: a swing
kills cloth in one or two hits (37-170k seen). Adds open on a random player and
go to healers on heal threat; both tanks stand on her between waves, 50-60 yd
from the doors. What kills 25H: fanatics on non-tanks (never picked up, or picked
up and lost), then a tank under the pile-up, then the cascade. Phase 1 never
ends at 25H (barrier drained 0.6-0.8%/s with 16-20 bots on her), so waves pile
up until a tank dies (median 3:26).

**Status on `e01f91cf8`.** 25N: A 10/10, B 10/10, C 10/10 clean (kills 1:38-5:00,
0-5 deaths): done rule met. 25H: A 0/10, B 0/10, C 0/10, all wipes, 26-33 deaths.

**Open failures, 25H, ranked** (30 pulls, `e01f91cf8`):

1. Fanatic melee on non-tanks: 476 deaths. Before the first tank death adds
   killed 206 non-tanks, 112 never held by a tank, 94 held and lost.
   - Lost: 488 losses (238 fanatic), the tank on another target in 364, the
     new victim hitting the add in 225. Bots run no threat throttle (`AiFactory`
     never adds `threat`); `DpsPick` had no threat check. Round 1 fix.
   - Never held: tanks start 50-60 yd away, one taunt per 8 s for 3-4 adds a
     side; the entrance add has no near tank. Plan question Q1, Q2.
2. Shadow Cleave 160: 54 non-tank deaths before the first tank death, 50 beside a
   tanked fanatic, 31 melee (in front of a fanatic while on another add).
3. Necrotic Strike 45, adherent melee 31, Death and Decay 24, Dark Martyrdom 10.
4. Dominate Mind: player spells (Consecration, Maul, pet hits) kill a victim or
   are cast by one; at 25N 12 of all 30 deaths.

**Fixes in place.**

- R1 fanatic threat cap (`ldw.addcap`): verdict due on the next window.

**Tried and rejected.** None yet.

**User answers in force.** Two tanks, four healers at 25 (no third tank, no fifth
healer without evidence). The loop runs without asking; plan questions go to the
user once per window. Done call: 25N met on `e01f91cf8`; no change may cost 25N.

**Open questions.**

- Q1 (plan): tanks wait at their door spawn points before each wave instead of
  on her. Recommend yes.
- Q2 (plan): hunters Misdirect the entrance add onto the nearer tank as it
  spawns. Recommend yes.
- Unexplained: at 25N the barrier broke at 18-34 s in 26 of 30 pulls with no
  hit in the trace near her mana (the other 4 drained it by 2:08-3:08); 25H did
  it twice (8 s, 34 s). The 25N pass leans on it.

## Round 1 (`e01f91cf8`)

**Read.** `w126-lady-deathwhisper-25n-job3.md`, `w126-lady-deathwhisper-25h-job4.md`;
all 60 traces with scratch scripts (now `--adds`), `postmortem.py --threat 37890`,
`--bot`, `--probes ldw.target` on `631_87`, `631_95`, `631_98`.

**Deaths.** 25N: 30 kills, 0-5 deaths, top Consecration 5 (Dominate Mind) and
fanatic melee 5 (4 pulls, median 0:18). 25H: 30 wipes; fanatic melee
15.9 a pull, Shadow Cleave 5.3, Necrotic Strike 1.5. First deaths 0:13-0:18
(wave 1, entrance or door fanatic on a ranged) or 0:58-1:03 (wave 2).

**Picked.** Fanatic melee. Two causes, split by `--adds` over all 30 25H pulls
before the first tank death: 112 non-tank deaths to adds never held, 94 to adds
a tank held and lost.

- Lost: of 488 tank-to-non-tank switches, the tank was on another target in
  364 (`TankPick` takes the nearest loose add first, `DeathwhisperTargets.cpp`
  `TankPick`, so a taunt is a 3 s loan, then real threat decides), and the new
  victim had the add targeted in 225. `DpsPick` ranks by kill order and health
  only; the generic `ThreatMultiplier` never runs (`AiFactory.cpp` 516 and 585
  only remove `threat`). Example `631_95` wave 2: Ichnaa taunts fan58 at 54.1,
  switches to adh56 at 55.0; `631_87` fan68124 goes Ichlaa to Ichlay (melee) at
  105.1 and back.
- Never held: `631_98` wave 1, tanks at x -585..-592 when the wave lands; the
  entrance fanatic walks in behind the raid, on its y-side tank's list but that
  tank is at the y 2262 door, and kills Ichzal 0:15.6 and Ichzav 0:17.7. `631_95`
  wave 2: tanks on her at x -636..-638; the entrance fanatic kills healer Ichnae
  at 0:58.7. A fix needs tank positions or a new assignment: Q1, Q2.

**Fix (bug: tanks are meant to hold their adds).** A damage dealer skips a Cult or
Deformed Fanatic a tank holds once its threat on it reaches 90% of that tank's,
and takes it back under 80% (`LdwCappedOnAdd`, `DeathwhisperBrake.cpp`; skip in
`DpsPick`), so its pick falls through the tiers, to her at worst, which also
drains the barrier. Area damage holds while such a fanatic within 12 yd of the
bot or its target is at 90% (`IccLadyDeathwhisperBrakeMultiplier`). Adherents
are left out: their melee is 36.7 and they lead the physical kill order. Probe
`ldw.addcap`; reader `--adds` (in `--summary`) and `--brake`. Shared code: none.
Review: from 90% damage aimed at a capped fanatic holds too, so a player's
skull can't bypass the cap; `--brake` ends a hold at the bot's death.

**Next window should show.** 25H `--adds`: fanatic losses well under 238/30 a
pull and few "to the unit hitting it"; non-tank deaths to lost adds under 94;
`--brake` shows `ldw.addcap` holds; barrier drain per wave up. 25N stays 10/10/10
clean. Watch add kill time: a pile-up sooner than 3:26 would count against it.

**Previous fix verdict.** None (round 1).
