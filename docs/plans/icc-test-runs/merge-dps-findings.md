# Merge DPS findings: windows 144 (`f1cd37a61`) vs 145 (`f094c7a60`)

**TLDR.** Melee damage dealers lost 2-6% of their damage, and casters did not change. Hunters gained.
Three changes explain the melee loss:

1. **Our upstream merge `111b14abc`, via #2870 (`df858fb7d`):** the enchant scorer now rates a
   weapon proc that does flat damage 14 times higher than before. Before every pull the test runner
   re-enchants the bots, and every melee bot except death knights lost its Berserking (or Black Magic)
   weapon enchant. The new enchant is most likely Giant Slayer, which only procs on giants and so
   does nothing in ICC. This is a bug, with a recommended fix below.
2. **Core upstream fix #28719 (`12297cf05`):** the off-hand penalty now applies to Frost Strike's
   off-hand hit and to Lava Lash. This costs frost death knights and enhancement shamans damage.
   Upstream intended this change.
3. **Core upstream fix #28409 (`f6d2fb1ba`):** the rogue T9 2-piece energy discount now ends after
   one ability. Before, every ability used it for its full 15 s. This only affects combat rogues in
   the 25n pools. Upstream intended this change.

The median damage dealer on Marrowgar 25n lost 1.4% of its damage per second, which matches the
1.2% longer kills. That was enough to tip Festergut 25h (15 → 9 kills of 30) and Blood-Queen 25n
(29 → 26).

Part of the Marrowgar 25n loss comes from none of the three: in window 145 most melee specs lost
9-12% of their damage in the first 30 s of that fight, while retribution paladins healed and melee
bots stood
without a target. The cause is not traced (see "Marrowgar 25n opening" below). It also means the
data shows no loss from cause 1 for retribution paladins.

## Method

- One pull per pool per boss per window, the same 26 characters per pool in both windows (pools
  `iccn1`-`iccn30` and `icch1`-`icch30`, character names `Icn*`/`Ico*` on 25n and `Ich*`/`Ici*` on
  25h; each pull takes 25 of them; item level identical per character in the DC records). Each
  character is compared with itself: change = B DPS / A DPS − 1, then the median per spec.
- DPS = growth of the snapshot `dealt` field (damage to non-raid units, pets included) divided by
  the seconds the bot was alive. `dmg` rows cannot be used: they record damage the roster *takes*.
