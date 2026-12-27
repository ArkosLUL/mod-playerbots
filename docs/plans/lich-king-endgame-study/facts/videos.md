# The Lich King 25 heroic, 40% to 10%: where real raids get their damage

## TLDR

1. **Their dealers hit no harder than ours in the first window:** 11.2k a second each (onym's damage meter), ours 10.7k. They have 18 up, we 10 to 12 on
   average, and 78% of theirs lands on him against 59% of ours. That makes 159k a second on him there, 61k here.
2. **It is decided in the second winter.** Whole raids do 180 to 235k a second there, nearly all into Raging Spirits; we do 94k. So they come back from the
   sword to **one spirit at 46 to 68% health** (four raids, `tra` 90%), dead 17 to 29 s later. Until then he loses 45 to 155k a second, after it 185 to 300k.
3. **Winter: every spirit into the same pile,** two or three on top of each other, all melee on them, the ranged in a string beside it that does not walk for
   45 s. **Nobody shoots him, and in `hun` a hunter does Ice Spheres** between two spirits. Ours: 22% aim at him, 24% at spheres.
4. **One crossing a window, right behind the first Vile Spirits cast (+ 8 to + 25), at no loss of damage:** the ranged already wait in the middle of the ring,
   he is pulled past them. **For the second set nobody crosses.** We lose 40% of our damage walking at + 40 to + 50.
5. **Second window: no spirit left, Bloodlust 1 to 7 s after the return.** 95 to 99% of all damage is on him; in onym all have him as target within 3 s.
6. Nobody ignores the leftover spirit. `lor` comes closest (cleaved beside him until + 41 s) and has the worst first window of all.

## Basis

- Raids, servers, setups, places: `../../lich-king-video-study/facts/kills-phase3.md`. Used: onym, onyp (one raid), lor, pas, pal, tra, off, aft and `hun`
  (`HSZ64u8Gtm0`, marksman hunter, zone buff). Times are video time. R1, R2 = first, second return from the sword; "+ 17" = seconds after that return.
- Frames: `D:/OBSRecordings/lich-king-study/replay3/frames/<name>.jpg`, named behind each claim: contact sheets with the time in yellow in each cell.
- **Read** = off the screen (all figures, unless marked). **Seen** = by eye. **Guess** = mine. Ours: `replay3/o_ledger_all.txt`, `o_window15.txt` (17
  windows).
- Whole raid's damage: `onym` shows the meter's total, exact. `lor`: 19 dealers plus 3%. `pas`, `off`, `tra`, `aft`: the shown rows divided by their shown
  share, so 10 s can be off by 50k a second, a minute by about 10k.
- Labels early by half a step, corrected below: `onym-meter-a` 2.5 s, `onym-tip-winter` 1 s, the other `onym-tip-*` 0.5 s.

| | onym | lor | pas | tra | aft | off (buff) | pal (buff) | hun (buff) |
|---|---|---|---|---|---|---|---|---|
| Quake | 34:46 | 10:31 | 8:55 | 8:17 | 8:03 | 6:14 | 7:47 | 7:26 |
| R1 | 35:50 | 11:34 | 9:58 | 9:18 | 8:58 | 7:17 | 8:49 | 8:28 |
| R2 | 37:38 | 13:19 | 11:45 | 11:06 | 10:46 | 9:05 | 10:38 | 10:14 |

## 1. The second winter

Thousands a second, from his cast to the Quake (58 to 65 s):

| | onym | lor | pas | tra | off | ours |
|---|---|---|---|---|---|---|
| Whole raid | 179 | 193 | 236 | 193 | 207 | 94 (14 dealers up) |
| He loses | 8 | 18 | 5 | 8 | 17 | 7 |

- **A dealer does 9.4k a second there in onym** (18 dealers, 33:46 to 35:04, `onym-meter-full`), ours 6.8k. Ours aim 40% at spirits, 24% at spheres, 22% at
  him, 14% at nothing. Of onym's 10.7M about 9.7M went into spirits, 0.5M into him, 0.5M into spheres and the rest (by subtraction).
- **Hunters and mages do not shoot him.** onym's mage has a spirit as target from 33:57 to the sword (`onym-meter-a`), both its hunters are on the spirits'
  "Targeted by" lists (34:27, 34:45, 34:47, `onym-tips`). What he loses there is damage over time (**guess**).
- **hun's hunter, every 3 s from 6:30 to 7:27** (`hun-tgt-winter`): a spirit 13 times, an Ice Sphere 5 (6:54, 7:15, 7:18, 7:24, 7:27), nothing 2, him never.
  A sphere has 54k, 7 to 8 of his shots (3.3 to 7.1k). He changes to it at once and back again.

**When each spirit dies,** seconds after his cast (4.15M each, same as ours; they come at 5, 20, 35 and 50 s, `pas-chat`):

| | First | Second | Third | Fourth | Alive at the Quake |
|---|---|---|---|---|---|
| onym (`onym-meter-a`, `onym-tips`) | 30 | 57 | 1.4M left at the sword | 2.9M left at the sword | 2 (3.2 and 3.7M) |
| pas (`pas-own-tgt`) | 31 | about 45 | just after the Quake | 2.7M left at the sword | 2 (about 1.0 and 3.7M) |
| off (`off-tgt`) | 26 | 43 | 63 | 2.2M left at the sword | 1 (3.6M) |
| pal (`pal-tgt`) | 32 | 55 | just after the Quake | alive at the sword | 2 (0.7M and a fresh one) |
| tra (`tra-tgt`, `tra-quake-view`) | 27 | 58 | 49% at the Quake | fresh at the Quake | 2 |

- **One pile** (**seen**: `onym-`, `pas-`, `off-`, `lor-winter-view`). Tanks, melee and every spirit on one spot at the outer end; a new spirit goes there as
  soon as it walks. Name plates lie on each other: two in lor 9:55 to 10:29, three in pas 9:00.
- The ranged stand 10 to 30 yd from it in a loose string along the ring, on the same stones for 45 s. onym's raid peaks at 284k a second (34:40 to 34:45)
  with two spirits in the pile; the mage keeps Living Bomb on both.
- **The 14 s from the Quake to the sword** stay on the spirits: onym 160k a second in all, he loses 0.3M. He comes to the spirits, not the other way round
  (`onym-quake-view`, `lor-quake-view`, `pal-quake-view`).

## 2. After the first return

**What the leftover spirit costs** (he loses: k/s until it is dead, and from then on):

| | Its health at R1 | Where | Dead at | He loses until then | After | Sheets |
|---|---|---|---|---|---|---|
| **onym** | 2.2M, 54% | beside him, under 10 yd | + 17 | 72 | 192 | `onym-w1-sec` |
| **off** | 1.9M, 46% | beside him | + 20 | 155 | 300 | `off-tgt`, `off-lk-w1`, `off-w1-view` |
| **hun** | 2.8M, 68% | about 35 yd off, on the side he is pulled to | + 21 | 80 | 207 | `hun-tgt-w1`, `hun-w1-view` |
| pal | not read | about 35 yd off, old side | about + 25 | 105 | 243 | `pal-w1-view`, `pal-sp`, `pal-tgt` |
| aft | not read | beside him | about + 26 | about 125 | about 255 | `aft-w1-view`, `aft-tgt` |
| pas | 2.5M, 61% | 15 to 20 yd off, then beside him | + 28 | 82 | 187 | `pas-own-tgt`, `pas-w1-view` |
| tra | 90% | 25 to 30 yd off, beside him from + 22 | about + 29 | 43 | 186 | `tra-w1-view`, `tra-tgt` |
| lor | not read | 25 yd off, beside him from + 20 | + 41 | 98 | 187 | `lor-w1-view`, `lor-w1b-view` |
| ours | 1.3 spirits | beside him | 0.7 left at + 35 | 46 to 59 | 60 to 93 | |

**Who is on what in onym** ("Targeted by" list of the game without healers and tanks: `onym-tips`; damage: `onym-w1-sec`):

| | + 1 to + 8 | + 11 | + 16 | + 17 on |
|---|---|---|---|---|
| Dealers on him | 5 to 7 of 18: rogues, shadow priest, two warlocks, a hunter | 5: three warlocks, a rogue, a hunter | 9 | all (18 at + 62) |
| On the spirit | the rest, all melee but the rogues | 12 and the mage | the rest | dead |
| Raid, k/s | 100 | 210 | 300 | 200, flat to the end |

- Two thirds of the damage go into the spirit for 15 s, then all of it into him: 7.7M dealt from + 17 to + 56, he loses 7.5M. Vile Spirits get nothing.
- **The free tank has it:** "Targeting: Rosenhart" (protection paladin) in onym, the recorder himself in off. The two that hold it beside him from the first
  second are the quickest.
- hun's hunter: him for 3 s, the spirit from + 4 to + 21, then only him. pas (enhancement shaman): the spirit from + 0 to + 28, then only him.
- **The price is its health at the return,** not how the damage is shared out: raids deal 160 to 215k a second in all once running, whatever they aim at.

## 3. The crossing

- **When:** as the first Vile Spirits cast ends, + 8 to + 25. By + 24 to + 27 he stands on the other side (onym, lor, pas).
- **How:** from the return on, ranged and healers wait in the middle of the ring, 20 to 30 yd from him. The tank pulls him through between them, they turn
  round and walk a few yards. **Seen** in onym 35:53 to 36:15 (`onym-cross1`, `onyp-w1-view`), pal 8:57 to 9:16, lor 11:44 to 11:58, hun 8:34 to 8:55
  (from the middle they reach him on one side and the spirit on the other). Melee run beside him.
- **Casting:** onym's mage has a cast bar in 19 of 21 samples, one a second, from 35:54 to 36:14 (`onym-w1-sec`).
- **The raid's damage does not dip:** onym 196k a second from + 17 to + 27, 198k after; lor 158 then 191k; pas 206 then 215k. onym's six ranged I can follow
  do 51k in the last ten seconds of it, 61k in the next ten, so 15% less (`onym-tip-w1b`).
- What dips is the landing with the second Defile (+ 30 to + 40): pas 161k against 211k around it, onym 176k for 5 s against 200k.
- **The second Vile Spirits (+ 38 to + 51) move nobody.** He stays put from about + 30 on (`onyp-w1-view` 35:33 to 35:49, `lor-w1b-view` 12:14 to 12:28).
  The sword takes all 8 to 20 s after that cast, before they are down (pas: cast 10:46, sword 10:54); they land after the next return.
- **Ours walk exactly then:** 129k dealt at + 35, 78k at + 40, 75k at + 45, with 60 to 74% of the dealers moving.

## 4. Bloodlust, potions, cooldowns

| | When | From |
|---|---|---|
| Bloodlust | onym 37:44 (R2 + 6), lor 13:26 (+ 7), pas 11:46 (+ 1), aft 10:47 (+ 1) | time left on it: `onym-buffs`, `lor-`, `pas-`, `aft-buff-w2` |
| Potion of Speed | onym's mage 36:12 (R1 + 22), 5 s after the spirit died; not kept for Bloodlust | `onym-buffs` 36:16, 10 s left |
| Mirror Image | in the winter (34:17), ready again in the sword, used at 37:44 with Bloodlust | `onym-meter-a`, `onym-cds` |
| Combustion | about 36:20 and 38:21, both with no spirit left | `onym-meter-a`, `onym-cds` |
| Army of the Dead | blue ghouls round him at R1 in pal, aft, off, tra (**guess** by their look), not in onym | `blue-pal`, `blue-tra` |

- Other players' potions can't be seen.
- **Raid cooldowns at each return:** onym Aura Mastery (6 s left at 35:50) and Divine Sacrifice (35:51), both again at R2 (`onym-chat`, `onym-s3`). aft Hymn
  of Hope inside the sword, Aura Mastery just before R2 and R3, Divine Sacrifice early in the first window (`aft-chat`).

## 5. Why the second window is so much better

| k/s, whole raid / on him | First window | Second window | On him |
|---|---|---|---|
| onym | 203 / 159 | 241 / 237 | 78%, then 98% |
| lor | 164 / 113 | 206 / 199 | 69%, then 97% |
| pas | 185 / 134 | 239 / 226 | 72%, then 95% |
| ours | 103 / 61 | too few alive | 59% |

- **onym's 78k more on him: about half because no spirit takes any, half because the dealers do more** (Bloodlust, 40 s; 261k while it runs against 200k).
- Bloodlust is not all of it: `pal` used its own before 40% and still goes from 186 to 228k on him.
- At R2 all dealers have him as target within 3 s (`onym-tip-w2`, 37:39), and he is hit from + 3 on, not from + 17 on.
- By class in onym: warlocks 11.3 to 15.3k, rogues 9.9 to 12.6k, death knights 11.2 to 13.2k, warriors 11.6 to 12.7k, mage 14.4k in both.

## 6. Who dies

| Raid | Deaths | Sheet |
|---|---|---|
| onym | none seen | `onyp-w1-view` |
| off | 2 on the way out into the winter (one raised); a tank by his melee after the first Soul Reaper (soulstone); 1 to Spirit Burst at 9:15 | `off-chat` |
| pal | 2 to Spirit Burst by 9:33, 2 more by 11:09 | `pal-chat` |
| aft | 2 to Spirit Burst between 9:36 and 9:50; one says Vile Spirits can be taunted (11:08) | `aft-chat` |
| lor | 2 dealers around the first return, cause not shown | `lor-meter` (their damage stops) |
| pas | 1 in the winter, had pulled a spirit off its tank at 8:20; raised | `pas-chat` |

## What they do that we don't, best first

| # | What | Worth for us (**guess**) | Walking |
|---|---|---|---|
| 1 | **Winter: all on one pile of spirits.** Nobody on him, a hunter or two on spheres | 9.7M into spirits by the Quake, ours about 5M: our leftover | less |
| 2 | **No crossing at the second Vile Spirits** if the sword comes within 20 s | 10 to 15 s at 128k, not 77k: 0.5 to 0.7M a window | one less |
| 3 | **Ranged wait in the middle of the ring from the return on,** he is pulled past them | the one crossing left costs them nothing | much less |
| 4 | **Spirit beside him at once, two thirds on it until dead,** then all on him | 17 to 21 s instead of 35 and more | none |
| 5 | Bloodlust 1 to 7 s after the second return, long cooldowns once no spirit lives | about + 20 to 30% for 40 s | none |

Number 1 touches decision 410 (three winter groups, the spirit tanks between them): one pile of spirits need not mean one string of ranged.

## Not settled

- onym's third spirit: 1.4M at 35:06, not seen after the return, and the meter shows no kill. Leftover health in pal, aft and lor.
- The third window was not looked at. No video that is not on disk is needed.
