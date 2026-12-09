# Polish log: Valithria Dreamwalker (25N, 25H)

Trace slug `valithria-dreamwalker`, raids `iccn` (25n) and `icch` (25h); scenario, comps and done
rule in the boss doc's `## Test runs`. Reader `tools/botobs/bosses/valithria_dreamwalker.py`
(`--summary` = `--health`, `--chase`, `--tanks`, the last each tank's death against the raid
healer; healers in `--mana`, suppressers in `--suppressers`, abomination kills against their tanks
in `--abominations`, add lives and their killers' age, targeting and adds ahead in `--lives`, Gut
Spray bystanders in `--spray`, damage dealers' live time per pick in `--adds`, each guide tactic
scored in `--guide`), tests `tools/botobs/tests/test_valithria_dreamwalker.py`. Mechanics and
decisions: `docs/raids/icecrown-citadel/valithria-dreamwalker.md`. Older rounds:
`history/valithria-dreamwalker.md`.

## State

**Fight model.** She starts at 50% and must be healed to 100%; adds spawn from the doors on decaying
timers, so the add count ramps until it outpaces the raid. Her healing comes almost wholly from the
portal healers: Emerald Vigor gives +10% healing and 200 mana every 3 s a stack, so they never run
dry and their heals on her grow fivefold by 5:00. Raid healers carry no Vigor, so the one raid
healer, healing her too, runs low late. Suppressers (−10% healing on her
each) and, late, piled-up skeletons stall her at 75-95%. On `6e62e1cd2` each bot tank held one
abomination where it met it, often 45-65 yd from her by a door, and face-tanked any zombie
meanwhile; damage dealers take abominations only under a tank and within 50 yd of her. Once a tank
dies, the loose abominations, worms and zombies cascade through the raid. Zombies follow threat: at
25N each changes victim ~6.6 times, mostly to a healer healing or a tank taunting, and one-shots a
caster it turns on in reach. Heroic zombies run 8 yd/s (normal 5) against a player's 7, so on
heroic the kite holds only while a snare does. Each dead abomination leaves 8 worms at 25 (70k
health at 25N, 112k at 25H), each biting a random player, 11-22 yd from her (quartiles of their
kills). On heroic, portal healers carry Twisted Nightmares stacks between waves (never 40 s apart),
and inside a dream the DoT matches all the healing they get.

**Compositions on `6e62e1cd2`** (10 pulls each; deaths a pull):

| | 25N | 25H |
|---|---|---|
| A | wipes 31-32 | wipes 31-33 |
| B | wipes 29-31 | wipes 29-31 |
| C | wipes 31-32 | wipes 30-32 |

25N: a median 8:25 (6:57-9:11); she peaked at 65-95%, 80% in 26 of 30; first tank death median A
8:05, B 7:01, C 7:41. 25H: a median 6:21 (4:37-8:16), peak 55-75%; first tank death A 5:29, B 5:04,
C 5:31.

**Open failures, ranked by deaths across the 60 pulls on `6e62e1cd2`:**

1. Worm melee, 356 (25N 173, 25H 183), the top killer before the first tank death at 25N (A 4.2, B
   4.6, C 4.0 a pull) and 25H A (5.4). Killers never targeted 149/173, 138/183, behind skeletons,
   suppressers and zombies in the order. Round 9 moved worms up; the guide round puts them last
   again, with area damage.
2. Abomination melee, 350 (143/207), ~93% after the first tank death. Picked in rounds 4, 7 and 8:
   r4 and r7 held for their targets, r8 failed, so a failing fourth pick is stuck. First tank
   deaths by blow: 25N Gut Spray 10 of 30, abomination 7, zombie 5; 25H abomination 12, worm 5,
   Gut Spray 5.
3. Zombie melee, 309 (91/218); 25H 7.0-7.5 a pull, about half before the first tank death.
   Picked in rounds 1, 5 and 7: r1 failed, r5 and r7 held for their targets, so a failing fourth
   pick is stuck.
4. Frostbolt Volley 236 (151/85), archmage melee 201 (156/45), 25N Lay Waste 84: archmages last
   then, third since the guide round.
5. Gut Spray 94 (40/54); 25H Twisted Nightmares 63, up from 43.

**Fixes in place:**

- Round 1, snare election and kite reach (zombies): failed on `6fb528b18` and `3a80eba9f`.
- Round 2, Innervate on the driest non-portal healer, raid healers heal her unless a tank is under 85%
  or anyone else under 65%: worked on mana on `3a80eba9f`, her 80% mark unmoved.
