# Sapphiron

Slug `sapphiron`, prefix `sapphiron.` ([Naxxramas](README.md)). Code: `src/Ai/Raid/Naxx/Sapphiron/`; nodes
`sapphiron` hide position, remove curse, raid save, avoid chill, frost aura, frost totem, position, choose target.
Script `boss_sapphiron.cpp`, but `spell_sapphiron_frost_explosion` comes from `boss_sapphiron_40.cpp` in
`mod-individual-progression`.

## Mechanics

Boss 15989 (40-player raid 351018), 5.4M (10) / 17.0M (25) health, combat reach 22 yd: melee reaches 24.8 yd and a 30 yd
spell about 52 yd from his centre, a hunter's minimum range ends at 30 yd. Berserk after 15 min. Home (3522.4, -5236.8).

| Ability | Script | Bots |
|---|---|---|
| Frost Aura 28531 / 55799 | 1200 / 1600 to everyone every 2 s, the whole fight | Frost resistance |
| Cleave, Tail Sweep 55697 / 55696 | Every 10 s each; the tail is a rear cone of 82°, 30 yd | Nobody in front or behind |
| Life Drain 28542 / 55665 | 2 / 5 players at 17 s, then every 24 s: 2.5k / 5k per 3 s for 12 s, heals him double. A curse | Decursed at once |
| Blizzard 16474 | Every 8 / 6.5 s one more for 16 s, walks at random and leaves Chill 28547 / 55699: 3 yd, 10 s, 4k / 6k per 2 s, half speed | Step out |
| Flight | After 45 s, then every 80 s, never under 11% health | See below |

**He can be interrupted at every size**; on 10 he can be stunned and silenced too, and is immune to frost damage.

**A flight**, from the order to go (he turns passive):

| After | What |
|---|---|
| 2-3 s | He is home; 0.5 s later in the air. He can still be hit |
| 3 s more | First of 2 / 3 Icebolts 28526, a 2 s cast each, 2-3 s apart: 7.1-7.9k to all within 10 yd of the victim, who stands frozen (28522) and safe until the breath |
| with each next step | The block, game object 181247, appears where the victim stands then. An interrupted bolt still makes a block, but its victim walks on |
| 9.5-10.3 s after the last block | **Frost Breath** 28524, 112-187k. The blocks go with it. 29318 kills everyone within 70 yd of (3493, -5375) at the same time: a y under -5305 is never safe |
| 3.25 s, 1.5 s | He lands; he attacks again |

**Cover.** The breath reaches whoever it can see from his feet, and **whoever still melees within 24.8 yd of him, block or not**
(`FilterTargetsOutOfSight`). A block covers 1 yd to each side of the line from him from 2 yd behind it on, 1.25 yd from 5 yd
on, 1.5 yd from 8 yd on, whichever way it is turned (`navprobe` with its model, display 6752). Of 230 recorded players inside
the 1 yd and more than 26 yd from him, none was hit. The 40-player script asks the frozen player instead: 2 yd to each
side of the line through him, up to 10 yd behind him. There the bots hide behind him.

## Places

All on his right side (165° from the middle), each with its own floor height, checked with `navprobe`:

- **Boss tank** (3512.1, -5274.1). He comes 17.7 yd forward and faces 256°. The other tanks are damage
  dealers and never taunt; [tank lead](README.md#tank-lead).
- **Melee** (3510.7, -5249.1), at his hind leg, 28° clear of the tail.
- **Ranged and healers** on 17 places 10.3 yd or more apart, on rings of 26, 37 and 48 yd: healers from the end that
  reaches the tank, hunters from the other one, 48 yd out. A place belongs to its player for the whole fight, dead or alive.
- **While he flies** melee and tanks spread over 8 more places, five of them in melee reach.

Chill wins over the place: the shortest way out, once, and back when the patch is gone. The boss tank stays in it.

## The breath

The order to hide (phase `hide`) comes when the last block stands: 2 on 10, 3 on 25, or no new one for 4 s. Then:

1. Every cast and channel ends. Swings, auto shot and pets stop for everyone, tanks too, and nothing aimed at him starts again
   until he has landed.
2. Each bot walks to the nearest spot 4-8 yd behind a block, out of Chill if one is. It is hidden when its **own** centre
   is 1 yd or less off the line and 2 yd or more behind; then it stands still and heals.
3. Who has more than 45 yd to every block drops its cast and leaves already while the last bolt is cast.

Nobody interrupts, stuns or silences him at either size: a kicked bolt leaves a victim without a block near him.

## Support

- **Life Drain**: one curer per victim (mage, druid, restoration shaman), above every walk but the one into cover.
- **Frost resistance**: a paladin's aura, one with Aura Mastery first; without a paladin a shaman's totem, a healer's first.
- **One raid cooldown per flight** from the first block on: Aura Mastery with the frost aura up, else Divine Sacrifice with
  Divine Guardian.
  Open: nobody replaces a caster who is frozen before he presses it.
- **Damage cooldowns** wait from 10 s before a flight until he has landed. Heroism at the pull ends just before the first one.

## Decisions

| Choice | Why |
|---|---|
| Spread the whole time, not only for the bolts | 8 s from his walk home to the first bolt; a fixed place costs no walk |
| Hide after the last bolt, not after the first | Together behind block 1, everyone takes bolts 2 and 3 |
| Behind the block, never the frozen player (10 and 25) | He ended up to 6.5 yd from it in 10 of 31 cases, 47 yd after a kick |
| Nobody shoots while hidden | The line of sight that hits him is the one the breath uses |
| Tank lead | The second tank had the most threat at 0:03, so he turned and the first Cleave hit the melee; some died in 7 of 10 pulls |

## Tried and dropped

- **A tolerance of 2.5 yd to the line**, edge to edge: 124 of 253 deaths stood still 2.8 yd off it.
- **Hiding without stopping the attack**: 125 of the 253 stood behind a block and in his melee reach.
- **The victim of Life Drain walks away**: the curse asks for no place.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `sapphiron.phase`, `sapphiron.holder` | raid | `1` ground, `2` walk home, `3` bolts, `4` hide, `5` landing; who he is on |
| `sapphiron.flights`, `sapphiron.blocks` | raid | Flights so far; blocks standing |
| `sapphiron.cover` | per player | While the raid hides: `1` in his sight, `2` hidden, `3` attacking, `4` frozen |
| `sapphiron.bursthold`, `sapphiron.raidsaver` | raid | `1` while damage cooldowns wait; who gives this flight's raid cooldown |
| `sapphiron.duty`, `sapphiron.target` | per bot | `boss`, `melee`, `healer`, `ranged`, `chill`, `hide`, `frozen`; the resolver's pick, none while the attack stops |
| `sapphiron.opened`, `sapphiron.braked` | raid, per player | The tank lead |
| `sapphiron.aura` | per paladin | `frost` for the one who holds the resistance |

`tools/botobs/bosses/sapphiron.py`: `--flights` (blocks, how fast the raid was in cover, who was not at the breath, who died to
it), `--drains`, `--chill`, `--support`, `--tanks`, `--deaths`, `--summary`.
