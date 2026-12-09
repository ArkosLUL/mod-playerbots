# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 5 healers (decision 61); 10 2 tanks, 2 healers. Tanks: A prot paladin
holds, blood DK kites; B prot warrior holds, bear kites; C prot paladin holds,
bear kites. Reader `tools/botobs/bosses/rotface.py` (`--summary` is
`--births`, `--kiterdeaths` and `--vilegas`; `--grabs` judges r3, `--tanks` r4,
`--kiterdeaths` and `--spread` r5, `--births` `beside`, `--dodges` `stray` and
carrier dodges r6, `--tanks` `taker` r7, `--guide` the guide round), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds: `history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured, lapsed or dead; it never lands on his victim, so a tank who
lost him can get it. Carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-64k at 25H: usually the
carrier just cured. A Little Ooze spawned more than 8 yd from the live Big Ooze
trails its owner (median 7-8 s); one that meets another on the way makes an
extra Big Ooze beside the live one. A Big Ooze moves 4 yd/s, so a kiter that
stops for a few seconds is caught. A flood every 25 s covers a quadrant, 4-5 of
the 13 outer slots. A Big Ooze at 5 stacks explodes: every player and pet is
marked, and everyone dodges off the marks and waits until the last lands, 6-12
s. 25H adds Vile Gas every ~20 s: Putricide picks among players more than 14.5
yd from Rotface while 8 stand there, else anyone; the hit set (8 yd round the
victim) is fixed at the cast and lands 3-4 s later; gas and its carriers'
pulses confuse, and a confused main tank loses his hold, so he swings 46-51k
at the next on threat. What kills 25H raids on `6e62e1cd2`: a new Big Ooze's
opening swing (52 of 163 deaths, 12 from births beside a live one); Vile Gas
25; the kiter caught by its ooze (20 kiter deaths), and after a tank kiter's
death the damage dealer kiters one after another (the one wipe); his melee 22,
11 of them once both tanks were dead; Radiating Ooze 18. At 25N the opening
swing.

**Compositions on `6e62e1cd2`** (10 pulls per design, four healers at 25): 25N
clean A 10, B 10, C 10, all kills, 37 deaths (A 12, B 13, C 12): meets the done
rule. 25H clean A 7, B 6, C 9; 1 wipe (B icch11), 163 deaths: A 57, B 74, C 32
(`42a171ef9`: A 5, B 6, C 9, 1 wipe, 170). The next window runs five healers.

**Open failures, ranked** (25H deaths over 30 pulls on `6e62e1cd2`):

1. A new Big Ooze's opening swing 52 (A 20, B 13, C 19); 25N 27. Births beside
   a live Big Ooze 15, 12 lethal (A 5, B 3, C 4), by cause lapse 5, littles 5,
   low cure 4, cure 1; at 25N 6 of 93 births, all lethal (1 of 91 on
   `42a171ef9`): watch. Births with none live: shields (r2) answer them in
   part.
2. Vile Gas 25 (A 14, B 9, C 2; 17 on `42a171ef9`, A 6); casts hitting two or
   more 294 of 477, `short` 5.
3. Kiter deaths 20 (tank 12, damage dealer 8): tank kiters under their own
   ooze after `spray`, `sticky`, `pickup` or `flood` rows; in icch11 the bear
   kiter died with both oozes on it, then three damage dealer kiters in 14 s,
   then the main tank: the wipe. 446 of the window's kiter swings past the
   openings came while it held an ooze under 3 stacks (`tank`), 215 kiting.
4. His melee 22 (A 5, B 17, C 0): 11 in icch11 once both tanks were dead, 3 at
   0:01, 7 on confused tanks.
5. Radiating Ooze 18 (A 5, B 10, C 3); explosion 8; Mutated Infection 8.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers (every difficulty since the guide
  round). Holds on `0f8518b8e`: short casts outside explosions 72 to 25,
  deaths after them 80 to 24.
- r2: heroic melee and his tank dodge inside his pick range (`in`). Holds:
  melee beyond it 2 s after the marks 393/791 to 89/814 (`0f8518b8e`), 87/798
  (`98994c87b`).
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`). Holds, partial: births with no live Big Ooze lethal 47, 35,
  37, 41 on `0f8518b8e` to `42a171ef9`.
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Holds on
  `98994c87b`: Big Oozes on the kiter 25H A 98%, B 90%, C 89%.
