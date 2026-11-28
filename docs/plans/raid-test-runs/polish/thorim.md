# Thorim polish log (25-man hard mode)

Reader: `tools/botobs/bosses/thorim.py` (`--deaths`, `--phase2`, `--blizzard`, `--chains`, `--shelters`,
`--ringcone`, `--colossus`, `--chainwait`, `--ringwait`, `--chaintiming`, `--reaction`, `--frostnova`, `--spree`,
`--stalled`, `--drift`, `--swings`, `--gauntlet`, `--pettaunts`; the banner flags a starved server; `raidtest.py
report` runs `--summary` on every counted pull). Rounds 1-40: `history/thorim.md`.

## State

**Fight model.** The start pack (a mock fight in the arena) dies first; Sif casts Touch of Dominion 62507 20 s after
its last death, and phase 2 must start within ~150 s of that or she casts 62565 (normal mode: Thorim −30% health, no
Sif); hard up to ~151.4 s, normal from ~152 s (`--gauntlet`). Phase 2 starts only on a player's hit on Thorim from
above z 430, allowed once the Rune Giant dies. The arena squad holds the adds; the bot gauntlet squad (12, two
healers) pulls the lever, clears the corridor's two trash packs under the Runic Smash lanes, kills the Runic Colossus
(the leader tanks him ~4.4 yd south of him; Smash 62339, a 3 s cast, 37k in a 10 yd frontal cone), the ramp's Honor
Guards and Acolyte and the Rune Giant (held at (2187.79, −432.78)), walks the balcony and hits him from `BALCONY_5`.
No phase 2 by phase 1 + 5 min wipes the raid to the Lightning Orb. Segment medians (w63 hard and normal): pull to
lever ~28 s, lever to Colossus ~65, Colossus ~22, to the Giant ~22, Giant ~31, to phase 2 ~21. Phase 2: tanks hold
him on the tank spot (2110.75, −252.65), the waiting tank on the off-tank spot (2107.25, −252.65), a swap on every
Unbalancing Strike; he stands 4.5-4.8 yd off the tank spot; melee on a 3-slot ring (r 8.8, slots at anchor
+105/+180/+255°, his melee range 9.08), the slots composed off a lit cone ≥60° apart and off the anchor (R38 solves
them together when one alone can't); ranged on 6 camp spots with shelter rows from the Lightning Charge cone (lit
orb 4.5-5.3 s ahead); a camp bot mid-cast runs no AI until the cast ends (R36 breaks such casts). Chain Lightning
every 15 s, p50 0.1 s past a whole cycle after the one before; 8 targets at ×1.5 a hop, hop 8 yd (8.9 under
Heroism), **players only**. Hard mode adds Sif: Volley (−50% speed), Frostbolt (−65%), Blizzard (−65% in a zone;
its bunny walks a fixed path at ~7 yd/s dropping a 10 s zone every 2 s) and Frost Nova: she teleports every ~26 s
(landings ~+8.5, 34, 60, 86, 112, 137 … s), starts a 2.5 s cast 2.5 s later, and roots everyone within 15 yd for
6 s, the root landing 4.8-5.2 s after the landing snapshot (all four Magic); the camp steps out of 16 yd (R37).
Sif is unselectable. **His swing:** 1.5 s, each Lightning Charge stack (one a cone, every 15 s from ~+16 s) +15%
melee haste and damage, the tanks' slows hold him at 1.2x 90-98% of the time, so gaps run 1.8 / (1 + 0.15 n) s.
Only a parried white swing hastens him (`Unit::DealMeleeDamage`), never a special attack: parry-cut gaps (under
0.8 of the hasted swing) w64 3.6% with the waiting tank's swings held, 1.1-2.2% with no ring melee in his front half.
Killing Spree puts a rogue 3.3 yd behind him for 2.5 s. **Guardian taunts:** since core `c3e629753` Spirit Wolves
autocast Twin Howl 58857 (10 yd, 6 s, every 15 s from ~80 ms after Feral Spirit), which spends his **taunt DR**
(0x80000): the fifth taunt in a row and all until 15 s after the last fades are immune; R41 turns the howl off
after each summon's first.

**Gate.** From `e976e0bd8` (w63) Thorim's nodes and tick run only while he is `IN_PROGRESS` (his `JustEngagedWith`
to the reset or kill), but for the between-pulls rows (nature resistance, aspect hold, fall rescue, the follow-master
reset row); the per-bot stale reset is a fight-end reset (`70379252c`). w63-w64 showed no change it explains.

