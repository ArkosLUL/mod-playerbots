# Algalon the Observer, 25-man: what nine recorded kills do differently

Research only. `1:52` is time in the saved video; `+185 s` counts from the end of his intro, when he becomes attackable. **Inference** marks what the footage or
trace doesn't show directly, **Estimate** a derived or eyeballed figure.

- **Frames:** `build-toc-wt/_guides-uld/img/video/algalon/<id>-MMSS.jpg` in the server repo (sheets start at that time; `insanity-tank` and `slurp-hp` cover the
  whole fight). `harmony-dk` is a private 3.3.5 server, the closest to our core and gear; the rest are Classic. `celyss`, a tenth video, is a
  tank's commentary, used for tactics only.
- **Ours:** all 30 pulls of `bin` 1797763002000 (2026-12-20), traces `603_150` to `603_183` `_algalon-the-observer_17977639xx-17977641xx`, every one 3 tanks,
  4 healers, 18 damage dealers.
- **Code** is under `src/Ai/Raid/Uld/Algalon/`; "boss doc" is `docs/raids/ulduar/algalon.md`; "core" is `boss_algalon_the_observer.cpp`.

## TLDR

1. **We kill him 23 times in 30, at a median 5:51, 9 s before Berserk.** 4 of the 23 kills came after 6:00. Our damage is not the problem: 126.6k/s beats the
   3.3.5 raid (113k/s), and per dealer we match `slurp`. His health is 1.30 times what that 3.3.5 raid faced.
2. **Each Big Bang costs us 9.5 s of raid damage, the videos about 6.** The two fastest raids we could read walk back to him *inside* the void and hit him the
   moment the phase drops. Our melee stand beside the hole, 25-29 yd away, until it drops. We also leave him about 1.7 s sooner than our own star forecast asks. Together
   **~8 s a kill**, both small changes.
3. **We open slowly:** 0.74M in the first 10 s against 1.8-2.1M, because our melee wait on staging spots. **~2 s.**
4. **Stars that go off outside a Big Bang are the top killer:** 127 of them killed 68 bots, 211 under a Big Bang only 17. All 7 wipes start with star deaths. The
   fastest guild uses the same plan we do, so the videos offer no better one; a shorter fight is what they do offer.
5. **No video shows a third tank.** Swapping ours for a dealer is worth ~15 s (Estimate), the largest single gain, but it is a composition choice for the user.

## Where the time goes

"Rate" is 98% of his health over the kill time, since he gives up at 2% (core 633-648).

| Kill | Length | His health | Rate | Tanks / healers / dealers | Lost per Big Bang (1 / 2 / 3) |
|---|---|---|---|---|---|
| `nota-hpal` | 3:32 | 41.83M | 193k/s | 2 / 3 / 20 | 6.0 / 4.8 s |
| `starkadal` | 3:53 | 41.83M | 176k/s | 2 / ? / ? | not measured |
| `ellev` | 3:57 | 41.83M | 173k/s | 2 / 3 / 20 | 5.2 / ~6 s (Estimate) |
| `insanity` | 3:58 | 41.83M | 172k/s | 1 / 3 / 21 | 5.0 / 4.5 s |
| `fati-enh` | 4:28 | 41.83M | 153k/s | 2 / ? / ? | not measured |
| `slurp` | ~5:30 | 41.83M | ~125k/s | 2 / 5 / 18 | - / ~5.6 / 7.8 s |
| `goc` | ~5:36 | 41.83M | ~122k/s | 2 / ? / ? | not measured |
| `kamikaze` | ~6:00 | 41.83M | ~114k/s | 2+ / ? / ? | - / - / 7.4 s |
| **`harmony-dk`** | **~5:02** | **34.86M** | **113k/s** | 2 / 5 / 18 | 8.3 / 5.3 / 5.6 s |
| **ours** | **5:51** | **45.32M** | **126.6k/s** | 3 / 4 / 18 | **9.4 / 8.8 / 10.2 s** |

"Lost" is the damage missing from cast start to 17 s later, in seconds of that raid's own rate, read off his health (`nota-hpal-4814`, `-4944`,
`insanity-0128`, `-0258`, `slurp-0300`, `-0436`, `harmony-dk-7148`, `-7320`, `-7452`).

