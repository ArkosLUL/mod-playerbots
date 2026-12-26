# The Lich King, 25 normal, round 50: tactics

From window 232's 30 pulls (build e548a2feb, 1 kill). Code is under `src/Ai/Raid/ICC/LichKing/`. Phase three starts at 40%. In it he casts Vile Spirits every
30 s: ten ghosts wake after 15 s, chase random players and burst for about 25k on all within 5 yd. The free tank, the "soaker", waits 22 yd ahead
of the stacked raid and walks into them. "Harvest" is Harvest Soul: one player must win a fight inside his sword.

## 1. Answer

- **Today's plan can barely win.** Phase three starts at a median 8:19 with 39%. With 20 or more alive the raid does 59k a second on him: 10% at
  about 14:53, 7 s before the Berserk (measured). C is usually a minute faster, A and B slower.
- **It loses to deaths first.** 27 of 30 pulls enter phase three with 20 or more alive; Spirit Burst is the largest cause of the collapse in 16 of 30 (measured).
- **A third of the 362 burst deaths come from one bug:** the wave is closed before its first spirit exists, so nobody soaks (measured).
- **Changes 1 and 2** should take burst deaths from 12.1 to about 7.5 a pull, and pulls reaching 10% from 1 to perhaps 3 to 5 of 30 (guess).

## 2. The changes

### 1. A wave may not end before its first spirit is born

**Now.** `UpdateVileWave` ends a wave once 2.0 s have passed without a spirit. The first one comes 1.34 to 2.88 s after the cast (measured,
125 waves). When it is late, soaker and loose layout are dropped, and ten spirits land on a tight stack.

**Instead.** Wait 5 s before an empty wave counts as over. All sizes and difficulties; phases one and two are untouched.

**Source.** Our own pulls; the soaker is the video study's pick 17 (decision 433).

**Arithmetic (measured).**

| Waves | Number | Burst deaths | A wave |
|---|---|---|---|
| Closed early, both tanks alive (A 5, C 4, B 0) | 9 of 80 | 113 | 12.6 |
| Closed early, free tank dead (B) | 1 | 17 | 17 |
| Soaker kept, 18 or more alive | 57 | 87 | 1.5 |

In 10 of 30 pulls. 130 deaths should become about 15: **3.8 fewer a pull**.

**Replay (measured).** Recorded flights against today's soaker walk. Check on 56 kept waves: 332 touches for 361 recorded.
On 8 closed waves he meets 65 of 79 spirits first (A 29 of 40, C 36 of 39); hits on the raid fall from 305 to 50.

**Risk.** Low: an empty wave ends 3 s later. **Start:** `Jobs/LichKingVile.cpp:39`, `:167`.

**Must move:** waves with both tanks alive that lose their soaker in the first 5 s, 9 of 80 to 0; burst deaths 12.1 a pull to under 8.5.
**Out:** burst deaths not under 11 with the first figure at 0.

### 2. Cross only once the old spirits are gone

**Now.** At each new cast raid and soaker cross to the other side. In 56 of 75 waves old spirits still fly, and the raid runs into them unsoaked.

| Kept waves (measured) | Bursts | On a tank | Raid hits a burst | Deaths |
|---|---|---|---|---|
| Before the next cast | 424 | 76% | 0.58 | 41 |
| After it | 121 | 40% | 1.95 | 55 |

**Instead.** Keep side, soaker and stand while a woken spirit lives, at most 4 s after the cast; then flip as today. New spirits are asleep and
do not count.

**Source.** "As soon as the previous wave of spirits have been soaked, the main tank will start running" (sourced,
`build-icc-wt/_guides/text/the-lich-king.techno-video.md:246-249`). Filmed tanks leave during or after it (sourced,
`docs/plans/lich-king-video-study/facts/kills-phase3.md:98`).

**Arithmetic.** The last old burst comes a median 1.0 to 1.2 s after the cast, 90% within 3.4 s. New spirits wake 16.5 s or more after it; crossing takes
8 to 9 s, so 4 s of waiting leaves 3 s (measured). Half of these deaths: **0.9 fewer a pull** (guess).

**Replay (measured).** 42 waves. Today's plan: 220 raid hits for 236 recorded; waiting: 118. By design: A 25 to 23, B 117 to 63, C 78 to 32.
The distances were fitted (trigger 6.5 yd, burst 5.5 yd); others give 45 to 54% of today. **A gains nothing.**

**Risk.** A Defile under the raid must break the wait. The shields read `waveMs`, which must stay the cast's time.

**Start:** `Jobs/LichKingVile.cpp:212` (`DetectVileCast`), `Jobs/LichKingStack.cpp:242`.

