# Polish log: Deathbringer Saurfang (25N, 25H)

Trace slug `deathbringer-saurfang`, raids `iccn` (25n) and `icch` (25h), DC
scenario `icc-deathbringer-saurfang` (stage B): preDone 0, 1, 2, the event
NPC (Muradin 37200, the pools are all Alliance) un-hidden, each pull started
from its gossip with the raid in the room, never an engage. Reader
`tools/botobs/bosses/deathbringer_saurfang.py` (`--guide` judges the guide
tactics, `--opening` the intro, `--kites` the kites, `--sight` each slot's
sight, `--beasthits` beast hits on non-tanks), tests in
`tools/botobs/tests/test_deathbringer_saurfang.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/deathbringer-saurfang.md`. Older rounds:
`history/deathbringer-saurfang.md`.

## State

**Fight model.** Each pull replays his intro: the gossip starts fixed core
timers, the NPC reaches its first step about 30.4 s later (Horde 27.3 s),
and he attacks the nearest player 15.6 s after that (Horde 66.2 s), so the
pull lands about 46.0 s after the gossip (Horde 93.5 s). Until then he is
immune, can't attack and drops any combat. Blood Power (0-100) rises with
his spell damage and +3 per beast hit; at 100 he Marks a random non-tank,
permanently: each of his swings then hits every marked player for 6.2-6.8k
(25), armor ignored, and a marked death heals him 5% (20% heroic). Rune of
Blood on his victim every 20-25 s leeches and heals him: the other tank
taunts at once. Boiling Blood on 3 players every 15-20 s. Blood Nova every
20-25 s hits everyone within 12 yd of a ranged victim: 11 slots 13.5 yd
apart. Blood Beasts from 30 s after the pull, every 40 s, 5 at 25, 8 yd/s,
-95% area damage; on heroic Scent of Blood 10 s after each wave slows the
raid 80% and gives the beasts +300% damage. Frenzy at 30%. Berserk 8 min
(6 min heroic). 25H kills land 5:08-5:48, so one marked death (+20%) there
turns a kill into the berserk.

**Status.** `f094c7a60` (60 pulls): 25N done, 30 of 30 clean, kills
4:02-4:58; 25H not, clean A 9, B 6, C 9 of 10. All six 25H wipes were the
berserk after a marked bot died on slot 11; 22 of the 23 deaths before any
berserk were slot 11's holder. Round 2 fixed lust; slot 11 waits on
question 5.

**Open failures** (pulls failing a `--guide` line on `f094c7a60`, current
reader):

1. Slot 11 blind, 60: the shut door hides it. Its holders cast 0-0.4 times
   a minute at another unit (every other slot 16.8 or more) and take a
   median 0.7 heals a minute from others (elsewhere 28.6). Question 5.
2. Lust never cast, 60: the area damage hold vetoed Heroism and Bloodlust.
   Fixed in round 2.
3. Beast hits on non-tanks, 60: 1852 in all, 755 on stack ranged whose kill
   duty drew a far beast onto the stack, 671 on melee beside a back spawn
   while its beast is still rooted, 362 on the stun rogue, 20 on slot
   holders. None killed; each feeds him 3 Blood Power. Question 6.
4. Shared Blood Novas, 19: 50 of 720 novas shared, mostly the north trap
   hunter walking from slot 6 past slots 1 and 2, or on a stand within 12 yd
   of slot 2 or 4. Question 7.
5. Mark healing plan, 18: the planned healer is out of the 38.5 yd heal
   reach of a Mark on slot 10 or 11 (47-61 yd from the slot 7 bait) or on 4
   or 8 (38.8-39.2 yd). Slot 11 falls with question 5.
6. Covers over 50 in Frenzy, 16 (25H A 5, B 6): every cover duty is cast,
   but Divine Sacrifice 2-6 and Divine Hymn 2 a pull cover under half of a
   long Frenzy; Aura Mastery is rare (no Devotion Aura switch). Capacity,
   not a bug.
7. Kites caught, 10: one kite of 1-7 hit a pull, each with Nitro Boosts,
   never Blink or Circle. Not root-caused.
8. Beasts die at once, 9 (all 25H, 6 in B): 85-89% dead within 10 s, the
   slowest at 11-16 s. Not root-caused.
