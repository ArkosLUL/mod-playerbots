# The Lich King round 60: proposals 1 and 4 of the Val'kyr phase study

Scenario `icc-lich-king`, 25 heroic first, one code path for every size and difficulty. The tactic is the user's pick (decision 463 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build it as written. Proposals 2 and 3 come in rounds of their own, leave them out, and leave
`SIPHONERS_BEFORE_HIM` at 12.

**Sources, read them first:** `docs/plans/lich-king-valkyr-study/lich-king-valkyr-study.PLAN.md` § Proposals 1 and 4 (what to do, where to start, when it
works) and `facts/ours.md` beside it (server rules, drop heights, flight lines, how the three spells act in the fall). Where your own reading of the code or
the traces contradicts the study, yours wins, and the report says so.

**The change:**

1. Warlocks, hunters and mages come back alone from a drop: Demonic Circle: Teleport, Disengage, Blink. Nobody shoots, stuns, slows or drags for their
   Val'kyrs while the spell is ready or will be at the drop. A spell that will not be ready: the bot is called like anyone else.
2. The hunters' seats in the pile lie 10 yd or more from him, on the side away from him.

**Limits:**

- No made-up jump and no teleport other than the spell: cheats are out (405). Every way back is a real cast by the bot with its cooldown, cost, range and
  facing. If one of the three turns out not to work in the fall, leave that class out (its Val'kyrs are shot as today) and say so at the top of the report,
  with the line of core code that stops it.
- Only bots count as people who save themselves. A real player's Val'kyr is called as today, whatever the class.
- What the drop needs stays in the Lich King's strategy (442): the general code for a bot's own jump keeps its numbers for every other boss.
- The Val'kyrs keep their 1.3 health modifier (443), every damage dealer hits one Val'kyr at a time and a healer's first (416), nobody is called onto a
  carrier past 50 yd (r58).
- No default talents change (439). A bot without the spell in its spec is called like anyone else.
- Nothing is gated on difficulty (30). At 10-man and on normal, where a Val'kyr dies instead of becoming a siphoner, say what the change does there.

**Watch for:**

- The bot that is back stands at r 30 to 44 with a Defile, Shamblings or a second Val'kyr about: the first steps back to the pile go by the rules that hold
  for anybody set free over the floor.
- The circle laid on the way in must not be moved by the general warlock code, nor by the circle rule of another phase, and must exist before the first
  wave. `EdgeDuty` uses the same circle and Disengage to come back from a carrier: a bot that spent it there is called.
- `NoteDrops` clears the bot's movement and casts on the tick of the drop, `KeepFalling` clears the falling flag Blink needs, and the fall multiplier stops
  every action of a falling bot.
- Two dropped bots landing on one spot, and a landing in a Defile: rare, but the bot must walk out as from any other.

**Places, floor checked by navprobe with the platform on a 3 by 3 yd grid (840.857 everywhere):** bearing 281 r 30 (509.35, -2154.11), bearing 125 r 30.
Single points with floor: r 42 and r 44 on bearings 106, 125, 241, 267, 295 and 320. List any other new place in the report as unchecked.

**Baseline:** window 254, 30 pulls at 25 heroic on `cd3671c36` (round 58 with the siphoner limit at 12). Report and reader output, already read, do not run the
reader on them again:
`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window254/w254/w254-the-lich-king.md` and
`…/scratchpad/window254/ana/lk25h.txt` (same folder tree).
Round 59 is merged into your branch and has no pulls yet (its aims: `docs/plans/icc-test-runs/polish/the-lich-king.md`). It plays in window 256, whose
pulls are your second baseline once they are read; I do not wait for them.

| Window 254, 30 pulls at 25H | |
|---|---|
| Median end; best | 47.0%; 39% |
| Dropped past the edge | 12.4 a pull, all waves |
| Passengers alive in waves one to six, of 3 | 2.46, 1.92, 1.33, 1.12, 0.84, 0.38 |
| Pulls that reach wave six | 24 |
| His loss a second between waves, 14 or more dealers alive | 179k with 0 to 3 siphoners up, 174k with 4 to 6, 144k with 7 to 9 |


**Reader:** teach `the_lich_king.py --window` what the next window is judged on, and print it for the baseline from the traces where they hold it:

- per class (warlock, hunter, mage): grabs, left alone or called and why, drops, how each drop ended (back on the floor by which spell, dead, freed before),
  and for a drop that failed the reason (spell not ready, out of reach, too late, flag or facing);
- deaths by a drop in waves one to six, all classes, a pull; alive at the start of wave six; his health then;
- passengers of the other classes freed a wave, with and without somebody left alone in it;
- Steady Shot a minute of the hunters in the calm between waves, and their distance to him.

**Aims for the next window** (yours may be tighter, never looser): 70% or more of the three classes' drops end on the floor, under 50% that class goes out;
deaths by a drop in waves one to six under 6 a pull; Steady Shot 12 a minute or more. Kills are not the measure.
