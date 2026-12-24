# Polish log: Yogg-Saron (25-man, Freya only)

Trace slug `yogg-saron`, raid `uld`, DC scenario `uld-yogg`, pools `uld1`-`uld30` (design A/B/C by (n-1) mod 3), item
level 226. Reader `tools/botobs/bosses/yogg_saron.py` (`--ahead --window <report>` judges round 1; `--help` for the rest),
tests in `tools/botobs/tests/test_yogg_saron.py` and `test_botobs.py`. Mechanics and decisions:
`docs/raids/ulduar/yogg-saron.md`. The 70 rounds of the loop before this one: `git show
0d6a8c262^:docs/plans/raid-test-runs/polish/yogg-saron.md` and `.../polish/history/yogg-saron.md`; "r60" below is one of
those, "round 1" this loop's.

## State

**Fight model.** Phase 1 (~2 min): Guardians die beside Sara, each death a Shadow Nova. Phase 2 (~5 min): three trips
of ten bots to the brain room, tentacles on the platform. Phase 3 (from Yogg's 30%, a median 194 s): one Immortal
Guardian more every 10 s, none of which dies without Thorim. A Guardian hits by its health (x17.2 full, x6.4 at 30%). Two
tanks hold two piles, the ranged bring Guardians to 30%, the melee stay on Yogg, and from 12% everyone burns him. Shadow
Beacon heals three Guardians at ~+56, 102, 148 and 194 s; marks are dragged away first. The kill is a race: the tanks die
around the fourth beacon, whether Yogg is dead or not.

**Rosters.** Tanks: A paladin + death knight, B warrior + bear, C paladin + bear. Healers: A paladin, disc priest, shaman,
druid; B paladin, disc and holy priest, shaman; C disc and holy priest, shaman, druid.

**Status** (60 pulls: 20 on `2cc158057`, 10 on `a6f55f9cc`, 30 on `9aed8c1b4`; the first two 2026-12-06, the last
2026-12-20): 46 kills, 23 in either half. A 15 of 20, B 15 of 21, C 16 of 19. Only 25-man ran.

**Open failures, ranked**

1. Tanks dead from 60% or more within 4 s in phase 3: 38 deaths in 28 of 60 pulls (A 9, B 11, C 8), warriors 12,
   paladins 11, bears 10, death knights 5; the pull's first at a median +180 s. 18 of those 28 killed, 28 of the
   other 32. Round 1.
2. Yogg not under 12% by +150 s: no bug found in the old loop.
3. Before phase 3: Shadow Nova on the melee, the odd wipe to Dark Volley.
4. In phase 3 before the first tank death: a fresh Guardian on a raider.

Leads, not picked: the boss doc's "Open leads".

**Fixes in place.** The old loop's are in its log. Round 1: heals timed to the Guardians' hits, not yet played.

**Tried and rejected**

- The old loop's list is in its log.
- In replays (60 pulls, round 1), of heals ahead: one healer (31 of 38 outlived, against 35 with two), a floor of 20 or
  30% (31), 50% (33, 21 casts a minute off the raid against 16), every Guardian counted (33, 20 casts), only those at
  75% or more (32, 12 casts).

**User answers in force**

- Decision 415 (2026-12-24): heals ahead in phase 3, "maybe only for those Immortal Guardian hits that are on full HP".
- Freya is the only Keeper; Thorim stays caged, and his kills are no model for phase 3.
- Every tactic answer of the old loop, listed in its log and written into the boss doc. Among them: three brain room
  trips; ranged take Guardians to 30%, the heavier pile first; under 12% everyone on Yogg, Heroism there; the tanks'
  long buttons and the raid's saves wait until 13%.
- The speedrun study's tactic for him (burn Yogg, leave the Guardians) is not copied: the user's stands.

**Done call.** Done since 2026-12-06 ("good enough"). Round 1 is an order of the user's, not a reopening.

**Open questions.** None.

## Round 1 (HEAD `9b29c1e7d`, judged on the 60 pulls above, changed)

**Task.** `g-predict.PLAN.md` part 2: the shared predictive tank healing at Yogg-Saron, phase 3.

**Read.** The 60 newest traces (`--ahead --window <traces>`) and a replay of heals ahead and instants on them.

**The failure.** 38 times a tank went from 60% or more to dead within 4 s with 70% of the raid up: a median 5 hits in 2.8
s for 83k, 36 times off two Guardians or more. Tanks have 48-61k, a full Guardian hits for up to 29k every ~2.45 s. A
cast heal was under way at 37% of the Guardians' hits, and at the first hit of 13 of the 38 deaths. Healers had 53% mana
two minutes in.

**The fix.** `Jobs/YoggSaronPredict.cpp`, rows at `ACTION_CRITICAL_HEAL + 14` (spike) and `+ 13` (ahead).

- Guardians at 50% health or more count, on every tank on the platform.
- Two healers ahead (paladin, shaman, druid, priest), one with two or three healers; the rest answer spikes.
- An Insane raider takes no place and gets no heal (review).
- Floor 40%, only each Guardian's next swing: a second never comes within a heal's cast.
- Replay: 35 of 38 deaths outlived (18 on spikes alone), 29 casts a minute, 16 of them off the raid; hits with a cast
  heal under way 54%.

**Next window should show** (30 pulls, `yogg_saron.py --ahead --window <report>`)

| | Was (60 pulls) | Aim | Back out |
|---|---|---|---|
| Pulls with a tank dead in 4 s in phase 3 | 28 (13 of 30, then 15) | 8 of 30 at most | 14 or more |
| Kills | 46 (23, 23) | 25 of 30 at least | under 20 |
| Guardian hits of 8k or more with a cast heal under way | 37% | 50% at least | - |
| Healer mana at +60 / +120 s of phase 3 | 63 / 53% | the same | under 50 / 38% |
| Raid deaths a minute to the first tank death | 0.44 | the same | over 0.60 |

If mana or raid deaths meet their line, the second healer goes back to the raid first; the spikes stay either way.
