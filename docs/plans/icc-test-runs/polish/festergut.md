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

- 25N on `eb505e4c1`: 30 kills, clean A 10, B 10, C 10, no death.
- 25H on `eb505e4c1`: every pull valid; clean A 4, B 6, C 9, kills A 6, B 7,
  C 10. On `ab30657c7` clean A 3, B 7, C 8; older builds in the boss doc.
- 10N on `f89dd28f9`: clean A 10, B 10, C 10, no death (as on `42a171ef9`).
- 10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`).

Not polished: no build passed all four. `98994c87b` passed 25N and 25H, but
10H failed on `42a171ef9`, whose Festergut code is the same.

**Open failures.** `--guide` mechanics by pulls missed on `eb505e4c1` (60
pulls, r13 reader):

1. Opening spots 2 (25H B, 25N B), fixed r14: a healer he turned to at 0.2
   s walked on into him with Nitro Boosts, dead at 0:01 (decision 204 keeps
   polishing it); a 25N raid walked out 3.7 s before the engage, its gate
   ready but the reason not in the trace, which `fg.openlead` and
   `fg.openheld` now give.
2. Tank buttons at 3 Inhaled 2 (25H A, A): one swing plus Gastric Bloat at
   2 stacks took a paladin holder under 25%, where its class nodes spent
   Divine Protection (decision 71); 68-69% covered. Stuck (r2, r8, r13):
   question 1.
3. Pungent Blight covers 1 (25H B), fixed r14 in shared code: the Divine
   Guardian paladin was under 50% from its own Hand of Sacrifice at the
   deal, back to full 0.4 s later, never re-dealt.

Vile Gas spread, raid heal, lust, stack points, swap, externals, Hand of
Sacrifice, Nitro and Inoculated pass in every pull; no pull engaged before
DC's start step.

Then deaths: 25H at the berserk (Gaseous Blight 274 in 13 pulls, his melee
20 in 12, Gastric Bloat 7, Blighted Spores 5); 10H tanks at 3 Inhaled
Blight; a paladin holder keeping Divine Protection for 3 can fall under 25%,
where its class nodes cast Lay on Hands or Divine Shield and the bubble
hands him on.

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
  deals a cover left open on a later read before the hit lands. Untested.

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

**Open questions:**

Answered: plan decision 216, Festergut is done; question 1 closes with it.

1. Tank buttons at 3 Inhaled Blight are stuck. Recommendation: accept about
   70% cover in these pulls and stop work on it. In 2 of 30 25H pulls one
   hit at 2 stacks (his swing plus Gastric Bloat) took the paladin tank
   under 25%, so it used Divine Protection then, as decision 71 says. At 3
   stacks it had only other players' cooldowns (Pain Suppression, Hand of
   Sacrifice): 68-69% of the stretch against the 75% the check wants. No
   tank died before the berserk on the last two builds. The other choice,
   keeping Divine Protection for 3 stacks even under 25%, risks the tank
   dying at 2 stacks. Accept it, or keep the button?

## Round 14 (build `eb505e4c1`, round 13's fixes)

**Read:** `w153-festergut-25n-job19.md` and `w153-festergut-25h-job20.md`;
60 traces, all valid: `--guide`, `--opening`, `--pins`, `--flips` and
`--bursts` on all; scratch scans of each pull's first victims and their
walks, the holder heal against `ab30657c7`, the cover deals and Hand of
Sacrifice transfers before each Pungent Blight.

**Deaths:** 25N none. 25H: Gaseous Blight 70140 230 in 11 pulls, 70137 44
in 2, his melee 20 in 12, Gastric Bloat 7, Blighted Spores 5; all at the
berserk but a healer at 0:01 (icch20). Not clean: A icch1, 19, 22, 28 wiped
0.4-2.7% short, icch4, 16 killed with 26-27 dead after the berserk; B icch8,
20, 23 wiped, icch26 killed with 24 dead; C icch27 killed with 25 dead.

**r13 verdict**, the same in every comp: the Vile Gas hold and the victim's
cast spot worked (spread 2 pulls to 0; 105 `hold` and 191 `gassed` notes at
25H). `pet acid spit` held: no pet first on him (was 1). `fg.openwait`
reached every trace. Decision 58's holder heal fired (136 `due` notes, 64
casts at 25H) but moved nothing: the holder's share of bot healing in the
8 s after a burst 26.0% to 26.9% at 2 stacks, 31.7% to 34.4% at 3; the
holder under 50% after 41 bursts at 2 stacks (36), under 25% after 8 (5).

**Failures:**

1. Opening (2). icch20 (B): resto shaman Ichvae, slot 6, walking in from
   the drop with Nitro Boosts, was his first victim at about 0.25 s and
   kept walking, 40.8 to 15.7 yd from him by 1.27 s; his swing hit 49.6k at
   1.396 s and killed it at 0:01 with no tank taunt yet (the tanks' ticks
   ran 100-370 ms late: their stand walk at 0.648 s, 0.275 in icch26). In
   15 of 60 pulls the first victim was such a walking healer, 17-25 yd off
   when a tank took him at 0.95-1.24 s. Cause: `DesiredStand`
   (`FestergutStands.cpp`) gives a non-tank victim no stand, so its slot
   walk in flight runs on; its threat source isn't in the trace (Nitro
   Boosts has none, its heals start from 1.2 s). iccn14 (B): 4 of 10 off
   their slots, the ranged setting out 3.66 s before the engage against
   23.7 s and more elsewhere; `fg.openwait` 0 at the engage, so the gate
   went ready late for a reason no pre-pull note shows.
2. Tank buttons (2), stuck. icch7 and icch22 (A), paladin holders: at 1:21
   a 33.5k swing at 97% and Gastric Bloat 9.5k left 24%, under
   `FG_TANK_LAST_RESORT_PCT`, so class nodes spent Divine Protection; the
   stretch at 3 then had Pain Suppression and two cut Hands of Sacrifice:
   68% and 69%. Picked r2, r8, r13: no change; question 1.
3. Pungent Blight covers (1). icch11 (B) 4:23: holy paladin Ichlac (Divine
   Guardian) put Hand of Sacrifice on the holder at 4:17.5; a transfer of
   15.3k left it at 46.7% at 4:23.37, 0.12 s before the cast. The deal at
   4:23.49 gave Aura Mastery and Divine Hymn and skipped it under
   `SACRIFICE_MIN_PCT` (50%); healed to full by 4:23.89, it was never
   re-dealt: `Deal` (`RaidDefensive.cpp`) ran once per hit. In several pulls
   the holy paladin's Hand ended within 12 s of the cast at 68-72%.

Minor, not picked: `--pins` 6 late walks after Evocation, Hymn of Hope or a
cast; `--flips` 3 changes leaving a member out of the spores, Inoculated
passing everywhere.

**Fix:**

- `DesiredStand`: a non-tank duty bot he is on before `fg.petsfree` gets
  stand `victim`, latched where it stood; `IsFgVictimHalt` has the stand
  action stop it while it moves (`StopMoving`, last movement cleared), and
  it walks back only past `FG_STAND_UNPARK`. Nitro already skips his
  victim. Once a tank takes him its slot comes back.
- `UpdateOpeningReady` keeps the time the gate went ready and its last
  wait; each fight tick writes `fg.openlead` (ms ready before the engage)
  and `fg.openheld`.
- Shared `RaidDefensive.cpp`: `GetRaidCover` calls `Deal` again, every
  250 ms, while a cover slot is open and the hit hasn't landed; `Deal` fills
  only the open slots with bots holding none, the floor count only on its
  first pass. Blood-Queen Lana'thel, Deathwhisper and Jaraxxus deal through
  it too: a cover nobody could take at the first read (cooldown, mana, form,
  health, aura) can now be dealt before the landing. Stinky and Precious
  deal through it as well, but their Decimate hit starts at the stun
  (`DogsDefensives.cpp`), never ahead, so it never refills there.

**10-man check:** not run; 25H isn't passing.

**Reader:** the guide's opening line adds the gate's lead and last wait;
`--opening` marks a victim that stopped; `victim` stands don't count as
walks for `--pins`. Tested.

**Shared code:** `src/Ai/Raid/RaidDefensive.cpp` (`Deal`, `GetRaidCover`).

**Next window should show:** `--guide` opening passing in every pull, a
non-tank first victim noting stand `victim` and `--opening` marking it
`(stopped)`, no healer hit at 0:01; where a raid walks out late, the line
naming the gate's lead and wait; Pungent Blight covers passing with a
Divine Sacrifice after a Hand at under 50%; tank buttons still failing
where a paladin holder drops under 25% at 2 stacks (question 1); Vile Gas
spread and the rest passing as on `eb505e4c1`.
