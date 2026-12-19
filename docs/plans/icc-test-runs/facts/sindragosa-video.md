# Sindragosa: what two real 25H kills do differently

We have never killed Sindragosa, so this compares two recorded 25-man heroic kills with our strategy
on build `a3685abc6`, window 190 (30 pulls per difficulty, no kill). Sindragosa r22 (`0a51a109f`)
merged after that window and doesn't touch the swap or the Buffet reset. This is research only. Timestamps are video
time; "fight" marks the in-game fight timer. **Inference** marks what the footage doesn't show
directly. **Estimate** marks a polar spot `(θ°, r yd)` from her latched spot read off the camera,
mirrored so the videos' raid flank is our S side; navprobe it before anything is built
(`Jobs/SindragosaCommon.cpp:51` `PolarSpot`, θ from +x north toward +y west).

Frames are in `build-icc-wt/_guides/img/video/sindragosa-kill/`, named by source and video time:
`kami-MMSS` and `ens-MMSS` full frames, `kami-ui-MMSS` crops of Kamigami's buff row, target of
target and threat list (10 tiles 3 s apart from that time), `*-sheet-MMSS` contact sheets (9 tiles
4 s apart). The videos are in `build-icc-wt/_guides/video-raw/sg-kill-*`.

## TLDR

1. **They swap tanks every 14-31 s, the outgoing tank at 3-5 Mystic Buffet stacks.** Kamigami
   swaps 13 times in a 4:38 last phase (`kami-ui-0512` to `kami-ui-0912`). After our first swap the
   holder keeps her 34-53 s and peaks at 8-11 stacks, then dies to her melee, the breath, Frost Aura
   or Blistering Cold 25-60 s into the last phase, and the raid follows within 30-40 s.
2. **The free tank drops its Buffet behind whichever tomb is newest, on either side, 10-28 s after
   it hands her over, then takes her back at 1-2 stacks** (`kami-0524`; Buffet gone at 5:27,
   taunt back at 2 stacks at 5:39, `kami-ui-0512`). Ours hides only behind B's tombs (decision
   292) and is elected only at 1 stack or less, so it gets at most one reset per two tombs. On the
   round log's open question 1 the footage backs option b (either side), not a.
3. **Last-phase tombs land 15-20 yd off her on the raid's front flank, a short walk from the raid
   and the tanks** (`kami-0612`, `kami-0700`; `ens-0640` closer still). Ours land at A `(310, 27)`
   and B `(235, 28)`, 37 yd and 50 yd from the free tank's F `(45, 18)`, and A's tombs stood only
   10-15 s in our traces; the video's free tank needs 6-9 s behind its tomb.
4. **Frost Aura kills after the tanks fall.** Kamigami loses players in the last phase too (Frost
   Aura ticks of 6.7k and 9.3k, `kami-0524`, `kami-0700` chat) and still wins, because its tanks
   hold. Our 25N collapse starts with a tank or a healer at 6:21-6:46, and the 302 Frost Aura deaths
   follow (median first 6:45). On 25H Frost Aura also kills in the air phases (median first death
   3:25), which the footage says nothing about.
5. **Kamigami lusts at the pull and reaches 35% at fight 4:23-4:27, before the third air phase**
   (`kami-ui-0020-0100`). Ensemble lusts as the last phase starts (`ens-0604`). We lust only in the
   last phase; our 25N takes three air phases in 29 of 30 pulls (four in one), and our 25H skipped
   the third in 4 of 30, which ended at 16-22% against a median 25% for the 21 others that reached
   the last phase.

## Sources

