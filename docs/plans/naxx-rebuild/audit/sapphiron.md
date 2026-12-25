# Sapphiron: audit of today's play

Paths: `script` = `src/server/scripts/Northrend/Naxxramas/boss_sapphiron.cpp` in the core; `helper` = `NaxxBossHelper.h`,
`act` = `Action/NaxxActions_Sapphiron.cpp`, `mult` = `NaxxMultipliers.cpp`, `ids` = `NaxxSpellIds.h`, all under
`src/Ai/Raid/Naxx/` as they stood before the split into boss folders. Fact sheet: `../facts/sapphiron.md`. No pull was ever
recorded, so "works" means "nothing in the script speaks against it".

## What the code does

| # | Behaviour | Can it work here? | Verdict | Why |
|---|---|---|---|---|
| 1 | Tank holds him from (3512.07, -5274.06) once he has threat (`act:26-34`) | Yes: 38.7 yd from his spawn, he stops about 24 yd short, so he comes 17.7 yd forward and turns 2.5° | Keep | The guides' "don't move him" |
| 2 | Bots in his front or rear quarter go to a point on his left, 30 yd out (ranged, healers) or 5 yd (melee) (`act:36-67`) | Works, but 5 and 30 yd stack a whole raid on two points | Change: a place per bot on one side | Icebolt and Chill hit stacks |
| 3 | A bot with Life Drain walks to that same point (`act:43-55`) | Useless: the curse asks for no place, only for a decurse (`script:254-256`). The walk is up to 60 yd and stops its casts | Drop | |
| 4 | For 5 s after he lands everyone goes to an arc on his *right* side, 3.6° per group slot (`act:69-93`) | Works against row 2: the left-side rule only calls back those in his front or rear, so the raid ends up split over both sides. Slots 16 and up stand in his cleave quarter | Drop | |
| 5 | Chill: step 5 yd when the aura is on (`helper:959-1035`) | Partly: a ranged bot rolls a new random angle every tick, so its path jitters; melee walk to or around him by slot, not away from the patch | Change: shortest way out of the 3 yd patch, picked once | |
| 6 | Flight: from the first ice block on, everyone runs behind it (`act:124-138`, `helper:913-920`) | Harmful: only one block exists then, so the raid stands together while bolt 2 and 3 land, 7.1-7.9k each to all within 10 yd (`script:299-343`) | Change: hide after the last bolt | |
| 7 | "Hidden" test: block within 2.5 yd of the line from him to the bot (`act:239`, `281`) | **Wrong.** Navprobe with the block's real model (display 6752): 0 to 6 yd behind a block 20-38 yd from him, cover ends 1.5 to 2 yd to each side | Change: at most 1 yd off the line, 2 to 8 yd behind | A bot coming from the side stops at the first tick inside 2.5 yd, still in his sight |
| 8 | Places behind the block 9 yd back and 1.5 yd to the side by slot (`act:233-279`) | Yes, but the side step uses up the whole margin | Change with 7 | |
| 9 | Block pick: by group slot, nearest if the pick is 20 yd further, then kept (`act:195-231`) | Yes. It picks once, at the first block, so everybody keeps block 1 | Change with 6 | |
| 10 | Hidden healers heal, everyone else stands idle and owns the tick (`act:131-133`) | Idle for about 15 s. The guides let ranged shoot until the breath | Change: work until the last bolt has landed | |
| 11 | Nothing ends the bot's melee attack before the explosion | **Deadly.** Since core commit `bf30a70b9` the explosion ignores cover for a player who is melee-attacking within melee range, 24.8 yd here (`script:411-420`). `AttackAction.cpp:168` puts every bot in that range into melee mode, casters too | Change: `AttackStop()` before the breath, as `GetSgHoldUnits` does for Sindragosa (`SindragosaTargets.cpp:707`) | Any block within 24.8 yd of him hides nobody who still attacks |
| 12 | `ChangeStrategy("cure")` on healers (`act:22-25`, `113-116`) | No effect: "cure" is on by default for every class that dispels (`AiFactory.cpp:395-447`). Where a user turned it off, it stays on after the fight | Drop | |
| 13 | While Life Drain is on anyone, healers may only heal and cure (`mult:244-258`) | Yes | Drop | Healers do that anyway; mages and elemental or feral decursers aren't covered |
| 14 | Death Grip and formation moves are off (`mult:259-262`) | Yes | Keep formation; Death Grip on a boss does nothing | |
| 15 | Cooldowns are held in flight (`mult:683-686`) | He can be hit in the air: no flag is set (`script:276-298`), only his reaction changes | Change | Melee lose the time only while they walk |
| 16 | `IsBreathCasting` watches 30101 and 28524 (`helper:1083-1102`) | Never true: both are cast instantly, 30101 untriggered at +1 s and 28524 triggered at +9.5 s | Drop | The cue is 1 s after the last block, or `EMOTE_BREATH` (`script:351-355`) |
| 17 | `IsBreathWindow`: 1 to 12 s after the last ice aura was seen (`helper:921-938`) | The auras last until the explosion, so this is the time *after* the breath | Drop | Healers are kept from everything but heals while he lands |
| 18 | Ids: `Chill25` = 28547 is the 10-player one (25: 55699), `Icebolt25` = 28526 is his cast, never an aura, `LifeDrain` lists only 28542 (25: 55665) (`ids:103-107`) | Works by name lookup | Change: right ids, no names | |

**Worst defects:** rows 11 and 7. Both kill bots that stand where the code wanted them, and both look like "ran too late" in
a trace. Row 6 costs up to 15k on the whole raid just before.

## What the script does that no code answers

- **He walks home first** (`script:276-287`): 17.7 yd, 2 to 3 s, then 0.5 s, 3 s and a 2 s cast until the first bolt lands.
  That is 8 s to spread out. The code notices the flight only when he is in the air (`IsFlying`).
- **Three bolts on 25, two on 10** (`script:297`), each on somebody who isn't frozen yet. Nobody spreads for them.
- **The explosion comes 9.5 s after the last block appears** (`script:347`, `355`), enough for 60 yd on foot.
- **A second kill zone:** 29318 kills within 70 yd of (3493.45, -5375.38), the entrance side, at the same moment
  (`script:359`). No place with a y below -5305 is sure to be safe then, ice block or not.
- **No flight under 11% health** (`script:277`).
- **Frost resistance** is worth 1600 (25) or 1200 (10) every 2 s on everyone for the whole fight. No paladin or shaman is told
  to bring it.
- **On 10 players he is immune to frost damage** (immunity set -6, school mask 16; the 25-player version has -286 without it).
  Frost mages and frost death knights lose most of their damage there.
- **Berserk after 15 minutes**, pushed back 35 s by each flight (`script:170`, `282`). No concern at our damage.
- **Blizzards follow nobody:** each walks at random (`script:258-273`), several live at once in a 25-player raid (16 s of
  life, a new one every 6.5 s).

## What `docs/raids/naxxramas.md` says that is wrong

- Burst table: "never burn burst while the boss is untargetable". He is targetable and takes damage in the air.
- "`WaitForExplosion()` is true for essentially the whole phase because Icebolts persist": right, and that is the fault of row 6.
- "+ orientation + π/2" is his *left* side, while the landing arc uses his right (row 4). The file doesn't mention the arc.
- Missing: the melee-attack rule of the explosion, the spread for the bolts, the second kill zone, his frost immunity on 10.