**Ours by stretch:** first 30 s 169k/s (Bloodlust), 30-88 s 136k, 107-178 s 127k, 198-268 s 134k; phase 1 123k/s, phase 2 153k/s. Phase 2 starts at a median
294 s and lasts 54 s. Per dealer we do 7.0k/s: `slurp` 7.1k, `insanity` 8.2k. In phase 1 our melee do 7.4k, ranged 6.6k, a tank 1.5k. 95.4% of phase 1 damage
goes into him, 4.6% into stars and constellations.

**Where phase 1 leaks**, in seconds of raid damage per kill:

| Leak | Ours | Videos | Worth copying |
|---|---|---|---|
| three Big Bangs | ~28 s | ~18 s | ~10 s |
| ~9 meteor waves outside a Big Bang | ~11 s (1.22 s each, 138 waves) | little (`harmony-dk-7326`, 1 wave; `nota-hpal-4814`, 1 wave) | ~4 s |
| melee held back at the pull (~7 s each) | ~4 s | ~1 s | ~2 s |

**Deaths before Berserk**, 189 in 30 pulls: star explosion 85, Constellation Barrage 26, Algalon on a tank 25, loose Algalon 21, meteor 18, Black Hole 6, Big Bang
4, void Dark Matter 3, other 1. Star explosions split like this (phase 1, one death counted to its nearest explosion):

| Explosion | Count | Dead | Dead each |
|---|---|---|---|
| in a Big Bang's cast or within 4 s of its hit | 211 | 17 | 0.08 |
| outside one | 127 (4.2 a pull) | 68 | 0.54 |

A third of the outside ones (41) killed somebody. They hit for a median 14.4k; the dead are mostly ranged (51 of 68), and they come after the first Big Bang: 4 dead
in the 34 explosions before +90 s, 64 in the 93 after.

**The 7 wipes:** Berserk with him at 6.2% (`181`, lowest 2.9%), 12.5% (`169`), 13.6% (`152`, `163`), 17.9% (`168`, 5 lost to a star in Big Bang 2's cast); dead by
6:19 at 22.5% (`171`, 13 star deaths); dead at 5:06 (`183`, 8 lost to two stars at once at +177 s). Each lost 3-13 bots to stars first.

## What the raids do

**Big Bang, going out.** Two raids hit him until about 3 s are left. `insanity`: all melee on him at 1:50.0, in the void at 1:50.5-1:51, hit at 1:53
(`insanity-0148`). `harmony-dk`'s death knight still lands hits at 72:04, is in the void at 72:06, hit at 72:09 (`harmony-dk-7156`); again at 73:35. `nota-hpal`'s
healer is in at 48:21 of a 48:19-48:27 cast (`nota-hpal-4814`), about as early as our bots: three stars die under it (Inference on the reason).

**Big Bang, inside the void.** This is what we don't do. `insanity`'s melee stand on his spot by 1:52-1:53.5 with Dark Matters following them, and are hitting him at
1:54.0-1:54.5, as the colours return (`insanity-0148`). `nota-hpal`: the crowd is at his spot at 48:26-48:27 and on him at 48:28; the same at 49:55-49:58 and 49:59
(`nota-hpal-4814`, `-4944`). `harmony-dk`'s player waits by the hole and is back on him within 2 s, so it was close (`harmony-dk-7156`). So 2 of the 3 kills
read at this detail do it. `nota-hpal` hides as early as we do and still loses only 5-6 s, so this matters more than leaving late.

**Who stays out.** The tank holding him, on a cooldown (`celyss` names his; `insanity` has only one tank). We didn't check every cast for a second soaker.

**Stars.** `nota-hpal` has its plan on screen (`nota-hpal-4802`): star 1 and star 5 in the open, each under a named paladin's cooldown ("DSAC", Inference: Divine
Sacrifice), stars 2, 3 and 4 under Big Bang, held level at 32-35% 16 s before the cast. `insanity` kills them all in the open 24-30 s apart; the raid drops
to 25-60% health and loses 1-2 players. `harmony-dk` takes one right after Big Bang 1 (72:13), as we often do.

**Constellations.** 2 of 4 kills where it shows (`nota-hpal`, `insanity`) stack them on a paladin next to the melee (`nota-hpal-4802`, `-4908`: a holy paladin holds
all three, others interrupt), so they eat stray cleave. `slurp` and `celyss` use the off tank; `celyss` stuns them and keeps them off the holes.

