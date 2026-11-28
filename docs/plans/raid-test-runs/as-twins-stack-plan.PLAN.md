# Lane AS: Twin Val'kyr stacked by a Light portal, no door

Invoke the `raid-boss-strategy-recipe` skill and follow it. Work only in the mod-playerbots worktree `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-polish-val-kyr-twins`, on branch `rt/twins-stack` (already checked out from Custom). The effort is `docs/plans/raid-test-runs/raid-test-runs.PLAN.md`: mod-dungeon-clear (DC) pulls the Twins unattended at 25H (row `totc-twins`) on 30 roster pools, three designs A, B, C. Strategy `src/Ai/Raid/ToC/TwinValkyr/`, design doc `docs/raids/trial-of-the-crusader/twin-valkyr.md`, reader `tools/botobs/bosses/val_kyr_twins.py`, polish log `docs/plans/raid-test-runs/polish/val-kyr-twins.md`, core `G:/DevStuff/GitHub/azerothcore-wotlk-pb/src/server/scripts/Northrend/CrusadersColiseum/TrialOfTheCrusader/boss_twin_valkyr.cpp`.

**Why.** The door plan (doc § Strategy) relied on orbs never reaching the entrance tunnel. The core merge `36aa5ea3b` (Custom's sync of it: `0effda08f`) added orb stalkers there. Three pulls on the build of `75bd5a0f4`, all wipes (31, 30, 32 deaths): Unleashed Light 46 deaths, Light Surge 24, orbs within 3 yd of a door stand 13-15 times a minute. Report `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/coresync/coresync/coresync-val-kyr-twins.md`, traces `649_{1,2,3}_val-kyr-twins_1795877601.ndjson` in `G:/DevStuff/GitHub/azerothcore-wotlk-pb/env/dist/logs/botobs/`. Window 64 is pulling 30 more door-plan pulls on the same build; its report, once written, is `.../scratchpad/window64/window64/window64-val-kyr-twins.md`. Traces from before `75bd5a0f4` show the old orb paths: don't take orb traffic from them.

**The user's decision (2026-11-28).** Replace the door plan with the guides' non-door plan: Wowhead's "The Parse Strategy (advanced)" and Warcraft Tavern's 25-man guide ("The Pull", "Positioning", "The Fight"). Converted texts: `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides/text/val-kyr-twins.wowhead.md` and `val-kyr-twins.wt25.md` beside it; positioning diagrams `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides/wowhead/Twin Val'kyr Strategy Guide - Trial of the Crusader Raid WotLK Classic - Wowhead_files/29455.jpg` and `G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/_guides/img/wt25/val-kyr-twins/de6a9fa2bb-image-9-1024x576.png` (read them as images). The guide text stays out of git: docs paraphrase decisions and name the source.

**Task.** Build that plan at 10 and 25 man, normal and heroic:

- The raid, except the tanks and the soakers, holds Dark, stacks tight behind the twins next to the Light portal on Fjola's side, and tunnels Fjola. The twins are tanked side by side for cleave, backs to the stack.
- 3 to 5 soakers hold Light, ring the stack, catch the Light orbs heading into it and dodge Dark ones. Same-colour orbs that would miss the stack are caught by whoever is nearest.
- Each of the four specials gets the guides' answer for the colour the raid holds at that moment: who swaps, when the raid moves to the other portal, when a Pact shield is broken by lust at half damage and when by a swap.
- Where the guides leave a choice to the raid leader, decide it from the core and the traces, and give the reason in the doc. This covers the soaker count and classes per size, the exact stack and soaker spots, whether the stack catches Dark orbs on purpose, and the heroic Touch: Wowhead says not to swap for it, while the current code does.
- Anchor every spot on the script's own points and on cells players stood on. The doc's § Floor says why: the arena floor can't be checked offline.
- Keep what works and still fits: the spellclick essence swaps, the Pact shield and interrupt duty, the lust window, the Vortex defensives and raid cover, the redirects, the tank deal, the pull with or without a player.
- Remove the door code the new plan no longer uses. Don't leave it behind a switch.
- Extend the reader so the next window shows the new plan:
  - how tight the stack holds;
  - Light orbs reaching the stack against those a soaker caught;
  - Dark orbs the stack caught, and Powering Up / Empowered uptime;
  - every swap and move per special;
  - deaths by cause.
- Rewrite the doc's § Strategy and § Known gaps.
- The polish log has no `## State` yet. Migrate it as `docs/plans/raid-test-runs/g-polish.PLAN.md` describes, then add this work as round 2.
- Done means the plan can meet the Twins' done rule: 8 of 10 pulls clean, a kill with at most 5 deaths, per design at 25H, plus a 10H check.

**Boundaries.**

- One code path: it runs the same with or without a real player in the raid. A player only changes who does a job that player is doing.
- Write no code comments: raid code comments were stripped on Custom (`c163ec11a`).
- New or moved boss files go where `docs/raids/README.md` § "Boss folder shape" puts them.
- Run no Docker beyond `pb-check`'s own check containers: no SOAP, server, navprobe or live run.
- Make no changes outside mod-playerbots: the core and DC are read-only. If the DC row must change, say so in the report.
- No branch, merge, push, amend or rebase.
- Check with `PB_JOBS=4 PB_REPO=G:/DevStuff/GitHub/azerothcore-wotlk-pb/build-toc-wt/rt-polish-val-kyr-twins ~/.claude/scripts/pb-check <changed paths>`. If its pblint step fails with "Argument list too long", run `python -I tools/pblint/pblint.py src/Ai/Raid` instead.
- Commit on `rt/twins-stack`. Write each message to `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/commit-msg-as-twins-<n>.txt` and use `git commit -F`. Other lanes share that folder.

**Report** as your final message:

- what changed, with commits;
- the plan at 10 and 25, normal and heroic: spots and how each was anchored, soakers, swaps per special;
- each choice where you went past the guides, and why;
- what a real player in the raid changes;
- what the next window should show in the reader;
- what can't be verified without a live run;
- questions for the user, each with a recommendation.