9. Rune swap, 7 (25H): the free tank's taunt went to a beast in a Scent
   window, so the next swap comes 3-6 s late, about 10k leech, about once a
   pull. Question 8.
10. Single misses: control (iccn7, 2 of 3 cast), Shadowfury (icch28, 7 of 8
    waves), Hand of Protection (icch23, 3 of 4 timed).

**Fixes in place.**

- R1 opening stands from the intro's start, melee on the stack until the
  pull (decision 70, `dbs.opening`): works, 25 of 25 parked in all 60.
- R1 Army of the Dead 10 to 4.5 s before the pull, timed from the NPC's
  first step (decision 102, `dbs.army`): works, leads 9.5-10.2 s; the first
  wave's beasts turn to the ghouls within 0.2 s.
- R1 Demonic Circle on each warlock's slot from the intro on (decision 69,
  `dbs.circle`): works, 80 of 80 slot warlocks down at the pull; a stack
  warlock never kites and has none.
- R1 Frost Trap per side 9 to 2 s before every wave (decision 68,
  `dbs.trap`): works, every wave in all 60; the north walk shares Novas.
- R1 kites slot to slot with Blink, Circle teleport and Nitro Boosts
  (decisions 69, 114, `dbs.kite`): 38 pulls kited, 10 had a kite caught;
  Nitro only inside kites in all 15 that used it.
- R1 Typhoon on a kited beast only (decision 121, `dbs.typhoon`): idle, no
  pool druid knows Typhoon (question 4), n/a in all 60.
- R1 rogue on a beast each wave, Kidney Shot second in the control duty
  (decision 103, `dbs.stun`): works, every wave in all 60; Kidney Shot
  twice, behind Hammer of Justice as meant.
- R2 buff actions pass the area hold but Magma Totem, Blade Flurry and
  Sweeping Strikes (`IccDbsAreaDamageMultiplier`), so lust casts in Frenzy:
  not yet pulled.

**Rejected.**