**Must move:** raid hits a burst after the next cast 1.95 to under 1.0; deaths there 55 in 57 waves to under 30.
**Out:** no fall over 40 waves, or players still crossing as the new spirits wake in over 1 in 10.

### 3. Round 49's strong save for a lost Harvest goes out

**Now.** A lost Harvest triples his damage for 15 s, and the tank presses his strongest button.

**Verdict (measured, 15 or more alive).** A tank died within 16 s in 14 of 15. The button was pressed in 4, and a tank died each time; in the other 11
it had been used 5 to 96 s before. Hits are 47k to 154k on 61k health.

**Instead.** Drop only this trigger. The strong save after a Soul Reaper stays (pick 9; tank dead in 7 of 66). The cure is winning the Harvest:
"Do not fail" (sourced, `build-icc-wt/_guides/text/the-lich-king.wowhead.md:150-153`).

**Gain:** simpler code, no deaths. No replay: the pulls are the test.

**Start:** `Jobs/LichKingSaves.cpp:336-345`, `Jobs/LichKingInfest.cpp:275`, `State/LichKingState.h:360`.

**Out:** his tank dead in over 1 in 5 covered Soul Reapers.

### 4. A second stop for death knights and shadow priests in the sword

**Now.** Soul Rip must be stopped inside. Two death knights cast Mind Freeze, the Rip ran on, and they died 6 to 8 s later with nothing else
tried. One of three shadow priests died without a stop (measured).

**Instead.** When the first stop is missing or failed: Strangulate for the death knight; Silence, then Dispel Magic, for the shadow priest.

**Source.** The Rip "must be interrupted or dispelled" (sourced, guide `:151`); the Warden is immune only to fear, horror and taunt (sourced,
`docs/plans/icc-test-runs/facts/the-lich-king.md:1146`).

**Arithmetic.** About 1 Harvest in 20 more (guess). No replay: never tried.

**Risk.** Low. Silence is a talent: use it where known. **Start:** `Jobs/LichKingFrostmourne.cpp:37`, `:80`, `:178`.

**Must move:** both back in 3 of 4 entries. **Out:** under half after 8 entries.

### 5. Second round: the soaker taunts spirits that pass him

**Now.** In 57 waves he taunted 18 times during the landing, never a Vile Spirit (measured).

**Instead.** When no Raging Spirit needs his taunt: taunt the woken spirit nearest the raid, within 30 yd, not already coming to him. He must not chase.

**Source.** "Our off tank... taunt one or two and soak it with a defensive" (sourced, techno video `:241-242`). They have no taunt immunity (sourced, facts sheet `:1149`).

**Replay (measured, upper limit: every taunt lands).** Spares 108 of 483 raid hits: A 9 of 57, B 61 of 239, C 38 of 187. Partly change 2's gain.

**Risk.** He already takes 6.3 bursts a wave at 14k on 61k health; he died in 14 of 57 waves, 4 by bursts.

**Start:** `Jobs/LichKingTanks.cpp:452`, `:950`; `Classes/LichKingActions.cpp:156` attacks after every taunt and must not here.

**Must move:** bursts on a tank before the next cast 76% to 85%. **Out:** he dies by bursts in over 1 in 8 waves.

## 3. Order of building

- **Round 50:** 1 to 4 together, each with its own figure.
- **Alone, after it:** 5, once 2's gain is known and question 1 is answered.
- **Reader:** report the two figures of 1 and 2.
- **Approved picks, weighed first:** none moves a 25 normal kill as much. 13 saves 4 to 5 s (guess), 15 about 0.4% of melee damage: next, for the
  thin margin. 8 had no Infest death in phase two to save and 11's traps are heroic only: both at 25 heroic.
- **For `raid-positions`, after round 50:** the looser stand. Loose without a soaker gave 1.36 raid hits a burst, tight behind him 2.43; deaths a burst
  0.35 against 0.40 (measured).

## 4. For the user

**Rulings in the way:** none for changes 1 to 4.

1. May the free tank taunt Vile Spirits (change 5)? Decision 94 holds back Army of the Dead, stuns and knockbacks on them until pulls meet them; an
   earlier round counted taunts too. Pulls now meet them. Recommended: yes.
2. A video of a healer, best a holy paladin, winning inside the sword on normal. Healers came back 1 of 10 times, the others 25 of 27. They stop every
   Rip but hit the 60 s limit: about 115k damage is needed, priests do 93k to 111k, shamans 85k, paladins 41k (measured).
3. Pick 12 (looser threat rules) is in decision 433, but the polish log's answers in force say "the 90% threat brake stays". Which holds? The brake costs all
   18 dealers together 209 s a pull in A, 387 s in C (measured).

**Ideas without a source:** Shadowfiend, elemental totems and judgements for healers inside the sword.
