# Gunship Battle round 4: proposals 1, 2, 3 and 5 of the video study

Scenario `icc-gunship`, 25 heroic first, one code path for every size and difficulty. The tactics are the user's picks (decision 456 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build them as written. 4 and 6 come in later rounds, leave them out.

**Source, read it first:** `docs/plans/gunship-video-study/gunship-video-study.PLAN.md`: § Proposals (with "Works if" and "Back out if") and
the lines starting with 1, 2, 3 and 5 in "Details for the builder". Measurements of our pulls: `facts/ours.md` beside it. Replay scripts and
parsed pulls: `D:/OBSRecordings/gunship-study/replay/`, `README.md` first (`A:/Whisper/venv/Scripts/python.exe <script>` from that folder,
low priority).

**1, the passenger fix, in a commit of its own:** in `src/Bot/PlayerbotAI.cpp`, `PlayerbotAI::UpdateAI`, `shipPassenger` holds only where
`!bot->GetMap()->Instanceable()`. General code by the user's choice, nothing else in that commit: another session sends it upstream after our
test. Check in the code what else runs once a second again on an instance ship with it (the raycast after a rocket jump, a bot thrown off, the
docked ship before the start) and say so. Add the commit's row to `docs/plans/shared-changes-upstream/shared-changes-upstream.PLAN.md`, section 1.

**1 and 2 belong together:** today's kills are won against a captain who ignores the boarders. With 1 he hits again (Cleave 23k on up to three),
so the party's landing place, the way to the mage and the wait for the tank must hold against him. Read what the older rounds learned about
his Cleave before the merge: the State section and `history/icecrown-gunship-battle.md`, and the fight sheet
`docs/plans/icc-test-runs/facts/icecrown-gunship-battle.md`.

**5:** a gunner who sits down goes before a dodge only in the seconds the study names; he may take one rocket (8k), never two.

**Must stay:** decision 286 (the captain held on the near rail), 295 and 297; a real player keeps any job he takes, and the whole plan works
with a real player as tank, boarder or gunner; no cheats; the Horde side keeps working by the same code.

**Baseline:** the study's 30 pulls of 2026-12-20 (25H, all kills, median 2:37); the newest window reports are older still. Each change can come
out alone: name how. Give the aims for the next window, each with its limit, from "Works if" and "Back out if", for 25H and for 25N, where the done
rule was met with a median of 1:40.

Teach the reader `tools/botobs/bosses/icecrown_gunship_battle.py` what the next window needs: the time from the ice to the mage's death and to
each gunner's seat, who the captain attacks in a freeze, yards a pull by duty, rocket hits, attackers alive on the home deck.
Any new place on either deck: name it in your report as unchecked. A map probe does not see a ship's deck, so take places where bots stood in
the recorded pulls and give the count.
