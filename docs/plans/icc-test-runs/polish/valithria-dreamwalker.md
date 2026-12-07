# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`; healers in `--mana`, suppressers in `--suppressers`,
abomination kills against their tanks in `--abominations`, add lives and their killers' age and
targeting in `--lives`, Gut Spray bystanders in `--spray`), tests
`tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor. Suppressers (−10%
healing on her each) and, late, piled-up skeletons stall her at 75-95%. Each bot tank holds one
abomination and face-tanks any zombie meanwhile; damage dealers take abominations last and only under
a tank, so they pile up; once the tanks die, the loose abominations, worms and zombies cascade
through the raid. Zombies follow threat: at 25N each changes victim ~6.6 times, mostly to a healer
healing or a tank taunting, and one-shots a caster it turns on in reach. Heroic zombies run
8 yd/s (normal 5) against a player's 7, so on heroic the kite holds only while a snare does. Worms
(70k health at 25N, 112k at 25H, five per dead abomination) bite whoever they spawned on. On heroic,
portal healers carry Twisted Nightmares stacks between waves (never 40 s apart), and inside a dream
the DoT matches all the healing they get.

**Compositions on `a0320f695`** (10 pulls each; deaths a pull, all wipes):

| | 25N | 25H |
|---|---|---|
| A | 31-33 | 31-32 |
| B | 29-31 | 29-31 |
| C | 31-32 | 30-32 |

25N: wipes at a median 8:33 (3:38-9:17); she peaked at 55-95%, 80% in 19 of 30, 95% in 8. 25H: a
median 5:48 (3:02-8:28), peak 50-75%. First tank death median 25N 7:12, 25H 4:11. On `4f95646ef`
25N C killed twice (iccn3 clean, iccn24).

**Open failures, ranked by deaths across the 60 pulls on `a0320f695`:**

1. Abomination melee, 634 (25N 301, 25H 333): own tank 46/55 (25N/25H), held by another tank 9/8,
   held by none 246/270, of which after both tanks' first deaths 150/214 and while every live tank
   held one 96/56; none with a tank free. Plan-level: question 1.
2. Zombie melee, 363 (25N 141, 25H 222). 25N: 97 victims had kited in their last 8 s, 26 never (the
   zombie turned on them in reach); switches to healers healing 596, to taunting tanks 325. Heroic
   down from 357 on `4f95646ef` (round 5). Plan-level at 25N: question 2.
3. Worm melee, 255 (25N 114, 25H 141): killers 11 s old, 216 of 255 never targeted; at 197 of the
   kills the bots' commonest pick was a suppresser or skeleton, the tiers above. Kill order is the
   lever; decision 25 is in.
4. Gut Spray, 202 (25N 108, 25H 94), most on bystanders: round 6.
5. 25N skeletons and archmages: archmage melee 77, Volley 74, Lay Waste 71, mostly after 8:00.
6. Twisted Nightmares, 47 (25H portal healers): round 6.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer and three portal healers at 25; suppressers right after skeletons: worked
  on `d98c29b4a` (fewer channelling, life 17 s from 23); her 60% and 70% marks unmoved; worm deaths
  tripled on that build.
- Round 4, a tank with an abomination assigned never kites: worked on `4f95646ef` (kills while the
  holder kited 45/41 → 0/0, held-by-another-tank kills 57/60 → 9/15); abomination deaths overall
  unchanged, moved to loose ones and the tanks themselves.
- Round 5, worms before archmages; on heroic, ranged take zombies right after suppressers: heroic
  zombies worked on `a0320f695` (12.6/9.5/13.6 → 7.4/8.1/6.7 a pull); worms mixed (25N A, B and 25H
  A, B down, 25N C and 25H C up), their killers still untargeted.
- Round 6, bots dodge Gut Spray's cone and core; no totems in Dream State: unread.

**Ideas tried and rejected:** none yet.

**User answers in force:** two tanks at 10 and 25, never a third (plan decision 7); four healers at
25 unless a fifth is shown necessary, the four made to perform first, druids Innervating healers
(decision 8); one raid healer and three portal healers at 25, suppressers right after skeletons
(decision 10); worms before archmages (decision 25); on heroic, ranged kill zombies right after the
suppressers (decision 26). Done call: the loop's rule.

**Open questions:**

1. (Round 5) Abominations ahead of archmages? Recommended: yes, at both difficulties.
2. (Round 6) On normal, ranged on zombies right after worms, ahead of archmages? Recommended: yes.

**Watch:** tank healing with one raid healer: by every tank death on `4f95646ef`, raid-duty effective
healing in its last 15 s was a median 0.00-0.14 of its health, all healing 0.53-0.96. 25N archmage
and skeleton deaths, up since round 5 (melee 49 → 77, Volley 47 → 74, Lay Waste 58 → 71).

## Round 6 (traces on `a0320f695`)

**Read:** w133c reports `w133c-valithria-dreamwalker-25n-job2.md`, `-25h-job3.md` (30 valid pulls
each, but they list 29 and 24; regenerated with `raidtest.py report --head a0320f695 --pulls 1` for
all 30), w131's 60 on `4f95646ef` for the verdict. Over each build's 60 traces: deaths by mechanic
per composition, `--abominations`, `--lives`. On `a0320f695` also zombie target switches and their
cause (heal, taunt, targeting), the zombie kills' last 8 s, every Gut Spray application against the
abomination's target, distance and bearing, and Twisted Nightmares stacks at death, in-dream damage
against healing, and dreamers' casts by class.

**Deaths a pull by mechanic:**

- 25N A: abomination 9.3, Gut Spray 3.9, zombie 3.9, archmage melee 3.5, worm 3.4, Lay Waste 3.1,
  Volley 2.8; B: 11.7, zombie 4.8, worm 3.5, Gut Spray 3.4, archmage 1.9; C: 9.1, zombie 5.4, worm
  4.5, Gut Spray 3.5, Volley 3.0.
- 25H A: abomination 11.9, zombie 7.4, worm 4.2, Gut Spray 3.7, Twisted Nightmares 1.2; B: 11.2,
  zombie 8.1, worm 3.6, Gut Spray 2.7, Twisted Nightmares 1.9; C: 10.2, zombie 6.7, worm 6.3, Gut
  Spray 3.0, Twisted Nightmares 1.4.

**Previous fix (round 5): heroic zombies worked in every composition; worms mixed.**

- Heroic zombie melee a pull, `4f95646ef` → `a0320f695`: A 12.6 → 7.4, B 9.5 → 8.1, C 13.6 → 6.7;
  zombie life 29 → 16 s, killer age 28 → 19 s, targeted 13% → 24%, never-targeted killers 111 → 53.
- Worm melee a pull: 25N A 5.1 → 3.4, B 5.2 → 3.5, C 4.0 → 4.5; 25H A 5.2 → 4.2, B 7.0 → 3.6,
  C 4.9 → 6.3. Worm life 9 → 5 s (25N), 9 → 7 s (25H), but the killers are still never targeted
  (94 of 114, 122 of 141), 11 s old, a median 7 worms up; at the kills the bots' commonest pick was
  suppressers in 56/57 (25N/25H), skeletons in 35/49, worms in only 22/35. 25N worm deaths before
  4:00 53 → 55, 4:00-6:00 29 → 8.
- Costs, one build so no regression call: 25H abomination melee 8.6 → 11.1 a pull (held by none 186
  → 270, after both tanks' first deaths 150 → 214); 25N archmage melee 49 → 77, Volley 47 → 74, Lay
  Waste 58 → 71; 25H Acid Burst 5 → 10.

**Picked: Gut Spray (202), with Twisted Nightmares (47) as a small independent second.** Abominations
and 25N zombies rank above it but need a kill-order call (questions 1 and 2); worms already moved.

- Gut Spray: 1220 applications at 25N (tank 735, melee 361), 946 at 25H; cleanses work (nearly all
  off before 11 s). Deaths 25N melee 44, tank 25, ranged 25, heal 14; 25H melee 42, tank 29, ranged
  17, heal 6. Melee hit while not its target, 25N/25H: in its cone while on another add 208/173,
  within 2.2 yd on another add 68/47, within 2.2 yd while attacking it 60/60 (at its back ~1.2 yd
  out). A held abomination's spray hit bystanders in 110 of 735 casts at 25N (271 hit), 79 of 544 at
  25H (192); they were on that abomination 82/77, suppressers 67/37, archmages 43/45, skeletons 43/21.
- Root cause: nothing moved a non-tank out of it. `Danger` (`ValithriaHazards.cpp:96-112` on
  `a0320f695`) knew columns and bursts only, and the generic `SetBehindTargetAction`
  (`MovementActions.cpp:2906`) parks melee at max(distance, melee range / 2) less both reaches,
  1.2-1.5 yd from an abomination's centre, where the cone hits at any bearing (boundary radius at
  least 2 yd; engine pitfalls).
- Twisted Nightmares: all 47 on portal healers, 27 inside Dream State at 12-24 stacks, below the
  25-stack skip. Inside dreams the DoT dealt 14.5M against 14.6M healing received. Shaman portal
  healers cast 1263 times in dreams, 1063 of them totems (Flametongue 344, Mana Spring 289, Stoneskin
  251, Wrath of Air 189) against Riptide 42, Chain Heal 24, Healing Wave 22; deaths to it per
  portal-healer seat: shaman 20 of 29 (16 in a dream), priest 12 of 21, paladin 12 of 20, druid 3 of
  20. Root cause: the generic totem nodes keep firing in Dream State, where a flying shaman leaves its
  totems behind.

**Fix:**

- `ValithriaHazards.cpp`: a third danger, `spray` (boss doc, Duties: Spray dodge): within 2.75 yd
  of an abomination on someone else, or in its cone widened to 120°, a bot walks forced to the
  nearest of 4 collision-checked spots clear of every cone (140°) and core (3.25 yd): melee round
  their target in reach, off its front; ranged round themselves in spell reach; healers near her.
  Spots may lie past the 30 yd disc, as abominations sit 24-45 yd out. A human is never moved.
- `ValithriaMultipliers`: `icc valithria dream totems` zeroes every totem cast and Call of the
  Elements in Dream State.
- Reader `--spray` (not in `SUMMARY`), test added.

**Next window should show:** `vd.dodge spray` spans; melee bystander hits in `--spray` well under
341 (25N) and 296 (25H) over 30 pulls; Gut Spray deaths under 3.6 a pull at 25N and 3.1 at 25H,
melee's under 44 and 42; no damage cost: abomination lives (median 39 s 25N, 46 s 25H) and
abomination melee not up. No totem cast inside Dream State; Twisted Nightmares deaths under 47,
shamans' under 20.

**Questions for the user:**

1. **Abominations ahead of archmages** (round 5, still open). Abomination melee since rose to 11.1 a
   pull at 25H and stays 9-12 everywhere, most with no tank holding one; still recommended: ahead,
   at both difficulties.
2. **On normal, zombies ahead of archmages?** Zombie melee is 4.7 a pull at 25N and isn't a bot
   bug: zombies follow threat, so each changes victim ~6.6 times, mostly to a healer that healed (596
   switches) or a tank that taunted it off one (325); 97 of 141 victims had kited in their last 8 s,
   26 never did (it turned on them in reach). Heroic's ranged-on-zombies-third (decision 26) cut
   zombie melee there by over a third. Choice: at 25N and 10N ranged take zombies right after worms
   (skeleton, suppresser, worm, zombie, archmage, abomination; with question 1 also yes,
   abominations before archmages), or keep them last. Recommended: yes; the cost is archmages
   living longer, whose deaths already rose (archmage melee 77, Volley 74 over 30 pulls).

**Shared code:** none touched.
