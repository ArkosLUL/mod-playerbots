# Polish log: Lord Marrowgar (25N, 25H)

Trace slug `lord-marrowgar`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-marrowgar`: dropped inside his door at (-358, 2211, 42.3); DC engages him
on the main tank; his room's trash despawned; the ICC zone buff is off. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/lord_marrowgar.py` (sections in its docstring;
`--summary` prints `--slices`), tests in
`tools/botobs/tests/test_lord_marrowgar.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/lord-marrowgar.md`. Older rounds:
`history/lord-marrowgar.md`.

## State

**Done rule:** 8 of 10 clean kills (at most 5 deaths) per roster design at 25n
and at 25h on one build, then the 10n and 10h checks (one pull per pool).
**Done call:** 25n and 25h meet it on `71b843665` (25n A 10, B 10, C 10; 25h
A 10, B 8, C 9); 10n meets it on `42a171ef9` (10, 10, 10; 1 death). 10h does
not on `42a171ef9` (A 6, B 7, C 3; ten wipes): work on 10h, and no change may
cost 25n, 25h or 10n.

**Fight model** (`6e1e78f04`, 10-man from `42a171ef9`):

- Normal phase, then Bone Storm (cast at 45-50 s, then every 90-95 s; 30 s at
  25, 20 s at 10). Bone Slice is every swing from 10 s after the engage and
  10 s after each storm: up to 3 (25) or 2 (10) targets within 5 yd of his
  victim, damage split. A tank alone takes 60-94k at 25h, over its 54-61k
  health. Two tanks split it.
- Engage: the main tank walks through him and 40 yd on to its stand under his
  plain swings for 9 s, dealing no threat but its taunt. A Daze (1604) from
  behind can let him follow it onto the tank spot.
- Chase: he stands while his victim is within 22.25 yd, walks after it past
  that, backs off a victim within 10.9 yd to 11.5 yd. A walking main tank drags
  him, and the inner group after him, through Bone Slice.
- Storms end with him on an anchor: from 180 the recentre pull walks east
  onto the storm stack and back; from 60/300 it walks west, clear of the raid.
- Spikes: 1 (10) or 3 (25), health 39k / 63k / 113k / 113k (10N, 25N, 10H,
  25H); Impaled takes 10% max health a second; heroic spikes go on in storms.
  At 10 all three ranged are Coldflame baits 31 yd out, so a bait's spike gets
  two ranged; at 10H that is too slow (median 11.0 s) and pinned bots die to
  Impaled or to Coldflame and Bone Storm they can't leave.
- Threat at 10: a combat rogue (Tricks to the main tank 0:01-0:07, Heroism at
  0:05, Killing Spree) outran the walking main tank at 0:14-0:23 in 15 of 60
  10-man pulls; his swings at it killed the healers inside him.
- 25h: once a tank dies the swings go to damage dealers and kill 2-3 a swing.

**Compositions on the newest build of each size** (10 pulls each):

| | 25n `71b843665` | 25h `71b843665` | 10n `42a171ef9` | 10h `42a171ef9` |
|---|---|---|---|---|
| A | 10 clean | 10 clean | 10 clean | 6 clean, wipes icch10, 19, 25, 28 |
| B | 10 clean | 8 clean | 10 clean | 7 clean, wipe icch29; kills of 8, 7 |
| C | 10 clean | 9 clean | 10 clean | 3 clean, wipes icch6, 9, 24, 27, 30 |

**Open failures**, 10h first (`42a171ef9`: Impaled 61, Coldflame 51, Bone
Slice 51, Bone Storm 16; 121 of 181 dead were Impaled when they died):

1. 10H spikes outlive their victims: bait spikes median 11.0 s (96 of 117
   over 8 s; 10N 5.0 s, 25H 6.1 s), inner 5.4 s (25H 2.6 s). Plan question
   below; leading cause in 8 of the 14 10h pulls not clean.
2. Engage threat at 10: a rogue took him at 0:14-0:23 in 8 of 30 10h pulls
   (7 of 30 10n); 39 swings at a non-tank with both tanks up killed 8, healers
   among them, opening wipes icch9, icch10, icch24, icch28 and icch14's
   8-death kill. r6 fix below.
