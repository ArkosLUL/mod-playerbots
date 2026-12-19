# The Lich King: Shambling Horror deaths

Investigation for plan decision 307 (no deaths to Shambling Horror melee at any difficulty). Read
only. Sources: window 178 (build `3f864d085`, Lich King r28) and window 175 (`add6f2e78`, r27), 30
pulls each at 25N and 25H; core `boss_the_lich_king.cpp`; module `src/Ai/Raid/ICC/LichKing/`; the
guides in `build-icc-wt/_guides/`; the web pages under Guides. Trace figures come from scratch
scans of the botobs traces. **Inference** marks what the traces don't show directly.

## TLDR

- **25H: 417 (w178) and 399 (w175) deaths, 13-14 a pull.** 395 and 371 of them come at or after
  the pull's first tank death, which every pull had. The free tank is the first tank to die in 24
  of 30 pulls (w175: 23), a median 3:16 in (w175: 2:58), most often under 3 Shamblings. After that
  nobody taunts a new Shambling and they kill the raid.
- **25N: 23 and 19 deaths.** 19 and 16 of them are a Shambling turning off a live tank onto a
  damage dealer 8-20 s after it spawned.
- **Three causes.** (1) At 25H a Shambling lives longer than the 60 s between spawns, so 2-4 pile
  onto the free tank, and its healing falls short. (2) At 25H the 72% hold almost never releases,
  so phase one rarely ends and Shamblings keep coming. (3) At the emerge, threat from melee procs
  (25N) and from area spells already running, such as Mind Sear (25H), pulls a fresh Shambling off
  the tank.

## Death classes

Every death whose killing blow was Shambling melee, by who died and the tanks' state at that
moment. Free tank = `lk.tank` 2, the add tank; holder = `lk.tank` 1, his tank.

| Class | 25H w178 | 25H w175 | 25N w178 | 25N w175 |
|---|---|---|---|---|
| A: the free tank, holder alive | 26 | 26 | 1 | 0 |
| B: the holder, free tank already dead | 17 | 19 | 0 | 0 |
| C1: non-tank, both tanks alive, the Shambling never on a tank | 7 | 10 | 0 | 3 |
| C2: non-tank, both tanks alive, the Shambling turned off a tank | 15 | 18 | 19 | 16 |
| D: non-tank, the free tank dead | 208 | 149 | 1 | 0 |
| D: non-tank, the holder dead | 12 | 10 | 0 | 0 |
| E: non-tank, both tanks dead | 132 | 167 | 2 | 0 |
| Total (matches the window reports) | 417 | 399 | 23 | 19 |

25H w178, all classes: killer Frenzied in 54, Enrage open in 27, Tranquilized in 4, stunned in 1;
413 in phase one, 4 in the first winter.

Samples (trace file in `env/dist/logs/botobs/`, time into the pull):

- A: icch10 `631_38_the-lich-king_1797689068` 2:56.6, DK free tank, 3 Shamblings on it, one
  Enraged and unanswered; icch14 `631_44_..._1797689063` 2:05.6, druid; icch12
  `631_37_..._1797689071` 3:15.2, paladin.
- B: icch12 3:45.1; icch13 `631_48_..._1797689077` 3:47.6.
- C1: icch12 1:24.9 and 1:31.6; icch13 2:22.8; icch27 `631_56_..._1797689094` 0:23.0; 25N w175
  iccn9 `631_8_..._1797684000` 0:23.0, iccn30 `631_25_..._1797684079` 1:26.0.
- C2: icch10 1:34.2 (shadow priest) and 2:26.1; icch13 3:19.7; 25N iccn10 `631_9_..._1797689017`
  3:31.2 (shaman), iccn13 `631_18_..._1797688989` 2:30.4 (shaman), iccn14 `631_14_..._1797689019`
  0:25.9 (mage), iccn11 `631_10_..._1797689002` 3:32.7 (ret paladin).
- D and E: icch10 2:58.1 to 3:38.3; icch1 `631_32_..._1797689054` 5:15.6 to 6:30.2.

### 25H: the first tank death (w178)

- Role 10 s before: free tank 24, holder 6. Class: paladin 17, druid 7, warrior 3, DK 3.
- Killing blow: Shambling melee 16, his melee 5, Infest 3, Shockwave 3, Necrotic Plague 2, ghoul 1.
- Shamblings attacking that tank: none 5, one 5, two 5, three 13, four 2. Enraged on it in 6,
  Frenzied in 8.
