# Polish log: Twin Val'kyr (25H)

Trace slug `val-kyr-twins`, raid `toc`, scenario `totc-twins` (Barrett 35770 gossip, `preDone` {0,1,2},
60 s first-pull wait, DC engages Fjola on slot 0 once she turns attackable). Reader
`tools/botobs/bosses/val_kyr_twins.py` (`--summary` is the banner, `--deaths` and `--specials`; also
`--stack`, `--essence`, `--touch`, `--pact`, `--orbs`, `--cover`, `--tanks`, `--targets`), tests in
`tools/botobs/tests/test_val_kyr_twins.py`, soak planner test `tools/nativetest/twin_valkyr_soak_test.cpp`.
Older rounds and the door plan's record: `history/val-kyr-twins.md`.

## State

**Fight model.** One shared health pool; each twin's Surge hits every holder of the other colour
every 2 s (25H 4.5k, ~33k/s raid-wide). A special every 45 s from 45 s, the four kinds (Light Vortex,
Dark Vortex, Fjola's Pact, Eydis's Pact) once each per cycle: a Vortex (6 s cast heroic, 5 s channel)
is lethal to the wrong colour, a Pact shield (1.2M on 25H) must break inside 15 s for the kick, else
the twins heal 50%. Heroic Touch: 60k over 20 s on one player of the other colour. Orbs: 16 of each
colour roam at 7 yd/s on chords between 88 rim stalkers (9 in the entrance tunnel since core
`36aa5ea3b`), bursts of 11-15 Light on 25-man; one meeting a player within 3 yd blasts everyone
within 6 yd for 15k on 25H unless they hold its colour. Berserk at 6 min heroic. What kills raids on
the stack plan: a Pact shield that outlasts a lust-less brute (+40%, then berserk at 6:00), and
harmful orbs on the stack, whose healer deaths turn every Surge lethal.

**Plan in force.** The guides' stack (round 2): the raid on one point beside a portal of the colour
it doesn't hold (Light camp by Light 2 when Dark, Dark camp by Dark 1 when Light), 4 soakers on
25-man and 2 on 10-man (ranged DPS, hunters first) catching the other colour's orbs on a 12 yd ring,
camp moves after a raid swap, Pact swaps by Wowhead's cycle rule, no Touch swaps. Round 3 adds the
soakers' staging by Light 1, the orb cover (Aura Mastery + Divine Sacrifice) and the tanks' opener
taunt. Detail: `docs/raids/trial-of-the-crusader/twin-valkyr.md` § Strategy.

**Compositions** (window 65, build of `3309198bf`, the stack plan's first window): A 10 of 10 clean;
B 6 of 10 (toc5 wipe 31, toc17 wipe 29, toc20 kill 7, toc23 wipe 30); C 9 of 10 (toc30 wipe 30).
The door plan was done at 25H and 10H through 11-26 and wiped every pool on core `36aa5ea3b`.

**Open failures, ranked** (window 65, 144 deaths in 30 pulls):

1. Berserk after a lust-less brute on Eydis's second shield (toc17, toc30: 59 deaths). Question Q4.
2. Harmful orbs on the stack: 85 blasts, a median ~10 stack bots each. 30 in uncovered windows (r3's
   cover); of 55 with soakers holding the harmful colour, 36 came from the rim behind the portal,
   where no catch clears the tank (Q5), and 21 had a soak job dropped 1-8 s before the blast (cause
   unread). Wipes toc5 (tank side, 1:08) and toc23 (uncovered after a Pact swap, 3:04).
3. Opener: 10 deaths in 8 pulls at 0:02-0:07, all to Fjola, 9 of them in B, whose warrior and druid
   tanks hold no Defensive Stance or bear form until 6.7-10.5 s, so no Taunt or Growl (r3's stance
   step).

**Fixes in place.**

- r1: the harness pulls (DC lane P, `0498f87`): works.
- r2: the stack plan: works, Unleashed deaths 19 in 30 pulls (the door on the new core: 46 in 3).
- r3: soak staging by Light 1, orb cover, tank stance or form first: verdict on the next window.

**Tried and rejected.**

- The door plan: core `36aa5ea3b` put 9 orb stalkers among its stands (orbs within 3 yd of a stand
  13-15 a minute, 0 before): 46 Unleashed Light deaths in 3 pulls.
- The 2026-10 centre stack, no soakers: 56 Unleashed hits in one 25H kill.
- A normal raid hold through a Light Vortex under Aura Mastery: went with the door, the stack swaps in
  place.
- Touch swaps: the Touch hurts only the touched since core `512343e24`, a swap at the Light camp
  strands a stack bot Light 40 yd from a Dark portal.
- An opener taunt on a twin already on her tank (r3 draft, dropped in review): `Spell::EffectTaunt`
  matches no threat then, so it only moves the flip to the 3 s lock's end with the taunt on cooldown.

**User answers in force** (2026-11-28).

- Replace the door plan with the guides' non-door plan (Wowhead "The Parse Strategy", Warcraft Tavern
  25-man).
- Q1: soakers stay ranged DPS only.
- Q2: Warcraft Tavern's Divine Sacrifice plus Aura Mastery on the orbs' resistance aura (Fire for
  Light, Shadow for Dark) whenever orbs may reach the stack while the soakers are away for a Vortex or
  the raid swaps colour.
- Q3: soakers wait before the pull on their own spots in click reach of Light 1, on its Light camp
  side, with margin outside 42 yd of both idle twins, take Light there and walk to the Light camp
  with the raid at the pull.

**Open questions.** Round 3's Q4 and Q5.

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