- Round 3, one raid healer, the rest on portals; suppressers right after skeletons: worked on
  `d98c29b4a` (fewer channelling, life 17 s from 23); her 60% and 70% marks unmoved; worm deaths
  tripled on that build.
- Round 4, a tank with an abomination assigned never kites: worked on `4f95646ef` (kills while the
  holder kited 45/41 → 0/0, held-by-another-tank kills 57/60 → 9/15); abomination deaths overall
  unchanged, moved to loose ones and the tanks themselves.
- Round 5, worms before archmages; on heroic, ranged take zombies right after suppressers: heroic
  zombies worked on `a0320f695` (12.6/9.5/13.6 → 7.4/8.1/6.7 a pull); worms mixed, their killers
  still untargeted. Its order is replaced by the guide round's.
- Round 6, bots dodge Gut Spray's cone and core; no totems in Dream State: worked on `ba0a7ffd7`
  (Gut Spray 25N 3.6 → 2.5, 25H 3.1 → 2.6 a pull; melee bystander hits 341/296 → 189/227; no totem
  in 175 shaman dreams, shamans' Twisted Nightmares deaths 20 → 10); 25H melee spray deaths and
  Twisted Nightmares overall (47 → 50) unchanged.
- Round 7, kill order skeleton, suppresser, zombie (ranged), worm, abomination (held), archmage:
  worked on `42a171ef9` (abomination melee 286/351 → 144/205, held by none 238/278 → 95/127; 25N
  zombie melee 150 → 67); worms 95/117 → 169/158, Volley 52/25 → 136/118 and archmage melee 63/22
  → 132/65 rose. Its order is replaced by the guide round's.
- Round 9, kill order skeleton, worm, suppresser, zombie, abomination, archmage (decision 53):
  never pulled, replaced by the guide round's.
- Round guide, the video guide folded in: kill order skeleton, suppresser, archmage, zombie
  (ranged), abomination (held) with worms; halves with own-side picks; tank stands 18 yd out;
  abominations to their half's tank; a disc priest raid healer standing under her; no heroic stack
  cap; hunters Distracting Shot zombies, tanks no longer taunt them; suppressers snared, Avenger's
  Shield too; Amplify Magic on her; Crusader Aura in dreams: unread.

**Ideas tried and rejected:**

- Round 8's raid healer walk to a far tank: failed on `6e62e1cd2` (its healing on those tanks a
  median 3.1k/1.1k against 13.0k/12.2k within reach), removed in the guide round for the stand under
  her.
- The heroic 25-stack portal skip (from before the loop): removed in the guide round, the guide
  keeping stacks up every wave; Twisted Nightmares deaths are the cost to watch.

**User answers in force:** two tanks at 10 and 25 (plan decision 7); five healers at 25, two at 10
(decision 61), druids Innervating healers (decision 8); one raid healer, the rest on portals
(decision 10); the video guides' tactics, kill order skeleton, suppresser, archmage, zombie,
abomination and worms, zombies ranged only (decision 62, replacing decision 53, itself replacing
the orders of decisions 10, 25, 31 and 37); a change runs everywhere unless its mechanic is
heroic-only or a window shows normal loses by it (decision 30). Done call: the loop's rule; after
the guide window, no polish round until the user says (decision 62).

**Open questions:**

1. The video parks a tenacity hunter pet inside her and has the holy paladins Beacon her and Holy
   Light the pet, for the pet's healing-taken talent. Unverified on this core and optional in the
   video, and it needs pet placement and a heal target no bot picks today. Recommended: skip it.

**Watch:** the guide round's costs: worms last again (worm melee 173/183 on `6e62e1cd2`), archmages
third (Volley 151/85, archmage melee 156/45), Twisted Nightmares with no stack cap (63), suppressers
channelling (`--guide` 1.05-1.36 mean), zombies on hunters, and tanks held at their stands against
abomination and Gut Spray deaths. The raid healer at the first tank death: under 5% mana at 7 of 23
(25N) and 12 of 23 (25H) on `6e62e1cd2`. Decision 30: 25N clean kills 2 → 0 on `6e62e1cd2`, one
build.

## Round guide (no window; video guide folded in on top of `af3983128`)

**Read:** `_guides/text/valithria-dreamwalker.video.md` with its sheet map
(`img/sheet/valithria-dreamwalker/positions.png`) and the guide review's Valithria section; the boss
doc; the core script for suppressers (passive, channel only standing in her melee reach), zombies
(Acid Burst interruptible, stun immune) and Crusader Aura's flight speed (`Unit::UpdateSpeed`).
Baseline `--guide` on `631_293_…1796728193`, `631_294_…1796728206` (25N) and `631_357_…1796728696`,
`631_358_…1796728699` (25H), all wipes on `6e62e1cd2`.