**Rosters.** From window 34 every pool carries all eleven professions at 450 with their perks and enchants: compare
only windows from 35 on. Tanks: A paladin + DK, B warrior + bear, C paladin + bear (bear or DK as corridor tank).
Four healers at 25 (user). Every design has an enhancement shaman (Feral Spirit).

**Pace.** The banner flags a pull with over 10% of its time in snapshot gaps past 350 ms (w58-w64 none).

**What kills raids.** Hard mode at ilvl 226 is a race against the Lightning Charge ramp (his melee per second on a
tank grows (1 + 0.15 n)², n +1 every 15 s): the raid takes ~66-69 points of his health by +140 s (w64 A 68.8, B
67.8, C 66.5; w63 69.5, 66.2, 65.2), so a kill needs ~+200 s, and the tanks fall first: first tank death p50 A
+169 (1 of 9 none), B +157, C +168 (w63 A +187, 5 of 9 none, B +139, C +156), by Thorim's melee mostly, then
Unbalancing Strike. After it Thorim's melee kills the raid. Deaths before the first tank death, w64 hard pulls, 28
(w63, 23): Chain Lightning 25 (24), Lightning Charge 22 (13), Blizzard 8 (4), Volley 7 (9), Frost Nova 3 (5),
Frostbolt 3 (3), Unbalancing Strike 2 (2), Thorim melee 1 (5). Normal mode: kills with 0-4 deaths.

**Compositions** (w64, build 75bd5a0f4 with R40 on core 36aa5ea3b and the upstream module merge `af193deec`; one
pull per pool; unstarved). Hard mode in 28, normal in 2 (A uld25, C uld12), both kills with 0 deaths. Hard-mode
clean kills: A 3 (uld7 1, uld22 5, uld28 2), B 0, C 0: 3 of 28 (w63 7 of 23). Other hard kills A uld1 7; C uld18 12,
uld27 12 (6 of 28, w63 11 of 23; A 4 of 9, w63 9 of 9). Wipes: A uld4, uld10, uld13, uld16, uld19 (2.4-7.2% left);
B all ten; C uld3, uld6, uld9, uld15, uld21, uld24, uld30.

**Open failures, ranked** (w64):
1. The race: tank attrition under the stack ramp and healer mana; B 0 of 10 hard kills. A's tanks fell earlier
   (+169 against +187) with its damage by +140 s unchanged; A and C healers' mana at +120 s 38% and 46% (w63 46,
   53), B 30 (30), not traced (the upstream module merge is in this build). Four healers stay.
2. Guardian taunts (R41): Twin Howl took him 93 times in phase 2, 32 stretches off the tanks before the first
   tank death (96 s), C uld6, uld9, uld24 17-23 s (taunt DR); unanswered Unbalancing Strikes 2 → 16.
3. Chain Lightning 25 before the first tank death: no cluster.
4. Lightning Charge 22 before the first tank death (w63 13).
5. Late gauntlet: 2 of 30 normal mode (w63 7); Touch of Dominion to phase 2 p50 142.7 s (142.8).
6. Blizzard 8, Volley 7, Frost Nova 3 before the first tank death.
7. Phase 1 (all pulls): Runic Smash 3, Iron Honor Guard melee 3, Colossus Smash 2, Rune Detonation 2.
8. Blizzard on the tanks (~23% of their intake; the user keeps the waiting tank there); self-res into hazards (shared
   res code); a healthstone use stops a walking bot (`UseItemAction` StopMoving, shared).

**Fixes in place** (round: fix — verdict):
- R1-R5: no DPS pick before Thorim is in combat; arena anchors once he is (user); lever from touching distance; the
  leader walks to the Rune Giant once the first Colossus doors open; a corridor bot past `BALCONY_5` may hit him —
  held.
- R6-R9: `RingBodyBridgesChain` breaks the deadband; gauntlet non-healers don't trail the leader while fighting;
  off-tank spot (user), only the tank he hits takes the tank spot; corridor packs one at a time — held.
- R10-R14: lever wait, Colossus pulled from his 29-30 yd stop, Rune Giant hold, balcony walk, holder arrival 1 yd
  exact, ring anchor at the tank spots' midpoint plus `RelatchRingAnchor`, lane waypoints near y −360, squad
  gathered within 20 yd before the Colossus pull (user) — held.
