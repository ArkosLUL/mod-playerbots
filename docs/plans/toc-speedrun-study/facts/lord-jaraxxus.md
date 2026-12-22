# Lord Jaraxxus: what seven recorded 25H kills do differently

We kill him every time, so this is about speed and the few deaths. Research only. Times like `7:43` are
time in the saved video file; times with "fight" count from the engage. **Inference** marks what the footage
or trace doesn't show directly, **Estimate** a figure derived from others or read off the camera.

- **Frames:** `build-toc-wt/_guides/img/video/lord-jaraxxus/<id>-MMSS*.jpg` in the server repo; `-sheet` files print
  the video time on each tile. **Voice:** `build-toc-wt/_guides/text/video/<id>.srt`, quoted only where a frame agrees.
- **Ours:** 30 pulls of the current build (`bin` 1797766558, 2026-12-20), traces `649_261` to `649_291`
  `_lord-jaraxxus_17977677xx/78xx`, unless "all 66" is said (every 25H trace on disk, all kills).
- **Code** is under `src/Ai/Raid/ToC/Jaraxxus/`; "boss doc" is `docs/raids/trial-of-the-crusader/lord-jaraxxus.md`.

## Two corrections first

- **Our baseline is 3:46, not 3:30.** The median of the 30 pulls is 226 s (204-317 s), 2:54 divided by 1.3. The
  3:30 of window 106 mixes in pulls whose volcano never came: a kick of Fel Fireball locked his fire school, and
  a lockout covering fight 1:20 or 3:20 cancelled the summon. Core `bb5f0b584` (2026-12-03, `Spell.cpp:5976`)
  ended that: 0 of 60 volcanoes missing since. Medians by volcanoes seen: none 193-197 s (19 pulls), one
  204-210 s (7), two 222-228 s (39). So **a volcano costs us about 15 s**, and nothing regressed.
- **The 1.3 health setting also covers the portal and the volcano**, not only the boss. mod-dungeon-scale counts
  a boss's direct summons as bosses (`DungeonScale.cpp:755-805`). They have 1,160,224 health against 806.4K in every
  Classic frame (`ash-tank-0608`: 629K = 78%). That is 13,945 (level 83 base) × 64 × 1.3. The base is level 83, not the
  template's 80, since a summoned guardian takes its owner's level (`SpellEffects.cpp:6292`; **Inference** that these
  go that way). Mistress (976K against 944K) and Infernal (321K against 310K) carry only the level.

## TLDR

1. **They stop killing adds when he is nearly dead; we don't.** At fight 3:20 our second volcano comes with him at a
   median 6.8%, all damage dealers turn away, and the kill takes 24.5 s more. In 5 of 5 kills where a wave came
   at about 21% or less with 24 s or less to go, the raid stayed on him. Costs us **about 13 s**, the best trade here.
2. **They pull him onto the portal and the volcano, so melee hit both.** Clear in 6 kills. Ours stays 15 yd off and
   our melee walk. Around the four waves we lose about 23 s of output (**Estimate**) on top of the adds' health.
3. **Our raid damage equals the nearest raid's.** `navion` (item level 245-248) does 193k/s, we do 190k/s. `yep` and
   `staedt` do about 265k/s, which is gear and play, not tactics.
4. **Nearly all our deaths are one event:** Fel Lightning right after Nether Power. 34 of 36 deaths in all 66 pulls,
   in 14 events, each within 0.83 s of the Nether Power cast. No dispel can be that fast.
5. Bloodlust, interrupts, Nether Power removal and Incinerate Flesh healing are as fast as theirs or faster.

## Where the time goes

Ours: 42.6M damage in 226 s = 188.5k/s, of which 8.2M (19%) goes into adds. Each row is converted at 188.5k/s.

| Part of the gap | against `yep` (105 s, 28.3M, 270k/s) | against `staedt` (114 s, ~30M, 262k/s) | against `navion` (162 s, ~31.3M, 193k/s) |
|---|---|---|---|
| Boss health × 1.3 (server setting) | 7.95M = 42 s | 42 s | 42 s |
| More add health killed | 6.4M = 34 s | 4.7M = 25 s | 3.4M = 18 s |
| Raid damage per second | 45 s | 45 s | 4 s |
| Sum | **121 s** | **112 s** | **64 s** |

- **Add row:** about 5 s is the 1.3 on portals and volcanoes and 3 s the level 83. The rest is tactic: a longer
  fight meets four waves instead of two, and we kill everything where they cleave or ignore.
- **Damage row holds our lost uptime.** Without the dips around waves we would do about 210k/s. On `yep`'s damage
  total that is 15 s of the 45 s (**Estimate**); the other 30 s is raw damage.
