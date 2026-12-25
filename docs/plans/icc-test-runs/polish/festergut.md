# Polish log: Festergut (25N, 25H, 10N, 10H)

Trace slug `festergut`, raids `iccn` (25N, 10N) and `icch` (25H, 10H), DC
scenario `icc-festergut`: the lower spire set done (Marrowgar, Deathwhisper,
Gunship, Saurfang), dropped north of his door at (4267.7, 3095, 360.39); DC
engages him on the main tank; Stinky is left alive; the ICC zone buff is off.
Comps: 25 2 tanks, 5 healers; 10 2 tanks, 2 healers. Reader
`tools/botobs/bosses/festergut.py` (`--summary` runs `--race`, `--vilegas`
and `--bursts`; `--healers` for heal gaps, `--guide` for the guide's and the
plan's tactics, `--flips` for anchor flips and shifts against each burst,
`--opening` for healers in his reach before the pets go loose, `--pins` for
stand walks begun late),
tests in `tools/botobs/tests/test_festergut.py`. Mechanics and decisions:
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
inside, 8-18 (28.5 yd) outside. A pet is level 80 too and follows its reach
plus 2 yd off its owner's left (3.5 yd parked, up to 4.2 walking).

DC's start step doesn't wait on the opening: anything that engages him before
it voids the pull, and a start before the opening walk begins leaves the raid
at the drop. At the engage DC's tank has no threat: his zone-wide combat puts
everyone on his list at 0, so the first threat source takes him: a pet's hit,
a healer's proc or its own `dps assist` swing at 0.2-0.3 s, a druid tank's
bear form at 0.02 s, or a passive pet's buff autocast (21-143 ms in). A
paladin tank 42 yd off has no threat until a hunter's Misdirection carries
some, 0.45-1.75 s in. Healers without an opening spot walk in at the engage,
Nitro Boosts on (about 17.5 yd/s), passing about 11 yd from him; at 1.2-1.4 s
he drifts 10 yd off his spawn and the slot stands drop. A heal cast then
within 12-14 yd of him (Riptide, Renew, Wild Growth) turns him to the healer
while the tank's threat is low. On `eb505e4c1` his first victim was such a
walking healer in 15 of 60 pulls, still walking in, 17-25 yd off, when a tank
took him at 0.95-1.24 s; the source of its threat isn't in the trace.

Each window ends in a burst: everyone stacked with a carrier, the holder in
the close stack included, takes Blighted Spores for 6 s (about 24k at 25H),
then Inoculated, while the far stacks walk back to their slots, healing
nothing. The 8 s after a burst are 17% of a 25H pull; the bot healers land
about 37k a second there against 27k elsewhere. A far anchor flip moves a 25
stack 14.4 yd: 1-3 s before the burst it left members out in 11 of 18 cases
on `852104884`, from 3.4 s on never more than one. Vile Gas waits 20 s from
the spore cast (`boss_festergut.cpp:222`): on `ab30657c7` 338 of 366 casts
came 20.0-20.2 s after it, 8 s past the burst, 18 at 21-23 s behind his own
casts. Its targets are picked at the cast round where its target stands (7.7
yd off was hit, 9.1 not). Its victim is disoriented 6 s, wandering up to 2.8
yd, and pulses 8 yd round itself every 2 s; each player hit pulses too; its
aura lands 1.0-1.8 s after the cast record. Malleable Goo flies
from Putricide's balcony at 12 yd/s, landing 4-7 s after the throw (within
0.15 s of the hits); one thrown just before a burst lands up to 5 s after it.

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

What kills 25H raids: the berserk. With a fifth healer for a damage dealer at
25 (DC `f291be0`, decision 61) A and B fall 0.4-2.7% of his health short at
5:00 on `eb505e4c1`. 10H on `f89dd28f9` loses little: tanks at 3 stacks at
4:10-4:13 in two kills, one wipe after an opening hit on a healer.

**Status** (30 pulls each unless said):

- 25N and 25H on `7f46b4b07` and on `9aed8c1b4` (round 14's code and the
  shared changes since): 30 of 30 kills each time, no death; median end 4:15
  and 3:50 on `9aed8c1b4`.
- 25H on `eb505e4c1`: clean A 4, B 6, C 9; older builds in the boss doc.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Done by the user's decision 216. Lower gear is still unpulled.

**Open failures.** `--guide` mechanics by pulls missed on `9aed8c1b4` (30 at
25N, 30 at 25H), none of them a death:

1. Opening spots 6 (25N): a paladin's blessing held the walk out to 0.5-6.3
   s before the engage, or past it, in 4-10 of 10 bots.
