# Faction Champions: what six fast 25H kills do differently

Six recorded 25-man heroic kills against our 30 newest: Chronicle logs and traces
`649_241`-`649_274` `_1797764[56]xx`, 2026-12-20, roster designs A, B and C, all kills. Research only,
no code. Times are video time. **Inference** marks what the footage doesn't show directly,
**Estimate** a figure derived rather than measured.

Frames: `build-toc-wt/_guides/img/video/faction-champions/<video>-MMSS-<kind>.jpg`, first tile at
MMSS, every tile labelled with its time (`panel` = health bars, `plates` = nameplates).
Videos and transcripts: [SOURCES](../toc-speedrun-study.SOURCES.md).

Champion health: ours 4,193,280 and 3,354,624 (cloth) in the traces, 1.3x Classic's 3.226M and 2.580M.
`sntt` (Warmane) shows 3.57M and 2.86M. The boss doc's 4.64M and 3.71M are stale.

## TLDR

1. **All four kills with readable health bars put 56-66% of their damage on champions that aren't the
   focus target. We put 8% there.** That includes the slower `ash-tank` (56%) and `joardee-rsham`
   (59%), so "the fast two damage everything, the slow four focus" is wrong. Only `sntt` clearly kills
   one at a time.
2. **Our single-target damage is already higher than theirs**: ~115k/s on the kill target against
   55-87k/s. What we lack is the damage beside it.
3. **Much of that spread is damage our server doesn't reduce.** Champion's Aegis cuts area damage by
   75%, but not single-target DoTs, nor the diseases Pestilence copies. We veto DoT spreading because it
   breaks Polymorph and Fear, but the veto also covers the melee champions our DKs hold in Chains of
   Ice, which get no breakable control. Lifting it there: **Estimate −14 to −25 s** by roster.
4. **Each target switch costs us ~3.5 s of raid damage, 31 s a kill.** Raids that spread barely pay it,
   and `yep` calls the next target 20 s before the current one dies. Moving ranged bots on a few
   seconds early: **Estimate −7 to −14 s**.
5. **The fast kills' ball doesn't work here.** One tank holds most champions in at least four of the first
   six kills, in neither of the two seen later (`katsa-disc` 3:22, `warmane-tank` on 3.3.5). Our core re-deals champion threat every ~9 s and heroic champions can't be taunted.

## Where the time goes

| Kill | Time | Scaled to our health | Champion health per s | Same raid on Jaraxxus | Ratio |
|---|---|---|---|---|---|
| Ours, median of 30 (282-385 s) | 315 s | 315 s | 125k | 152k | 0.83 |
| `yep` | 121 s | 158 s | 250k | 253k | 0.99 |
| `staedt` | 129 s | 168 s | 235k | 232k | 1.01 |
| `joardee-rsham` | 199 s | 259 s | 152k | not usable | |
| `sntt` | 240 s | 282 s | 140k | 217k | 0.64 |
| `navion` | 221 s | 293 s | 134k | 164k | 0.82 |
| `ash-tank` | 235 s | 312 s | 126k | 174k | 0.73 |

"Scaled" is our 39.42M over their rate, which evens out 3 or 4 cloth champions. `joardee-rsham`'s
Jaraxxus plays at ~3x speed; its Champions part is real time (buff timers, `joardee-rsham-0820-cc`).
**We already use our damage as well as `navion` and better than `ash-tank` and `sntt`.**

