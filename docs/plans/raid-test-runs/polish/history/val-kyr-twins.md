# Polish history: Twin Val'kyr

## Round 1 (2026-11-21, build 1a95e2554, DC 9d5e1b2)

**Data.** Window 4, one run per pool, all `no_progress` at 600 s, no trace (a ToC trace opens at the
engage): toc1 `tr-20261121-200302-9` (instance 9), toc2 `tr-20261121-200342-10` (11), toc3
`tr-20261121-200342-11` (10). Each logged `pull 1/1 started (gossip)`. The chronicle logs
`instance_649_{9,10,11}_*.log` were already gone from `env/dist/logs/chronicle_logs`; the run records
in `env/dist/logs/dc/dc_testruns.jsonl` (lines 58-60) carry a teardown snapshot of every member.

**Stop rules.** Not polished: no kill. First round.

**Deaths by mechanic.** None: no pull engaged, 25/25 alive in every run.

**Picked: the twins are never pulled (harness, not a fork bug).** In all three teardown snapshots
every member stands exactly on its fork-dealt door stand, out of combat: Fjola's tank on (560.5, 88.2)
(Tocxaa, Tocyaa, Toczaa: slot 0, `MEMBER_FLAG_MAINTANK`), Eydis's on (565.5, 88.2), the rest on the
melee/heal/ranged rows (`ToCHelpers_TwinValkyr.cpp:65-77`). So staging and the door deal ran as
designed and the raid waited for the pull. By design nothing in the fork starts it:

- A bot tank's hold walks to its door spot until a twin is in combat or a pull was called
  (`TwinValkyrTankHoldAction::HoldTwin`, `ToCActions_TwinValkyr.cpp:315-317`);
  `TwinValkyrFetchDue` before the pull needs a tank's `pull target` on a twin (`PullCalled`,
  `ToCHelpers_TwinValkyr.cpp:1628-1644, 1698-1699`), which only the `attack` / `tank attack` command
  sets, and that reads `master->GetTarget()` (`AttackAction.cpp:32-51`): under DC the master is the
  headless driver off the map.
- Staging blocks tank and dps assist (`ToCDefinition_Staging.cpp`), `twin valkyr tank target guard`
  zeroes tank assist while a twin is attackable.
- The twins turn aggressive at (585.5, 170) / (545.5, 170), ~85 yd from the door, far outside their
  23 yd proximity aggro (`instance_trial_of_the_crusader.cpp:777-785`).

Beasts and Jaraxxus engage because their scripts attack on their own; the twins need a puller.