2. Pungent Blight covers 5 (4 at 25N, 1 at 25H): Aura Mastery cast by a
   paladin with no aura up (`none` in the line).
3. Tank buttons at 3 Inhaled 2, stack points planted 2 (off by 1.2-1.3 s a
   window), Hand of Sacrifice 1 (25H); Nitro Boosts 1 (25N, one 5 yd walk).

Vile Gas spread, raid heal, lust, swap, externals and Inoculated pass in
every pull. At 10H (`f89dd28f9`) tanks still die at 3 Inhaled Blight; a
paladin holder keeping Divine Protection for 3 can fall under 25%, where its
class nodes cast Lay on Hands or Divine Shield and the bubble hands him on.

**Fixes in place**

- r1: ICC opener on him; damage dealer brake at 100% of the holder's threat
  in his melee range, 120% out, release 10 under. Kept.
- r2: drag spot latched; a tank's last button kept for 3 stacks, spent there
  under 70%; spore halves at 25; redirects on the holder or the taker.
- r3: drag spot short by his overshoot (drags 82 to 16-17); ranged on slots
  11-18 first (Vile Gas inside at 3 stacks 22 of 53 to 0-2).
- r4: far anchors home between waves when clear. Worked at 10H.
- guide (62): planted healers, a priest external at 3 stacks, Pungent cover
  on the raw hit with a shadow Aura Mastery.
- r6 (72, 104, 114): opening spots, Hand of Sacrifice with HoTs, Nitro.
- r7: pets passive until a tank held him 2 s (cap 5 s); tank stance above the
  stand walk; Vile Gas neighbours step 12 yd clear.
- r8: spec-aware externals; pet buffs held; Vile Gas step inside a wave.
- r9: opening waits on a ritual portal; a GCD cover's holder casts nothing
  else; walks redirect at once; Vile Gas caught at its cast. Covers 6 to 0.
- r10: opening walks keep pets' clearance (0 of 60 engaged early, was 85 of
  103); goo dodges keep 12 yd off Vile Gas victims. Worked.
- r11: bot healers braked until the pets go loose; no far flip in a wave's
  last 4 s (Inoculated 7 to 2). Worked.
- r12: slots kept through his drift out of his reach; a healer in it holds
  every spell till the pets go loose (opening heal hits 7 pulls to 0); walks
  break harmful channels; goo past the burst waits. Worked.
- r13 (decision 58): while Vile Gas is due (`fg.gasdue`) a spread ranged or
  healer starts no stand walk; a ranged or healer victim holds its cast spot
  (stand `gassed`); `pet acid spit` held with the pets; the holy paladin and
  discipline priest heal the holder after a burst at 2-3 stacks under 50%;
  `fg.openwait`. Worked on `eb505e4c1`: Vile Gas spread 2 pulls to 0, no
  pet first on him; the holder heal fires (64 casts) with the holder's share
  of bot healing flat.
- r14: a non-tank he is on before the pets go loose stops where it stands
  (stand `victim`); `fg.openlead`, `fg.openheld`; shared `RaidDefensive.cpp`
  deals a cover left open on a later read before the hit lands. Worked: no
  healer dead at the opening, no cover missing for a paladin under 50%.

**Ideas rejected**

- Putricide's 90/80% brake for damage dealers: warriors run near the tank's
  threat, so a 90% cap throttles them all fight in a race decided by 0-3%.
- A fixed threat headroom on the opening brake: 1-2% of the damage idles.
- A generic threat strategy: bots never get `threat` (`AiFactory.cpp:516,585`
  only remove it); shared code for every raid.
- Loosening the r1 brake: the rips it stopped killed 7 damage dealers in 4
  of 30 pulls.
- The drag to his full chase stop (r2): he walks on 0.57 d + 2 yd past.
- Ranged on 4 and 5 first: at 3 stacks only 7 then stand past Vile Gas.
- Healers healing on the walk (r4): "set facing" and healthstones take its
  tick first.
- The last button at 2 stacks under 40% (r5): 7 holders died at 2 of those
  keeping it, 7 of 25 at 3.
- Beacon, Earth Shield and Sacred Shield on the holder (r5): they follow the
  main tank flag, not the holder.
- Parry haste from melee in front (r5): 0.383 hits a second against 0.394.
- A tank button timed to each burst (r5): 11 of 50 holders with one up died
  against 18 of 129 without.
- Far stacks staying put after the burst (r5): Vile Gas can come 8 s later.
- Aura Mastery on spore bursts too (decision 98): its 2 min cooldown fits
  only the two Pungent Blights.
