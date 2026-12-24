# Lane: predictive tank healing for every raid boss

Decisions 415 and 421 of [icc-test-runs.PLAN.md](icc-test-runs.PLAN.md) (read 413, 414a, 415 and 421 there, nothing else in it). The
prompt names your part, worktree, branch and reports. Rules of the loop that hold here too:
[g-polish.PLAN.md](g-polish.PLAN.md) from its step 6 on (one code path at every size and difficulty and with or without a
real player, readers, closing, boundaries).

## Part 1: the shared code, and Thorim on it

The Lich King's prediction works: no main tank died in phase one in 58 pulls. It lives in
`src/Ai/Raid/ICC/LichKing/Jobs/LichKingPredict.{h,cpp}`, its structs in `State/LichKingState.h`, its two triggers and
actions in `Classes/`, and it uses `PlayerbotAI::MarkHealAhead`.

1. **Move it** to `src/Ai/Raid/` as shared code that a boss switches on. The shared part owns the arithmetic: swing
   timers, hit size, forecast, heals under way, the choice and timing of a heal ahead, letting a cast go, the answer to a
   spike. A boss says, each tick, whether it runs now, which tanks in which order, which units hit and which of them
   count, which healers may cast ahead and who only answers spikes, and what is special to it (Beacon feeding, who is
   too busy, who may not stand still). A boss that says nothing gets none of it, and no other boss's behaviour changes.
   The state lives in each boss's own per-instance state. Its cost stays off fights that don't run it.
2. **The Lich King behaves exactly as before**, probe keys (`lk.ahead`, `lk.spike`) and reader lines included. His saves
   (`LichKingSaves`) stay his. His round 43 turns it on for phase two on top of your code: leave that to it, but nothing
   in the shared part may stand in its way.
3. **Turn it on for Thorim, phase 2** (round 73, log `polish/thorim.md`): his melee on the holder, whose hits come faster
   and harder with each Lightning Charge stack, and Unbalancing Strike when its cast can be read. The tank that waits for
   the swap counts from the moment he turns to it. The healers' other work there (Chain Lightning, Volley) goes on:
   choose who heals ahead by class and by how many tanks are held, name your choice, and keep raid deaths where they are.

Measured on windows 213 and 215, 60 pulls: in 33 a tank went from 60% or more to dead within 4 s with 70% of the raid
alive, 58 deaths, 53 to his melee, a median 4 hits in 2.8 s for 74k, at 6:19; a cast heal was under way at the first hit
in 6. 18 of those 33 pulls killed him, 25 of the other 27. The count is `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/lkpov/spike2.py`: put it
into the reader `tools/botobs/bosses/thorim.py` (shared code in `tools/botobs/` if it serves the next bosses), with the
share of his hits that had a heal under way.

Judge, over the next window's 30 pulls: such deaths in 8 pulls or fewer (33 of 60), a cast heal under way at 60% of his
hits on the holder, hard kills 24 or more (23). Back out for Thorim if the healers run dry sooner (compare their mana at
+120 s and +160 s of phase 2) or raid deaths before the first tank death rise.

## Part 2: Algalon, Yogg-Saron and Anub'arak

Starts once part 1 is merged. Turn it on in each boss's own strategy; the shared part changes only for a bug or a missing
hook, named in your report.

- **Algalon** (round 52, `polish/algalon.md`): his melee on the tank holding him. 26 of 60 pulls had such a death, 47
  deaths, 36 to his melee, 5 to Big Bang. Not while the raid is in the black holes or on the bot staying for Big Bang.
- **Yogg-Saron, phase 3** (no log yet: start `polish/yogg-saron.md`): Immortal Guardians on their tanks, 29 of 60 pulls,
  39 deaths. The user: "maybe only for those Immortal Guardian hits that are on full HP". Their hits follow their health:
  a median 17.8k at 90% and up, 15.3k at 75-90%, 11.4k at 50-75%, 6.5k at 25-50%, 1.2k under 10%; every one of 65 such
  deaths had one at 50% or more hitting, 54 had one at 90% or more. Count only Guardians at 50% or more (lane may tune).
