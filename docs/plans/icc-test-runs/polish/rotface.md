# Polish log: Rotface (25N, 25H)

Trace slug `rotface`, raids `iccn` (25n) and `icch` (25h), DC scenario
`icc-rotface`: the lower spire set done (Marrowgar, Deathwhisper, Gunship,
Saurfang), dropped north of his door at (4445.7, 3095, 360.39); DC engages him
on the main tank; Precious is left alive; the ICC zone buff is off. Comps: 25 2
tanks, 4 healers; 10 2 tanks, 2 healers. Tanks: A prot paladin holds, blood
DK kites; B prot warrior holds, bear kites; C prot paladin holds, bear kites.
Reader `tools/botobs/bosses/rotface.py` (`--summary` is `--births` and
`--vilegas`; `--grabs` judges r3), tests in
`tools/botobs/tests/test_rotface.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/rotface.md`. Older rounds:
`history/rotface.md`.

## State

**Fight model.** The main tank holds him at his spawn; the kiter (the other
tank) waits at the ooze spot, picks up each Big Ooze and kites it on the 36 yd
ring. Mutated Infection every 14 s (6 s by 6:00) puts a Little Ooze on its
victim once cured; carriers walk to the Big Ooze and are cured there, and two
Little Oozes merging make a new Big Ooze. That ooze is born on one of the two
carriers and swings at once at the nearest player, 37-50k at 25H: usually the
carrier just cured. A flood every 25 s covers a quadrant, 4-5 of the 13 outer
slots. A Big Ooze at 5 stacks explodes: every player and pet is marked, and
everyone dodges off the marks and waits until the last lands, 6-12 s. 25H adds
Vile Gas every ~20 s: Putricide picks among players more than 14.5 yd from
Rotface while 8 stand there, else anyone; the hit set (8 yd round the victim)
is fixed at the cast and lands 3-4 s later; gas and its carriers' pulses
confuse, and a confused main tank loses his hold, so he swings 46-51k at the
next on threat. A Big Ooze off the kiter swings 54k at whoever holds it, and at
him it puts its aura on the melee pile and pushes the slots inward. What kills
25H raids on `0f8518b8e`: B's Big Oozes taken off the kiter (his warrior's
snare taunts and spread DoTs), then his tank dying under one and his melee
through the raid; C's spread DoTs; the opening swing everywhere; Vile Gas
casts finding too few beyond his pick range. At 25N the opening swing.

**Compositions on `0f8518b8e`** (10 pulls per design): 25N clean A 10, B 9,
C 10, all kills: meets the done rule. 25H clean A 9, B 2, C 7; 3 wipes (all
B), 254 deaths: A 37, B 157, C 60 (`fbd076c73`: A 5, B 1, C 2, 7 wipes, 444).

**Open failures, ranked** (25H deaths over 30 pulls on `0f8518b8e`):

1. Big Oozes off the kiter: B his melee 49 (32 after his tank died), later
   Big Ooze melee B 20, C 15, Radiating Ooze B 10. Fix in r3.
2. A new Big Ooze's opening swing, 25H 61 (A 16, B 23, C 22), 25N 37.
   Shields (r2) halved it; no stand answers it.
3. Vile Gas short casts, 25 casts, 24 deaths (B 14 casts, C 5): icch24
   4:26.6 reshuffled every slot, healers and ranged inside, 7 beyond, 10 hit.
   Not yet root-caused across pulls.
4. Unstable Ooze Explosion 19 (B 14: icch23 9, icch5 5). Not examined.
5. His first swings at 0:01 on melee or a healer (6 pulls): DC engages from
   27 yd. Generic, not picked.

**Fixes in place:**

- r1: heroic outer-slot holders keep out of his pick range in dodges (`out`)
  and slot walks. Holds, partial (`fbd076c73`).
- r2: heroic healers and ranged return to their own ring once it has room;
  healers own the outer ring at 3+ healers. Holds on `0f8518b8e`: short casts
  outside explosions 72 to 25 (A 24 to 6, B 24 to 14, C 24 to 5), deaths after
  them 80 to 24.
- r2: heroic melee and his tank dodge inside his pick range (`in`). Holds:
  melee beyond it 2 s after the marks 393/791 to 89/814; melee victims under
  marks 24 casts, 60 deaths to 9, 3.
- r2: the two players of a merge that makes a new Big Ooze shield first
  (`rf.shield`). Holds, partial: opening-swing deaths 25H 116 to 61, 25N 58 to
  37; a shield beside 79 of 146 births (25H), 48 of 94 (25N).
- r3: no debuffs on other attackers and no snare-target Taunt, Heroic Throw or
  Shockwave while he is live (`icc rotface ooze grabs`). Pending.

**Tried and rejected:**

- Stepping out of the gas after the cast: the hit set is fixed at the cast;
  321 of 327 players within 8 yd of the victim at the cast were hit, almost
  none beyond.