**What DC must do (no fork change).** Keep the Barrett gossip start and add an engage after it, every
pull (the retry gossip replays scenes 301-304): once Fjola Lightbane 34497 (the row's first focus) is
alive and `!HasUnitFlag(UNIT_FLAG_NON_ATTACKABLE)` (cleared with `REACT_AGGRESSIVE` by
`EVENT_VALKYRIES_ATTACK`, ~25.5 s after the gossip: 13 + 3 + 6.25 + 3.25 s) and neither twin is in
combat, run the existing `EngageFocus(tank)` once, `tank` being slot 0 (the gossip's clicker, the
`MEMBER_FLAG_MAINTANK` member the fork deals Fjola to, `ResolveTwinTanks` :272-285). Fjola's
`JustEngagedWith` then zone-combats the raid and sends Eydis at her nearest player
(`boss_twin_valkyr.cpp:218-226`); Eydis's bot tank taunts her in at 30 yd (`HoldTwin` :323-328).
Not earlier: before the flag clears they are passive and mid scripted flight. Not the `attack` chat
command (master off map), not DC's own pull logic (DC stays held).

The same gap will meet Faction Champions ("nobody in aggro range, so a player starts it",
`ToCHelpers_Staging.cpp:573`) and Anub'arak (stands kept out of his proximity aggro, :674-675) in Wave
4 batch 3.

**Question for the user.** Should the harness pull (DC engages Fjola on the main tank, recommended:
keeps "no strategy starts an encounter" and matches the doc's player-pull path), or should the fork's
tanks pull by themselves when no real player is in the raid (a plan change)?

**Next window should show.** A DC log line for the engage ~25 s after the gossip, a
`val-kyr-twins` trace per pool, Fjola's first victim the slot-0 tank (`val_kyr_twins.py --tanks`),
Eydis taken by her own tank within a few seconds of reaching the tunnel. Deaths then become the
round-2 data.

## The door plan's known gaps, as the boss doc held them when round 2 retired it

Every pull below ran the door plan: the raid in the entrance tunnel, no soakers.

- 25N 2026-10-28 (trace `649_3_fjola-lightbane_1793222782`): 2:22, 0 deaths, the raid in the tunnel
  87% of living time, 2 Unleashed hits there. Its Light Vortex swap took Light 2.3-5.1 s into the 8 s
  cast and kept bots off their stands 17.8-23.5 s from the cast (77-108 yd); nobody used Nitro then.
- 25H 2026-10-29 (trace `649_2_val-kyr-twins_1793302950`, 4 bot healers): 3:21, 11 deaths. Against
  the old centre stack (2026-10-25, 2:43, 56 Unleashed hits, 3 Eydis Touches per Light Vortex): 0
  Unleashed in the tunnel, one Eydis Touch, tanks alive through each Vortex, no bot Vortex tick (13
  Nitro uses), lust inside Eydis's Pact; the kill missed the 3:00-3:15 target and DPS cooldowns
  against the lust window went unchecked. 8 died at 3:14, after the Light Vortex: that Touch's 3
  ticks, then the ~55 yd walk Light 1, Dark 1, stand with healers moving at the raid's low point
  (32% average), and one Light orb going off where bots still walking out on Light crossed bots
  walking home on Dark, its blast killing 4. The raid still takes Light 1 and Dark 1 around the
  channel, by the user's choice.
- 25H 2026-11-02 (traces `649_54_val-kyr-twins_1793657909` and `_1793658373`): a wipe with the twins
  at 3%, then a 3:21 kill with 1 death. The wipe: Eydis's Touch, picked on Assasin while Light after a
  Fjola Touch, landed after his swap back to Dark and was never re-taken (16 s, 1.09M) before the
  Light Vortex walk. Hunters did 5-8k against 10-16k: Fjola, fetched and walked in, stopped over her
  tank, 10-11 yd 3D from every hunter stand.
- 25H 2026-11-04/08/10 (traces `649_3_fjola-lightbane_1793819637`, `649_1_val-kyr-twins_1794146392`,
  `649_2_val-kyr-twins_1794263217`): kills at 2:59.9, 3:16.8 and 3:11.1 with 0, 3 and 2 deaths, every
  one on the Light Vortex walk (11-04 had none). 11-10: the column ran out through a 36-orb wave
  spawned 1 s before the cast, the dodge off, and two Light blasts (8, 6 hit) killed two healers.
  11-08: 14 bots swapped to Dark at one spot by Dark 1 beside a Light orb (14 hit); no direct heal on
  the 6 s walk home; Tree and Assasin flipped between dodge and door stand into an 8-hit blast.
- 25H 2026-11-16 (trace `649_1_val-kyr-twins_1794829396`, orb waits live): 2:45.8, 0 deaths, no
  unabsorbed blast. Bots stood a median 8.1 s at Light 1 through the channel with 1-3 orbs up, then
  walked to Dark 1 through the 36-orb wave spawned at its end: Dark 4.6 s and the tunnel 7.0 s after
  it (11-10, no wave: 2.7 and 5.6 s). Both twins first took Deathsong's ghoul, in 11-10 too.
- The door no longer keeps orbs off. 9 of the 88 stalkers sit among the stands: Light (560.1, 79.6),
  (563.6, 79.6), (567.0, 79.6), (555.7, 86.0), (570.8, 86.3); Dark (556.1, 84.7), (560.9, 80.2),
  (566.2, 80.1), (571.0, 84.9). The ranged rows stand 0.4-1.5 yd from one, the healer rows
  2.4-4.4 yd, so an orb spawned there pops on them at its first pulse; a hop ends there one time in
  ten, every orb leaving the back five (y 79.6-80.2) walks out through the stack, and a 25-man burst
  puts a Light orb within 6 yd of a stand 79-90% of the time, against a raid holding Dark. None of
  40 traces from before the change (to 2026-11-26) had an orb within 3 yd of a stand. Open: leave
  the tunnel, or hold Light on 25-man, where every burst is Light.
- A Touch on a holder of its colour can't be cleared: the bot keeps that colour until it drops
  (20 s), and a Vortex of the other colour meanwhile makes it eat the ticks.
- A tank's pull from ~85 yd backs up facing her the whole way in, ~13 s at backpedal speed with her
  in melee, the first ~4.5 s past healer range.
- The dodge clears 5 yd against a 6 yd blast, and stacked bots all pick the same nearest clear spot.
- A twin a heal-threat pull parks deep in the tunnel stays there: re-parking her needs ~10 yd into
  the arena.
- Each Fjola Touch ticks once: the 25-27 yd walk to Light 1's reach takes 3.2-4.0 s, the first
  tick lands at 2 s.
- 25H Surges dealt 33k/s after resists (6.66M over 3:21); 4 healers held the raid at 76-81% between
  specials, so any Touch tick eats into it.
- A human paladin on Fire Resistance Aura leaves no bot fire holder (`ResistAura` skips his school),
  so the normal raid hold through a Light Vortex never latches and the raid swaps (25N 2026-10-28).
- Humans hold no stand and no interrupt duty: there is no `PlayerbotAI` to ask. A human Eydis tank
  who keeps her in the arena leaves melee on Fjola only.
- A tank with no defensive ready holds through a Vortex anyway, on heals.
- The heroic Light Vortex walk to Light 1 barely fits the 6 s cast; a late bot without Nitro Boosts
  eats a tick or two.
- A lone tank can't truly hold both (**Targets**): Light bots deal half on Fjola, and an Eydis
  Pact still pulls her off.
- Deferred cleanup: each essence and orb trigger re-derives `GetWantedEssence` every tick. A
  per-bot, per-ms `thread_local` memo must match its `tv.essence` probe and the peer loop in
  `IsTwinPactInterrupter`, which reads other bots' wants.

## Round 2 (2026-11-28, on Custom 36e84ae56: the user's stack-plan decision)

**Data.** The core-sync report `scratchpad/coresync/coresync/coresync-val-kyr-twins.md`, traces
`649_{1,2,3}_val-kyr-twins_1795877601` (toc1 A, toc2 B, toc3 C, 25H on the build of `75bd5a0f4`):
wipes at 3:21 / 3:26 / 3:50, 31 / 30 / 32 deaths. Window 64's report was not written yet.

**Deaths by mechanic** (reader `--deaths`): toc1 Unleashed Light 17, Light Surge 7, melee 7; toc2
Light Surge 10, Unleashed Light 9, Dark Surge 5, melee 5, Twin Spike 1; toc3 Unleashed Light 20, Light
Surge 7, melee 3, Touch of Light 1, Dark Surge 1. First deaths: toc1 four at 1:06-1:07 to Light blasts
in the tunnel, toc3 three at 0:24 to the first burst.

**Picked: the door no longer keeps orbs off.** The world update `2026_11_21_00` (in core `36aa5ea3b`)
spawns 9 of the 88 Bullet Stalkers among the door stands; the ranged rows stood 0.4-1.5 yd from one,
so an orb spawned there blasts on them at its first pulse, and every orb leaving the back five walks
out through the stack. Orbs within 3 yd of a door stand went from 0 (40 traces to 11-26) to 13-15 a
minute. Not a bug: a plan change, decided by the user.

**Change.** The guides' stack plan, door code removed (`Jobs/TwinValkyrDoor` gone):

- `Jobs/TwinValkyrCamp`: two camps on Light 2 and Dark 1, every spot derived from the portal and
  `ARENA_CENTER` and checked against 74 arena traces (each stood on in 34-60 of them, z 394.4-394.8);
  the job deal (tanks, 4/2 soakers, the stack); the camp hold; the stand walk.
- `State/TwinValkyrTick`: the raid colour, camp and special cycle; the lust window on a brute-force
  shield or the 3rd special.
- `Jobs/TwinValkyrSoak` + pure `TwinValkyrSoakPlanner.h` (native test): soak jobs on the 12/10 yd
  ring, blast reach kept 7 yd off every other-colour player.
- `Jobs/TwinValkyrOrbs`: an orb a same-colour holder will meet first, its blast clear of the bot, is
  no hazard (the stack ignores soaked orbs, a soaker ignores the stack's).
- Wants: no Touch reason; tanks hold, stack the raid's colour, soakers their camp's; Vortex walks go to
  the nearest portal; no portal within 42 yd of an idle twin before the pull.
- Targets: `reach` (10 yd off the stand) replaces `door`; normal ignores a Pact on the raid's own twin.
- Removed: Touch swaps and their Nitro, the normal raid hold and its raid cover, door stands and hold.
- Probes: `tv.stand` (was `tv.door`), `tv.raid`, `tv.camp`, `tv.soak`; essence reasons `tank`, `stack`,
  `soak`.
- Reader: `--deaths`, `--specials`, `--stack` (replacing `--door`), `--orbs` by source orb and job.
- Staging puts the raid on the Dark camp's stands before the pull; the DC row needs no change.

**Next window should show** (`--summary`, `--stack`, `--orbs`): the camp move to the Light camp
within ~8 s of the engage with the stack's median under 2.5 yd once settled; soak jobs mostly
`caught`, soak-colour orbs near the stack mostly `soaked`, few `on stack` blasts; raid-colour blasts
`stack caught` with Empowered uptime on the stack; per special the table's swaps (stack in place,
soakers out and back), camp moves after each raid swap, `swap`/`brute` Pact answers as the cycle
says; Unleashed Light deaths near zero.

**Verdict on r1.** Works: every core-sync pull engaged with Fjola on the slot-0 tank.

**Questions for the user.**

- Q1. Soakers are ranged DPS only (hunters, shadow priests, the rest), never healers, 4 on 25-man and
  2 on 10-man. Wowhead prefers a disc priest and a resto druid among them. Recommended: keep DPS
  soakers; revisit only if the next window shows soakers dying to Vortexes they can't reach in time.
- Q2. Nobody catches orbs while the soakers walk for a Vortex of the raid's colour (~12 s), during a
  camp move or a shield swap's Pact; the stack dodges. Warcraft Tavern calls Divine Sacrifice and Aura
  Mastery for that window. Recommended: wait for the window's `--orbs` before adding a raid cover.
- Q3. Before the pull soakers fetch Light at Light 1 (~80 yd round trip), since Light 2 sits 8 yd from
  idle Fjola. Recommended: keep it; under DC the pull comes ~9.5 s after the portals.

## Round 3 (2026-11-28, window 65 on `3309198bf`: the stack plan's first window)

**Data.** `scratchpad/window65/window65/window65-val-kyr-twins.md`, 30 valid pulls (toc12's first
void), traces `649_{31..60,121}_val-kyr-twins_*`. Scratch passes over all 30: harmful blasts on the
stack by soaker colour, soak job and approach side; opener victims; paladin `toc.aura` duties and
AM/DS casts; floor cells near Light 1 over 90 arena traces.

**Deaths by mechanic** (144): Dark Surge 59, Light Surge 27, melee Fjola 22, Unleashed Light 12,
melee Eydis 12, Unleashed Dark 7, Touch of Darkness 3, Twin Spike 2; 20 pulls deathless. toc17 and
toc30 wiped at berserk (6:02, 6:14) after Eydis's 3:45 shield outlasted a lust-less brute (+40%).
toc5: two Light orbs from the tank side hit 17-18 stack bots at 1:08, 3 healers among 6 dead. toc23:
a Dark orb hit 14 stack bots 4.6 s into Eydis's Pact swap, 2 healers dead, then Dark Surge took the
rest. toc20 (kill, 7): scattered, its bear dead to Eydis at 3:38.

**Failure 1: the lust-less brute** (59 deaths). 17 brutes in 30 pulls: 11 under lust all broke at
8.3-13.3 s; of 6 without, 3 broke at 12.5-13.7 s, 2 held (`--pact` 649_48, 649_57 at 3:45) and 1
was cut by the kill. A plan change: Q4.

**Failure 2: harmful orbs on the stack** (85 blasts). 30 fell while no soaker held the harmful
colour, 0.5-15 s into a raid-colour Vortex or a raid swap: Q2's cover. 55 fell with soakers holding
it: 34 never had a soak job, 21 had one dropped 1-8 s before; 36 came from the rim behind the portal,
where the catch's blast reach falls inside 7 yd of the tank not holding the soak colour
(`ClearOfBlockers`, `TwinValkyrSoakPlanner.h:128`), so no job. 649_32 0:26.6 and 1:08.08: orbs from
(609.9, 169.1) and (597.8, 180.3) walked straight through the stack while the soakers stood 12-20 yd
off on the inward ring. A plan change: Q5.

**Failure 3: twins without threat in the opener** (bug). The tanks walk ~7 s from the Dark camp to
the Light camp casting nothing (649_55: the warrior's first cast at 7.19 s), and the first Surge's
heals and Lightning Shield procs at 2.07 s turned Fjola off her tank: 649_32 Tocvaa → Tocvak at
2.075, one 24k swing at 2.183, then a healer, a pet, the bear. 6 of the 10 deaths fell at 2.16-2.21 s
with Fjola 22-26 yd from her tank, inside taunt reach (30 plus both combat reaches); 649_55 and
649_48 lost the bear to Fjola at 6.3 and 7.7 s.

Review: the taunt-back was due from 2.075 and failed. 9 of the 10 deaths are B's, whose tanks enter
the pull bare: Defensive Stance at 6.7-7.6 s and Dire Bear Form at 7.1-10.5 s in every warrior and
druid pull, taunts only after (649_32: `taunt` IMPOSSIBLE at 7.278, `defensive stance` at 7.571,
Taunt 7.856; both bears died in caster form). `HoldTwin` (64) returns OK all walk and starves the
class stance nodes (29, 28). A and C's paladins taunt back in 0.05-0.4 s (649_33: flip 2.033, HoR
2.129), C's one death (649_47) to a swing 50 ms before it. The draft's opener taunt on a twin
already on her tank can't fix it: `Spell::EffectTaunt` matches no threat when the caster is the
victim, the tanks deal 0 damage to the twins in the first 5 s (10 pulls read), so it moves the flip
to the 3 s lock's end with the taunt on cooldown. Fix: `TwinTankFormSpell` (`Jobs/TwinValkyrTanks`):
in combat `HoldTwin` takes Defensive Stance or bear form before its taunt loop; the opener taunt is
gone.

**Q2 built: the orb cover** (`Jobs/TwinValkyrCover`, `tv.cover`). Window: a Vortex runs or no living
soaker holds the colour the raid doesn't. Due: a harmful orb's next 2 s pass within 4 yd of 3 stack
bots. Aura Mastery from the paladin holding the orbs' resistance aura, Divine Sacrifice from the
lowest-GUID bot paladin with it and Divine Guardian at 50%+, unless one is up; both class nodes held
all pull (the holy and prot strategies spent them 1-3 times a pull at random). Sized from `--specials`: soakers
off 2.6-3.5 s after the cast and back 0.2-1.4 s after its end, the stack on a new stand 3.6-9.1 s
after a move 11 s in, so windows of 10-25 s against 6 s of Aura Mastery or Divine Guardian: it
answers the orb, not the window's start. The resist holders were rets (B, C) or a ret and the holy
(A), all knowing Aura Mastery. toc23's blast did 11.4-11.7k after 20% resist on healers at 11-12k;
doubled Shadow Resistance (~33%) and Divine Guardian (−20%) leave ~8k.

**Q3 built: soak staging** (`StagingSoakSpot`, `Jobs/TwinValkyrCamp.cpp`): Light 1 + 7u +
(−3 ± 1.5, −3 ± 4.5)w, (551.3, 116.9) to (544.9, 123.3), 7.2-10.3 yd from the portal, 46.7-53.4 yd
from idle Eydis, stood on in 43-48 of 90 arena traces. At the engage Eydis takes her nearest player,
now a staged soaker 46.7 yd off (before: a Dark camp soaker, 51.4); window 65 shows her on the top
threat within 0.8 s (649_32, 649_55). Q1 needs no change.

**Reader.** `--cover`: each `tv.cover` window, its AM/DS casts with the caster's `toc.aura`, each
harmful stack blast inside under AM or not and its bots under Divine Guardian; tests in
`OrbCover`. `--tanks` adds each tank's first Defensive Stance or bear form from the engage.

**Next window should show.** `--cover`: AM on fire for Light windows and shadow for Dark, and DS,
cast 0-2 s before each harmful stack blast inside a window, those blasts under AM and Divine
Guardian, fewer deaths to them. `--tanks`: B's Defensive Stance and bear form within ~1.5 s of the
engage (window 65: 6.7-10.5 s), its Taunt and Growl from then; twin melee deaths in the first 10 s
down from 10 (B 9), a few left to the 2.07 s flip racing the taunt-back. `--essence`: soakers' pre-pull Light clicks at 10.3 yd or less with no
fetch walk; no soaker death before 10 s.

**Verdict on r2.** Works: Unleashed deaths 19 in 30 pulls against 46 in 3 on the door, A 10 of 10
clean. What remains is the brute rule and the soak ring's tank side, not the stack.

**Questions for the user.**

- Q4. On a shield of the raid's own twin where the cycle rule says brute (Wowhead: don't move
  twice), brute only with lust up or ready, else swap. Without lust 2 of the 5 brutes that ran out
  held, and each wipe followed at berserk; a swap here is an in-place click and one more camp move, now under the
  orb cover. Recommended: yes.
- Q5. Let soakers catch tank-side orbs: a catch past the tanks, 7+ yd off the tank not holding the
  soak colour (Wowhead's goalies ring the raid), with one soak slot moved to that side. 36 of 55
  stack blasts with soakers in place came from there. Recommended: yes.

**Shared code.** None changed; the cover calls `RaidHasDivineGuardian` and `FinishRaidCover`
(`RaidDefensive`) and reads the aura `RaidResistAura` elected.