- Kills only. p = Wilcoxon signed-rank on the per-character changes; CI95 = bootstrap of the median.
- The window 145 binary also carries a core upstream merge. The core checkout's reflog shows
  `d1a1b5463` from 7 Dec 22:26 until `2dedb3fe8` ("Merge upstream/test-staging", 209 commits) on
  12 Dec 01:11 (+0200). The window 144 binary was built 9 Dec 15:21 UTC and the window 145 binary
  12 Dec 09:16 UTC (trace header `bin`, the binary's file time). That the server was built from this
  checkout is not checked (it needs Docker).

## DPS per class and spec

Marrowgar 25n (30 pool pairs; Marrowgar code is untouched in the range). Pull length +1.2% (p 0.008).

| Spec | n | 144 median | 145 median | Change | CI95 | p |
|---|---|---|---|---|---|---|
| Rogue assassination | 28 | 9815 | 9275 | **−5.9%** | −7.9..−2.3 | <0.001 |
| Rogue combat | 30 | 9664 | 9078 | **−5.6%** | −9.6..−3.0 | <0.001 |
| Warrior arms | 30 | 8940 | 8623 | **−3.6%** | −4.8..−2.4 | 0.001 |
| Hunter survival | 20 | 8255 | 8046 | −3.5% | −4.7..−0.7 | 0.108 |
| DK frost | 30 | 8834 | 8335 | **−3.2%** | −5.7..−1.9 | 0.001 |
| Shaman enhancement | 28 | 9761 | 9491 | **−2.0%** | −4.3..−0.1 | 0.021 |
| Paladin retribution | 45 | 9590 | 9404 | **−1.9%** | −3.5..+0.9 | 0.025 |
| Druid feral | 20 | 8949 | 8932 | −1.1% | −4.1..+3.4 | 0.63 |
| Warlock demonology | 30 | 9120 | 9097 | −1.1% | −4.8..+3.1 | 0.52 |
| DK unholy | 30 | 9641 | 9499 | −1.1% | −3.2..−0.1 | 0.072 |
| Warlock destruction | 29 | 9922 | 9737 | −0.8% | −5.1..+1.2 | 0.32 |
| Druid balance | 20 | 8845 | 8813 | −0.4% | −2.5..+4.4 | 0.97 |
| Hunter marksmanship | 20 | 8170 | 8160 | −0.3% | −5.1..+2.7 | 0.97 |
| Mage arcane | 28 | 8859 | 8623 | −0.1% | −6.9..+3.0 | 0.75 |
| Warlock affliction | 30 | 9602 | 9409 | 0.0% | −5.4..+2.7 | 0.57 |
| Shaman elemental | 30 | 7720 | 8097 | +0.5% | −3.4..+8.8 | 0.30 |
| Priest shadow | 30 | 9495 | 9647 | +0.5% | −1.3..+2.1 | 0.59 |
| Mage fire | 20 | 9690 | 10048 | +2.6% | +0.3..+8.7 | 0.033 |
| Mage frost | 10 | 7353 | 7766 | +5.2% | −8.5..+10.1 | 0.72 |
| Hunter beast mastery | 20 | 7434 | 8040 | **+6.9%** | +4.8..+10.9 | <0.001 |
| All damage dealers | 528 | | | **−1.4%** | −2.1..−0.8 | <0.001 |

Pull-to-pull spread is wide (per-character IQR for a spec is often ±4%), so only the bold rows go
beyond noise. Counting only damage to the boss gives the same picture, a little stronger: assassination
−6.7%, combat −6.3%, arms −5.9%, frost DK −5.0%, ret −3.5%, unholy −3.1% (p 0.027), BM +9.9%.

Second check, same metric (each of these bosses got a polish round, so movement can differ):

| Spec | Marrowgar 25h | Festergut 25n | Rotface 25n | Blood-Queen 25n |
|---|---|---|---|---|
| Rogue assassination | −4.2% (p<0.001) | −6.6% (<0.001) | −5.3% (0.007) | −15.2% (0.006) |
| Rogue combat | +1.6% (0.68) | −4.6% (<0.001) | −4.7% (0.026) | −8.6% (0.021) |
| Warrior arms | −2.0% (0.68) | −3.1% (0.001) | +0.1% (0.81) | −8.5% (0.13) |
| DK frost | −1.5% (0.63) | −4.4% (<0.001) | −3.7% (0.004) | −3.9% (0.25) |
| Shaman enhancement | −2.5% (0.011) | −5.4% (0.001) | −5.0% (0.13) | −4.2% (0.23) |
| Paladin retribution | +1.0% (0.22) | −0.7% (0.17) | −1.7% (0.54) | −0.7% (0.99) |
| DK unholy | −0.1% | −0.8% | +2.3% | +5.7% (0.005) |
| Hunters (mm / sv / bm) | +7.9 / +7.4 / +7.7% | +0.5 / +1.0 / +1.4% | +5.8 / −0.8 / −0.9% | +8.0 / +2.9 / +2.0% |
| All damage dealers | +0.1% (0.36) | −1.9% (<0.001) | −0.8% (0.70) | −0.3% (0.71) |
| Pull length | +0.4% (0.63) | +2.5% (<0.001) | −0.1% (0.91) | +1.1% (0.004) |

Festergut 25h had only 6 pool pairs with a kill in both windows (enhancement −6.5%, assassination −4.8%,
frost DK −2.4%), too few to test.

## Cause 1: melee bots lost their weapon proc enchant (bug, #2870 `df858fb7d`)

**What the traces show.** On Marrowgar the Berserk buff (59620, Berserking enchant) appears in all
60 window 144 traces and in none of the 60 window 145 traces. Black Magic (59626) is gone the same
way from every melee bot that had it. Uptime of the buff on the bot itself:

| Spec | 25n: 144 → 145 | 25h: 144 → 145 |
|---|---|---|
| Rogue combat | Berserk 57.6% → 0 (30 bots → 0) | Black Magic 39.7% → 0 (30 → 0) |
| Rogue assassination | Berserk 45.5% → 0 (29 → 0) | Berserk 51.5% → 0 (30 → 0) |
| Warrior arms | Berserk 48.5% → 0 (30 → 0) | Berserk 57.4% → 0 (30 → 0) |
| Paladin retribution | Berserk 43.2% → 0 (50 → 0) | Berserk 50.1% → 0 (50 → 0) |
| Druid feral | Berserk 33.2% → 0 (20 → 0) | Berserk 34.6% → 0 (20 → 0) |
| Shaman enhancement | Black Magic 38.8% → 0 (30 → 0) | Berserk 56.9% → 0 (30 → 0) |

These procs still work. Two comparisons show it:

- Fallen Crusader procs through the same core path as Berserking (a combat-spell enchant), and
  death knights keep it unchanged: Unholy Strength frost 54.5% → 54.7%, unholy 63.9% → 64.1%.
- Casters keep Black Magic unchanged: arcane 27.6% → 26.2%, shadow 27.2% → 27.4%.

So the proc code is fine. What changed is which enchant the melee bots wear. No other weapon proc
took its place. None of the 120 Marrowgar traces has a row for Icebreaker (44525), Deathfrost (46579),
Mongoose (28093), Executioner (42976) or Tendon Rip (44622). Rogues carried Berserking on both weapons.
For example, rogue Icnkaf (guid 544162) in `631_10_lord-marrowgar_1796829793.ndjson` gets one logged
Berserk at 5.2 s, then two removals at 25.0 s and 34.8 s.

**Why the enchant changed.** The test runner re-enchants every bot before every pull:

- `RefreshMember` runs `maintenance` (mod-dungeon-clear `src/TestRun/DcTestRunRepull.cpp:1138`).
- `MaintenanceAction` calls `ApplyEnchantAndGemsNew()` (`src/Ai/Base/Actions/TrainerAction.cpp:220`,
  `:280`).
- That function scores every weapon enchant with `CalculateEnchant` and keeps the highest
  (`src/Bot/Factory/PlayerbotFactory.cpp:6019-6060`). Two kinds of bot skip the scoring
  (`:6009-6011`): frost death knights, who always get the fixed runeforge (`:147-163`), and bots that
  resolve to the sim BiS dataset, who get the dataset's enchant. The current `Playerbots.log` loads a
  dataset of 21 roster characters and no spec subjects (`21 roster raiders, 0 specs`). Not checked:
  whether any pool character is one of the 21. It changes nothing here, since the dataset path does
  not read the scores that #2870 changed.

A combat-spell enchant is scored as `CollectSpellStats(spell, 0.25f)` (`src/Mgr/Item/StatsCollector.cpp:557`).
It uses the default cooldown of −1 ms (`StatsCollector.h:78`), which the collector treats as a 5 s cycle.
For a proc that does flat damage (`SPELL_EFFECT_SCHOOL_DAMAGE`), the conversion to attack power changed:

- before, at `f1cd37a61:src/Mgr/Item/StatsCollector.cpp:307`: `float transfer_multiplier = 1;`
- after, at `src/Mgr/Item/StatsCollector.cpp:524`: `float transfer_multiplier = 14;`
  (`// 14 AP = 1 DPS`), added by #2870 `df858fb7d`.

Berserking itself is a fixed 120 AP in both builds (`f1cd37a61:…StatsCollector.cpp:427`, now
`:724-726`). Recomputed from the client DBC (average damage / 5 s × 0.25 × multiplier):

| Weapon enchant | Proc | Score before | Score after |
|---|---|---|---|
| Giant Slayer (3251) | Tendon Rip 44622, 237-323 damage, **giants only** | 14 AP | **196 AP** |
| Icebreaker (3239) | 44525, 185-215 fire | 10 AP | 140 AP |
| Berserking (3789) | +400 AP for 15 s (fixed value) | 120 AP | 120 AP |
| Deathfrost (3273) | 46579, 150 frost | 7.5 AP | 105 AP |

After the change Giant Slayer outscores Berserking for every bot scored as melee. Unholy death
knights still keep Fallen Crusader: their Unholy Strength uptime is unchanged. That its fixed 75
strength (`SpecialEnchantFilter`, `:851-854`) outscores 196 AP for them is inferred from that, not
computed. Tendon Rip only hits giants (`TargetCreatureType` 16), so in ICC the enchant does
nothing. That fits the missing proc rows. Black Magic's score for a melee bot was not computed. The
traces only show that every melee bot lost it while casters kept it.

**Not checked:** the actual enchant on the bots' weapons. It needs one read of the characters
database (`item_instance.enchantments` for a rogue's main hand should hold 3251).

**Size.** This data gives no clean number for one Berserking. Rogues and arms show the loss best:

- Assassination lost Berserking on both weapons and kept its rotation (Mutilate 11.1 → 10.7/min,
  Envenom 6.2 → 6.1/min, Hunger for Blood uptime 96% → 97%, poison procs within 2%). After the first
  30 s of the pull it lost 2.9% (Marrowgar 25n, p 0.004) and 3.3% (25h, p 0.002).
- Arms lost 4.2% after the first 30 s on Marrowgar 25n (p 0.006), but nothing beyond noise on 25h
  (−2.0%, p 0.68).
- Retribution paladins lost Berserking on both difficulties, yet show no loss beyond noise: Marrowgar
  25h +1.0% (p 0.22), Marrowgar 25n after the first 30 s −0.2% (p 0.54), Festergut −0.7%, Rotface
  −1.7%. Their −1.9% on Marrowgar 25n sits in the first 30 s (see "Marrowgar 25n opening").
- Feral druids lost Berserking too and show no loss (Marrowgar 25n −1.1%, p 0.63).

**Recommended fix** (in `src/Mgr/Item/StatsCollector.cpp`):

1. In `CollectSpellStats`, give no value to a damage proc whose spell has `TargetCreatureType` set.
   This covers the `SPELL_EFFECT_SCHOOL_DAMAGE` case (`:514`) and periodic damage. It removes Giant
   Slayer and Demonslaying.
2. Raise Berserking's fixed value (`:724-726`). It is 120 AP now. Its real worth is 400 AP times the
   45-57% uptime seen in window 144, so about 180-230 AP. Without this step, Icebreaker (140 AP) takes
   the slot after step 1. Icebreaker does about 10 DPS per weapon (3 PPM × ~200 fire, from
   `spell_enchant_proc_data` in the core's base SQL; the live table was not read), far below a
   400 AP buff.
3. Check after a test window: on Marrowgar 25n, Berserk uptime should be back at about 45-58% for
   rogues, arms, ret and feral, and Black Magic or Berserking back on enhancement.

The ×14 factor makes one point of proc damage per second worth what 14 AP add to one weapon's
white hits. Across a whole rotation, AP is worth more than that, so the factor probably overvalues
every flat damage proc. I did not measure this.

## Cause 2: off-hand penalty on non-physical weapon spells (core #28719 `12297cf05`, intended)

Outside the Marrowgar 25n opening (see below), frost death knights changed nothing visible:

- Their rotation is the same: Frost Strike 9.76 → 9.92/min, its off-hand hit 66962 9.71 → 9.89/min,
  Obliterate 6.51 → 6.66/min, Killing Machine uptime 18.0% → 18.7%.
- Their enchant is the same (fixed runeforge, Unholy Strength unchanged), and they move as much as
  before (14.35% → 14.31%).

Even so, they lost 3.2% (Marrowgar 25n; 2.7% after the first 30 s), 4.4% (Festergut) and 3.7%
(Rotface); on Marrowgar 25h −1.5% is within noise. Unholy death knights
use a two-hander, so they have no off-hand hit, and they show no such loss (−1.1%, −0.8%, +2.3%).

The core change is in `Spell::EffectWeaponDmg`. Before, at `d1a1b5463:src/server/game/Spells/SpellEffects.cpp:3818`,
the code read `if (isPhysical && (fixed_bonus || spell_bonus))`: a non-physical off-hand weapon spell
skipped the off-hand modifiers. Now (`2dedb3fe8`, `:3788-3833`) its damage is multiplied by
0.5 × the off-hand damage auras. Two spells the bots use are affected:

- the Frost Strike off-hand hit (66962, frost);
- Lava Lash (60103, fire, off-hand only; enhancement casts it 4.98 → 4.71/min on Marrowgar 25n).

On 25n, enhancement also lost Black Magic's haste (cause 1), which shows as fewer Flametongue
Attack procs (47.0 → 42.0/min). On 25h, where the lost proc was Berserking, Flametongue procs rose
(46.3 → 53.2/min) and Lava Lash too (4.69 → 5.94/min), yet damage still fell 2.5%.

Upstream calls this a correctness fix, and I did not check it against 3.3.5 beyond the PR. It trades
away damage that the old code gave too freely. It is not a bot bug, so no fix is recommended.

## Cause 3: power-cost aura charges are now used up (core #28409 `f6d2fb1ba`, intended)

Only combat rogues in the 25n pools have the T9 2-piece bonus. Its Clearcasting buff (67210) takes
40 energy off the next ability, has 1 charge and lasts 15 s.

Before the fix, at `d1a1b5463:src/server/game/Spells/Auras/SpellAuraEffects.cpp:1265`, the check
read `|| !spellInfo->ManaCost || !spellInfo->ManaCostPercentage`. Energy abilities have a fixed cost
and no percent cost, so they never used up the charge. Every ability got the discount for the full
15 s. Now (`2dedb3fe8`, `:1265`) one ability uses up the charge. In the traces:

- Clearcasting uptime fell from 20.0% to 2.4% (28 and 26 bots).
- Sinister Strike fell from 20.6 to 18.1 casts/min (−12%).
- Slice and Dice uptime fell from 99.2% to 93.6%, and Instant Poison procs from 71.3 to 65.4/min.

Combat rogues in the 25h pools have no T9 bonus (the buff shows on a 25h rogue in only 1-2 of 30
pulls per window). They lost only their weapon proc, and their DPS did not change significantly
(+1.6%, p 0.68). This is an intended fix with no bot change.

## Gain: hunters took Swordguard Embroidery (#2869 `6c16df309`, intended)

All 60 hunters wear Swordguard Embroidery (cloak, tailoring) in window 145, with 24-28% uptime of a
400 attack power and ranged attack power buff. None wore it in window 144. #2869 fixed how the
coverage factor is applied:

- before, at `f1cd37a61:src/Mgr/Item/StatsCollector.cpp:269`: `multiplier *= coverage;` applied the
  factor twice to the buff's second effect, the ranged attack power;
- after, at `:486`: `multiplier * coverage` applies it once per effect.

This explains part of the hunters' +6.9% to +7.9% (beast mastery 25n, all hunters on 25h).

## Marrowgar 25n opening: melee lost damage in the first 30 s (found in review, cause not traced)

On Marrowgar 25n, melee bots lost far more damage in the first 30 s of the pull than in the rest of
it. Per character, median change:

| Spec | First 30 s | Rest of the pull |
|---|---|---|
| Rogue assassination | −12.3% (p<0.001) | −2.9% (p 0.004) |
| Rogue combat | −11.6% (p 0.12) | −3.2% (p 0.001) |
| DK frost | −10.4% (p<0.001) | −2.7% (p 0.060) |
| Paladin retribution | −8.8% (p 0.017) | −0.2% (p 0.54) |
| Warrior arms | −6.4% (p 0.24) | −4.2% (p 0.006) |

Two things changed in those 30 s in window 145:

- Retribution paladins healed: 38 Flash of Light and 9 Holy Light on party members across 50 ret
  bots, against 1 heal in window 144.
- After the ICC opener released them (median 2.2 s in window 144, 2.6 s in window 145), melee bots
  spent more of the first 30 s with no target: arms 1.8 → 5.7 s per bot, ret 1.3 → 4.3 s, combat
  1.2 → 2.7 s, frost DK 1.5 → 2.4 s. Before these gaps the bot's last action was often a heal (ret),
  `icc lm move to stand`, `drop target`, or an action that runs only out of combat (`add all loot`,
  `clean quest log`).

Neither shows on Marrowgar 25h (ret: first 30 s +0.5%, 6 party heals in the first 30 s against 7 in
window 144) or Rotface 25n (no party heals by ret). The cause is not traced. `flash of light on
party` reads `party member to heal`, which #3106 (`bbd03857a`) rewrote, but why only Marrowgar 25n
changed is unknown.

So the Marrowgar 25n totals in the first table include this opening loss. The "rest of the pull"
column is the better measure of causes 1-3 there.

## Things checked that are not causes

- **Movement:** the share of time melee bots spend moving changed by 0.4 points or less (assassination
  11.7 → 12.0%, combat 13.7 → 13.3%, arms 15.3 → 15.1%, ret 12.6 → 12.3%, enhancement 13.8 → 13.6%).
- **Time with no cast:** the time per minute spent in gaps of more than 3 s between two casts
  changed by under 1 s for every melee spec that lost damage (assassination 21.6 → 22.2 s, combat
  17.4 → 16.8 s, arms 17.3 → 18.2 s, frost DK 16.2 → 15.9 s, enhancement 9.3 → 9.4 s, ret
  10.7 → 10.4 s; Marrowgar 25n).
- **Target swaps:** within ±0.5/min for every melee spec.
- **Raid support:** one Heroism per pull in both windows (Heroism uptime on melee 21.4% → 20.3%).
  Casts that put debuffs on the boss are unchanged within a few percent: Devastate 2.46 → 2.36/min,
  Curse of the Elements 2.40 → 2.34/min, Faerie Fire, and the Blood Frenzy and Trauma procs.
  Party auras on melee bots did move (mean uptime, Marrowgar 25n): Retribution Aura 17.2% → 3.7%,
  Devotion Aura 1.2% → 15.8%, Commanding Shout 16.6% → 4.4%. None of those adds melee damage.
  Heroic Presence (+1% hit from a Draenei in the party) fell 21.5% → 16.5%, a small loss for the
  few bots that lost it. Why the party auras moved is not checked.
- **Healing by damage dealers:** retribution paladins now cast `flash of light on party` 0.39/min
  on Marrowgar 25n (0.01 before). These heals sit in the first 30 s of the pull and are part of
  the opening loss above, so this is not ruled out as a cause there.
- **Shared ICC code:** the Marrowgar strategy and `RaidWide` are untouched in the range.
  `ICC/Shared/ICCSeams.cpp` only gained a Putricide hook (3 lines). `src/Util/EncounterHelpers.cpp`,
  which the Marrowgar jobs use, changed only in #3111 (`aaeb006af`, Sunwell): new helpers, renames,
  a same-map check in `FindClassRoleChoice` and `IsMechanicTrackerBot`, and `IsTauntAction`
  dropping its tank-only check (no ICC code calls it). The same melee loss on Marrowgar rules out the
  ICC polish rounds.
- **Other upstream changes:**
  - Core #28772 (`eb1136c11`) splits how attack power modifiers are stored and keeps their values.
    No module uses its hook.
  - #3082 (rogue poisons and assassination rotation) changed nothing seen in ICC: assassination
    casts almost no Rupture (under 0.3/min) in either window, and poison proc rates are within 2%.
  - #3094 (pet taunts off in raids): pets cast no Growl in either window.

## Questions for the user

1. **Should the weapon enchant scoring be fixed now, so melee bots get Berserking back?** Since our
   upstream merge, every melee bot except death knights wears a weapon enchant that does nothing in
   ICC. It explains most of the rogues' loss (4-7% on Marrowgar, Festergut and Rotface wherever they
   lost Berserking) and part of the arms loss. Retribution paladins and feral druids lost the
   enchant too but show no loss beyond noise. It is the part of the slower kills we can undo.
   The fix is the two-step change under cause 1: no value for procs that only hit one creature type,
   and a higher fixed value for Berserking. I recommend yes, in a short lane before the next test
   window. #2870 is upstream code, so the same fix could also go upstream afterwards.

2. **Should the two core fixes count as the new normal?** The off-hand penalty on Frost Strike and
   Lava Lash and the single-use rogue T9 discount cost frost death knights about 3-4% of their
   damage, and part of the enhancement and 25n combat rogue losses (those also lost their weapon
   proc). Upstream made these changes on purpose, to match the original game. Undoing them would
   mean patching the core against upstream. I recommend accepting them and
   judging the berserk-timer bosses (Festergut 25h, Blood-Queen 25n) against the new damage level.

3. **Should someone confirm the enchant on the bots' weapons before the fix?** That the bots now wear
   Giant Slayer is worked out from the code and the missing buffs. Nobody has read it from the
   database, because this lane may not use Docker. One query of `item_instance.enchantments` for a
   rogue's main-hand weapon would confirm it. I recommend running that query at the start of the fix
   lane, because it costs a minute and the fix assumes this answer.

4. **Should a lane trace the Marrowgar 25n opening now?** In window 145, retribution paladins healed
   in the first 30 s of Marrowgar 25n, and melee bots stood without a target for a few seconds more.
   Assassination, frost death knights and ret lost 9-12% of their damage in those 30 s. It shows on
   no other boss checked (Marrowgar 25h, Rotface 25n) and in one window only, so it may not come
   back. I recommend no lane now: check the next window's Marrowgar 25n for party heals by ret
   paladins in the first 30 s, and trace it only if they are still there.