- Free tank intake by the number of Shamblings on it, per second (taken / healed / absorbed): one
  6.4k / 6.0k / -; two 13.0k / 12.2k / 1.8k; three 19.1k / 17.7k / 2.5k; four 22.7k / 19.7k / -.
- Its last 6 s: 100-250k taken against 20-190k healed. Damage share: Shambling melee 46%, his
  damage (plague included) 31%, Shockwave 7%, ghouls 6%, Enraged Shambling melee 5%.
- Free tank health: paladins 73-78k, druids 87-94k. Paladins cast one defensive a pull, Divine
  Protection at 1:24-2:02; druids and DKs used several.
- Two free tank deaths were a single plague tick of 844k (icch11) and 512k (icch29). **Inference:**
  a plague on an add ran out and jumped to the free tank at 4-6 stacks.

### Why Shamblings pile up at 25H

- **Lifetimes (w178).** The first Shambling lives a median 154 s, because focus on heroic starts
  at 75% (decision 288), about 2:15-2:45 in. The second lives 87 s, later ones 57-64 s. At 25N
  each lives 42-47 s.
- **The plague barely touches them.** Before focus a 25H Shambling loses about 1% of its health
  every 10 s.
- **Raid damage, from health drops (25H w178).** 324k/s before the first tank death: him 59%,
  Shamblings 18%, ghouls 23%. During focus (`lk.focus` 1) the held Shambling gets 191k/s, so its
  7.8M takes about 40 s; during the 72% hold (`lk.focus` 2) it gets 115k/s. 25N during focus:
  193k/s, 39% of it on the Shambling. **Inference:** split by health drops, since traces log no
  damage done to creatures.
- **The pile gets 18 of 225 plagues (25H w178).** `lk.plague` steps: isolate 184, far 47, walk 18,
  delivered 18, stranded 6. Cures: isolated 202, delivered 20, on the add tank 37, emergency 14. The
  trap squares are 27-41 yd from AT, past the 20 yd limit of decision 278 (`PLAGUE_FAR`,
  `LichKingPlague.cpp:32`), so even the first two plagues mostly isolate. 25N: isolate 237, walk 50,
  far 31, delivered 37.
- **Focus from the pull on heroic was tried** (decision 277, rounds 25-26 on `ba5375e96`): the free
  tank still died under two Shamblings in all 30 pulls, and his median low rose from 71-72% to
  82-84%.

### The 72% hold at 25H

- The hold (`FOCUS_HOLD_PCT` 72, `LichKingTanks.cpp:40`) lets him below 72% only once no Shambling
  lives and `PushOutrunsShambling` (`:84-102`) finds the push to 70% ends before the next summon. At
  25H that push takes about 28 s (12.4 s a percent plus 3 s), so a Shambling has to die within
  about 32 s of its summon. They die 40-65 s after it.
- Result: 1 of 30 25H pulls in w178 reached the first winter (icch16, after about four minutes at
  71-72%, about 3:20 to 7:20), 2 of 30 in w175; at 25N all 30 of w178 did. **Inference:** the hold,
  not damage, keeps 25H in phase one.

### C1: Shamblings nobody taunted (25H w178)

25 of 127 Shamblings drew no taunt within 15 s of their spawn. 22 of them emerged after the free
tank had died (the stand-in holds ghouls only), 3 with a live free tank. Example of the last: icch12 1:16.7, the new Shambling spawned 52 yd from the paladin free
tank, which held another; its emerge taunt fired at 1:20.5 with no cast (taunt range 30 yd), and
it started walking at 1:23. 25N w178: all 124 taunted.

### C2: flips off a live tank

- **25N:** victims melee shamans (7 and 10), ret paladins (5 and 3), warriors, a DK, hunters, mages;
  in 14 of 19 (w178) during focus; the Shambling 8-20 s old. `lk.addbrake` was often never set
  before the flip (iccn30, iccn16, iccn15, iccn27). **Inference:** Windfury, Flametongue, Seal of
  Vengeance and Deep Wounds threat passes the 90% cap within one 250 ms check, while the tank's
  threat right after the taunt is still small. Spirits got a 3 s settle for the same reason;
  Shamblings have none.
- **25H:** victims mostly ranged priests (7 of 15 in w178), flipping about 3.2 s after the taunt,
  with no cast on the Shambling. icch10 1:34.2: the shadow priest channelled Mind Sear on him six
  times from 1:15.0, over the 1:17 spawn. 25N iccn14 0:25.9: a mage's Blizzards on ghouls at 0:15.5
  and 0:18.3 covered the 0:16.2 spawn. **Inference:** area channels already running hit the
  emerging Shambling, and Splash only blocks new area actions.