- r4: the main tank hands the kite duty back once the other tank is free and
  no ooze is on him (`ElectKiter`). Holds on `6e1e78f04` to `6e62e1cd2`: the
  tank he opened on kited at most 3.4 s while the other tank lived.
- r5: the kiter kites a Big Ooze on it within 15 yd before a pickup, and a
  kiting kiter's dodges clear its oozes by 11 yd. Holds in B and C on
  `42a171ef9` (kiter deaths under its own ooze B 7 to 1, C 13 to 1), not in A
  (1 to 4, after dodges).
- r5: heroic overflow spots past his pick range (decision 36). Holds on
  `42a171ef9`: `short` casts 20 to 2, gas deaths 26 to 17, deaths to his
  melee on a confused tank 18 to 5; casts hitting two or more 141 to 287.
- r6: while a Big Ooze lives, an infected carrier but the kiter keeps 10 yd off
  a stray: its walk waits, it dodges (`stray`), it gets no cure within 10 yd;
  a melee carrier dodges like ranged. Holds in part on `6e62e1cd2`: 25H births
  beside a live Big Ooze 32 to 15, lethal 24 to 12 (A 9 to 5, B 8 to 3, C 7 to
  4; low cure 18 to 4); melee carrier dodges of 15+ yd ending within 12 yd of
  him 61 to 0; Mutated Infection deaths 8 to 8.
- r7: once he has spent 2 s on no tank and the one live tank is a bot, it
  takes him and a DK or paladin damage dealer kites (`rf.taker`, decision
  52). Pending.
