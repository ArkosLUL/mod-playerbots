# Gunship Battle round 5: proposal 4 of the video study, alone

Scenario `icc-gunship`, 25 heroic first, one code path for every size, difficulty and faction. The tactic is the user's pick (decision 456 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build it as written. Proposal 6 comes in a round of its own, leave it out.

**Source, read it first:** `docs/plans/gunship-video-study/gunship-video-study.PLAN.md`: § Proposals, row 4, and the line "4, places" in "Details for the
builder". The jump as it works today: `docs/raids/icecrown-citadel/icecrown-gunship-battle.md` § Boarding and § Movement. Replay scripts and parsed pulls of
the study: `D:/OBSRecordings/gunship-study/replay/`, `README.md` first (`A:/Whisper/venv/Scripts/python.exe <script>` from that folder, low priority).

**The change:** a boarder jumps from where he stands as soon as he has clear way of at most 40 yd to a landing place beside the freeze mage, instead of walking
to the one launch point and from the one landing point. He walks only the part that is out of reach, and goes home the same way, to any clear place on our
deck. The tank still goes first and the party after his landing, as round 4 built it.

**What must still hold:**

- The captain's Cleave killed most of the bots lost in the round 4 pulls (all 3 at 25H, 6 of 7 at 25N). Landing places stay outside his front and out of
  the chain from the board tank, and are chosen again when he is not where the tank should hold him.
- The board healers' place: heal range to the tank and to the party at the mage. Say why it moves, or keep it.
- A jump over the gap can lose its ship and stop in the air (`GsbOverGap`, `de9102fca`). Longer jumps are longer in the air: measure how often it would
  happen from the recorded jumps' speed and height, and keep the way across working from everywhere the new jumps pass.
- Bots don't land on each other's spot, nor under a marked rocket circle, nor in Burning Pitch.
- Horde raids: the ships' distance and landing side differ (30 yd against 24). If 40 yd does not reach the mage there, the part left is walked.
- Decisions 286 (the captain on the near rail), 295 and 297. A real player keeps any job he takes and the plan works with him as tank or boarder.

**Baseline:** window 249, 30 pulls at 25H and 30 at 25N on `2a7609eb6`, all kills. Reports, in
`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window249/w249`:
`w249-icecrown-gunship-battle-25h-job1.md` and `w249-icecrown-gunship-battle-25n-job2.md`. `--summary --guide` of every pull is already read, in `../gsb-25h/`
and `../gsb-25n/` beside that folder, summed up by `../gsbsum.py <folder>`.

| Median a pull | 25H | 25N |
|---|---|---|
| Kill | 1:21 | 1:16 |
| First freeze | 17.3 s | 16.5 s |
| First hit on the mage after the ice | 5.2 s | 3.7 s |
| Yards by the raid | 2,944, of them 2,053 by the boarders (mean) | 2,487 |
| Fourth gunner after the thaw | 1.3 s | 1.4 s |
| Captain on the board tank | 75% of a freeze | 78% |

The study's estimate for this proposal (3 s a freeze, 690 yd) was made on the old, slower play. Work out from these pulls what is left to gain before you
build, and give the aims and back-outs of the next window from that, for 25H and 25N. If it is under 1 s a freeze and under 300 yd a pull, build nothing and
report the numbers.

Replay the new places on the recorded pulls: who jumps from where, how far each still walks, where the captain and his target are at each landing. A map probe
does not see a ship's deck, so take landing places where bots stood in recorded pulls, give the count for each, and list them in your report as unchecked.
Teach the reader what the next window needs and does not print yet: jumps a freeze by length, yards walked to and from a jump, seconds from the mage's
appearance to each boarder's landing, jumps that stopped between the ships.