**Tanks.** Two, swapping at 4 stacks (`ellev-0020`, `nota-hpal-4802`, `celyss`) or 3 (`slurp`, `harmony-dk` 3-4). `insanity` uses one: at 4 stacks a druid or
warrior dealer taunts for about a second, takes the punch, and the tank taunts back (`insanity-0341`, `insanity-tank`). `celyss` runs Shield Block, Shield Wall,
Last Stand, Shield Block, then an outside cooldown, never two at once, and says the attack power debuff on him must never drop. He died when a taunt missed.

**Where he stands.** Six of seven kills hold him at the platform's edge like us; `slurp` mid-room. `celyss` once walked him toward a hole before a Big Bang.

**Opener.** Melee hit him within ~2 s of the pull and follow him to the edge (`insanity-0010`, `starkadal-1142`, `nota-hpal-4642`):

| Damage by | +5 s | +10 s | +15 s | +20 s | +30 s |
|---|---|---|---|---|---|
| ours | 0.14M | 0.74M | 1.91M | 3.14M | 5.01M |
| `nota-hpal` | 0.60M | 1.82M | 3.37M | 4.82M | 6.79M (27 s) |
| `starkadal` | - | 1.86M | 3.26M | 4.60M | 6.95M |
| `insanity` | - | ~2.1M | 3.5M | 4.7M | - |

Against its own average rate each raid is level with ours again by +30 s: our burst comes later, it isn't lost. What is lost is the melee's early seconds.

**Last 20%.** Holes, stars and constellations vanish and four Worm Holes open (core 619-632). `insanity` and `slurp` park the Dark Matters on Army of the Dead;
`nota-hpal`'s warrior and healers hold them. Bloodlust goes on the pull wherever the pull is visible.

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| leaving for Big Bang | ~3 s before the hit in 2 kills, ~6 s in `nota-hpal` | last bot leaves 5 s before; a star dying under the cast adds a flat 3 s (`Jobs/AlgalonUnder.cpp:621-631`, `AlgalonCommon.h:200`) | ~1.7 s each |
| in the void | walk to his spot | exit to 8 yd off the hole, then stand: released melee have no slot (`Jobs/AlgalonPositions.cpp:342-402`, `Jobs/AlgalonDodge.cpp:223-240`) | ~2.7 s of melee each |
| melee opener | on him at 2 s | staged until the tank is on its slot or 8 s (`Jobs/AlgalonPositions.cpp:493-506`) | ~2 s |
| meteor | step out of the circle | clear 15 yd (`AlgalonCommon.h:269-270`) | up to ~4 s |
| tanks | 1 or 2 | 3, the third collects constellations | a dealer |
| tank swap | 3-4 stacks | 4, early at 3 (`AlgalonCommon.h:116-117`) | none |
| stars | most under Big Bang, the rest covered | same; 57 of 127 open ones covered | see TLDR 4 |
| soaker | cooldown or Dispersion | shadow priest, ~6.5k taken (`603_150`) | none |
| Bloodlust, edge hold | pull, edge | same | none |

## Proposals, ranked

A second of raid damage is 126.6k. 1-3 together: ~10 s a kill, ~1.3M, 2.8% of his health. That would have won wipe `181` and put two of the four late kills (362 and
366 s) inside 6:00. It wouldn't have saved the other wipes on its own; those need fewer star deaths, which a shorter fight also trims.