| Our gap | to `yep` (157 s) | to `staedt` (147 s) |
|---|---|---|
| Raid damage (at their ratio we'd need 262 s and 257 s) | 104 s | 89 s |
| Target switches: 9 at ~450k lost each | 31 s | 31 s |
| Champion healing: 0.78M a pull, 2% | 6 s | 6 s |
| Rest: kiting, control and ice duties, area ban, less spreading | 16 s | 21 s |

- **Switch cost** (270 switches): raid damage runs 21, 47, 65, 91, 105, 116, 122, 131k in the first 8 s
  after a death, ~141k later. Bots retarget within 0.4 s, so the loss is travel (next target a median
  20 yd from melee, 24 from ranged), cast time and DoT ramp-up. Ranged lose ~220k, melee ~215k.
- **Idle** (over 2.6 s between offensive casts): warlock 35%, shadow priest 31%, mage 28%, rogue 26%,
  about half of it kiting. On Jaraxxus 1-12%.
- **Script**: threat re-dealt every ~9 s, no taunt on heroic, Aegis. No bot rule wins this back.

## What the raids do

**Gathering.** The champions land at the gate and stay there. `yep` and `staedt` fight one ball on that
spot, Death and Decay under it, melee inside, ranged ~20-25 yd off (`yep-0930-view`, `yep-0948-view`,
`staedt-1024-full`, `staedt-1100-full`). Death Grip brings in strays: `yep` 9:20-9:50 and 11:01-11:19,
`ash-tank` 11:22 (voice only). Lust comes at the pull (`yep`, `staedt`, `navion`, `sntt`), as ours
does at 4.3 s.

**Who holds them**
- `yep`: paladin tank Superpalaa is the target's target in 16 of 23 samples up to 11:00, none after.
  Damage dealers sit at 1.5-2.1M threat, the tank far above (`yep-0932-threat`).
- `staedt`: paladin Sacred tops the threat list on the Warrior, Rogue, DK and Ret in most frames to
  11:36 (`staedt-1024-full`, `-1100-full`).
- `joardee-rsham`: nameplates name paladin Leonhands as target of the Rogue, Warrior, Warlock, DK and
  Shadow Priest (`joardee-rsham-0820-cc`).
- `navion`: druid tank Faceblok holds Warrior, Rogue, DK, Mage and Shadow Priest, Army of the Dead three
  of them at 10:18-10:30 (`navion-1018-cc`). His account (11:16): hit them early, use defensives.

**Damage split**, champion health lost, net of healing. "Focus" is whichever champion falls fastest in
each interval, which flatters the focus share:

| Kill | Frames | Focus | Others | Share on others | Each other champion |
|---|---|---|---|---|---|
| `yep` 9:32-11:30 | `yep-0930-panel`, `-1030-panel` | 87k/s | 166k/s | 66% | 15-31k/s |
| `staedt` 10:24-12:09 | `staedt-1024-plates` | 85k/s | 163k/s | 66% | 16-28k/s |
| `joardee-rsham` 7:53-10:57 | `joardee-rsham-0745-panel` | 64k/s | 94k/s | 59% | 6-34k/s |
| `ash-tank` 8:32-12:08 | `ash-tank-0824-panel` | 55k/s | 71k/s | 56% | 6-16k/s |

- `sntt` hardly spreads: its Resto Druid goes 99 → 92% in 133 s off target (`sntt-0625-plates`).
- The recording warlock in `yep` shows the method: a new target almost every 4 s, his Corruption timer
  running on the Hunter, Holy Priest, Ret, Resto Druid and Rogue in turn, 5th-7th on the meter among
  the DKs (`yep-0932-threat`, `yep-0936-meter`).
- `yep` fields 7 unholy DKs and 4 warlocks. Raids swap in extra DKs for this boss, nine in one
  (`sarthe-prog` commentary, 12:31-14:05, 15:15).

**Control, interrupts, dispels**
- No Polymorph, Cyclone or Fear seen on a champion in the sampled frames of `yep`, `staedt`,
  `joardee-rsham` and `ash-tank` (sampled, not watched end to end). `navion` calls for a sheep on the
  Hunter (10:18, 10:31), who is at 100% past 11:07.
- Interrupts replace control on healers. `yep` names a kicker per healer before the pull (9:08-9:13).
  `staedt` leaves all three healers alive to ~12:00 and interrupts Lesser Healing Wave, Flash Heal and
  Hex throughout (`staedt-1024-full`, `-1100-full`).
- Champion Bloodlust: `yep` strips it from eight of ten within 2 s, from all by 9:50 (`yep-0930-panel`).
  `ash-tank` calls a Mass Dispel at 8:38, yet two still have it at 9:04.

**Deaths**: none seen in `yep` (`yep-1134`), at least two in `ash-tank` (8:44, 10:24,
`ash-tank-0824-full`), the others not established. Ours: median 1, 11 of 30 clean.

**Kill order.** All have Rogue, Warrior, DK, Hunter and, but for one, Mage (`sntt`'s Rogue death not read):

| Kill | Also in the line-up | Order of death |
|---|---|---|
| `yep` | RSh, RDr, HPr, SPr, Ret | RSh, Warrior, HPr, RDr, Hunter, Mage, SPr+Rogue, DK, Ret |
| `staedt` | the same | Warrior, Rogue, DK, then HPr, RSh, Ret, the rest, Hunter last |
| `joardee-rsham` | Enh, HPr, HPal, RDr, SPr, Lock, no Mage | Enh, HPr, HPal, RDr, Lock, Warrior, Rogue, DK+SPr, Hunter |
| `ash-tank` | RSh, HPr, HPal, SPr, Lock | RSh, Rogue, Warrior, DK, HPr+Lock, HPal, SPr, Mage+Hunter |
| `navion` | RSh, HPr, HPal, SPr, Lock | RSh, HPal, HPr, Warrior, Rogue, DK, casters |
| `sntt` | RSh, RDr, HPr, Ret, Lock | Ret, Warrior, DK, Lock, Mage, Hunter, the three healers last |
| Ours | drawn per pull | healers, casters, melee (`FactionChampionsCommon.h:105`) |

- They share no order. The same ten went Resto Shaman first (`yep`) and healers late (`staedt`), 8 s
  apart. The Warrior is among the first four in five of six, which a ball needs (Bladestorm, fear).
- Our median barely moves by line-up: Enhancement ~315 s (8 pulls), Retribution ~314 s (12, closest to
  `yep`'s ten), Balance ~308 s (5), Shadow Priest ~315 s (5).

## Video against ours

| Topic | Videos | Ours | Gap |
|---|---|---|---|
| DoTs beside the focus | On nearly every champion, 4 of 4 readable kills | Zeroed on all but the kill target (`FactionChampionsMultipliers.cpp:111-134`) | The veto also covers iced melee champions |
| Area damage | Death and Decay, cleaves in the ball | Suppressed (`FactionChampionsMultipliers.cpp:27`, `:70`) | None: −75%, breaks control |
| Next target | Called before the death (`yep` 10:37, druid at 35%; `ash-tank` 9:46, Rogue at 5%) | Latch moves on death (`FactionChampionsTargets.cpp:381`), focus follows (`FactionChampionsActions.cpp:14`) | 31 s a kill |
| Holding | One tank | Chains of Ice, control, kiting | Core rule |
| Healers | Kicked, or killed first | Killed first, others controlled | None: 2% of our damage |
| Champion lust | Gone in 2-4 s at best | Median 5.2 s per champion; 3 of 30 deaths inside it | None |

**Core facts** (`src/server/`): Aegis (aura 229) applies in `Unit::CalculateAOEDamageReduction`
(`Unit.cpp:16284`), called only for area auras and area or cleave hits (`SpellAuraEffects.cpp:6450`,
`Spell.cpp:8872`, `spell_dk.cpp:360`). Corruption, Unstable Affliction, Vampiric Touch, Shadow Word:
Pain, Moonfire, Insect Swarm and Serpent Sting tick in full, as do diseases Pestilence spreads
(`spell_dk.cpp:1910`). `boss_faction_champions.cpp:106` `RecalculateThreat` resets every attacker to
10M times a modifier (`:76`): casters weigh low health and ignore distance to 35 yd, melee weigh
distance and armour, so a tank's own threat is wiped each time.

## Proposals

### 1. Spread DoTs onto the iced melee champions

- **What bots do**: the Affliction and Demonology warlocks, Shadow Priest and Balance druid keep their
  DoTs on each champion a DK's ice duty names, besides the kill target. Never on another champion, nor
  the un-iced Warrior, whose Repentance, Blind and Freezing Arrow need him clear of DoTs
  (`FactionChampionsDefencePeel.cpp:98`). Instants first while kiting, when these bots idle anyway.
- **Evidence**: 4 of 4 readable kills, and two seen later: `katsa-disc`'s warlock is off the kill target in 3 of 6 samples
  (`katsa-disc-1155-target-sheet`), and `warmane-tank`'s Resto Shaman falls to 24% before his turn. The boss doc's veto rests on 25H 2026-10-21, where spread DoTs
  broke control on casters. It never tested iced targets alone, and the control duty skips those.
- **Gain (Estimate)**: DoT damage per s on one more target, from our logs: Corruption 2.2k, Unstable
  Affliction 1.1k, Vampiric Touch 2.0k, Shadow Word: Pain 1.3k, Insect Swarm 1.8k, Moonfire 0.8k,
  Demonology Corruption 0.75k. Iced champions off the kill latch: 2.44 with three DKs, 1.75 with two,
  in reach 68-85% of the time. Gross, minus casts taken from the kill target: A 17.7 − 6.6 = +11.1k/s
  (−25 s), B 12.7 − 4.7 = +8.0k/s (−19 s), C (no Balance druid) 8.8 − 3.0 = +5.8k/s (−14 s).
- **Risk**: medium. The Shadow Priest and Balance druid join the melee champions' pick lists more often
  (warlocks already draw 34-49% of their time). Each champion still chases one raider, so who runs
  changes, not how many. Healers and casters die ~5% later, and our roots and fears on an iced champion
  end sooner. Watch the four-melee line-up, the only one that still wiped.
- **Code**: the veto above, plus a `TargetValueExclusionType::DebuffTarget` answer in `ToCRaidStrategy`
  leaving only the iced ones and the kill target (model: `BTStrategy.cpp:465`). The shared picker takes
  the highest-health attacker without the DoT (`AttackerWithoutAuraTargetValue.cpp:16`). Balance's
  nodes sit at 5.1-5.2 (`GenericDruidStrategy.cpp:173`), so check that they fire at all.
- **Test**: 30 pulls at 25H and a 10H check. Works: damage off the kill target from 8% to 14% or more,
  median 315 → 303 s or less. Back out: median deaths above 1, a wipe on the four-melee line-up, or
  `--cc` uptime on casters and healers down over 5 points. 30 pulls separate ~8 s, so don't judge on fewer.

### 2. Move ranged bots on just before the kill target dies

- **What bots do**: once the kill target has ~3 s of raid damage left (~10%), ranged damage dealers
  start on the champion the latch will pick next; melee and pets finish. The next target's control duty
  stops at the same moment, or the first bolt breaks it and Cyclone eats the rest.
- **Evidence**: early calls in 2 kills (table above) and our 270 measured switches. The boss doc has
  nothing tried or decided on it.
- **Gain (Estimate)**: half to two thirds of the ranged ~220k over 9 switches is 1.0-1.3M, −8 to −11 s;
  range −7 to −14 s. Overlaps with proposal 1 on the melee champions, which would already carry DoTs.
- **Risk**: medium. A champion healer leaves control ~3 s earlier. A Divine Shield, Ice Block or big heal
  at 10% strands the ranged, so send them back once it is above ~15%.
- **Code**: a "next" pick beside the latch (`FactionChampionsTargets.cpp:317`), the focus action, the
  candidate list in `FactionChampionsCrowdControl.cpp`.
- **Test**: its own window after proposal 1. Works: raid damage over the 5 s after a death from ~66k/s to
  90k/s. Back out: champion healing above 4% of our damage, or more deaths.

## Not worth copying

- **The ball with a tank holding it**: a tank can't keep champions on this core, and stacked melee
  trigger the champions' area abilities, which need 3+ raiders in range.
- **Area damage and Pestilence**: a quarter damage; Pestilence reaches only ~1 more champion (0.8-1.35
  within 10 yd) and breaks control on casters. **Seven unholy DKs** are a roster choice, not a rule.
- **Dropping Polymorph, Fear and Cyclone**: their tank absorbs what our control prevents. Where no tank does, on Warmane, a
  warlock fears champions and a mage slows them all fight (`warmane-tank-0822-plates-sheet`).
- **A new kill order**: all ten must die and healing is 2%, so order moves our time by ~6 s at most.
- **Mass Dispel on champion Bloodlust**: our purges already end it in a median 5 s.

## Questions for the user

1. **May the warlocks, the Shadow Priest and the Balance druid put DoTs on the melee champions our death
   knights slow with Chains of Ice?** Today they put DoTs only on the kill target, because DoTs break
   Polymorph and Fear. The slowed melee champions never get Polymorph or Fear, so nothing breaks there.
   I expect kills 14-25 s faster. The price: the Shadow Priest and the druid get chased more often.
   **Recommendation: yes, as the first test.**
2. **May ranged bots leave a dying champion about 3 seconds early and start on the next one?** Every
   switch now costs about 3.5 seconds of raid damage. I expect 7-14 s. The price: the next champion,
   often a healer, is freed from crowd control about 3 seconds sooner. **Recommendation: yes, but in a
   separate test after the first, so we can tell which change did what.**