- **Script:** nothing forces a wait. Portal at 20 s, volcano 60 s later, then alternating
  (`boss_lord_jaraxxus.cpp:117`, `:176-186`): fight 0:20, 1:20, 2:20, 3:20.

Our damage on him in 30 pulls, k/s: 220 (0-20 s, Bloodlust), **98** (20-40, portal 1), 203 (40-80), **60**
(80-100, volcano 1), 187 (100-140), **59** (140-160, portal 2), 192 (160-200). `yep` holds 307, then **263** through
its portal. `navion` goes 219, **159**, 147, **~118** (volcano).

Why ours dips: at fight 0:25-0:30, 51% of melee are moving and 40% are over 8 yd from their add target (43% and 35%
at 2:25). While Infernals die one by one, ranged cast 61-70% of the time instead of 90%, and 17-20% have no target.

## What the raids do

**Opening.** Tank and pets on him at once, tricks and misdirection on the tank (`ash-tank-0541-sheet`). Bloodlust at
the pull: `staedt` 7:00, `yep` about 6:35. Ours goes up 3.3-4.1 s in. `ash-tank`'s and `joardee`'s are unread.

**Portal 1 (his health 74-85%).** He is dragged onto it within about 5 s (`yep-0644-1s-sheet`; `ash-tank` by 6:05, voice
6:02 "everyone in the portal, every single person"; `staedt-0720-sheet`; `yep-solo`). Looks the same in `navion`,
`joardee` and `sntt`. It lives 6-8 s in `staedt` and `yep`, about 12 s in `ash-tank`. In `yep` only 3-5 of 23 leave him
for it (`yep-0642-tip`, "Targeted By" 23 before, 20, then 18). `ash-tank`'s total damage rises 28% with the cleave.

**Mistress.** Cleaved beside him, not focused: `yep` lets her live about 18 s on an Army ghoul (`yep-0653-1s-sheet`),
`staedt` has her at 62.6% 10 s in. `navion`, `ash-tank` and `joardee` get two from a portal over 12 s and cleave both
(`ash-tank` voice 6:13 "we got two mistress"). Aura Mastery is planned for her Kiss: `joardee` voice 6:07 asks for it
on the first Kiss; `yep` chains two (`yep-0800-chat`, 20:54:19-26).

**Volcano 1 depends on his health.**

| Kill | His health, time left | Volcano or late portal |
|---|---|---|
| `yep` | 20.5%, 24 s | Ignored: 23 stay on him to the end (`yep-0743-tip`), voice 7:43 "we're ignoring it, I'm not even moving boss" |
| `navion` | 12.6%, ~22 s | Second portal ignored (`navion-0830-sheet`) |
| `yep-solo` | ~9% | Volcano ignored (`yep-solo-0540-sheet`) |
| `ash-tank` | 6% | Second portal ignored, 98.9% when he is at 3.7% (`ash-tank-0743-sheet`), voice 7:58 "ignore the portal", 8:02 "hard tunnel the boss" |
| `joardee-rsham` | ~2% | Second portal ignored, 97.8% at his 1.5% |
| `staedt` | 20.7%, 33 s | Killed in ~8 s (`staedt-0818-sheet`) |
| `sntt` | 30% | Killed in ~6 s (`sntt-0516-sheet`) |
| `ash-tank`, `navion`, `joardee` | 40%+ | Killed. `ash-tank`: 802K 7:04 to 331K 7:14 while a rogue stays on him (`ash-tank-0704-2s-sheet`) |

`yep` covers its burn with two Divine Sacrifices back to back, 8 s and 12 s after the volcano (`yep-0754-dsac`,
`yep-0759-dsac`, `yep-0800-chat`), as the Infernals' first Fel Streaks fall due (10-14 s).

**Spots.** Ranged and healers stand singly in a loose arc, 8-15 yd apart (**Estimate**), and don't move for waves
(`yep-0635`, `navion-0651`). No kill stacks its casters. Chains still reach 3-4 of them (`navion` 7:07, 8:27).

**World-first raiders** (`sarthe-prog`, three guilds at once): first portal "at 75 percent", kills about 1:30-2:00
after the pull. What they talk about is class mix (Unholy death knights, warlocks), not a tactic.

