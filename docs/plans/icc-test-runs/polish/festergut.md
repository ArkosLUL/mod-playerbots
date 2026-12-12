# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics), tests in
`tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
`docs/raids/icecrown-citadel/festergut.md`. Older rounds:
[history/festergut.md](history/festergut.md).

## State

**Fight model.** Berserk at 5:00 on every difficulty; once it lands his
Gaseous Blight kills the raid within seconds. His health: 25N 52.57M, 25H
67.98M, so 25H needs about 227k raid damage a second from the pull (25N kills
at a median 4:15-4:19). Inhale Blight every 34 s from 25-30 s; 3 Inhaled
Blight from about 1:38 to the Pungent Blight at 2:08-2:12, and 3:54 to
4:24-4:28. Spore windows of 12 s every 40-45 s from about 0:20 (7 a pull, a
quarter of the fight). DC engages him from 42 yd, so he walks toward the door
and the holder drags him back. At 25H his swing (42k on plate DPS) kills a
damage dealer outright, and at 3 Inhaled Blight takes a tank from 70% to dead
in about 1.2 s. He aggroes a level 80 within 23 yd: slots 1-7 (18 yd) lie
inside, 8-18 (28.5 yd) outside.

At the engage DC's tank has no threat: his zone-wide combat puts everyone on
his list at 0, so the first threat source takes him: a pet's hit, a healer's
proc at 0.2 s, a druid tank's bear form at 0.02 s, or a passive pet's buff
autocast (Furious Howl, Rabid: PetAI casts positive spells in combat whatever
its stance, 21-143 ms in). A paladin tank 42 yd off has no threat until a
hunter's Misdirection carries some, 0.45-1.75 s in.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
then Inoculated, while the far stacks walk back to their slots, healing
nothing. The 8 s after a burst are 17% of a 25H pull; the bot healers land
about 37k a second there against 27k elsewhere. Vile Gas waits only 20 s from
the spore cast (`boss_festergut.cpp:222`), so it can come 8 s after the burst
or 0.3 s before the next wave. Its victim is disoriented 6 s, wandering up to
2.8 yd, and pulses 8 yd round itself every 2 s; each player hit pulses too.

At 10 his health is 12.24M (10N, kills at 3:05-3:38) and 17.77M (10H, about
59k raid damage a second; kills at 4:13-5:04). The swap at 9 Gastric Bloat
lands at about 2:20-2:30, so the second tank holds him through the second
cycle (2 Inhaled Blight about 3:18, 3 about 3:55). At 2 stacks his swing takes
17-26k off a 51-62k tank every 1.3 s: 3-5 s without a heal kills it. Both 10
healers stand in the one far stack.

His reach grows 20% a stack, and two things scale with it. Vile Gas takes a
random player past 14.5, 16.1, 17.7, 19.3 yd from his centre at 0-3 stacks
once 8 (25) or 3 (10) stand there, else anyone. His chase starts once the
holder is past both reaches plus 0.5 (10 yd, 14.8 at 3 stacks); he runs 11
yd/s to a tank's 7, so he gains 0.57 yd for each yard the holder walks past
that, and stops only at a 400 ms recheck that finds the holder still.

Dual spec: `spell id` resolves a spell of a bot's inactive spec, while
`CanCastSpell` (`Player::HasSpell`) refuses it, so a ready check on `spell
id` alone passes a spell the bot can't cast.

What kills 25H raids: the berserk. With a fifth healer for a damage dealer at
25 (DC `f291be0`, decision 61) A and B fall 0.3-1.4% of his health short at
5:00 on `2ecfc013c`; up to `f6aff54e5` the melee wore Giant Slayer, which does
nothing in ICC (replaced in `802b91e8b`). A warlock channelling Ritual of Souls
into the fight (about 26 of 60 pulls on `2ecfc013c`, to about 8.5 s) costs
damage too. 10H on `f89dd28f9` loses little: tanks at 3 stacks at 4:10-4:13 in
two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N on `2ecfc013c`: clean A 10, B 10, C 10, 30 kills, one death (a healer to
  his melee at 0:01).
- 25H on `2ecfc013c`: clean A 5, B 5, C 9; kills A 6, B 7, C 10 (clean 1, 6, 7
  of 28 on `f6aff54e5`; 1, 1, 5 on `f094c7a60`; 2, 1, 8 on `f1cd37a61`; 8, 6,
  10 on `f89dd28f9`; 10, 8, 8 on `98994c87b`).
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `2ecfc013c` (60
pulls, r9 reader):

1. Opening spots 12 (25N 2, 25H 10): 11 a warlock channelling Ritual of Souls
   off its slot, fixed r9; icch24 walked out 3.6 s before the engage, icch30's
   first swing took a healer: untraced.
2. Vile Gas spread 9 (25H): 6 a cast 0.3-1.8 s before the seventh wave whose
   victim walked into its stack, 3 a slot-5 healer waiting off its goo-fouled
   slot 3.3-6.5 yd from the victim: fixed r9.
3. Inoculated 7 (25H, the second Pungent Blight, 15-24 of 25): stand walks
   refused up to 4.5 s after a redirect or a Killing Spree, a one-tick re-deal
   at the burst: fixed r9.
4. Covers 6: Divine Sacrifice lost to the global cooldown, fixed r9.
5. Tank buttons 2 (icch13, icch28: 59%, 70%): a death knight holder spent
   Icebound Fortitude on its health at 3:25; by design, a Known gap.

Lust, stack points, swap, externals, Hand of Sacrifice, raid heal and Nitro
pass in every pull.

Then deaths: 25H at the berserk (Gaseous Blight 263 in 13 pulls, his melee 18,
Gastric Bloat 8, Blighted Spores 7); 25H tanks within 8 s of a spore burst
(decision 58, not built); 10H tanks at 3 Inhaled Blight; a paladin holder
keeping Divine Protection for 3 can fall under 25%, where its class nodes cast
Lay on Hands or Divine Shield and the bubble hands him on.

**Fixes in place**

- r1: ICC opener on him (damage held until a tank held him 2 s), brake for
  damage dealers at 100% of the holder's threat in his melee range, 120% out,
  release 10 under. Kept: one rip in 30 25H pulls on `0f8518b8e`, one at 10H
  on `42a171ef9` (a spree already running).
- r2: drag spot latched as it begins, ended once he stops within 2.5 yd or
  stops; a tank's last ready button kept for 3 Inhaled Blight, spent there
  under 70% (a button in 48 of 60 25H stretches on `0f8518b8e`).
- r2 (decisions 15, 19): spore halves at 25; hunter and rogue redirects on the
  holder or the taker. Worked: 1166 of 1220 casts, three stacks a window.
- r3: drag spot short of his chase stop by his overshoot. Worked at 25H: drags
  from 0:30 82 on `0f8518b8e`, 16-17 since.
- r3: ranged take slots 11-18 first, then 4-7. Worked: 25H Vile Gas on a
  player inside at 3 stacks 22 of 53, then 0-2.
- r4: far anchors back on their first spot between waves when clear. Worked at
  10H; neutral at 25H.
- guide (decision 62): planted healers, a priest external at 3 Inhaled Blight,
  Pungent Blight's cover on the raw hit with a shadow Aura Mastery paladin.
- r6 (decisions 72, 104, 114): opening spots, Hand of Sacrifice with HoTs on
  its paladin, Nitro Boosts past 15 yd. Spots held in 55 of 62 pulls; Nitro in
  every pull (20-35 uses).
- r7: pets passive until a tank held him 2 s (cap 5 s); a bot tank's stance or
  bear form above the stand walk; Vile Gas neighbours step 12 yd clear of the
  victim's spot; the Hand probe. Worked on `f6aff54e5`: lust 47 of 47, no 25N
  death, B's openings clean, no neighbour hit by the victim's wander.
- r8: external pick spec-aware; pet buff autocasts held with the pets; Vile
  Gas step inside a wave when it can rejoin; the planted healer last as a spare
  carrier. Worked on `2ecfc013c` in all three designs: Hand misses 21 to 0,
  tank buttons 18 to 2, externals 9 to 0, stack points 6 to 0, no pet first.
- r9: opening waits on a Ritual of Souls portal, then holds and breaks rituals;
  a global cooldown cover's holder casts nothing else; walks redirect at once
  and re-issue a stall; the deal kept through the burst; Killing Spree held
  on a stack; Vile Gas caught at its cast, its victim keeping its slot; a goo
  wait spreads off members and held stands. Untested.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat (they passed 110% at 4-23 s on 25H), so a 90% cap throttles them all
  fight in a race decided by 0-3%.
- A fixed threat headroom on the brake for the opening: damage dealers would
  idle until the tank's slow opening threat cleared it, about 1-2% of the
  fight's damage.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); changing that is shared code for every raid.
- Loosening the r1 brake to win its 0.1-0.9% back: the rips it stopped killed
  7 damage dealers in 4 of 30 pulls.
- The drag to his full chase stop (r2): he walks on 0.57 d + 2 yd past his
  spawn and the next drag starts the other way.
- Ranged on 4 and 5 first for the nearer spore anchors: at 3 stacks only 7
  then stand past Vile Gas's range.
- Healers healing on the walk (r4): "set facing" and the healthstone use take
  a walking healer's tick first; both need blocking first.
- Spending the last button at 2 stacks under 40% (r5): of B's warrior holders
  keeping it there, 7 died at 2; of the 25 that reached 3, 7 died there.
- Beacon, Earth Shield and Sacred Shield on the holder (r5): they follow the
  main tank flag, yet the second holder gets the first's bot healing.
- Parry haste from melee in front (r5): 0.383 hits a second with 0-1 melee in
  front, 0.394 with 7 or more.
- A tank button timed to each burst (r5): at 3 stacks 11 of 50 holders with
  one up died against 18 of 129 without.
- Far stacks staying put after the burst (r5): Vile Gas can come 8 s later.
- The guide's Aura Mastery on spore bursts too (decision 98): its 2 min
  cooldown fits only the two Pungent Blights, 2:16 apart.
- Nitro Boosts on the holder's drag (r6): the drag's aim assumes a 7 yd/s tank.
- The Vile Gas victim stepping away (r7): it is disoriented and can't walk.
  Slots 14.5 yd apart: a new layout and probe for a 6 s problem.
- Holding pet buffs before the engage (r8): the hold node runs in the fight
  only, and a restore outside it has nothing to fire it; the fight hold came
  first in 47 of 47 pulls.
- ToC's staging ritual guard, no Ritual of Souls at all (r9): two helpers
  finish one within 0.6 s when the opening lets them walk.
- Leading the shared cover window by a global cooldown (r9): it moves every
  raid's covers; the hold is Festergut's.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); every difficulty and size unless the
mechanic is heroic only (30); two far spore groups at 25 (15); redirects on
cooldown on the holder or the tank taking him over (19); the holy paladin and
discipline priest heal the holder first after each burst and at 2-3 Inhaled
Blight under 50% (58, not built); the video guide folded in (62); the swap at 9
and personals only under 25% (71); a paladin's Hand of Sacrifice at 3 Inhaled
Blight with HoTs on it (72); opening spots outside his aggro range (104); Nitro
Boosts where a run decides a death (114); every mechanic executed in every
pull, not in some or half (r7, 25N's misses fixed too, 131). No done call yet.

**Open questions:** none.

## Round 9 (build `2ecfc013c`, the enchant fix in)

**Read:** `w148b-festergut-25n-job3.md` and `w148b-festergut-25h-job4.md`, 60
valid pulls; `--guide` on all 60 with the r8 and r9 readers; `--defensives` on
icch13; scratch scans of `icc festergut stand` move refusals, ritual channels
and their helpers, the cover holders' actions, each multi-hit Vile Gas's
victims and stands at cast and hit.

**Deaths:** 25N iccn19 a healer to his melee at 0:01. 25H: wipes icch1, 4, 13,
14, 19, 20, 29 at the berserk 0.3-1.4% short; Gaseous Blight 263 in 13 pulls
at 5:01-5:03, his melee 18, Gastric Bloat 8, Blighted Spores 7.

**r8 verdict:** worked in A, B and C (see Fixes in place); Vile Gas spread 14
to 9, its stack cases now at the seventh wave; Inoculated 4 to 7, covers 4 to
6, by causes below.

**Failures:**

1. Opening (11 of 12): the slot-13 warlock channelled Ritual of Souls from
   about -28 s to +8.5 s off its slot. `join ritual of souls` and `use
   soulwell` are movement actions, held by `icc festergut opening still` and
   `stand hold` once `openingReady` flips, so no helper clicked, and `WalkTo`
   refuses while casting. Passing pulls: two helpers clicked at -29.7 and
   -29.4 s, before the opening. Casts at -16, -11 and -7 s came inside it.
2. Vile Gas (9): icch11 4:48.8 on Ichlao (slot 14), stand at the hit `far2`, 6
   hit; icch22 4:51.5 5, icch30 4:46.6 6, icch28 4:44.6 4, icch19 4:49.6 5,
   icch25 4:51.5 3: the victim on its slot at the cast, in its stack 3.5 s
   later (69248 and the pulses go round where it stands at the landing). icch3
   0:43, icch14 4:16, icch25 0:44: the slot-5 healer 3.3-6.5 yd from a
   slot-12 or slot-7 victim, waiting where a goo dodge left it
   (`GetFgStandWalk` false while its stand is under goo). icch27 4:14.8, 10
   on the leg: the quota short while far players walked back (3).
3. Inoculated (7): icch27 wave 4, the close carrier rogue Killing Spree'd 8.9
   yd off at 2:38.9 and its walk back was refused `dup` (`IsDuplicateMove`, 5
   s) to the 2:42.74 burst; 6 close members missed it. `WalkTo` stamped
   `walkIssuedMs` on refused moves, so its 500 ms stall clear never fired.
   Icidaq walked to the wrong anchor after a burst: a one-tick re-deal as the
   spores expired one by one (`UpdateDeal`), then the right walk refused
   `wait` (`IsWaitingForLastMove`, same priority inside the first walk's
   delay) about 4.5 s; every engage's holder drag is refused about 4.5 s too.
4. Covers (6): iccn18 Icnsaa Hammer of the Righteous 2:12.777, the cover
   FAILED 2:12.965 on the global cooldown, landing 2:14.41, next tick 2:14.44;
   icch19 Ichtaa the same at 4:29.3-4:31.0; all 6 a spell within 0.25 s before
   the 1.5 s window. Aura Mastery is off the cooldown, cast in all.
5. Tank buttons (2): icch13's death knight cast Icebound Fortitude at 3:25 on
   its health, leaving Vampiric Blood for the 3:53 stretch.

**Fix:**

- `UpdateOpeningReady` waits up to 10 s (`FG_RITUAL_WAIT_MS`) while a group
  warlock's portal stands; `icc festergut ritual hold` blocks `ritual of souls`
  once the opening is ready (`IsFgOpeningReady`); `WalkTo` breaks a Ritual of
  Souls channel pinning it.
- `icc festergut pungent cover gcd` blocks `Family::Spell` for a bot holding
  an uncast global cooldown cover (`IsFgPungentCoverPending`, shared
  `RaidCoverDealt`).
- `WalkTo` stamps only issued moves, and clears the last movement on a stall
  or a new spot mid-walk.
- `UpdateDeal` keeps the deal while carriers only drop out under the same
  holder at the burst, the rest within 1 s of theirs (`OnlyCarriersLeft`,
  `SporesRunningOut`); a death before it deals again.
- `icc festergut stack spree` holds `killing spree` on a spore stand
  (`IsFgInSporeStack`).
- `FestergutScripts.cpp` hooks the Vile Gas cast (`NoteFgVileGasCast`);
  `UpdateGasClouds` adds its victim at its cast spot for 2.5 s; `DesiredStand`
  gives a gassed bot that carries no spore its slot, not a spore stand.
- `GetFgGooWait`: a ranged bot whose stand is under goo, standing within 8 yd
  of a member or held stand, walks to the spread dodge spot, which now keeps
  8.5 yd from held stands too (`SpreadFrom`).

**Reader:** Inoculated's three due drop by one per burst under 6 s before the
landing (iccn9 read 0 of 25, now 24 of 25 at 2); tested.

**Shared code:** `RaidDefensive` (`RaidCoverDealt`, a read), `ICCScripts.cpp`
(registers `AddSC_IccFestergutBotScripts`). Read only: `MovementAction` gates,
`RitualOfSouls*`, core `boss_festergut.cpp` and `spell_paladin.cpp`.

**Next window should show:** opening spots in every pull, no ritual channel
past the engage; Divine Sacrifice at every Pungent Blight; Vile Gas on one
player but on a carrier or between tanks; Inoculated at both Pungent Blights;
few `icc festergut stand` refusals of 1 s or more; 25H A and B at 8 clean.