3. 25h engage: a Dazed main tank lets him follow it onto the tank spot, the
   inner group within 5 yd of it (icch5 on `6e1e78f04`, 11 splashed). Plan
   change (open questions).
4. 25h: the off-tank trails the main tank round Coldflame after a 180 storm
   (icch23, icch29 on `6e1e78f04`).
5. 25h: stacked tanks die to the shared swings when healing falls behind.
   Next lever a fifth healer, which decision 8 allows only once the four
   perform.
6. 25h: threat after a tank dies (non-tank swings 38 killed 84 on
   `6e1e78f04`); the r6 brake should cover it.
7. Minor: inner splash beside a walking tank; members other than tanks still
   channel Ritual of Souls past the engage.

**Fixes in place:**

- r1: tanks target only him; the off-tank's stand follows the main tank.
  Worked: 25h farther 191 → 15.
- r2: post-storm pull decided as the storm ends. Worked: late starts 22 → 0.
- r3: tank stands walk through Coldflame to the clear point nearest the
  stand. Worked in part (finished by r4).
- r3 (decision 28): a spike holding a healer goes first. Worked: Impaled
  deaths 15 → 6 at 25h.
- r4: clear point over the stand's half facing the tank; a pull ends with him
  within 8 yd; a tank stand walk breaks a pinning cast. Worked: open
  post-storm pulls 18/51 → 5/54.
- r5: a warrior tank duty out of Defensive Stance casts it first. Worked:
  every warrior main tank in it within 0.1 s at 25h, 10h, 10n; 25h B 6 → 8
  clean on `71b843665`, no main tank dead out of stance.