## Video against ours

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Target order | Portal and volcano killed early, ignored at the end | Portal, volcano, Mistress, Infernal, whatever his health (`Jobs/JaraxxusTargets.cpp:37-53`, `:80`) | ~13 s |
| Share of damage on adds | `yep` 6%, `staedt` ~12%, `navion` ~15% | 19% | in the split |
| Add lifetimes | Portal 6-12 s, volcano 6-12 s (`joardee` 16), Mistress 9-18 s | Portal 8.7 and 9.9 s, volcano ~10 s, Mistress 8.8 and 11.3 s, Infernal 4.5-15 s | none |
| Boss spot | Dragged onto the wave | Held at the arena centre (`Classes/JaraxxusActions.cpp:258-259`); adds stay 15 yd off | ~10 s |
| Melee at the portal | Stay on it and on him | Step 14 yd out around each Mistress (`Jobs/JaraxxusPortals.cpp:25-46`, `Jobs/JaraxxusCommon.h:38-40`) | part of it |
| Mistress pick-up | Off-tank or ghoul | Assist tank 0, doesn't wait at the portal (`Jobs/JaraxxusTanks.cpp:84-89`, boss doc known gaps) | blocks proposal 2 |
| Infernals | Cleaved or area damage; loose at the end | Focused one by one; assist tank 1 (`Jobs/JaraxxusTanks.cpp:40-62`) | ~3 s a volcano |
| Bloodlust, cooldowns | At the pull; no second-wave plan seen | At the pull; boss only, by the user's decision | none |
| Legion Flame | Carrier runs out alone, casts lost | Same: 47-67 yd in 8 s, 6-7 carriers a pull (`649_262`, `649_270`, `649_275`); at most 0.4M of damage, ~2 s | none |
| Nether Power | `navion` 10 stacks to 1 in 3 s, `yep-solo` 5 to 1 in 2 s | First stack off in 0.02-0.7 s, all gone in 1.1-2 s | we're faster |
| Incinerate Flesh | Healed off in 4-6 s | 2.3-6.2 s, mostly 2.5-4 s (27 casts, same three pulls) | none |
| Fel Fireball | Kicked | 56 of 57 kicked, none landed (same three pulls) | none |
| Mistress' Kiss | Aura Mastery in two kills | Instants only (`Classes/JaraxxusMultipliers.cpp:62-75`): 5.8 Kisses, 311K damage a pull | ~1.6 s |
| Tanks, healers | `yep` 3 healers, `navion` and `ash-tank` 2 tanks and 5 healers, `yep-solo` 1 healer | 3 tanks, 4 healers, 18 damage dealers; healers end at 56-62% mana, 84% overheal | see questions |

## Proposals

**1. Finish burn. ~13 s (6%), high confidence.** When he is at or below 12% health, damage dealers stay on him and
start no add; assist tanks keep picking adds up, and the melee portal hold is off.
- *Evidence:* 5 of 5 kills above. In our traces he is at or below 12.0% at fight 3:20 in 28 of 30 pulls.
- *Gain:* time actually taken from 3:20, less his remaining health at the 215k/s boss damage we do when nothing
  distracts: median 13.7 s, mean 13.0 s over those 28 pulls. 12% is 4.1M, about 20 s.
- *Risk:* 3-4 Infernals loose for 12-20 s, where today they die. `yep` took 24 s of it, with cover. Its two Divine
  Sacrifices are an optional second step if the window shows deaths there. The 12% must be checked on 10H and 25N.
- *Code:* `GetJaraxxusDpsTarget` skips the add branch (`Jobs/JaraxxusTargets.cpp:80`), `GetJaraxxusPortalToClear`
  returns nothing (`Jobs/JaraxxusPortals.cpp:49`). Latch it.
- *Window:* median near 3:33. Back out if deaths after 3:20 rise above today's level (all 22 deaths of the 30 pulls are
  Fel Lightning or Legion Flame, none by an Infernal).

**2. Main tank walks him to the portal and the volcano. ~10 s (Estimate), medium-low confidence.** He stops 10-12 yd
from it, melee stay on him and cleave, ranged kill it, assist tank 0 waits beside the portal.
- *Clearest footage:* `warmane-tank` (3.3.5, ICC gear). He is on the portal 4-6 s after it opens 10-12 yd away, on the volcano
  after 8-10 s, the off-tank already at the portal; his health falls 0.73% a second during the portal wave, 0.71 after
  it (`warmane-tank-0515-drag-sheet`). `katsa-disc` does the same. Both put him **on** it, not 10-12 yd short, and lose nobody.
- *Evidence:* 6 kills clearly, 3 more look the same. Our own melee do 13-14k each when a volcano's adds stand in reach
  (fight 3:25-3:30) against 10.5k.
- *Gain:* the waves lose 4.4M of output; winning back 40% is 1.8M = 9-10 s.
- *Against the doc:* it rules this out ("it spawns 15 yd from him anyway") and holds melee off because a Mistress'
  arrival (10.7K within 10 yd) and first swings (27.6K, 43.9K) killed two. The footage adds that 15 yd is a 5 s drag and
  that she is survivable with someone else as her nearest target. That someone must exist first.