## What the strategy does today

| Item | Today | Where |
|---|---|---|
| Spawn and held state | a Shambling is held while its victim is a tank player in melee range, or within 8 yd once held; Enrage, Enrage cast and Frenzy flags | `State/LichKingTick.cpp:72-160` (116-136), `HELD_SLACK` :69 |
| Tank roles | holder, free tank; with only the holder left a stand-in DPS holds ghouls only | `Jobs/LichKingTanks.cpp:256-311`, `AssignStandIn` :118-150 |
| Pickup | free tank taunts a Shambling in the last 1.5 s of its 5 s emerge, then loose adds; spares ghouls its taunt 55.5-63 s after the last Shambling | `AssignTaunts` `Jobs/LichKingTanks.cpp:327-412`, :57, `GetLkTauntTarget` :721-750 |
| Reach, fetch, face | free tank walks to a rising Shambling within 28 yd while holding one; fetches a Shambling within 10 yd of him from the AT side; faces it outward | `Jobs/LichKingStands.cpp:33-60`, :149-230, `StandFor` :292 |
| Free tank target | rising Shambling, its own lowest, a loose one, a loose add | `PhaseOnePick` `Jobs/LichKingTargets.cpp:197-278` |
| Focus | DPS on the lowest held unbraked Shambling; normal from the pull, heroic from 75%; him held at 72% while one lives | `Jobs/LichKingTanks.cpp:39-40, 74-102, 470-504` |
| Add brake | a DPS bot at 90% of the tank's threat stops attacking that Shambling, resumes at 80%; checked only while a tank is its victim; heals exempt; area damage near it not braked | `Jobs/LichKingTanks.cpp:37-38, 522-601`; `Classes/LichKingMultipliers.cpp:39-66` |
| Splash | new area actions blocked when the bot or its target is within 12 yd of an unheld or braked Shambling; heals exempt; running channels go on | `Classes/LichKingMultipliers.cpp:68-104`; `Jobs/LichKingPlague.cpp:311-335` |
| Shockwave | non-tanks walk out of a Shambling's cone | `Jobs/LichKingWalks.cpp:238, 257, 510` |
| Enrage | Tranquilizing Shot assignment and add hunters; two stunners on the cast; stun chain on an untranquilized Enrage | `Jobs/LichKingControl.cpp:39, 238-257, 261-356, 357` |
| Frenzy | stun chain; heroic melee DPS take a Frenzied Shambling first; free tank defensive | `Jobs/LichKingControl.cpp:257`; `Jobs/LichKingTargets.cpp:270-276`; `Jobs/LichKingTanks.cpp:231-239` |
| Free tank defensive | under 40%, an unanswered Enrage on it, a Frenzy, a Soul Reaper taunt; nothing for the number of Shamblings | `GetLkTankDefensive` `Jobs/LichKingTanks.cpp:664-692`, :51 |
| Externals | only the Soul Reaper victim or the holder under 60% | `AssignReaperExternal` `Jobs/LichKingTanks.cpp:414-456` |
| Healers | 5 at 25H: two tank healers heal the lowest tank under almost full, one free healer (generic engine), two raid healers; Beacon on the holder, a paladin tank healer heals the free tank to feed it; decision 304 (round 29, in progress) adds the free tank first before Soul Reaper | `Jobs/LichKingHealers.cpp:50-70, 138-207` |
| Plague | first two of phase one to the pile, carriers over 20 yd isolate, the rest end 12 yd clear | `Jobs/LichKingPlague.cpp:30-36, 64, 163, 305` |
| Redirects | Misdirection and Tricks only onto the holder while the bot targets him | `Classes/LichKingMultipliers.cpp:145-166` |
| Soulstones | the holder, then healers | `StoneSlot` `Jobs/LichKingHealers.cpp:113-135` |
| Kiting | none: a Shambling runs about 8 yd/s and is immune to snare and root (facts sheet) | - |

## Guides and web against ours