- R15-R16: cannot-reach step; corridor flee hold, Revive Pet hold on Sif's clock — held.
- R17-R20: covered ring melee step out of Blizzard, `avoid aoe` off ring melee (user); swap only within 8 yd of the
  tank spot; class taunts from past 8 yd held while he's on a non-tank or nobody, anchor exempt; the anchor with its
  taunt cooling gets no spot while he's loose — held.
- R21-R22, R27-R28, R32: Blizzard step lead passes out of the camp's and other slots' jump, 11 yd off the bunny's
  remaining walk, its next 8 yd counted as Blizzard, re-step while in another slot's jump, never across the lit
  cone — held.
- R23-R24: camp cone step 45° off the cone; channels break in the lit cone; ring walks across the lit cone hold —
  held.
- R25: gauntlet healers trail 15 yd short of the leader — held.
- R26, R29, R33: camp walks for orb 1 or 2 past another slot's body and ring walks under the lit orb ending in
  another group's jump wait for the chain (user), capped at the predicted cast + 0.5 s — partly held.
- R30: `killing spree` held for ring bots outside 5.5-9.0 s after the lit stamp — held.
- R31: phase 2 walks re-issue once stalled 500 ms; the waiting tank holds its charges — held.
- R34: `reach melee` held for ring melee — no effect, backed out in R35.
- R36: a lit orb breaks a camp bot's cast in the cone; a camp re-target clears its own booking — held (w60).
- R37: ring side slots at ±105° (user) — front-half melee fell in w61; camp Frost Nova step with cast breaks (user)
  — held (near-rooted 456 → 70 → 61).
- R38: `ComposeRingSeparated` solves held slots together — held (casts with two slots under 60° 67 → 2, slot-to-slot
  chain deaths 18 → 7); Frost Nova step out of other groups' jump — mixed (camp hops through a stepper w62 7, w63 3).
- R39: the waiting tank holds white swings on him until its taunt (user); reader `--swings` — held (melee started 0
  in every hold, w63 and w64).
- R40: the waiting tank's weapon strikes back, `melee` and on-next-swing strikes held (user) — held (w64: B and C
  +1.5 points by +140 s, first tank death 12-18 s later; A no gain).
- R41: bot guardians' taunt autocasts off (shared code since lane AT); reader `--pettaunts` — pending.

**Tried and rejected:**
- Balcony runner: the user ruled it out (phase 2 with the squad deep in the corridor).
- The waiting tank stepping out of Blizzard: user no (R18); R19 found no step point out of hop range for a whole sweep.
- A whole-ring rotation off the cone: built and deleted (two whole-ring turns per orb cycle; boss doc).
- The solver trading bearings for Blizzard: removed in R17 (swung slots onto each other).
- A bearing threshold for the ring re-latch: left 16-29% (R13).
- Moving the tank anchor east: breaks 11 of 18 camp points (boss doc).
- A 10-20 yd lookahead of the bunny's walk instead of all of it (R22).
- A body-clearance first pass for the camp cone step: saved 4 of 16 dying walkers against 6 (R23).
- The chain wait without a reach guard or with a fixed 1.5 s cap (R26 replay).
- The ring step kept on its own side of the bunny's path; a 10 yd ring lookahead (R27 replays).
- The ring chain wait also from a spot already in another group's jump (R29 replay).
- Kicking Sif's Frostbolt: she is `UNIT_FLAG_NOT_SELECTABLE` (R34).
- A Blizzard step inside his melee reach: no such point clears the zones and the other slots (R34 geometry).
- Holding `reach melee` for the ring (R34): drift and slot-to-slot chain deaths unchanged (R35).
- Holding the waiting tank's weapon strikes (R39): they never hasten him, and B and C lost damage (R40).

**User answers in force:**
- 2026-11-22: hold the arena group at the drop until Thorim is in combat; off-tank spot (2107.25, −252.65), only the
  waiting tank stands there.
- 2026-11-23: no balcony runner, make the gauntlet clear faster; the gauntlet tank waits at the lever and pulls the
  Colossus from his 30 yd stop; the Giant is walked down to ~15 yd of the add fight; one more lane waypoint near
  y −360.
- 2026-11-24: covered ring melee step out of Blizzard and walk back, `avoid aoe` off ring melee; the waiting tank
  does not step out of Blizzard.
- 2026-11-24: keep polishing Thorim on the 226 rosters with no end condition; the stop rules stay waived for him, as
  for Algalon, and he is not closed on mechanics.
