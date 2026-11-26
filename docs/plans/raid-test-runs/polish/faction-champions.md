# Polish log: Faction Champions (25H)

Trace slug `faction-champions`, raid `toc`, scenario `totc-champions`: after the intro DC engages the first
kill-order healer on the main tank. The grip chain needs a player's `pull`, which DC doesn't give, so the
healers die in place. Traces file under the first champion engaged. Reader:
`tools/botobs/bosses/faction_champions.py`. Rounds 1-15: `history/faction-champions.md`.

## State

**Fight model.** Ten champions a pull, drawn per instance: three healers and seven DPS. Kill order (also the CC
order): healers, then Rogue, Warrior, Hunter, Enhancement, DK, Ret, the casters; one latch per instance. The melee
champions are Maz'dinah (Rogue), Narrhok (Warrior), Broln (Enhancement), Gorgrim (DK) and Malithas (Ret); Narrhok and
Broln are Tauren (combat reach 6.075): swing reach 11.6 yd while both move, weapon specials 14.6, against 7.7 and 10.7
for the rest, and Broln's Stormstrike and Lava Lash take whoever tops his threat within 12.6 yd. Each bot DK holds one
melee champion in Chains of Ice all pull (ice duty, order Ret, Enhancement, Rogue, DK, Warrior); an iced champion gets
no peel, CC or danger, but an iced Tauren gets Disarm or Dismantle. Every bot but tanks kites a melee champion that
has it as victim; casters are held by our CC (Polymorph, Fear, Cyclone, Hex) off the latch.

**Rosters.** A brings three DKs (blood tank and two DPS), B and C two DPS DKs; B has no cat, C no Balance druid (the
cat takes Cyclone, Q4). Champion lineups are random, so compare a lineup with itself.