| Tactic | Source | Ours | Gap |
|---|---|---|---|
| Off-tank grabs each Horror at once, back to the raid | wt25:156; wowhead:51; Warmane blog | emerge taunt, AT-side fetch, facing | 25H: nobody takes Shamblings once the free tank dies; 25N: C2 flips |
| Never more than two up | video:39; MMO-C ("transition with 2 Shambling Horrors up was bad") | DPS kill the held one, heroic from 75% | 25H: 3-4 on the first dead tank in 15 of 30 pulls |
| The plague kills the adds: carriers run behind a Horror and are dispelled there | wt25:52, :158 ("burn them down without ever DPSing them"); wowhead:55-63 (every plague, merged stacks); video:44 (first two, 7-8 stacks); Mythic Trap; realnibba; Warmane blog | first two to the pile, far carriers isolate | 18 of 225 delivered at 25H |
| The off-tank never runs out of enemies, so a stacked plague doesn't land on it | wowhead:61; MMO-C | ghouls held at AT, DPS cleave them (decision 91) | 2 free tank deaths to one plague tick; ghoul count at the pile unchecked |
| Enrage: Tranquilizing Shot, Anesthetic Poison, or a stun (Hammer of Justice, Holy Wrath) | wt25:156; video:40; Warmane blog; MMO-C | Tranquilize plus two stunners | Enrage open in 27 of 417 25H deaths; Anesthetic Poison use unchecked |
| Frenzy: stun it throughout, kill it fast, tank cooldowns plus Pain Suppression and Hand of Sacrifice | wt25:156; video:42; Warmane blog | stun chain, melee take it first, own defensive | no externals for the free tank; killer Frenzied in 54 of 417 25H deaths |
| Push into the transition with a Horror alive; off-tank holds it away from the raid | video:15 and the review's Shockwave callout after "transitioning now"; Warmane blog phase 1.5 | 72% hold until none lives | the hold at 25H almost never releases |
| Tricks of the Trade to bring adds to the add tank | MMO-C (Enwa) | redirects only to the holder | C2 flips at the emerge |
| Paladin off-tank (Ardent Defender, stuns) | Warmane blog; realnibba | tank class as rostered | paladins were 17 of 30 first dead tanks, with the lowest health; unchecked how often a paladin is the free tank |

Web: <https://www.warcrafttavern.com/wotlk/guides/the-lich-king/> (saved as wt25),
<http://warmane-wow.blogspot.com/2016/05/the-lich-king-25-man-heroic-mode-on.html>,
<https://www.mmo-champion.com/threads/699657-Lich-King-25-Normal-Necrotic-Plague-and-Shambling-Horror>,
<https://www.mythictrap.com/en/icc/the-lich-king>, <https://realnibba.online/guides/lich-king-healing/>.
Not readable: <https://forum.warmane.com/showthread.php?t=324235> (login),
<https://royal-bloodline.shivtr.com/forum_threads/2414444> (401); Icy Veins and the wikis seen
only as search snippets. Wowhead was read from the saved copy, never fetched.

## Fixes a polish lane may do alone

1. **Area spells already running hit an emerging Shambling.** Splash weighs only new actions, by
   the bot's or its target's distance. Stop a running area channel (Mind Sear, Blizzard, Hurricane,
   Rain of Fire, Volley) and skip an area spell when its area (target spot plus radius) reaches an
   unheld or braked Shambling. Evidence: 25H C2 (ranged priests), icch10 1:34.2, iccn14 0:25.9.
2. **A settle before focus.** DPS wait after a Shambling's first tank victim before attacking it,
   as spirits wait 3 s (`SPIRIT_SETTLE_MS`, `LichKingTick.cpp:70`); lane may tune, start at 3 s.
   Evidence: 25N C2, 19 and 16 deaths.
3. **Free tank defensive on load.** It fires on 2+ Shamblings under a health line, and on 3+
   always (lane may tune). Evidence: deaths under 2-4 Shamblings with one Divine Protection a pull.
4. **Tank healers rank the free tank by load.** Within today's split, a free tank holding 2+
   Shamblings goes first while the holder is above a line (lane may tune). Evidence: 19.1k/s taken
   against 17.7k/s healed at three.
5. **A rising Shambling out of taunt range.** The free tank leaves for it early enough to taunt it
   before its emerge ends, even while holding another (raise or replace the 28 yd
   `REACH_WALK_HELD`). Evidence: icch12 1:16.7, 3 of 25 untaunted at 25H.
6. **Plague jumps onto the free tank.** Check the add-tank cure lands before the first tick at any
   stack count. Evidence: icch11 and icch29 (844k, 512k); whether a cure was tried is unchecked.

## Questions for the user

### Q1. How should Shamblings die at 25H, so the free tank never holds more than two?

**Recommended: send every phase-one plague to the add pile, at every difficulty, and put the pile
within reach of every carrier.** Today a 25H Shambling lives 57-154 s and one spawns every 60 s,
so they pile up. The plague, which the guides use to kill them, reaches the pile 18 times in 225.