- Bot tanks spend defensives from their class triggers only.
- 2026-11-25: camp walks for orb 1 or 2 past another slot's body wait for the chain (R26); ring walks and steps under
  the lit orb ending in another group's jump wait for the cast (R29; R33 moves the cap to the predicted cast).
- 2026-11-26 (answered twice): no fifth healer; keep 4 healers and keep polishing. Don't ask about a fifth healer
  again unless something new changes the picture.
- 2026-11-27: the ring's side slots at anchor ±105°; camp and healers within 16 yd of Sif's landing walk to 16+ yd
  before her Frost Nova, ring melee and tanks stay.
- 2026-11-28: the waiting tank holds only its auto-attack on Thorim until its taunt lands, keeping weapon strikes,
  spells, buffs and defensives (R38 Q1, revised by R39 Q1; built in R39-R40).

**Open questions:** R41 Q1 (the guardian taunt toggle in shared code for every raid).

## Round 41 (window 64: build 75bd5a0f4 with R40 on core 36aa5ea3b; window 63: build e976e0bd8 with R39)

**Data:** `window64-thorim.md` (session scratchpad `window64/window64/`); w64's 30 traces (epochs
1795880085-1795880892) and w63's 30 with `--summary`, `--swings`, `--gauntlet` and the new `--pettaunts`; scratch in
the session scratchpad `thorim_r41/` (per-composition aggregates, Thorim's stretches on non-tanks by victim, Twin
Howl takes, unanswered strikes, his health lost by +60/+100/+140 s).

**Pace:** unstarved (no pull flagged).

**Stop rules:** waived for Thorim (user, 2026-11-24). Hard-mode clean kills A 3, B 0, C 0 (the report's 4/0/1
counts uld25 and uld12, normal mode). Not polished.

**Build changes besides R40:** core 36aa5ea3b (upstream `0554bcdd6..69429067b`: nothing in `boss_thorim.cpp`, the
threat code or aura handling; `c3e629753` makes guardians autocast every autocastable spell); the module's upstream
merge `af193deec` (spell rank pick without mana save, ConserveMana removed, party dispel range, paladin Hand spells);
other lanes' Yogg-Saron, Hodir, Mimiron, Algalon and ToC files.

**Per pull** (hard unless noted; kill or wipe, deaths, first tank death):
A: uld1 kill 7 (+160), uld4 wipe 32 (+166), uld7 kill 1 (none), uld10 wipe 32 (+199), uld13 wipe 32 (+166), uld16
wipe 33 (+167), uld19 wipe 33 (+169), uld22 kill 5 (+191), uld25 normal kill 0, uld28 kill 2 (+178).
B: uld2 wipe 30 (+168), uld5 wipe 29 (+107), uld8 wipe 31 (+168), uld11 wipe 29 (+178), uld14 wipe 30 (+137), uld17
wipe 31 (+153), uld20 wipe 31 (+160), uld23 wipe 30 (+106), uld26 wipe 30 (+157), uld29 wipe 30 (+122).
C: uld3 wipe 32 (+168), uld6 wipe 31 (+122), uld9 wipe 32 (+175), uld12 normal kill 0, uld15 wipe 31 (+188), uld18
kill 12 (+179), uld21 wipe 32 (+179), uld24 wipe 30 (+148), uld27 kill 12 (+152), uld30 wipe 32 (+119).

**R40 verdict** (hard pulls, w64 against w63): melee started 0 in all 28 holds, the weapon strikes among the other
casts on him (Heart Strike, Death Strike, Shield of Righteousness, Hammer of the Righteous, Mangle, Devastate), no
Heroic Strike, Maul, Cleave or Rune Strike in a hold; parry-cut gaps A 3.0 → 3.3%, B 6.1 → 4.5, C 3.3 → 3.0, with no
front-half melee A 1.6 → 1.7, B 4.8 → 1.1, C 1.3 → 2.2. Health lost by +140 s A 69.5 → 68.8 points, B 66.2 → 67.8,
C 65.2 → 66.5; first tank death B +139 → +157, C +156 → +168, A +187 → +169 (none 5 → 1). Held for B and C; A's
earlier tank deaths come with the wolves and the merge in the same build, one build.

