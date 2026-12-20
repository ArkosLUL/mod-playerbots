# Raid POV video: live steps still open

The code is in: mod-playerbots `tools/raidtest/pov.py`,
`tools/botobs/raidobs/subtitles.py`, `tools/addons/RaidPov/`, the `raid.pov`
trace note; DC's `.dc test watch … camera= seat= overhead`.
[POV recordings](../../systems/raid-test-runs.md#pov-recordings) documents
it. What is left needs the user. Once step 2 is signed off, fold its findings
into that section and delete this plan.

1. **User setup, once:**
   - create the camera mage, no talents spent, on the ADMIN account (it
     carries NOKICK);
   - copy `tools/addons/RaidPov/` into the client's `Interface/AddOns/`;
     `/pov on`, then frame and `/pov save follow`, frame and
     `/pov save overhead`;
   - VLC on the iPad: "Always stream" at its first question; bookmark
     `http://192.168.49.35:8770/` in Safari.
2. **Smoke test:**
   `pov.py record --boss lord-marrowgar --scenario icc-marrowgar --raid iccn --camera <char> --views heal,overhead`;
   the user signs off on both videos. Check:
   - the camera binds to a healer and the addon applies the saved view;
     saved views survive a client restart, else store distance and pitch in
     `RaidPovCharDB` and replay them;
   - the follow camera's angle, the boss staying ahead while its bot runs
     or faces an add;
   - after a healer death the view moves to another healer within ~3 s, and
     the trace has `raid.pov`;
   - subtitles match what is seen within ~0.5 s (his first Bone Storm);
   - the overhead frame fits the arena: write Marrowgar's `OVERHEAD` row;
   - in the overhead video each bot's spec mark sits on its model; no totem
     icons or pet and summon nameplates;
   - `gfxcapture` keeps recording while another window covers WoW;
   - afterwards the camera is back out with no ICC bind
     (`.instance listbinds`);
   - no `dmg`, `heal`, `aura` or cast-target row touches the camera;
     outcome and deaths fit Marrowgar's latest window pulls on the same
     build.
3. **iPad:** a boss's page loads; its MP4 streams and seeks, top and bottom
   text and the overhead marks showing; VLC lists its chapters; "Live now"
   plays during a recording. If chapters fail, fall back to per-death clips.
4. **On first use there:** Valithria with a healer in Dream State (the
   camera must match phase 16), and the Lich King's Harvest Soul (the camera
   follows the bot into Frostmourne).
5. **Lich King overhead:** ask the user whether `511,-2114.5,840.9,1.5708`
   at height 75 becomes its `OVERHEAD` row.
