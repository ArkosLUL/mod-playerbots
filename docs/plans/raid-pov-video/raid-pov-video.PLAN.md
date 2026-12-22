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
   `pov.py record --boss lord-marrowgar --scenario icc-marrowgar --raid icch --camera <char> --views heal,overhead`;
   the user signs off on both videos. Check:
   - the camera binds to a healer and the addon applies the saved view;
     saved views survive a client restart, else store distance and pitch in
     `RaidPovCharDB` and replay them;
   - after a healer death the view moves to another healer within ~3 s, and
     the trace has `raid.pov`;
   - subtitles match what is seen within ~0.5 s (his first Bone Storm);
   - the overhead frame fits the arena: write Marrowgar's `OVERHEAD` row;
   - in the overhead video each bot's spec mark sits on its model; no totem
     icons or pet and summon nameplates;
   - no still picture reported while the user plays over WoW. One recording
     froze for two minutes, cause unknown: a full-screen WoW window over the
     client did not bring it back;
   - afterwards the camera is back out with no ICC bind
     (`.instance listbinds`);
   - no `dmg`, `heal`, `aura` or cast-target row touches the camera;
     outcome and deaths fit Marrowgar's latest window pulls on the same
     build.
3. **iPad:** the pages load in Safari; a pull's MP4 starts muted by itself,
   streams and seeks, top and bottom text and the overhead marks showing; a
   death link starts it 5 s before; the VLC buttons open VLC, which lists its
   chapters; "Live now" plays during a recording. If chapters fail, fall back
   to per-death clips.
4. **On first use there:** Valithria with a healer in Dream State (the
   camera must match phase 16), and the Lich King's Harvest Soul (the camera
   follows the bot into Frostmourne).