**What kills raids.** The four-melee lineup (Maz'dinah, Narrhok, Broln, Gorgrim) against B or C's two DKs: Broln and
Maz'dinah iced, Narrhok and Gorgrim free until the kill order frees a DK. Iced Broln catches kiters and hits the ranged
near his walk; once a healer or two CC bots fall in the first 2 min the casters (Ruj'kah first) finish the raid, wipes
at 3-7 min. Every other lineup is clean on all three rosters.

**Compositions** (window 55d, build `82c682723`, one pull per pool, the first after the boss folder refactor): A 10, B
6, C 8 of 10 clean. All six non-clean pulls drew the four-melee lineup with Broln (B: toc8 kill 8, toc23 wipe, toc26
kill 6, toc29 wipe; C: toc12 wipe, toc21 wipe); that lineup was clean 4 of 10 on B and C here and 2 of 5 on the build
before (11-25 19:43: A 10, B 8, C 9), drawn 10 of 20 B and C pulls against 5. Every other lineup clean 20 of 20. The
refactor changed nothing measurable (round 16).

**Open failures, ranked** (window 55d, 170 deaths, most in the four wipes):
1. Iced Broln in the four-melee lineup: top damage on 28 of its 10 pulls' first 57 deaths (first 8 a pull); report
   melee from Broln 34, Lava Lash 12, Stormstrike 9. Inside it the kite's hops back across a chaser (R16). Plan lever if
   it stays on top: Q6 (declined 2026-11-23).
2. Casters in the collapse: Ruj'kah 9, Ginselle 7 of those 57; Shoot 9, Arcane Barrage 7 deaths in all.
3. Free Gorgrim 6 and Narrhok 2 of the 57 (never iced on B and C until freed; the ice order is the user's).
4. Kiters Dazed from behind (half speed 4 s); no lever found.

**Fixes in place** (round: fix — verdict):
- R1: kite crawl reach and cast break on the chaser's moving reach — held in part (Tauren catches 40% from 47-79%).
- R2: Auto Shot or a wand no longer blocks a duty — held.
- R3: melee gates on the live swing reach (Tauren 11.6); concussive guard named `concussive shot on snare target` —
  held; Tauren deaths unchanged.
- R4: class Hammer of Justice held off iced champions — held.
- R5: an ice DK's own wall grip only while its Chains hold; the ice reach re-issues its stale leg — held.
- R6: a kite re-hop lowers its own walk's booking — held.
- R7: Disarm or Dismantle on an iced Tauren (Q1) — works where it lands, 1-9 a pull, too rare to matter.
- R8: no totem duty for an ice DK — held.
- R9: Disarm or Dismantle on the Hunter (Q3) — works where it lands.
- R10: no raid Fire Elemental; breakable CC skips a raid summon's target — held.
- R11: our splash suppressed (multi-target actions, Starfall, Searing and Magma Totem); an ice DK's wall walk fits its
  Chains — held, no kill-time cost.
- R12: kite crawl reach and cast break on the strike reach (Tauren 14.6); circle teleport 12 yd off every melee
  champion — held.
- R13: a cat takes Cyclone and the Roots peel with no ranged druid (Q4) — held.
- R14: a half-step (7.5 yd) kite hop, a cast break only with a hop; Q5 stance swap — held; Q5 ran in two window 55d
  wipes (toc21 69 s uncovered, 2 swaps, both Disarms on the Hunter; toc12 1).
- R15: Bladestorm reaches along his walk, casts broken inside a source (`fc.aoebreak`) — held (R16).
- R16: a healed kite hop not heading toward a chaser goes first; the tick resets the fight state off the live
  window; the CC dispel duty counts the champion's Repentance 66008 — pending.

**Tried and rejected:**
- Ice order changed for rosters short of DKs (Q2): user no.
- Ranged stepping off a Tauren that isn't on them (Q6): user no, for now.
- A disarm on the Enhancement by a warrior's Disarm: stops nothing (Stormstrike and Lava Lash need the off hand gone).

**User answers in force:**
- 2026-10-28: an iced champion gets no peel, CC or danger.
- 2026-11-22 Q1: Disarm or Dismantle on an iced Tauren whose victim is no tank.
- 2026-11-23 Q2: the ice order stays (Ret, Enhancement, Rogue, DK, Warrior).
- 2026-11-23 Q3: Disarm or Dismantle on the Hunter champion.
- 2026-11-23 Q4 (a): with no ranged druid bot, the cat takes Cyclone and the Roots peel.
- 2026-11-23 Q5: with no rogue alive and no prot warrior, a DPS warrior swaps to Defensive Stance to Disarm the Hunter
  kill target.
- 2026-11-23 Q6: ranged bots don't step off a Tauren that isn't on them, for now.
- Older calls (kite until the re-pick, melee kite too, every bot but tanks, kite hops end in heal reach) live in the
  boss doc.

**Open questions:** Q7 (round 16). Q6 comes back if iced Broln still tops the four-melee lineup's deaths after R16.

## Round 16 (2026-11-26, window 55d on build 82c682723)

**Data.** The window report `window55d-faction-champions.md`: toc1-toc30 one pull each, the first after the boss
folder refactor (`2676bc65a`). The build before (11-25 19:43, `bin` 1795628599, 30 pulls) and 11-26 12:46 (14 pulls)
reread for the comparison. Scripts in the round's scratchpad `fc16/` (gone with it); the reader's new `--personal` line
covers the key one.

**Stop rules.** A 10, B 6, C 8 of 10 clean: not polished. First round on this failure.

**Deaths.** 170: toc12 wipe 31, toc23 wipe 28, toc21 wipe 29, toc29 wipe 29, toc8 kill 8, toc26 kill 6, the other 24
pulls 0-4. Top mechanics: melee from Broln 34, Narrhok 14, Gorgrim 12, Lava Lash 12, Stormstrike 9, Shoot 9. First
deaths of the wipes: toc12 0:55 free Gorgrim, 1:01 Ruj'kah; toc23 0:33 healer to iced Maz'dinah, 0:51 Harkzog; toc21
0:52 Arcane Explosion, 0:59 iced Broln; toc29 0:52 and 0:53 iced Broln.

**Did the refactor cost it? No.** The four-melee lineup on B and C: clean 4 of 10 here, 2 of 5 on 11-25, 2 of 3 at
12:46; drawn 10 of 20 here against 5 of 20. Iced Broln there: Chains uptime 94-100% (11-25 96-100%), damage in the
first 150 s 309-488k (300-417k), kite catches alike.

**Verdict on round 15 (Bladestorm walk, cast break): held.** Bladestorm ticks on raiders but his victim and the tanks,
per pull: casting with no dodge 0.6 (windows 14-23 1.7, 11-25 0.5), dodged and still hit 2.8 (4.9, 4.1), damage 13k
(25.6k, 19.8k). `fc.aoebreak` 177 (Steady Shot 27, Lightning Bolt 15, Arcane Blast 12, Starfire 11). One Bladestorm
death (toc2).

**Failure ranking.** First 8 deaths a pull in the 10 four-melee pulls (57), by top damage dealer: iced Broln 28,
Ruj'kah 9, Ginselle 7, free Gorgrim 6, iced Maz'dinah 3, free Narrhok 2, others 2.

**Picked: a kite hop turns back across its chaser (bug).**

- `KiteHop` (`FactionChampionsBallKite.cpp:167-215` before the fix) tries turns of 0 to ±120° off the chasers' mean
  and takes, among hops within 30 yd of a healer or nearer one than now, the one farthest from every melee champion,
  measured where the chasers stand. A 120° hop from a chaser 16 yd off lands 15.5 yd from that spot but passes 13.9 yd
  from it while he closes, and near the 30 yd healer edge it is often the only healed turn.
- toc21 0:57.9: Tocqar (warlock), 29.3 yd from the nearest healer, iced Broln 16.4 yd south. Turns 0-60° landed 30.7-44
  yd from a healer, so the 120° turn (clearance 10.8, by Gorgrim) beat 0° (28.3); Broln closed 15.9 → 11.1 yd in 0.7
  s, two swings and Stormstrike, dead at 0:59.6, 1.6 s after the hop.
- Reader `--personal`, all 30 pulls: 883 of 6,062 hops headed toward a melee champion on the bot (cosine over 0.1),
  59% hit within 2 s against 31% of the rest. A replay of the pick (no hazards, 81% of picks matched): 611 of 4,863
  closing, and one was the last hop before 27 of the 88 deaths with a hop in the 5 s before. 11-25 the same (561 at
  120°, 60% hit): it predates the refactor.

**Fix** (`FactionChampionsBallKite.cpp`). `KiteHop` first searches both steps (15, then 7.5 yd) for a healed hop
skipping any turn heading toward a chaser it counts (cosine over `KITE_CLOSING_COS` 0.1), then, with none, both steps
as before. Ranking inside a pass unchanged; the cast break still needs only some hop. Reader `--personal`: hops
heading toward a melee champion on the bot and how many of them and of the rest were hit within 2 s (`closing_hops`,
tested). The reviewer narrowed the lane's first pass, which took an open hop out of heal reach over a healed closing
one, against the user's 2026-10-25 call (a hop ends in heal reach when one can); that trade is Q7. Replayed on 55d
(no hazards, chasers within 30 yd): of 805 closing picks, 668 now go to a healed open hop (Tocqar's to a 90° turn
22.9 yd from a healer, clearance 7.7) and 137 stay closing, 82 with no open turn; the lane's pass would have sent 148
out of heal reach.

**Fixed too, the refactor reviewers' two older bugs.**

- `EndPull` never ran: `TickFactionChampions` returned before `Refresh` off the live window
  (`FactionChampionsTick.cpp:164` before the fix), and `Refresh` is its only caller, only there. So after an
  instance's first pull `live` stayed true and a re-pull kept the last pull's `liveSinceMs` (no CC settle), pack centre, latches and duty maps. Window 55d can't
  show it (one pull per instance, each trace closing at the pull's end). The tick now always calls `Refresh`, which
  runs `EndPull` off the live window as the pre-refactor lazy refresh did.
- The CC dispel duty counted Repentance as 20066, a local constant shadowing the common 66008
  (`FactionChampionsDefenceDispels.cpp:45`, `:75`); the Ret champion casts 66008 (`boss_faction_champions.cpp:2141`,
  `:2283`). Four Ret pulls (toc10, toc19, toc22, toc30): 24 Repentances on the raid, the duty took none, class cures 20
  (held a median 0.27 s). The list reads 66008 now. The peel's 20066 is the raid paladin's own Repentance (`--peel`: 1-7
  a pull on champions), right as it was; renamed `SPELL_RAID_REPENTANCE` so the two ids no longer share a name.

**Next window should show.** `--personal` "fc.kite hops heading toward a melee champion on the bot" about a sixth of
55d's 883 of 6,062, kite hits within 2 s below 55d's ~36% and kites ending past 30 yd of every healer no higher;
fewer early deaths to iced Broln in the four-melee lineup (28 of 57); B at 8 of 10 clean. `--dispel`: Repentance 66008 drawing `faction champions dispel cc`. Kill times no longer (median
6:06).

**Questions for the user.** Q7: when a kiter's only hops in heal reach (30 yd of a living healer, or nearer one than
now) turn back toward the melee champion chasing it, should it hop away out of heal reach instead? Your 2026-10-25 call
keeps it in heal reach, after kites ended at the wall out of healing. A hop back toward the chaser is hit within 2 s
59% of the time against 31% for the rest; replayed, 53 of 55d's 6,057 hops (under 2 a pull) face this choice.
Recommended: not yet. R16 already moves 668 of the 805 closing hops away inside heal reach; if the next window still
shows closing hops before kited deaths, allow the out-of-reach hop then.

**Shared code.** None: the kite, tick and dispel and peel jobs are this fight's, the reader its own.