- r6: damage dealer threat brake (`lm.brake`, hold at 90% of the top living
  tank's threat, free under 80%), spikes still taken. Verdict next window.

**Rejected:** a third tank in the Bone Slice stack (user: two tanks for every
ICC boss). Inner bots crossing Coldflame into him after a storm (r4 draft):
lines aimed at the baits still run along the 180 pull walk, and it does not
shorten the pull. Forcing bear form on druid tanks (r5): they shift by 1.5 s
on their own, and it would undo caster form for Rebirth.

**User answers in force:** two tanks at 10 and 25, no lane proposes a third;
four healers at 25 unless a fifth is shown necessary, the four made to
perform first; the loop runs without asking; a spike holding a healer goes
first for every damage dealer that reaches it (decision 28); a change runs at
every difficulty unless its mechanic is heroic-only or normal loses by it
(decision 30).

**Open questions:**

- 10H spikes (r6): at 10H a spike has 113k health, three times 10N's, and all
  three ranged are baits, so a bait's spike gets two ranged while the melee
  stay on him; bait spikes last about 11 s and Impaled kills in about 10. The
  choice: (a) at 10H melee also take a bait's spike, walking about 30 yd out
  and back (five damage dealers kill it in about 3 s); (b) one bait at 10, so
  two ranged stand inside where five damage dealers reach most spikes, but the
  60 and 300 storm anchors then need another non-tank holder; (c) keep the
  split and waive the 10h done rule. Recommended: (a), at 10H only (10N
  spikes die in 5 s with no deaths, decision 30).
- 25h engage: if the Dazed chase keeps costing pulls, the lever is a plan
  change: the main tank waits for him inside the door and backs him to the
  tank spot facing him, instead of walking through him with its back turned.

## Round 6 (10-man check, build `42a171ef9`)

**Read:** `w139-lord-marrowgar-10n-job11.md`, `w139-lord-marrowgar-10h-job12.md`
(30 valid pulls each); `w138-lord-marrowgar-25h-job2.md` and `-25n-job1.md`
for the r5 verdict and the 25-man done call (`71b843665`). All 60 10-man
traces scanned for deaths with duty, phase and Impaled at death, swings at a
non-tank with both tanks up, Impaled spans by duty and phase (25h for
comparison), who targeted each spike; icch28 (`631_482_…483`) rogue and main
tank timelines 0:00-0:30, damage dealt by member at 5/10/15/20 s in icch7,
icch9, icch10, icch15, icch28; spike and boss `unit` max health at 10N, 25N,
10H, 25H; `--stance` on every B pull of w138 25h, w139 10h and 10n.

**Deaths:** 10n: 1 (iccn27 disc priest 0:23, Bone Slice after a rogue took
him at 0:16). 10h: Impaled 61, Coldflame 51, Bone Slice 51, Bone Storm 16,
own Impale 1, his melee 1. Wipes: icch28 A rogue took him 0:22, both healers
dead to Bone Slice by 0:29; icch9 C rogue 0:14, both healers dead by 0:34;
icch10 A rogue 0:17, disc priest dead 0:21, then Impaled and storm deaths;
icch24 C rogue 0:21, disc priest dead 0:21, then Impaled deaths; icch19 A
rogue 0:14 (no death), storm Coldflame on two at 1:05, Impaled; icch25 A
Impaled deaths, both healers by 2:41, tanks from 3:04; icch29 B disc priest
splashed 2:07, storm
and Impaled; icch6, icch27 C Impaled cascades; icch30 C Coldflame on Impaled
bots. Not clean kills: icch14 B 8 (rogue 0:18), icch26 B 7 (storm, bait
spikes), icch3 C 7 (Coldflame on Impaled), icch12 C 10 (bait spikes 15.7 s,
39.7 s).

**Picked first, a plan question:** 10H spikes. Impaled was on 121 of the
181 dead. Normal-phase bait spikes: 117, median 11.0 s, 96 over 8 s, 19 died
on the spike (10n 68, 5.0 s, none; 25h 299, 6.1 s, 3). Per bait spike only
the other ranged target it (`lm.spike` `far`, mostly 85-100% of the span);
every melee holds `boss`, 11-58 yd off (most 25-35). Spike health 113,400 at
10H against 39,060
at 10N; 25H has the same 113,400 with 19 damage dealers. The targeting rule
(`GetLmTarget`, `MarrowgarTargets.cpp:111` on HEAD: melee within 10 yd only)
works as written, so the lever is who takes a bait's spike: question in
State.

**Picked second, a bug:** the engage threat. The strategy means the tanks to
hold him; no damage dealer has a brake (`GetLmTarget` returned him whatever
its threat, `MarrowgarTargets.cpp:159`, `:193`; `docs/engine/pitfalls.md:723`).
icch28: rogue Icieaf's Tricks held on the main tank 0:01.7-0:07.7, Heroism at
0:05.2, Killing Spree 0:10.9; by 0:20 it had dealt 389k against the paladin
main tank's 44k and the DK off-tank's 33k (icch10 411k / 35k, icch9 262k /
31k); his target turned to it at 0:21.805, the first swing 0:22.018 took the
disc priest beside it from 100% (32,292), the holy paladin died 0:29.555. 25h
on `71b843665` shows none (more redirects at 25).

**Fix (bug):** threat brake for damage dealer bots, the
`docs/raids/README.md` pattern: `UpdateBrake` (`MarrowgarTargets.cpp`, run in
the tick) holds a bot at 90% of the top living tank's threat on him, frees it
under 80% (`lm.brake`); `GetLmTarget` then gives a spike if one is in reach,
else nothing (`lm.spike` `brake`); `icc lm brake stop` (`ACTION_RAID + 5.5`)
drops the swing, auto-repeat and current target on him, and Blade Flurry or
Sweeping Strikes (they carry its hits on a spike beside him onto him);
`icc lm brake` multiplier zeroes spells and melee at him, and area spells and
Killing Spree cast from or aimed within 20.25 yd of him;
`icc lm brake hold` blocks the generic pickers. Every difficulty: the threat
race is not heroic-only. Reader: `--brake` (spans, swings at a non-tank with
every tank alive), and `--slices` counts those swings apart; tests.
Marrowgar files and its reader only; no shared code.

**Next window should show:** 10h `--brake` with no swing at a non-tank while
both tanks live (39 on `42a171ef9`) and no healer dead before 0:40; brake
spans on the rogue in the first 30 s; 10n still 8+ clean per design; 25n and
25h still passing when next pulled.

**Previous fix (r5, warrior tanks take Defensive Stance first):** worked.
Every warrior main tank had it within 0.04 s at 25h (`71b843665`) and within
0.11 s at 10h and 10n (`42a171ef9`), no plain swing before it; no B main tank
died out of it at 25h (icch20's died in it to the first Bone Slice at 0:10;
before, 5 of 40 died at 0:06 out of it); 25h B 6 → 8
clean, A 10, C 9: the 25-man done rule is met.