1. **Every plague to the pile, in reach (recommended).** The trap squares or AT move so a carrier
   reaches the pile before the first tick, 5 s after the plague lands. Evidence: every guide makes
   the plague the add killer; on a 25H Shambling a plague does 30k a second per stack, so 6 stacks
   match the whole raid's focus damage (191k/s). Cost: more Plague Siphon on him (his 25H median
   hit grows from 45k at 0-9 stacks to 95k at 50-59); a stacked plague jumping onto the free tank
   kills it in one tick unless cured within 5 s; moving AT or the squares reopens the Shockwave and
   trap layout (decisions 92 and 229). Replaces decisions 226 and 278. Every difficulty: the
   plague and the Shamblings exist on normal too.
2. **As built.** First two to the pile, far carriers isolate. Evidence: the table above.
3. **Focus from the pull on heroic.** Tried in decision 277: the free tank died under two in all
   30 pulls and he stalled at 82-84%.

### Q2. How is the free tank kept alive while it holds two or more?

**Recommended: options 1 and 2 together.** At three Shamblings it takes 19.1k a second and gets
17.7k back, and it dies to 100-250k in its last 6 s.

1. **One tank healer only on the free tank in phase one**, the other on the holder (recommended).
   Cost: the holder's Soul Reaper is covered by one tank healer plus Beacon.
2. **Externals for the free tank** (Pain Suppression, Hand of Sacrifice, Guardian Spirit, Divine
   Sacrifice) when it holds 2+ under a health line or holds a Frenzied one (recommended).
   Evidence: the Warmane blog asks for Pain Suppression and Hand of Sacrifice on the off-tank
   during Frenzy. Cost: fewer externals for Soul Reaper.
3. **Stun rotation on its Shamblings** while it holds 2+. Stuns diminish on Shamblings as on
   players: full, half, quarter, then immune, reset after 18 s (core `Spell.cpp:3270-3279`,
   `SpellMgr.cpp:307`), so they compete with the Enrage stun.
4. **A third tank.** Overrides decision 7.

Every difficulty, by decision 30. **Inference:** 25N never needs it, so it costs nothing there.

### Q3. Should heroic push through 70% with a Shambling alive?

**Recommended: yes on heroic. Release the 72% hold when at most one Shambling lives and the free
tank holds it.** At 25H the hold needs a Shambling dead within about 32 s of its summon; they die
in 40-65 s, so 1-2 pulls in 30 reached the first winter. The kill video calls Shockwave for a Horror
right after the transition starts, and the Warmane blog has the off-tank hold leftover Horrors
through it. Cost: the free tank holds a Shambling through the first winter, whose Shockwave runs on
there (core `:777`, `:1808-1823`).

1. **Release with one held Shambling, heroic only** (recommended). Decision 30 allows it: the stall
   is measured at 25H only; at 25N all 30 pulls of w178 reached the first winter.
2. **Keep the hold.**
3. **Drop the hold at every difficulty.**

### Q4. Who takes the Shamblings after the free tank dies?

**Recommended: soulstone the free tank and battle-res it.** 395 of 417 25H deaths come after the
first tank death, and 22 of 25 untaunted Shamblings emerged after the free tank had died. Soulstones go to the
holder and healers today; no Lich King battle-res rule exists (the base bot AI's res is unchecked).

1. **Soulstone and battle res on the free tank** (recommended).
2. **The stand-in also taunts Shamblings.** **Inference:** a DPS stand-in dies fast to a 25H
   Shambling.
3. **Escapes for a loose Shambling's target** (Feign Death, Vanish, Ice Block, Divine Shield, Hand
   of Protection): the Shambling moves on to someone else.
4. **As today.**

### Q5. Misdirection and Tricks onto the free tank at each emerge?

**Recommended: yes, at every difficulty.** Today they go only to the holder. A hunter's or rogue's
next hits then build the free tank's threat on the new Shambling, which C2 lacks at both
difficulties. One Misdirection a minute leaves the hunters their Tranquilizing Shots. Options: yes;
no, wait for fixes 1 and 2 first.

## Not checked

- Damage done to adds: traces log none, so damage splits, plague damage on Shamblings and the Mind
  Sear hits are inferred from health drops and timing. The chronicle combat logs (Docker) were not
  read.
- Plague stacks on adds: traces carry no aura on adds.
- Hunters' state in the 27 open Enrages, Anesthetic Poison use, whether a cure was tried before
  the two plague ticks on the free tank.
- fightmodel static was not rerun; spell data is from the facts sheet and the core.