- Any stand against the opening swing: the Big Ooze is born on a carrier, so
  a carrier is 0-2 yd from it whatever the kiter does (kiter 2-16 yd off on
  icch5's five births).

**User answers in force:** the ICC decisions in `icc-test-runs.PLAN.md`: zone
buff off; two tanks for every boss, no third; four healers at 25 unless a fifth
is shown necessary; the loop runs without asking; 16, the two players of a
merge that makes a new Big Ooze take a physical immunity (own, else a paladin
bot's Hand of Protection, else none); 17, heroic healers to the outer ring
while early Vile Gas still lands on melee or tanks. Done call: 8 of 10 clean
per roster design at 25N and at 25H, then the 10N and 10H checks; 25N met on
`e01f91cf8`, `fbd076c73` and `0f8518b8e`, 25H not.

**Open questions:** none.

## Round 3 (build `0f8518b8e`)

Read: `w130-rotface-25n-job9.md`, `w130-rotface-25h-job10.md`; all 30 25H
traces (`631_262`-`631_300`) and the 30 25N (`631_218`-`631_267`) by scratch
scans: deaths by cause per composition, his target while his tank lived, how
his tank got confused, Big Ooze holders over time, each switch off the kiter
with the casts behind it, the kiter's casts while towing, casts on Big Oozes
by everyone else mapped to the action that fired them; postmortem of icch11
`631_273`, icch2 `631_287`, icch20 `631_266`, icch26 `631_292`, icch27
`631_275`. Then the new `--grabs` on `631_292`, `631_275`, `631_295`.

Deaths by mechanic (report): 25N Big Ooze melee 46 (37 opening swings), his
melee 3, explosion 2, Radiating Ooze 1. 25H Big Ooze melee 102 (61 opening),
his melee 56, Vile Gas 50, explosion 19, Radiating Ooze 13, flood 5. By
composition: A 37 (opening 16, gas 7, his melee 5); B 157 (his melee 49, gas
30, opening 25, later Big Ooze melee 20, explosion 14, Radiating 10); C 60
(opening 22, later Big Ooze melee 15, gas 13).

**Verdict on r2** per composition, as in State: ring return and healers out
hold (short casts A 6, B 14, C 5; deaths 0, 15, 9); the `in` dodge holds
(melee beyond his pick range 2 s after the marks A 43/267, B 32/256, C
14/291); shields hold, partial (opening deaths A 16, B 23, C 22 at 25H; 10,
13, 14 at 25N). `--spread` ranged on inner slots rose 23.8k to 31.8k s,
expected with healers on the outer ring.

**Picked: Big Oozes off the kiter**, two sources, both small.

Big Ooze time on the kiter A 93%, B 77%, C 75% (25N 96, 90, 90); on his tank B
395 s, A 13, C 30; on ranged A 204, B 443, C 923 s.

Root cause 1, B: his tank is a warrior. `TankWarriorStrategy.cpp:225-231`
fires `heroic throw on snare target` (falls back to `taunt on snare target`)
at `ACTION_INTERRUPT`, and `GenericWarriorStrategy.cpp:68` `shockwave on snare
target`; `SnareTargetValue.cpp:12-58` takes any attacker in spell range moving
after a non-tank, here every ooze. `icc rotface kiter taunts` blocks the
kiter only. His tank cast Taunt on Big Oozes 79 times in 10 B pulls; each
then stood at him. icch11 `631_273`: ooze born 2:10.712, `taunt on snare
target` 2:11.300 and 2:21.806, on him 2:11-2:44 while the bear sat in
`pickup` 2:10.951-2:45.653; his tank died 2:44.081 (two ooze swings 50k, his
melee 54k), then 19 to his melee, wipe. icch2 `631_287` 0:51.295: the ooze 4
yd from him on his tank, slots squeezed, 7 beyond his pick range, gas hit 12,
6 died. Ooze time on his tank per B pull: 98 s (icch20, wipe), 95, 53 (wipe),
42, 36, 33 (wipe), 17, 12, 10 (clean), 2 (clean).

Root cause 2, B and C: DoT spreaders, `<dot> on attacker`
(`CastDebuffSpellOnAttackerAction`, Family::DebuffOnAttacker, outside
`icc rotface targeting`'s families): 2.6k casts on Big Oozes over 30 pulls
(corruption, unstable affliction, curse of agony, immolate, serpent sting,
shadow word: pain, vampiric touch, living bomb). A bear's ranged threat while
towing is Faerie Fire (Feral), 188 casts in 2299 s (C); a Death Knight's Icy
Touch 314 and Death Coil 102 in 1912 s (A). Switches off the kiter past the
opening swing in C: 81 to ranged, warlocks 42, priests 26, mostly with their
DoTs in the 8 s before; icch27 `631_275` 2:40-3:55 the shadow priest took the
ooze four times right after Misery, Shadow Word: Pain, Vampiric Touch. Later
Big Ooze melee deaths on a warlock or priest who had dotted that ooze: B 6,
C 9.

Classified a bug: the resolver (`RotfaceTargets.cpp:41-64`) gives everyone
but the kiter him, and only the kiter's duty takes an ooze.

**Fix** (`RotfaceDefinition.cpp:67-68`, every difficulty, 10 and 25): rule
`icc rotface ooze grabs`, all roles while he is live, blocks
Family::DebuffOnAttacker and `taunt on snare target`, `heroic throw on snare
target`, `shockwave on snare target`. The single-target DoTs stay on him. A has
no warrior and only loses DoTs on oozes. Reader: `--grabs` (time by holder,
each switch off the kiter with the casts behind it, casts on Big Oozes by
others), tests. Shared code: none.

Not picked: Starfall's stars still reach oozes 30 yd out (A, B balance
druid, 24 s of B's ooze time); healers' wand and Judgement on oozes (B
holy paladin 160 s, mostly no cast before the switch).

**Next window should show:** `--grabs` Big Oozes on the kiter near 93% in B
and C at 25H (77%, 75%) and 25N (90%, 90%), on his tank near 0 (395 s),
no DoT or Taunt casts on them (2.6k, 79), `icc rotface ooze grabs` vetoes;
25H later Big Ooze melee (B 20, C 15) and Radiating Ooze (B 10) down, no B
wipe opened by his tank dying under an ooze; A and 25N at least as on
`0f8518b8e`.