- **Anub'arak, Leeching Swarm phase** (round 44, `polish/anub-arak.md`): both the main tank on him and the side tanks on
  Burrowers. The user: "we still need to protect main tank because borrowers hit too fast". At 25H a main tank died there
  in 16 of 58 pulls, mostly ground down from under 60%, and a side tank in 18, most of them bursting at 9 stacks of Expose
  Weakness. Leeching Swarm takes a share of current health and heals him by it, so no heal ahead goes to anyone but a tank
  being hit, and a tank is kept off the floor rather than topped: pick the floor by what a wave of hits takes and say why.

Measure each the same way as Thorim, before and after, in its reader, and give each its own aim and back-out numbers.

## Part 3: six more bosses, for raids in lower gear

Three lanes, two bosses each; the prompt names yours. Parts 1 and 2 are merged: `docs/raids/README.md`, "Predictive tank
healing", says how a boss turns it on, `SindragosaPredict.cpp` (`AddBreath`) reads a live cast as a hit and
`LichKingPredict.cpp` (`AddReaperTick`) a delayed one off its aura. One commit per boss. The shared part changes only for
a bug or a missing hook, in a commit of its own, named in your report: other lanes build on it at the same time.

In our raids' gear these hits kill almost nobody. The aim is a raid in lower gear: a hit that takes a third off our tank
takes a half or more off theirs. So nothing may rest on a health or damage number of our gear: read the size off the
caster and the target, and judge the result as below.

- **Sartharion, Flame Breath** (56908 at 10, 58956 at 25), doubled while Shadron's power is on him, on his tank.
- **Malygos, Arcane Breath** (56272 at 10, 60072 at 25), on his tank in phase one, in the normal and in the speed kill
  strategy. The rest of the normal strategy stays as it is.
- **XT-002, Gravity Bomb** (63024 at 10, 64234 at 25), on any raider: it goes off when the debuff ends. Its carrier takes a
  walk and is already healed first up to 90%; what counts here is a heal that lands before it goes off, on a carrier it
  would kill.
- **Assembly of Iron, Fusion Punch** (61903 at 10, 63493 at 25), Steelbreaker's cast on his tank, and the damage over time
  it leaves until it is dispelled. Overwhelming Power's death is planned and no heal's business.
- **Festergut, Pungent Blight** (69195 and its versions by size and difficulty), on the whole raid at once, smaller by every stack of
  Inoculated. A heal per member cannot answer it: find who it would kill, and bring those over the line before its cast
  ends, with raid heals and shields first.
- **Professor Putricide, phase three**, his melee on the tank holding him and on the one taking over. The one of the six
  that does kill: at 25N 7 tanks went from 60% or more to dead within 4 s in 6 of 30 pulls, 3 of those 6 wiped (4 wipes in all); at
  25H 1 pull of 30.

Measured on the newest 50-60 pulls a boss at 25 (`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/ph/deep.py`
finds the hits; XT-002 only on pulls before 2026-12-23, later ones ran a strategy since taken out): lowest health of a
tank right after the hit 40% on Sartharion, 26% on Malygos, 25% on the Assembly; 8 carriers dead in about 1,100 Gravity
Bombs, the lowest tenth at 30%; lowest member 63% after a Blight.

Judge each on two things:

1. **In our gear nothing gets worse**: kills, healer mana and raid deaths, each with a back-out number off the old pulls.
2. **In lower gear it saves someone**: replay the old pulls with the target's health and armor scaled down to a raid 13
   and 30 item levels lower (say how you scaled), once without and once with the heals ahead, and give the deaths of both.
   Put the count of these deaths, and the health left after the hit, into the boss's reader with `Judge`: the next window
   pulls XT-002 and the Assembly at item level 213, and Festergut and Putricide at 25N at 226 and 245.

If the replay saves nobody on a boss, or an existing rule of its strategy already does the job in lower gear, say so and
leave the prediction out there: a number is a better result than a row that never fires.