**Failure picked: the race (rank 1), through its new contributor, guardian taunts (rank 2).** Every pool has an
enhancement shaman. w64 had 121 phase 2 Twin Howl casts (w63 0); 49 took Thorim, 93 stretches on a wolf in all, 32
before the first tank death (96 s). uld6 (`603_262`, C): Twin Howl +13.37, wolf his victim +13.48, Righteous
Defense back +13.68, wolf again +14.44 (its 6 s taunt still on him), the owner Uldwaj +15.93, ring melee Uldwai
+19.99; seven taunts (Hand of Reckoning +16.67, +22.84, +28.96; Growl +17.43, +25.52; Righteous Defense +21.66,
+29.92) did not take him back until Growl +33.53; three ring melee died to one Chain Lightning at +42.0. uld9 17.3 s
and uld24 23.1 s ran the same way. Unbalancing Strikes no living tank answered within 15 s rose 2 → 16, 12 with a
howl in the 12 s before. Cause: core `CharmInfo::InitCharmCreateSpells` (`CharmInfo.cpp:122-131`) now enables
every autocastable charm spell and `PetAI` casts it (`PetAI.cpp:247-300`); the module's
`TogglePetSpellAutoCastAction` (`PetsAction.cpp:342-405`), which turns pet taunts off when the group has a tank,
reads only `bot->GetPet()`, never a guardian. A bug: no strategy asks a pet to take him.

**Review:** the seven failed taunts are his taunt DR (`flags_extra` 0x80000, `creature_template.sql`; boss doc §
Somebody has to hold the boss). uld6: Hand of Reckoning +0.39 and +10.61, the +13.37 howl (aura to +15.9, 42%) and
Righteous Defense +13.50 (27%, so the wolf again +14.44) spent all four levels; every taunt to +30.9 landed immune
(Hand of Reckoning +16.67, +22.84, +28.96 without the 67485 rider the earlier ones drew); Growl +33.53 took him.
uld9 (`603_258`, Righteous Defense +39.14) and uld24 (`603_282`, +36.11) fit the same. The fix still holds: fewer
howls spend fewer levels; each summon's first howl and the tanks' own taunt-backs still spend them (uld6's Hand of
Reckonings at +183.94 and +190.08, him on non-tanks, landed immune).

**Fix** (Thorim files only): `ThorimTickGuardianTaunts` (`ThorimPets.cpp`), called from `TickThorim`: for each
living non-pet, non-totem unit the bot controls, every enabled charm spell with `SPELL_AURA_MOD_TAUNT` or
`SPELL_EFFECT_ATTACK_ME` goes off via `CharmInfo::ToggleCreatureAutocast`, noted as `thorim.guardiantaunt`. Both
phases, 10 and 25, normal and hard; a real player's own wolves are his. The first howl of a summon lands p50 79 ms
after Feral Spirit, before the owner's next tick, so it stays (9 of the 49 takes). Reader `--pettaunts` with tests;
boss doc § Pets.

**Next window should show** (hard pulls): `thorim.guardiantaunt` notes in every pull; phase 2 Twin Howl casts
down from 121 to one per summon (~2-3 a pull) and stretches on a wolf from 93 to under 20; no stretch over 5 s off the
tanks before the first tank death (w64 3); unanswered strikes back toward 2; A's first tank death back toward +187;
health by +140 s B and C not below w64's 67.8 and 66.5.

**Seen, not picked:** Lightning Charge 22 before the first tank death (13); A and C healer mana lower at +120 s;
Chain Lightning 25 (no cluster).

**Questions:**
- Q1 (shared code, every raid): since core `c3e629753` every bot enhancement shaman's Spirit Wolves taunt the
  boss they fight (Twin Howl, 10 yd), and only Thorim turns that off. Move the toggle into shared code, letting
  `TogglePetSpellAutoCastAction` also cover guardians, so every boss is fixed and pulled again? Recommended: yes,
  once w65 shows the Thorim version works.

**Shared code touched:** none (Thorim files, the Thorim reader and its test, the boss doc; the review added
Thorim and guardian taunts to the taunt DR lesson in `docs/engine/raid-mechanics-lessons.md`).

**Lane AT (Q1, user: shared now):** moved the fix into shared code. `ThorimTickGuardianTaunts` is gone;
`TogglePetSpellAutoCastAction::ToggleGuardianTaunts` runs as each bot guardian spawns, so a summon's first
howl is off too, and notes `raid.guardiantaunt` (`Twin Howl off`, `Spirit Wolf Leap off`); the group's
main tank counts however far away, for pets too, so the corridor's wolves are covered. Next window: those
notes in every pull instead of `thorim.guardiantaunt`, Twin Howl casts 0 in both phases.
