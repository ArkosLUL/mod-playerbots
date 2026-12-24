# Lane: predictive tank healing for every raid boss

Decision 415 of [icc-test-runs.PLAN.md](icc-test-runs.PLAN.md) (read 413, 414a and 415 there, nothing else in it). The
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
