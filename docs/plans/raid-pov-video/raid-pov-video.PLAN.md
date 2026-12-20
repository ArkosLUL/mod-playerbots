# Raid POV video: live steps still open

The code is in: mod-playerbots `tools/raidtest/pov.py`,
`tools/botobs/raidobs/subtitles.py`, `tools/addons/RaidPov/`, the `raid.pov`
trace note; DC's `.dc test watch … camera= seat= overhead`.
[POV recordings](../../systems/raid-test-runs.md#pov-recordings) documents
it. What is left needs the live server and the user. Once step 6 is signed
off, fold its findings into that section and delete this plan.

1. **Rebuild**, on the user's go only (it disconnects their client): the
   capped worldserver rebuild and restart. Until then `pov.py` preflight
   reports "the running worldserver has no console camera yet".
2. **Pools** `iccn31` and `icch31` over SOAP, one at a time, per "New pools"
   in raid-test-runs.md: copy pool 1's template
   (`env/dist/logs/dc/dc_roster_<raid>1.conf`) under a free letters-only
   prefix, then `.dc test roster create <pool>`, `respec`, `professions`,
   `gear <pool> <raid ilvl>`, and `list` for 27 members, the tier, the ilvl
   and full DK talents.
3. **NOKICK** on the camera's account: show the user
   `.account flag add <account> NOKICK`, then run it over SOAP. If SOAP's
   account does not outrank the user's, the user types it in game.
4. **User setup, once:**
   - create the camera mage, no talents spent, on the GM account;
   - copy `tools/addons/RaidPov/` into the client's `Interface/AddOns/`;
     `/pov on`, then frame and `/pov save follow`, frame and
     `/pov save overhead`;
   - in an admin PowerShell:
     `New-NetFirewallRule -DisplayName raid-pov -Direction Inbound -Protocol TCP -LocalPort 8770 -RemoteAddress LocalSubnet -Profile Any -Action Allow`;
   - VLC on the iPad: "Always stream" at its first question; bookmark
     `http://<pc>:8770/` in Safari.
5. **Server:** ask before running `pov.py startup` (the Startup-folder
   shortcut) and before starting `pythonw pov.py serve`.
6. **Smoke test:**
   `pov.py record --boss lord-marrowgar --scenario icc-marrowgar --raid iccn --camera <char> --views heal,overhead`;
   the user signs off on both videos. Check:
   - the camera binds to a healer and the addon applies the saved view;
     saved views survive a client restart, else store distance and pitch in
     `RaidPovCharDB` and replay them;
   - the follow camera's angle;
   - after a healer death the view moves to another healer within ~3 s, and
     the trace has `raid.pov`;
   - subtitles match what is seen within ~0.5 s (his first Bone Storm);
   - the overhead frame fits the arena: write Marrowgar's `OVERHEAD` row;
   - `gfxcapture` keeps recording while another window covers WoW;
   - afterwards the camera is back out with no ICC bind
     (`.instance listbinds`);
   - no `dmg`, `heal`, `aura` or cast-target row touches the camera;
     outcome and deaths fit Marrowgar's latest window pulls on the same
     build.
7. **iPad:** the page loads in Safari; "Play in VLC" streams and seeks; top
   and bottom subtitles both show; VLC lists the chapters; "Live now" plays
   during a recording. If chapters or the two regions fail, fall back to
   per-death clips, or one bottom region.
8. **On first use there:** Valithria with a healer in Dream State (the
   camera must match phase 16), and the Lich King's Harvest Soul (the camera
   follows the bot into Frostmourne).