- Frost Trap before the pull (decision 68's first trap): an untriggered trap
  lasts the spell's 30 s and the first wave comes 30 s after the pull, so it
  is gone by then; the first trap goes down before the first wave instead.
- Earthbind Totem at the spawn: it drops at the shaman's feet, inside his
  Blood Nova spread for its whole life.
- Divine Intervention on marks 4 and 5: kept out by decision 63.
- Slot 11 west of the door: 9.2 yd of causeway lie between the door
  (x -469.62) and slot 10, short of the 13.5 yd spacing.

**User answers in force.** 30 (every difficulty unless the mechanic is
heroic only), 61 (guide comps, five healers at 25), 63 (no Divine
Intervention on marks), 68 (Frost Trap at the spawn), 69 (kiting with Blink
and Demonic Circle), 70 (spread spots before the pull), 102 (Army about 10 s
before the pull, from the intro's timers), 103 (rogue Kidney Shot backup to
Hammer of Justice), 114 (Nitro Boosts only where the run decides a death),
121 (balance druid Typhoon on a chasing beast), 125 (premade talents stay),
131 (every mechanic in every pull: 25N's misses get fixed though it passes).

**Open questions.**

1. Answered: the shut door blocks slot 11's sight (question 5).
2. Answered: Army ghouls draw the first wave's beasts within 0.2 s.
3. Answered: the DC row runs from the NPC's gossip.
4. Answered (plan decision 125): the `balance pve` premade spends no point
   in Typhoon, so its duty reads n/a; its Glyph of Typhoon (44922) trades
   the knockback for a daze, so a glyphed druid casts from any side.
5. Slot 11 is blind and its deaths decide 25H. Recommendation: drop it;
   its holder joins the stack. Ten slots still meet Blood Nova's 25-man
   minimum of 10 targets 12 yd out, at the cost of a Nova on the farthest
   stack bot while a trap hunter is off its slot (a few seconds a wave).
   The alternative is a new spot in sight, which needs navprobe.
6. Beasts hit non-tanks every pull. Recommendation: stack ranged take the
   melee beast instead of a far beast, and melee hit theirs only once it is
   stunned or on a tank.
7. Trap walks share Blood Novas. Recommendation: put the hunters on slots
   4 and 5, 12-16 yd from their side's stands with no slot between, then
   navprobe stands 12.75 yd clear of slots 2 and 3 if shares remain.
8. On heroic the Scent-window beast taunt costs one late swap a pull.
   Recommendation: keep it (a loose Scent beast deals +300%; the late swap
   leeches about 10k, 0.35% of him) and have the reader excuse a swap whose
   taunt went to a Scent beast.

## Round 2 (build `f094c7a60`)

**Read.** `w146-deathbringer-saurfang-25n-job1.md` (25N, 30 pulls) and
`w146-deathbringer-saurfang-25h-job2.md` (25H, 30 pulls); all 60 traces
through `--guide`, then scratch scripts per failing line (now `--sight`,
`--beasthits` and the guide rules below); `--marks` on every pull with a
death.

**Deaths by pull.** 25N, slot 11's holder: iccn2 (3:26), iccn4 (1:56,
marked), iccn8 (4:10), iccn14 (3:57), iccn17 (4:06), iccn20 (1:22, then the
next holder marked at 3:12), iccn23 (1:41), iccn26 (1:54), iccn29 (3:56);
iccn15 the slot 7 paladin, marked (3:19). 25H wipes, each the berserk after
a marked death on slot 11: icch2 (B, 4:25, an unmarked one at 3:54 first),
icch3 (C, 2:53), icch13 (A, 3:44), icch17 (B, 2:23), icch23 (B, 3:14),
icch26 (B, 5:33, an unmarked one at 1:12 first). 25H kills with a death,
slot 11 unmarked: icch5 (1:01), icch11 (2:32), icch14 (4:20).

**Slot 11 is blind.** By slot, casts aimed at another unit a minute held:
slot 11 0-0.4 in every pull, the others 16.8 or more; heals taken from
others: slot 11 median 0.7 a minute, the others 28.6. The door (GO 201825,
x -469.62) shuts when he reaches his spot, between slot 11 (x -465.35) and
the raid. A new spot is a plan change and navprobe needs the server:
question 5.

**Lust never cast (60/60).** Heroism and Bloodlust read as area spells
(`IsRaidAreaDamage`), so `icc dbs area damage` zeroed them on every non-tank
shaman. Other ICC bosses lust fine, so the hold is Saurfang's own. Fix: a
`CastBuffSpellAction` passes unless it summons or hits several targets, so
Magma Totem, Blade Flurry and Sweeping Strikes stay held; Army stays held by
its own block.

**Reader rules that were wrong.**

- Demonic Circle: slot warlocks had theirs 80 of 80; stack warlocks never
  do, since only slot holders kite. The rule now judges slot warlocks only.
- Control: casts land within 0.45 s of a duty (399 of 402 in 0.3 s); the
  misses were duties released inside 0.5 s with their need (beast held, on a
  tank, a ghoul or a pet). Only duties held 0.5 s or cast are judged: 52
  FAILs to 1.
- Rune swap: in 10 swaps he was already on the other tank with no taunt.
  A swap now counts once his target is another tank within 2 s.

**Beast hits, Nova shares, swaps.** Counted and traced to their stands
(open failures 3, 4, 9); each needs a new assignment or position, so they
are questions 6-8. Kites, slow beast kills, covers and the single misses
are not root-caused yet.

**Changes.** `SaurfangMultipliers.cpp` (lust). Reader: `--sight` and
`--beasthits` sections, an `every slot in sight` guide line, the Circle,
control and swap rules above, `--summary` as `--marks`; five tests. Shared
code: none (read `RaidSplash`, `RaidCombatHelpers`).

**Next window should show** (25N and 25H, every pool):

- `lust in Frenzy` passing: Heroism or Bloodlust once he is in Frenzy with
  no beast up, every pull.
- `Demonic Circle down`, `stuns and slows on beasts` and `rune swap at
  once` passing but for the Scent-window swaps; `every slot in sight` still
  FAIL on slot 11 until question 5 is answered.
- 25H faster kills than 5:08-5:48, and still every older line passing.

**Previous fix verdict.** Round 1 worked where it could be judged: opening
25 of 25 parked, Army leads 9.5-10.2 s, Frost Trap and the rogue on every
wave of all 60, circles down on every slot warlock, Nitro only on kites.
Kites caught in 10 pulls; Typhoon idle as decided.