**1. Melee walk back to him inside the void. ~4 s a kill. Confidence high, risk low.**
- *Bots:* once 8 yd clear of the hole, a phased melee walks to a point in his melee reach (his last seen position; he doesn't move in the cast), keeping off holes
  and off under-stars by the current rules. Ranged and healers already have a slot to go to.
- *Evidence:* two kills, the fastest and the rank 1 speed kill. Ours: melee in reach 12% at 1 s after the phase drops, 51% at 3 s, 66% at 5 s (Big Bang 1). They have ~5 s in the void and need ~3.5.
- *Core:* nothing stops a phased player walking. The void's Dark Matters spawn on the star points (18 yd from the hold spot), next to where our melee wait now, and
  follow whoever is phased.
- *Gain:* 2.7 s × 8.5 melee × 8.2k = 0.19M per Big Bang, 0.56M over three.
- *Code:* `FindAlgalonFieldExit`, `RawSlot`. *Test:* melee in reach at hit +2 s above 60%; void Dark Matter deaths not above 3 in 30 pulls. *Back out:* more phased
  bots back in a hole after the strip, or more void deaths.

**2. Leave him by the star forecast, not a flat 3 s. ~4 s a kill. Confidence medium, risk low to medium.**
- *Bots:* in `UnderHideExtraMs` drop the 3 s floor and keep the rest: in the hole 1.5 s before the first star dies, never later than today's normal margin, still
  capped at 4 s.
- *Evidence:* our own traces, not the videos. The first star dies a median 1.6 / 1.7 / 2.4 s before the hit, so the raid could stay a mean 1.8 / 1.7 / 1.5 s longer.
- *Gain:* 5.1 s less hiding, ~75% of the raid's damage in it.
- *Risk:* a star hit by stray splash goes off sooner than forecast and catches the raid outside; the boss doc's 3 s was a guard against that.
- *Test:* in-cast star deaths not above 14 in 30 pulls. *Back out:* above that. Fallback: a floor of 1.5 s keeps about half the gain.

**3. Release the melee when a swap tank has held him ~4 s. ~2 s a kill (Estimate). Confidence medium, risk medium.**
- *Bots:* the staged melee go in once a pair tank has held him that long and he is within ~20 yd of the hold spot, not when the tank reaches its slot.
- *Evidence:* the opener table. In our pulls a pair tank has him 0-0.3 s after the intro and nobody dies in the first 10 s (6 traces checked).
- *Gain:* ~3.5 s of the 7.3 s each of 8.5 melee, at the opener's higher rate.
- *Risk:* his chase start goes to a random player; a taunt missed late lets him loose among melee. Needs a real hold, not a first hit.
- *Code:* `ReleaseMelee`, `AlgalonCommon.h:293`. *Test:* damage at +10 s above 1.2M. *Back out:* any melee death to a loose boss before +20 s.

**4. Two tanks and 19 dealers. ~15 s a kill (Estimate). Confidence medium, risk medium. Needs the user (question 1).**
- *Bots:* the swap tank not holding him collects constellations; the code already allows it.
- *Gain:* a dealer for a tank, 7.0k - 1.5k = +5.5k/s, 4.3%.
- *Risk:* in 10 of our 23 kills a tank died more than 20 s before the end; with two, one is left and the 5th punch phases it. The off tank also has to leave the
  constellations at every swap. Untested at 25.
- *Test:* a side-by-side window; kill rate at least equal. *Code:* only the test roster, `mod-dungeon-clear` `DcTestDungeonRegistry.cpp:624`.

**5. Melee clear meteors by 11 yd instead of 15. Up to ~4 s. Confidence low, risk medium.**
- *Evidence:* no health dip in the two waves seen. Ours: each melee loses ~21 s a pull to meteors.
- *Core:* damage falls with distance: ~5.1k at 11 yd, ~3.7k at 15 (Estimate). That matters just before a star goes off, so keep 15 yd then.
- *Test:* after 1-3, alone. *Back out:* meteor deaths above 18 in 30 pulls, or more star deaths.

## Not worth copying, and why

- **One tank, a dealer taunting the 5th punch:** decided against (boss doc, "Not supported"); a dealer dies to two Quantum Strikes.
- **Stacking constellations for cleave:** 521K each here, damage not dealt to him; Barrage already kills 26 in 30 pulls.
- **Three healers:** four is the user's choice (2026-11-22), and healers aren't the spare we have: ranged die low.
- **All stars in the open** (`insanity`): costs players with 172k/s; ours would lose more.
- **Army of the Dead for Dark Matters:** no death of ours in phase 2 comes from them.
- **Moving him to a hole:** one tank, once; ours risks the cannot-reach reset (boss doc, "He is held at the edge").
- **Wanding stars down:** ruled out by the user; no fast kill does it.

## Questions for the user

1. **Shall we test two tanks and 19 damage dealers at 25?** Today a third tank collects constellations. No recorded raid brings one, and the swap from tank to dealer
   should save ~15 s, more than any other change here. The cost: in 10 of our 23 kills a tank died with 20 s or more to go, and there would be no spare. *Recommendation:* yes, as one window side by
   side with the current roster, after proposals 1-3.

## Not established

- `starkadal` and `fati-enh`: Big Bang cost and healer counts; `goc` only from a few frames. Exact kill times of `slurp`, `goc`, `kamikaze`.
- Tank cooldowns per Quantum Strike: only `celyss`'s own words, no damage log.
- When stars explode in `ellev` and `harmony-dk` beyond the one at 72:13.
- Spots seen in the videos are read by eye. Any new coordinate needs `navprobe` first; proposals 1-3 use only existing spots or his own position.