- guide: the kiter kites a Big Ooze from the pickup (the hold under 3 stacks
  is gone); the first infection is cured at the ooze spot once no one but the
  kiter is within 10 yd; healers on the outer ring at 3+ healers on normal
  too; Heroism 5 s in; Divine Sacrifice on each explosion (`rf.sacrifice`);
  an infected bot presses a magic defensive. Pending (`--guide`).

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births on `0f8518b8e`).
- Holding a Big Ooze under 3 stacks at the ooze spot (from the rebuild to r7):
  it drew two thirds of the kiter's swings; the video guide kites at once.

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; the loop runs without asking; 61, two tanks and five healers at 25,
two and two at 10; 62, the video guide is the main tactic source, then one
window for kill data and no polish rounds until the user says; 16, the two
players of a merge that makes a new Big Ooze take a physical immunity (own,
else a paladin bot's Hand of Protection, else none); 17 replaced by the guide
round: healers with ranged on the outer ring at 3+ healers on every
difficulty; 22, with 2 healers they stay inside; 36, on heroic a healer or
ranged left without an outer spot takes one about 16.5 yd out in the widest
clear gap; 52, once no tank holds him for 2 s, the other tank takes him and
hands the oozes to a DK or paladin damage dealer. Done call: 8 of 10 clean per
roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, `fbd076c73`, `0f8518b8e`, `98994c87b`, `6e1e78f04`, `42a171ef9`
and `6e62e1cd2`, 25H not.

**Open questions:**

- The sheet spreads healers and ranged over four spots S1-S4, one per diagonal
  quarter, 3-4 each. The core floods exactly those quarters (stalkers indexed
  by angle over 90 degrees), so a group there moves every 25 s, and 3-4 within
  8 yd chain Vile Gas. Recommendation: keep the two rings (9.5 yd apart, slots
  swap off the flood), which the guide's "spread so it doesn't chain" also
  asks for.

## Round guide (build `6e62e1cd2`)

Read: `rotface.video.md` (video, sheet, "On our server"), the review's Rotface
section, the sheet map, the older guides where the video is silent; `--guide`
on `631_272`, `631_263` (25H) and `631_161`, `631_157` (25N); a scratch scan of
kiter swings by `rf.bigooze` mode over the window.

**Tactics changed** (every difficulty, 10 and 25):

- Kite from the pickup: `TowMode` (`RotfaceKite.cpp`) returns `Run` for a
  tank kiter unless it carries an ooze; `KiteMode::Tank`, `KITE_TANK_REACH`,
  `RF_KITE_FROM_STACKS` and the `tank` note value are gone.
- First infection: `FirstCarrierAway` (`RotfaceCures.cpp`) readies the cure
  once no Little Ooze or mergeable Big Ooze lives, a bot carrier stands within
  2.5 yd of the ooze spot (a human anywhere), no one else is infected and no
  one but the kiter is within 10 yd.
- Healers out: `AssignSlots` (`RotfaceStands.cpp`) drops the heroic gate on 3+
  healers.
- Heroism: `icc rotface lust` (`RotfaceRaidCooldowns.cpp`), 5 s after the
  tick's first run, the lowest-guid ready shaman, with no lust in the raid;
  generic Heroism and Bloodlust blocked.
- Divine Sacrifice: `UpdateSacrifice` names the paladin nearest his spawn with
  it ready and Divine Guardian talented, at 50%+, in the cast's last second;
  15 s lockout after any Divine Sacrifice or Guardian aura; the action drops
  the redirect (`FinishRaidCover`). Generic Divine Sacrifice blocked.
- Infected defensive: `GetRfInfectedDefensive` (`RotfaceDefensives.cpp`), the
  next `NextMagicDefensive` button covering up to 5 s, never Divine Protection
  (Forbearance blocks the merge shields) or Cloak (it strips the disease).

**Answers replaced:** 17 (healers outer on heroic only) by healers outer at 3+
healers on every difficulty. The boss doc's hold under 3 stacks and "first
cure not at all" rows are replaced too.

**Dead code removed:** `IccInstanceState::rotfaceVileGasWaitUntil` and
`rfExplosionSlotMemory` (`rf.explosionslot`, never written) in
`Shared/ICCScripts.h`; the `Tank` kite mode and its constants. `icc rotface
totem` never fired in the newest traces but answers the opt-in Cleansing
Totem, so it stays.

**Baseline `--guide`** (old build):

| Line | 25H `631_272` | 25H `631_263` | 25N `631_161` | 25N `631_157` |
|---|---|---|---|---|
| lust | FAIL 12.8 s | FAIL 3.4 s | PASS 4.1 s | FAIL 3.8 s |
| healers out | PASS 93% | PASS 94% | FAIL 29% | FAIL 13% |
| first cure | FAIL 0/2 away | FAIL 0/3 (1 joined) | FAIL 0/1 (2 joined) | FAIL 0/1 (1 joined) |
| kite | FAIL 3.6/ooze | FAIL 2.5 | FAIL 3.7 | FAIL 4.0 |
| sacrifice | FAIL 0/3 | FAIL 0/4 | FAIL 0/2 | FAIL 0/2 |
| infected defensive | FAIL 1/4 | FAIL 1/3 | FAIL 0/2 | FAIL 1/5 |

Lines with no case print `n/a`: lust with no shaman in the raid, healers out
under 3 healers. Left out: first infections joined by a second before their
end, explosions with no holy or protection paladin off its 2 min cooldown or
within 21 s of the last Divine Sacrifice, infections within a minute of the
player's own defensive.

**Next window's `--guide` should show:** lust PASS (4-8 s) in every pull with
a shaman; healers out PASS at 25N and 25H; first cure 80%+ away; at most 2
kiter swings per Big Ooze; Divine Sacrifice on 80%+ of explosions; infected
defensive 70%+. Also the r7 marks: a `--tanks` `taker` line only when the main
tank dies while the kiter lives; 25H at least A 7, B 6, C 9; 25N all clean.
Watch births beside a live Big Ooze (the first carrier's Little Ooze now waits
at the ooze spot) and kiter deaths after `pickup` rows.