- *Risk:* the highest here: melee deaths, a moving boss across flames. Spots need `navprobe`.
- *Code:* `JaraxxusMainTankHoldBossAction`, `JaraxxusPortals.cpp`, `JaraxxusTanks.cpp:84`.
- *Window:* damage on him at 0:20-0:40 up from 98k/s. Back out on any melee death within 5 s of a Mistress.

**3. Ranged go back to him when the volcano dies; melee and tanks finish the Infernals. ~3 s for the first volcano,
low-medium confidence.** Evidence: `yep`'s Infernals die to cleave on the tank (132.7K left at 7:52); but `navion`
and `ash-tank` do turn on them (voice 7:16 "kill the infernals"). Risk: they live into Fel Streak at 10-14 s.
Code: `Jobs/JaraxxusTargets.cpp:49-50`. Window: ranged casting at 1:30-1:40 back to about 90% from 61-70%.

**4. Casters and healers in pairs 13 yd apart. For deaths, not speed; low-medium confidence.** Two bots a spot, so a
Fel Lightning chain ends at its second victim.
- *Evidence:* ours, not the videos'. Nether Power gives 20% a stack; a chain cast 0-0.6 s after it totals 130-171K
  against 54K, and 3-4 of 5 victims die at once: `649_262` 1:07, `649_264` 1:53, `649_268` 1:09 and 2:35, `649_280`
  0:25, `649_288` 2:30. 23 of the 34 deaths start in the caster and healer stack, and only about 4 of those fall on the
  two least-hit victims (**Estimate** of what a two-bot chain leaves).
- *Against the doc:* it decided on no spread and calls a death under stacks "a remover failure". The footage doesn't
  settle it, but the traces show it is not one: no remover can clear 10 stacks in 0.6 s. The other 11 deaths start in
  melee or tanks and stay.
- *Risk:* about 7 spots over some 200° at 22 yd, among 60 s flames; heal reach. Pulls with 3+ deaths took 236-317 s.
- *Window:* deaths per pull below today's 0.7, median no slower. This also answers the boss doc's open item.

**5. Small.** Aura Mastery with Concentration Aura for the Kiss (at most 1.6 s; whether the core's lockout respects it
is unchecked). First 5 s of the fight: we do 57k/s, `navion` about double (~1.5 s).

Together 1-3 would bring 3:46 to about 3:20 (**Estimate**).

## Not worth copying

- **Ignoring the volcano from 20% or more.** `yep` had 24 s left; we'd have 35 s or more and an Infernal every 5 s.
- **Leaving the Mistress to a ghoul.** Needs an Unholy death knight's Army ready; we have a third tank.
- **One to three healers, stacked Unholy death knights.** Item level and roster, not tactics.
- **Timing a kick to cancel the volcano.** It gave our 3:15 kills and is gone with the core fix.
- **Their Nether Power and Incinerate handling.** Ours is already faster.
- **Their loose single spread.** Chains still reach 3-4 players.

## Questions for the user

1. **Should the raid ignore adds when Jaraxxus is almost dead?** Today everyone leaves him for the second volcano,
   although he has only about 7% health left. Staying on him saves about 13 seconds. The cost is that 3-4 Infernals run
   loose until he dies. *Recommendation: yes, below 12% health.*
2. **Should the tank drag him to each portal and volcano?** Your doc says no, and melee step away from the portal because
   two of them died there. Four fast raids do drag him, and it could save about 10 seconds. It needs the second tank
   waiting at the portal first. *Recommendation: try it alone in one test window, after question 1 is built.*
3. **Should casters and healers stand in pairs instead of one stack?** You decided against spreading. But 23 of our 34 Fel
   Lightning deaths began in that stack, and they come too soon after his damage buff for anyone to dispel it. It cost 8
   of 30 pulls some bots, never a kill. *Recommendation: only if fewer deaths matter to you more than the work; test
   it alone.*
4. **Do you want to try two tanks or three healers here?** Swapping one healer for a damage dealer would save about 11
   seconds, one tank about 8 (**Estimate**). The healers have spare mana, but the deaths come in bursts, and question 2
   needs all three tanks. *Recommendation: keep the current raid, since the same roster is used on the other bosses.*

## Not established

- The main tank's own view: no recording has one. Boss drags are read from his position on the floor.
- Bloodlust in `ash-tank` and `joardee`, and healer counts in `staedt`, `joardee` and `sntt`.
- `joardee-rsham` runs at three times normal speed through this boss (volcano timer drops 9 s in 3 s of video,
  `joardee-rsham-0643-sheet`), so his kill took about 2:31, not 1:49.
