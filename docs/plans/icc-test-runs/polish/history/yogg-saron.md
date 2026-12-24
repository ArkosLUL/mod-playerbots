# Polish history: Yogg-Saron

Older rounds of [the polish log](../yogg-saron.md), oldest first. The 70 rounds of the loop before it:
`git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/yogg-saron.md`.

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