**Tactics changed:**

- Kill order skeleton 0, suppresser 1, archmage 2, zombie 3, abomination and worm 4 (`TierOf`).
- Halves (`ValithriaSides.cpp`, `vd.side`): bot tanks and damage dealers split by kind, then class,
  kept once set; each add's half is its first-seen y against hers. The resolver ranks (kind, other
  half, distance to her) and keeps the current pick while its kind and half match the best.
- Tank stands at her ±18 yd in y (`icc valithria tank stand`, `vd.stand`): walked to while holding
  the abomination or idle, once 6 yd off, unless dreaming, kiting or in a hazard. Abominations go
  to a free tank of their half first.
- Raid healer: a discipline priest first in the split; stands 5 yd from her toward the entrance
  (`icc valithria raid stand`), its generic reach heal blocked; it no longer walks to far tanks.
- Portal healers take every wave on heroic too (stack cap removed).
- Zombies: a bot hunter Distracting Shots each zombie chasing a non-hunter (`icc valithria distract`,
  `vd.distract`); `GetVdTankTaunt` no longer taunts zombies.
- Snares cover suppressers still walking in, one unit per bot, Avenger's Shield on suppressers only.
- Amplify Magic on her by the lowest-guid able mage (`icc valithria amplify`).
- Crusader Aura for a paladin dreamer (`icc valithria dream aura`), its other auras and the ICC
  resistance-aura raise held while it dreams.

**Answers replaced:** plan decision 53 (kill order), which had replaced 10's suppresser clause, 25,
31 and 37. Decision 10's one raid healer stays, the guide agreeing.

**Dead code removed:** `HurtTankOutOfReach` and `GetVdTankToReach` (round 8's walk) and the heal
action's walk to a tank; `NightmareStacks` and `VD_NIGHTMARE_STACK_CAP`; `GetVdTankTaunt`'s zombie
branch; `GetVdZombieToSnare` became `GetVdSnareTarget` for both kinds. Coverage over the newest
traces showed no dead node.

**Baseline `--guide` on `6e62e1cd2`** (25N 293, 294; 25H 357, 358):

| Line | 25N | 25H | Threshold |
|---|---|---|---|
| kill order | 68%, 70% | 58%, 66% | 75%+ |
| skeleton life | 10.3, 11.5 s | 9.7, 11.0 s | 20 s or less |
| suppressers on her | 1.36, 1.19 | 1.07, 1.05 | 0.5 or less |
| halves, own half, tank stand, abomination half | n/a | n/a | traced from this round |
| raid healer stand | 21.1, 20.0 yd | 24.2, 20.9 yd | 6 yd or less |
| raid healer reach | 91%, 82% | 85%, 97% | 90%+ |
| raid healer disc | pass | pass | Penance caster |
| stacks kept | 1, 1 lapse (peaks 48, 49) | 0, 1 (peaks 25, 20) | 0 lapses |
| hunters on zombies | 9%, 10%; 8, 5 taunts | 12%, 5%; 4, 5 taunts | 50%+, 0 taunts |
| amplify magic | never | never | by 1:00 |
| dream aura | n/a, 0 of 9 | n/a, 0 of 4 | 80%+ |
| suppressers slowed | 4%, 7% | 5%, 7% | 50%+ |

**Next window's `--guide` should show:** every line at its threshold. Most telling: `halves` PASS
with `own half` 80%+, `tank stand` 8 yd or less, `raid healer stand` 6 yd or less with reach 90%+,
`hunters on zombies` 50%+ with 0 taunts, `amplify magic` PASS, `dream aura` 80%+, `suppressers
slowed` 50%+ and `suppressers on her` down from 1.05-1.36. Deaths to watch against `6e62e1cd2`:
worm melee (173/183), Volley and archmage melee (151+156 / 85+45), zombie melee (91/218), Twisted
Nightmares (63).

**Navprobe before the merge:** west tank stand (4203.65, 2501.89, 364.87), east tank stand (4203.65,
2465.89, 364.87), raid healer stand (4208.65, 2483.89, 364.87).

**Questions for the user:** the hunter pet Beacon trick, in State.

**Shared code:** none in `src`; `docs/raids/icecrown-citadel/README.md` lists the new nodes, `vd.side`
and the hunters' zombie job.