- Nitro Boosts on the holder's drag (r6): the drag assumes a 7 yd/s tank.
- The Vile Gas victim stepping away (r7): it is disoriented. Slots 14.5 yd
  apart: a new layout for a 6 s problem.
- Pet buffs held before the engage (r8): nothing restores them outside the
  fight; the fight hold came first in 47 of 47 pulls.
- No Ritual of Souls at all (r9): two helpers finish one within 0.6 s.
- Leading the shared cover window by a global cooldown (r9): it moves every
  raid's covers.
- Undoing r9's immediate redirect for opening walks (r10): any re-aim
  converges on the tangent. One wider margin for every bot (r10): past 28 yd
  no ring chord passes.
- The shared ICC opener holding healers (r11): Festergut's brake covers it.
- No Hand of Sacrifice from the Divine Guardian paladin late in a stretch
  (r14): it takes an external off the holder; an assignment change.

- Heals ahead of Pungent Blight (r15, decision 421): it kills nobody, in our
  gear or replayed at item level 245 and 226.

**User answers in force** (`icc-test-runs.PLAN.md` Decisions): two tanks (7),
five healers at 25 (61), the loop runs without asking (12); 25N and 25H first,
the 10-man checks once 25H passes too (4); every difficulty and size unless the
mechanic is heroic only (30); two far spore groups at 25 (15); redirects on
cooldown on the holder or the tank taking him over (19); the holy paladin and
discipline priest heal the holder first after each burst and at 2-3 Inhaled
Blight under 50% (58, one window as built: 203); the video guide folded in
(62); the swap at 9 and personals only under 25% (71); a paladin's Hand of
Sacrifice at 3 Inhaled Blight with HoTs on it (72); opening spots outside
his aggro range (104); Nitro Boosts where a run decides a death (114); every
mechanic executed in every pull, not in some or half (r7, 25N's misses fixed
too, 131); `opening` and `vile gas` keep polishing past the stuck rule while
each round's fix holds for its own cause (204, in 177's form). No done call
yet.

**Open questions:** none (216 accepted about 70% cover by the tank buttons at 3
Inhaled Blight).

## Round 15 (build `9aed8c1b4`, round 14's code; user-ordered: 421)

**Read:** 60 pulls at 25N and 60 at 25H, 30 each on `7f46b4b07` and
`9aed8c1b4`, with `--ahead --window`; `--guide` over the 60 of `9aed8c1b4`.

**Deaths:** none in 120 pulls, all kills.

**Round 14's verdict:** the walk-in stop and the re-dealt cover hold (State).

**The question:** would heals and shields before Pungent Blight's cast ends
save anybody, in our gear or lower? **No, so nothing was built.** Its hits, the
members it killed and the lowest it left:

| | hits | our gear | item level 245 | 226 |
|---|---|---|---|---|
| 25N | 1550 | 0, 44% | 0, 42% | 0, 37% |
| 25H | 1500 | 0, 30% | 0, 27% | 0, 20% |

Scaled how: the hit as recorded after resistance and cuts, plus the part of
its absorb that lower gear loses; health x0.96 and x0.88 for damage dealers,
x0.975 and x0.89 for healers, x0.93 and x0.83 for tanks; every heal and shield
since the pull x0.91 and x0.82 (medians of our own item level 245 and 226
raids against the 25N ICC one). Armor plays no part, it is shadow damage.

**Why it is safe already:** 3007 of 3050 hits landed on three Inoculated (75%
less), the other 43 on two, and those are the lowest figures; 99 in 100 stood
at 94% health or more before it, his Gaseous Blight being gone at 3 Inhaled
Blight; the covers and personal buttons do the rest. One stack fewer than
those 43 costs half as much again: dead at 25H, under 20% left at 25N, in our
gear too. That is the spore stacks' job (`--flips`, the Inoculated line).

**Not covered:** the replay keeps the old heals, scaled, so it can say nothing
about healers changing what they cast. At 226 it lost 6 tanks in 60 pulls at 25N to his
melee, none at 245 or at 25H.

**Reader:** `--ahead` (`Judge`): members Pungent Blight killed and the health
it left the rest, tanks dead within 4 s from 60% or more, kills, healer mana 2:00
and 3:40 in, raid deaths; `--ahead --window <reports>` pools them beside the
old figures. Tested.

**Next window should show** (25N at item level 226 and 245): none killed by
Pungent Blight, the lowest left near 37 and 42%. Over 2 killed in 30 pulls
there, heals before it are worth building after all. A tank dead from 60% or
more there is his melee: the shared prediction on his swings would be next.

**Back-out:** none, no bot plays differently. **Shared code:** none of its own.
**Navprobe:** no new place. **Questions:** none.