| Id | Video | Length, quality | Difficulty, view |
|---|---|---|---|
| kami | [Sindragosa 25 Heroic - Kamigami - Feral Druid Tank POV](https://www.youtube.com/watch?v=olrZzBAs2Zs) (Kamigami's first heroic kill, 2010-05-23) | 9:50, 1080p30, 316 MB | 25H, retail, 15% buff. One of two tanks (Seriallos; the other is Ashbreeze), with buff row, target of target, threat list and the raid leader's chat on screen. Pull 0:20; fight = video − 0:21. Air phases 1:12 and 3:04, Blistering Cold 1:04 and 2:32, last phase 4:44 (fight 4:23), kill 9:22 (fight 9:01) |
| ens | [ICC Sindragosa 25 HM vs ensemble (POV Paladin Holy) (First kill incl Voice)](https://www.youtube.com/watch?v=dshSAYiCZxc) (2010-04-19) | 8:08, 1080p30, 206 MB | 25H, retail (her 46.02M), 10% buff. Holy paladin's view, zoomed out, voice comms. Pull 0:14, first air phase about 1:08, third 4:56 at about 38%, last phase 5:44, kill about 7:58 (DBM: 7:44) |

Our server: her health is 49.8M at 25N and 59.8M at 25H (the retail 38.3M and 46.0M times 1.3),
Frost Aura 4.5k (25N) or 6k (25H) every 3 s, and each Mystic Buffet stack +15% (25N) or +20% (25H)
magic damage taken. Window 190 (`tools/botobs/bosses/sindragosa.py --phases` on every trace): 25N
reaches the last phase at a median 5:48 (5:33-7:14) and wipes a median 1:34 later at 14-25%
(one pull 8.8%); 25H reaches it in 25 of 30 pulls, at 4:24-6:15, and wipes a median 1:11 later.
Our last-phase damage on her was about 85k a second at 25N and 110-130k at 25H in the four pulls
read, so a kill needs about 3 min (25H) to 3.5 min (25N) of last phase. Kamigami's lasted 4:38, ensemble's 2:14.

## What the raid does, phase by phase

**Ground phases.**

- Kamigami: the holder in front of her on the centre circle, the raid in one line along one flank
  from her side out to about 30 yd (`kami-0204`, `kami-0544`). Ensemble: the whole raid, healers
  and ranged included, in one tight ball at her side (`ens-0200`).
- The holder keeps attacking at 9 Chilled to the Bone stacks (`kami-0204`).
- Unchained Magic: right after her "Suffer, mortals" yell the raid leader marks the carriers with
  raid icons (`kami-0105` chat, 47:27-47:28). Ensemble's carriers stay in the ball: five stood
  within 20 yd of the healer as the debuff landed (`ens-0604`).
- Blistering Cold: the raid runs out along the flank and the holder stays at her front through the
  cast (`kami-0236`). At fight 0:43 one hit of 30.7k (part resisted) took it from 78.5k to 47.3k
  (`kami-0105`). At fight 2:15 it had Barkskin up, was still full as the ring went out and at 50.0k
  2 s later (`kami-ui-0240`); the frames can't split that from her melee.

**Air phases.**

- Kamigami: six tombs in a row of close pairs at the edge of the centre ring, the raid packed right
  behind them (`kami-0324`). The raid damages tombs between bombs, by the calls "Melee: DPS back
  tombs" and "Casters: DPS front tombs" (`kami-0204` chat, 47:46): at the second bomb of the second
  air phase the tombs read 66-97% (`kami-0324`).
- Ensemble: six tombs in one tight cluster near the centre, the raid inside it (`ens-0130`).

**Last phase.** Kamigami's tank swaps, read off the POV tank's buff row and target of target
(Ashbreeze's own stacks are not on screen):

| Video time | Event | Seriallos's Buffet stacks |
|---|---|---|
| 4:44-5:17 | Seriallos holds | 1 at 4:54, 4 at 5:12 |
| 5:17 | Ashbreeze taunts | 4-5 |
| 5:21-5:27 | Seriallos walks to the newest tomb; Buffet gone at 5:27 | 0 |
| 5:39 | Seriallos taunts back | 2 |
| 5:53 | Ashbreeze | 4-5 (5-6 in her sight until his tomb) |
| 6:09 | Seriallos's Buffet gone behind a tomb | 0 |
| 6:11 | Seriallos | about 1 |
| 6:29 | Ashbreeze | 3-4 (5-7 in her sight, no tomb until 6:54) |
| 6:57 | Buffet gone | 0 |
| 7:00 | Seriallos | about 1 |
| 7:17 | Ashbreeze | 3-4 (6 at the tomb, which he hits from 93% to 20% in 6 s) |
| 7:39 | Buffet gone | 0 |
| 7:41 | Seriallos | 1 |
| 8:05 | Ashbreeze | 5 |
| 8:15 | Buffet gone | 0 |
| 8:20 | Seriallos | about 1 |
| 8:35 | Ashbreeze | 4 |
| 8:45 | Buffet gone | 0 |
| 8:50 | Seriallos | about 1 |
| 9:10 | Ashbreeze; kill at 9:22 | 4-5 |

- After the first, every hold lasts 14-31 s. The free tank's Buffet goes 10 s after its hand-over
  when a tomb is up and up to 28 s when it waits for the next one; it is 6-9 s from reaching the
  tomb to the Buffet dropping (5:21-5:27, 7:30-7:39, 8:09-8:15).
- The free tank waits in her sight and keeps stacking, then walks to the newest tomb, whichever
  side, and hits it while hiding (`kami-0524`: beside a tomb at her front flank, Ice Tomb 99%).
- Tombs land 15-20 yd off her on the raid's front flank, between her and the raid, about
  `(300, 18)` **estimate** (`kami-0612`, `kami-0700`). The raid stands by the tomb ("STAY UP ON THE
  TOMBS AND WE WIN"). In ensemble the tomb lands against her flank, with the healer beside it
  (`ens-0640`).
- Ensemble's healer sits at 3-4 Buffet stacks, with a "Time to clear Mystic stacks" timer
  (`ens-0604`, `ens-0640`).
- Holder cover: its own cooldowns (**Inference:** Survival Instincts, max health 116.6k at 6:18,
  `kami-ui-0612`); the raid soulstones the other tank (`kami-0524` chat).
- Blistering Cold in the last phase: Kamigami's free tank runs to the stairs and comes back to a
  tomb (`kami-sheet-0636`). Ensemble: Colds at 6:20 and 7:28; the healer dies at about 7:34
  (`ens-sheet-0600`, `ens-sheet-0712`).
- Kamigami loses players and wins anyway (`kami-0524`, `kami-0544`, `kami-0700` chat): Frost Aura
  6.7k and 9.3k, Blistering Cold 40.7k and 105.5k (a Buffet-stacked player), Chilled to the Bone
  4.3k, and a tomb prisoner to Mystic Buffet.
- Ensemble's last phase: 30% at 5:52, 25% at 6:08, 18% at 6:40, about 9% at 7:12.

**Our last phase, for comparison** (`--tanks` and `--last` on 631_4 and 631_23 at 25N, 631_39 and
631_59 at 25H): the first swap comes 2-16 s in, then holds of 34-53 s peaking at 8-11 stacks. In
631_4 the free tank hid once, 16.8 s in all, at a peak of 8; the holder died to her melee at 6:39,
59 s into the last phase. A's tombs stood 10-15 s, B's 13-23 s.

## Video vs our strategy

Code paths are under `src/Ai/Raid/ICC/Sindragosa/`. Decisions are in `../icc-test-runs.PLAN.md`.

| Topic | Video | Ours | Gap |
|---|---|---|---|
| Swap rhythm | 13 swaps in 4:38, holds 14-31 s, outgoing at 3-5 stacks (`kami-ui-0512` to `kami-ui-0912`) | a swapper walks 12 s after a breath and taunts at 16 s, one per breath (`Jobs/SindragosaCommon.h:68`; `Jobs/SindragosaTanks.cpp:32`, `:135-155`, `:236`); holds after the first swap 34-53 s, peaks 8-11 | the rule fits; the free tank's reset breaks it: Q1, Q2 |
| Free tank's reset | behind the newest tomb, either side, 10-28 s after its hand-over (`kami-0524`, `kami-ui-0512`) | behind B's newest only, from 1 stack, each tomb tried once (`Jobs/SindragosaWalks.cpp:59`, `:824-835`, `:849-858`; decision 292) | Q1 |
| Incoming tank's stacks | 2 once, about 1 five times (`kami-ui-0512` to `kami-ui-0842`) | 1 or less (`Jobs/SindragosaTanks.cpp:35`, `:142`) | Q2 |
| Free tank between swaps | in her sight, 5-7 stacks before its tomb (`kami-ui-0542`, `kami-ui-0642`) | F `(45, 18)`, in her sight, the flank away from the raid (`Jobs/SindragosaCommon.h:81`; `Jobs/SindragosaWalks.cpp:906-907`; decisions 293, 298) | Q3 |
| Last-phase tombs | 15-20 yd off her, raid's front flank, `(300, 18)` **estimate** (`kami-0612`, `kami-0700`); against her flank in ensemble (`ens-0640`) | A `(310, 27)`, B `(235, 28)` (`Jobs/SindragosaCommon.h:84`) | goes with Q3 |
| Tomb life | stands until the hider's Buffet drops; the hider hits it meanwhile (`kami-ui-0712`) | the newest held at 20% (`Jobs/SindragosaTargets.cpp:33`, `:79-88`, `:126-133`), every older one broken (`:121-124`); A's stood 10-15 s | lane: a1 |
| Raid Buffet | the raid stays by the tombs; the healer at 3-4 on a "clear stacks" timer (`ens-0604`, `ens-0640`) | hide at 3, healers and the free tank at 1 (`Jobs/SindragosaWalks.cpp:58-59`, `:849`); raid peaks 3-5 | about the same; no change |
| Holder cover | own cooldowns, a soulstone on the other tank (`kami-0524` chat, `kami-ui-0612`) | tank buttons from 3 stacks, a healer external from 5 (`Jobs/SindragosaTanks.cpp:37`; `Jobs/SindragosaSupport.cpp:32`, `:269`) | about the same; no change |
| Lust | Kamigami at the pull (`kami-ui-0020-0100`), ensemble as the last phase starts (`ens-0604`) | last phase only (`Jobs/SindragosaCommon.cpp:172`) | Q4 |
| Ground stands | holder in front, raid in a line along one flank to about 30 yd (`kami-0204`); ensemble one ball at her side (`ens-0200`) | T `(0, 18)`, M `(257, 17)`, S `(270, 30)` (`Jobs/SindragosaCommon.h:78-82`) | same as Kamigami; no change |
| Ground Blistering Cold | the holder stays at her front and takes it, 30.7k (`kami-0105`), Barkskin the second time (`kami-0236`) | the holder runs to Tout `(0, 27)` (`Jobs/SindragosaCommon.h:79`) | different, but Blistering Cold killed only 12 (25N) and 6 (25H); no change proposed |
| Unchained Magic | carriers marked by the raid leader (`kami-0105` chat); ensemble's stay in the ball (`ens-0604`) | spells held at 3, in the last phase at 2 (normal) or at once (heroic); heroic carriers on nodes 24 yd off the raid (`Jobs/SindragosaUnchained.cpp:31-32`, `:387`) | no change; Backlash killed 36 (25N) and 9 (25H) |
| Air phase | six tombs close together, the raid right behind; melee on back tombs, casters on front ones (`kami-0324`, `kami-0204` chat, `ens-0130`) | two columns 13 yd apart (`docs/raids/icecrown-citadel/sindragosa.md:112-117`), tombs worn to 10% and broken after the 4th bomb (`Jobs/SindragosaTargets.cpp:36`; decision 299) | about the same; no change |
| Chilled to the Bone | the holder attacks on at 9 stacks (`kami-0204`) | the holder never stops; others at 6, in the last phase at 4 (`Jobs/SindragosaUnchained.cpp:41-42`) | same |
| Last phase length | 4:38 (Kamigami), 2:14 (ensemble) | median 1:34 (25N) and 1:11 (25H) to the wipe | follows from Q1 and Q2 |

## Gaps

### (a) A polish lane can do these alone

- **a1. Keep the tomb a Buffet hider stands behind.** `Breakable`
  (`Jobs/SindragosaTargets.cpp:121-124`) frees every tomb that is no longer the newest, with no
  exception for a bot hiding behind it, and A's tombs stood only 10-15 s in the four traces read
  even while newest, though the newest is held at its floor (`:79-88`, `:126-133`). The video's
  free tank needs 6-9 s behind its tomb. Find why A's tombs die early, and hold a tomb while a bot
  hides behind it with Buffet up.
- **a2. Swap figures in the boss reader.** `--tanks` and `--last` give holds and peak stacks, not
  per swap the outgoing and incoming tanks' Buffet stacks or the free tank's reset delay. Add them,
  and a `--guide` line against the video: holds after the first swap at most 31 s, the outgoing
  tank at most 5 stacks, the incoming at most 2.

### (b) Tactic questions

Q1 and Q2 are the main change; Q3 and Q4 can wait for a window on them.

**Q1. Where does the last phase's free tank drop its Mystic Buffet?** (The round log's open
question 1.)
Today it hides only behind B's tombs (decision 292), so that a holder death pulls her south, where
the drag spot brings her back. Tombs alternate A and B every 18-22 s, so it resets at most once
per two tombs, and after the first swap our holder keeps her 34-53 s and reaches 8-11 stacks. In
the Kamigami kill the free tank walks to whichever tomb is newest and takes her back 15-31 s after
handing her over.

- a) B only, and on a B beacon it walks ahead, waits 12 yd off the beacon and steps behind the tomb
  as it lands (the round log's recommendation).
- b) Either side: from 1 stack, behind the newest tomb at A or B (undoes decision 292).
- c) b, plus a's walk-ahead on either beacon.

Recommendation: **c**. One reset per tomb is what allows a swap every 15-25 s; a alone still
allows only one per two tombs, about 40 s apart. The risk decision 292 guards against, a holder death pulling her north
onto the narrowing balcony, gets rarer once the holder stops reaching 8 stacks.

**Q2. At how many Buffet stacks may the free tank take her?**
Today only at 1 or less (`SWAP_BUFFET_MAX`). After its reset our free tank waits at F in her sight
and gains a stack every 6 s, so it can miss the swap by one stack. Kamigami's tank took her at 2
once and at about 1 the other five times.

- a) Keep 1 or less.
- b) 2 or less.
- c) Up to 3 once the holder passes 5 (the round log's option c).

Recommendation: **b**. It matches the kill. c lets the new holder start at 3, which Kamigami never
did.

**Q3. Should the last-phase free tank wait nearer the tombs?**
Today it waits at F `(45, 18)`, on the front flank away from the raid (decisions 293, 298), about
37 yd from A's hide and 50 yd from B's: 5-7 s of running each way. Kamigami's tombs land 15-20 yd
off her on the raid's side, a short walk for everyone.

- a) Keep F.
- b) In the last phase only, wait at about `(325, 18)` **estimate**, between T and A: 14 yd from
  A's hide and 37 yd from B's. A holder death then turns her toward the raid's side, which decision
  293 avoids.

Recommendation: **a for now**. Q1 and a1 may be enough. Take b if the window on Q1 still shows the
free tank reaching its tomb more than 5 s after the tomb lands.

**Q4. When does the raid use Bloodlust or Heroism?**
Today only in the last phase (`Jobs/SindragosaCommon.cpp:172`). Kamigami lusts at the pull and
pushes her to 35% at fight 4:23-4:27, so the third air phase never comes. Ensemble lusts as the last
phase starts. Our 25H skipped the third air phase in 4 of 30 pulls without lust, and those ended
at 16-22% against a median 25% for the 21 others that reached the last phase.

- a) Keep it in the last phase only.
- b) On heroic, at the pull, to beat the third air phase; normal unchanged.
- c) At the pull on both.

Recommendation: **a for now**. Lust doesn't stop the holder deaths that end every pull 1-1.5 min
into the last phase. Test b once Q1 and Q2 keep the tanks alive.
