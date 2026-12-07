# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`, suppressers in `--suppressers`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds: `history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, about 6 stacks a
dream at 25N (40-61 by the end in the pulls read), so they never run dry and their heals on her grow
fivefold by 5:00. Raid healers carry no Vigor. Suppressers (−10% healing on her each; 1-2 channelling
over 1:00-6:00 at 25N, 3-4 over 7:00-8:00, 7-10 after) and, late, piled-up skeletons stall her at
75-85%. Raids die two ways: the ramp overruns the raid before she is full (25N: cascade at ~8:20,
Lay Waste, abomination melee once the tanks fall), or zombies pick off players one swing at a time
(25H: 30-60k swings, 13-15 deaths a pull, healers included, wipes at 4:10-8:00). Heroic zombies run
8 yd/s (normal 5) against a player's 7, so on heroic the kite holds only while a snare does.

**Compositions on `3a80eba9f`** (10 pulls each, every one a wipe; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | 30-33 | 31-33 |
| B | 29-31 | 28-31 |
| C | 31-32 | 30-32 |

25N: she peaked at 65-90%, reaching 80% in 17 of 30 pulls (A 6, B 3, C 8; median ~6:30), as on
`6fb528b18`; 25H: 55-65%.

**Open failures, ranked by deaths across the 60 pulls on `3a80eba9f`:**

1. Zombie melee, 548 (25H 431, first deaths median 0:54; 25N 117): rounds 1-2 left it at ~14 a pull
   on 25H. Of the 431 heroic kills, 193 were kiters with no snare on that zombie in the last 8 s,
   131 kiters snared inside 8 s, 111 not kiting (30 of them tanks holding an abomination). Next pick.
2. Abomination melee, 529 (25H 319 once zombies have killed the healers; 25N 210 in the cascade):
   expected to follow 1 on 25H and the clock on 25N.
3. 25N's clock: the ~8:20 cascade (Lay Waste 355, Gut Spray 68) comes before she is full. Round 3's
   healer split and suppressers' tier aim at it.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: worked on mana on `3a80eba9f` (raid healers under 5% mana 25N 34% → 25%
  of their time, 25H 30% → 20%; Innervates all on them), her 80% mark unmoved.
- Round 3, one raid healer and three portal healers at 25; suppressers killed right after skeletons
  (archmages third, worms fourth): unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10). Done call: the loop's rule.

**Open questions:** none.

## Round 3 (traces on `3a80eba9f`)

**Read:** w127 reports `w127-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md` (30 valid pulls each,
one per pool); `--mana`, `--health`, suppresser snapshot counts and pre-cascade deaths over all 60
traces, and the same over w125's 60 on `6fb528b18` for the comparison; zombie kills classified by
kite state and snare age over the 30 heroic traces; `--suppressers` on `631_159_…1796654227` (iccn2 B).

**Deaths a pull by mechanic:**

- 25N A: Lay Waste 12.5, abomination 6.0, zombie 3.4, worm 2.3, Gut Spray 2.2; B: 9.4, 8.3, zombie
  4.5, worm 2.9, Gut Spray 1.8; C: 13.6, 6.7, zombie 3.8, Gut Spray 2.8, Volley 1.6. Lay Waste's first
  death median 8:37.
- 25H A: zombie 15.5, abomination 10.0, Gut Spray 2.2, worm 2.1, Twisted Nightmares 1.4; B: 12.8,
  10.4, worm 3.2, Gut Spray 2.3; C: 14.8, 11.5, Gut Spray 3.1, worm 1.3. Zombies' first death median
  0:54.

**Previous fix (round 2, healer mana): worked on its target; the clock did not move.** Raid-duty
healers' share of alive time under 5% mana, `6fb528b18` → `3a80eba9f`: 25N A 33 → 23%, B 39 → 29%,
C 29 → 23%; 25H A 30 → 19%, B 31 → 24%, C 27 → 17%. First dry (median): 25N A 4:20 → 5:15, B 4:06 →
4:12, C 4:20 → 5:01; 25H A 3:36 → 3:56, B 3:02 → 3:07, C 3:39 → 3:30. B, with one non-tank druid
(balance), moved least. Innervates: 171 at 25N (resto 58, cat 60, balance 53) and 107 at 25H, every
one on a raid-duty healer; w125 had 67 balance and 2 resto self-casts. Raid duty's share of
all healer casts on her 44 → 50% (25N), 40 → 47% (25H); its overheal on raid members 31 → 25%, 25 →
20%. Her 80% mark: 17 of 30 on both builds (peak medians A 85 → 82.5, B 75 → 75, C 77.5 → 82.5);
25H 55-65% on both. Worm and tank deaths before the cascade (first five deaths inside 30 s) did not
fall: 25N worm 0.7 → 1.5 a pull, tank 0.2 → 0.3; 25H worm 0.6 → 0.8, tank 0.2 → 0.6. One build, so
no regression call.

**Picked: plan decision 10**, the user's yes to both round 2 questions, aimed at 25N's clock.

- Her healing rides on Vigor (round 2: a portal paladin's Holy Light on her ~21k at 0:00, ~99k at
  5:00; raid healers carry none). The split (`ValithriaHealers.cpp:92` as of `3a80eba9f`, `wanted =
  IsRaid25Man(bot) ? 2 : 1`) kept two of four healers off the portals at 25.
- Suppressers sat in tier 1 with worms (`ValithriaTargets.cpp:36-52`: skeleton and archmage 0, worm
  and suppresser 1, zombie and abomination 2). Mean channelling on her at 25N: 1.1-1.7 over
  1:00-6:00, 3.2-4.4 over 7:00-8:00, 6.6-7.3 over 8:00-9:00 (−30-70% healing taken while she stalls);
  25H 1.0-2.2 over 1:00-5:00, 3.0-3.5 over 5:00-6:00, 4.4-6.2 over 6:00-7:00. 54 spawned a pull at
  25N and 36 at 25H; those killed lived a median 22.7 s (25N) and 23.3 s (25H) from their first
  sample, p75 29.2 s and 32.4 s.

**Fix** (`ValithriaHealers.*`, `ValithriaTargets.cpp`, `ValithriaTick.cpp`):

- `AssignHealers` keeps one raid healer at both sizes, never the last bot healer; its unused `bot`
  parameter is dropped. The lowest-guid non-paladin takes it, the disc priest in every design; the
  portals go to A paladin, shaman, druid; B paladin, shaman, holy priest; C shaman, holy priest,
  druid. 10-man is unchanged (one and one).
- `TierOf`: skeleton 0, suppresser 1, archmage 2, worm 3, zombie and abomination 4. Archmages now
  rank strictly below skeletons too; worms stay below archmages.
- Reader `--suppressers`: per minute, mean suppressers alive and channelling Suppression (snapshot
  casting column 70588), and how many spawned, how many were gone before the end and their median
  life; test added.

**Next window should show:** `--heal` one raid and three portal healers at 25, `--waves` three claims
a wave; `--suppressers` channelling at 25N under 3.2-4.4 over 7:00-8:00 and under 6.6-7.3 over
8:00-9:00 (25H under 3.0-3.5 over 5:00-6:00), killed suppressers' median life under 22.7 s; her 80%
mark in more than 17 of 30 at 25N and before ~6:30, 25H past 65%. Watch, as costs of the change: the
lone raid healer's dry share (17-29% now), deaths before the cascade (25N 3.2-4.9 a pull, 25H
6.2-8.5), and archmage deaths at 25N (Volley 34, archmage melee 36, Column 6, Mana Void 4).

**Shared code:** none touched.
