# Festergut

Boss id 4, slug `festergut`, prefix `fg.`. Code: stem `Festergut` (`src/Ai/Raid/ICC/Festergut/`); nodes `icc festergut`
goo, tank external, bloat clear, pungent defensive, pungent cover, sacrifice heal, tank defensive, bloat swap, tank
stance, pet hold, brake, redirect, target, stand; multiplier `icc festergut brake`. Raid conventions:
[README.md](README.md). Core: `boss_festergut.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; the Spell constructor remaps a cast, so code matches the base id through
`GetSpellIdForDifficulty`. Inhaled Blight's heroic columns are empty and fall back to the normal id of the same size.
Gas Spore's aura 69279 has no row. His combat reach is 8, 20% more a stack of Inhaled Blight (its scale aura), so a
player's melee range from his centre is 10.83 yd, 15.63 at three stacks. Every area spell here comes from a creature or
reaches allies, so its radius is exact, centre to centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Gaseous Blight 69157/69162/69164 | Putricide fills the room from his balcony at the pull: shadow every 2 s, three levels, each Inhale Blight a level less | Heal through | Generic heals; a paladin's Shadow Resistance Aura (`HookRows()`) |
| Inhale Blight 69165, Inhaled Blight 69166 (10), 71912 (25) | 3.5 s cast every 34 s from 25-30 s; each stack +25% (10) or +30% (25) damage and attack speed, three at most | Tank cooldowns: minor at 2 stacks, major at 3; externals at 3 | Holder spends a button at 2 once a cycle, keeps one up from 3 (`fg.defensive`); a priest's external on him at 3 (`fg.external`) |
| Pungent Blight 69195/71219/73031/73032 | The fourth inhale event: 3 s cast, 42.9-45.1k / 48.8-51.3k / 63.4-66.6k / 73.1-76.9k shadow to everyone; takes his stacks and everyone's Inoculated; next Gas Spore 20-25 s later | Three Inoculated; Aura Mastery with Shadow Resistance Aura, Divine Sacrifice, then Divine Hymn; shields; immunities | `GetRaidCover` on the raw hit, `GetRaidPersonalDefensive` on it cut 25% per own Inoculated stack |
| Gas Spore 69278 (10), 71221 (25) → 69279 | 2 (10) or 3 (25) random players, first at 20-25 s, every 40-45 s; bursts at 12 s: Blighted Spores 69290/71222/73033/73034 on everyone within 8 yd of the carrier (1.95-2.05k / 2.9-3.1k / 2.9-3.1k / 3.9-4.1k shadow a second for 6 s); Inoculated 69291/72101/72102/72103 as it ends, 120 s, −25% shadow area damage a stack, three at most, one per 10 s | Groups stack on a carrier: WT10 melee with tanks and ranged; WT25 tanks, melee, ranged; a spare carrier moves to an empty group | Two groups at 10, three at 25, a deal per wave (`fg.carrier`, `fg.stand`) |
| Vile Gas 69240/71218/73019/73020 | From 30-40 s, every 28-35 s, held to 20 s after every spore cast: 8 s past its burst, up to 11 behind his own casts. On a random player past his melee by 5 yd (14.5 yd from his centre, 16.1, 17.7 and 19.3 at one to three Inhaled Blight) once 3 (10) or 8 (25) stand there, else anyone: everyone within 8 yd of where it stands at the cast (7.7 yd off was hit, 9.1 not), then each victim within 8 yd of its allies, 3.9-4.1k / 4.9-5.1k / 4.9-5.1k / 6.3-6.7k every 2 s for 6 s; 69248 disorients it at half speed for 6 s, wandering up to 2.8 yd (`ConfusedMovementGenerator`'s 4 yd box) | Ranged and healers 8 yd apart | 18 slots, 10.4 yd apart, 1-7 at 18 yd, 8-18 at 28.5; ranged fill 11-18 first; melee fill when too few stand out, players counted by spec; neighbours step clear (stand `gas`) |
| Gastric Bloat 72219/72551/72552/72553 | On his victim from 12.5-15 s, every 15-17.5 s: 9.8-10.3k / 12.2-12.8k / 12.2-12.8k / 14.6-15.4k nature, +10% damage done a stack, 100 s; at 10 Gastric Explosion 72227/72228 (10 yd, 29.3-30.8k) or 72229/72230 (everyone, 48.8-51.3k). School 40, no `SPELL_ATTR0_NO_IMMUNITIES`: Divine Shield 642 purges it on apply | Swap at 9 once the other tank's has dropped; the relieved tank stops attacking a while; a protection paladin can bubble it off (Wowhead) | Elected swap at 9 (`fg.swap`); threat brake (`fg.brake`); a paladin holder nobody can relieve bubbles (`fg.bloatclear`) |
| Malleable Goo (heroic) 72296 → 72297/72548/72549/72550 | Putricide, from his balcony (4324.8, 3166.0, 389.4), at a random player but his victim, from 15-20 s, every 15-20 s; lands where it stood at the throw after the 12 yd/s flight (46-97 yd to a stand, 3.9-8.1 s): 5 yd, 14.6-15.4k nature (72549/72550), 20 s swing and cast slow | Ranged dodge the circle; melee switch legs | Forced dodge, leg and far-anchor flips, spore stack shifts (`fg.goo`, `fg.leg`, `fg.sporespot`, `fg.sporespot2`, `fg.closeshift`, `fg.farshift`, `fg.farshift2`) |
| Berserk | 5 min | | |

His 2 s swing before armour and Inhaled Blight: 35.2-48.5k / 57.5-79.2k / 54.4-75k / 81.9-112.8k (level 83's 177 base
plus 805 attack power / 14, times damage modifier 75 / 122.6 / 116 / 174.5 and the 2 s attack time).

His boss state moves to `IN_PROGRESS` only once Putricide reaches his balcony point, about 7 s in, so the trace opens on
the engage, his gate (`FgGate`) is open and live from his combat, and every bot rule reads his combat, not the state,
with the bot within 60 yd of his spawn (his boundary lies 55-63 yd off it). He obeys taunt diminishing returns
(`flags_extra` 0x80000 on all four entries). His boundary is x 4205-4325, y 3082-3195.

He aggroes a level 80 player within 23 yd, centre to centre in 3D (`Creature::CanStartAttack`): `detection_range` 20 on
all four entries plus a yard a level he stands over the player, and as a boss (`type_flags` 108) he counts 3 over any;
`Rate.Creature.Aggro` 1, combat distance 0, no `MoveInLineOfSight` override. The stand code reads `GetAggroRange` and
`m_CombatDistance` live.

## Duties

What each duty is for, what was tried and what must not change. How a duty works is in its file under `Jobs/`, the
vetoes in `FestergutDefinition.cpp` and the brake multiplier. **User call** marks a choice only the user changes;
numbered decisions are in the ICC plan. Commits name the build a figure comes from.

### Tanks

- **One tank spot each, close enough that he turns to the holder without moving**, and far enough apart that goo on the
  free tank misses the holder. The holder never moves in a wave.
- **Swap at 9 Gastric Bloat, the taunter at most 7** (`fg.swap`): the relieved tank is clean before its partner gets
  there, while at 6 both can sit at 6 together. One elected taunt, generic taunts blocked, for the taunt diminishing
  returns; nobody taunts while a taunt aura is on him.
- **The brake** (`fg.brake`) holds a tank not on him from 90% of the holder's threat until 80%, over a full yield's ~100
  idle seconds. A braked druid stays in bear form.
- **A bot tank takes Defensive Stance or bear form above the stand walk**, which claims every engine pass for about 7 s:
  Taunt and Growl need it, and without it he stood on pets, melee and healers until 7.5 s.
- **A paladin holder nobody can relieve bubbles at 9** (`fg.bloatclear`) and cancels it as it lands: kept up, the
  immunity turns him to the next on his threat list. 6 s late while another tank lives.
- **A third tank holding him trades stands with the relieved tank**, since his facing and the close stack follow the
  tank spots.
- **The drag** (`fg.drag`) starts past 3.5 yd off his spawn, never in a wave (a holder leaving the close stack costs
  Inoculated). It aims short of his chase stop by his overshoot, 0.57 yd per yard it walks past his range: at the full
  stop he came to rest past his spawn, up to 19 drags a pull; a fixed 9 yd leaves him short at one Inhaled Blight and
  unmoved at two. The spot is fixed as it begins, and it ends only once he has stopped.
- **The last ready button is kept for 3 Inhaled Blight**, spent there under 70% (`fg.defensive`): used at 1 and 2 stacks
  it left 25H holders nothing at 3, where he takes a tank from 70% to dead in 1.2 s.
- **Externals one at a time at 3 stacks** (`fg.external`): Pain Suppression, Hand of Sacrifice, Guardian Spirit cover a
  30 s stretch with 8, 12 and 10 s. Hand of Sacrifice comes from a retribution paladin first, at 70% health or more,
  with the other healers' HoTs on it (user call): it moves 30% of his hits onto the paladin, and a holy one's cast costs
  the holder heals. The generic `hand of sacrifice on party` is held all fight, else it is on cooldown for the second
  stretch. A spell of the inactive talent spec doesn't count: `spell id` resolves it, the cast fails.
- **Holder heal** (`fg.holderheal`, decision 58): 8 s past a burst, at 2-3 Inhaled Blight and the holder under 50%
  together, not two windows that spend more of the raid heal on the tank.

### The first seconds

- **Damage waits until a tank has held him 2 s** (`icc.opener`), then the brake holds dealers 10 points under where he
  turns: DC engages from 42 yd, and his 25H swing kills a damage dealer outright. The berserk leaves no more damage to
  spare.
- **Bot healers are braked too until the pets go loose** (`fg.petsfree`), since their own target pick is `dps assist`:
  three walking past him swung at him and died. Inside his reach they hold every spell, heals included: his zone-wide
  combat puts each on his threat list, and a Riptide drew his swing in 7 pulls.
- **Pets stay passive as long, 5 s at most**, their buff autocasts and a hunter's `pet acid spit` off too: a passive pet
  still casts them, and before the tank has threat that turns him to it (about 50 of 62 pulls). The cap keeps a raid
  without a tank from losing its pets.
- **A non-tank he is on stops where it stands** (stand `victim`): it was still walking in, 17-25 yd off, in 15 of 60
  pulls.
- **Slots outside his aggro range plus 3 yd are taken before the pull** (user call), as the 5:00 berserk decides 25H;
  the rest walk in at it. Opening walks keep each pet's clearance too: a trailing pet engaged him early in 85 of 103
  pulls. They wait for blessings (40 yd range), the living, the leader in the room, and up to 10 s for a Ritual of Souls
  portal; until the pull a bot without a spot only follows, since a buff walk to a far slot enters his range.
- **Nitro Boosts on a fight walk past 15 yd, never the holder's** (user call): a booted holder breaks the drag's speed
  model.
- **Lust on the pull**, with no burst window: a 5 min damage race.

### Threat redirects

**Misdirection and Tricks of the Trade on cooldown on the holder**, or on the tank taking him over, never a damage
dealer (user call): it keeps dealers under the brake. The generic picks reached the holder with 55 and 41%.

### Slots

- **Ranged take the 28.5 yd ring first** (`fg.slot`): at three Inhaled Blight only it lies past Vile Gas's 19.3 yd, and
  37 of 72 casts landed inside while 7 stood out. Melee fill free slots when too few stand out, players counted by spec,
  since a position count flaps melee in and out.
- **Healers by stand-still rank**, the first two planted on the far anchors' first spots at 25, not nearest the tanks: a
  walking healer heals nothing.
- **Heal reach is kept on slots**, unlike Saurfang: the spread is 55 yd wide.
- **Slots drop once he is 10 yd off his spawn**, else a holder watches him walk out of range; before the pets go loose
  only one inside his reach does.
- **Legs at 135°, 7 yd**, behind him for either tank, not derived from where he settles.
- **A stand or dodge walk breaks a harmful channel** (Drain Soul, Mind Flay) or a Ritual of Souls: Mind Flay delayed 119
  walks by 1.5-2.2 s, and Drain Soul held two warlocks on a stack into a Vile Gas.

### Vile Gas

- **The neighbours step clear, the victim stays**: disoriented, it can't walk, and it wanders up to 2.8 yd.
- **From the cast on, a victim takes no spore stand** unless it carries a spore, and a ranged or healer one holds its
  cast spot: six casts just before a wave took 4-6 players each as their victims walked into their stacks.
- **No stand walk from 5.5 to 11.5 s past a burst until the cast** (`fg.gashold`): 338 of 366 casts came 20.0-20.2 s
  after the spore cast, and a healer walking home was cast on beside its neighbours.
- **A goo dodge keeps 12 yd off other victims**, a victim's own dodge 12 off everyone, since the pulses go round where
  it stands now.

### Spores

- **Two groups at 10; at 25 the far group splits into a south and a north half** (user call): one far stack walked the
  ranged up to 37 yd. Over WT25's third tank group.
- **A group with no carrier joins the other far half, else the close group**, ranged into melee included, against
  Wowhead: the core holds Vile Gas 20 s past every spore.
- **The far anchor goes back to its first spot between waves**: left flipped, healers walked 4.1 s a window against 2.2,
  and the tank fell under 40% in 70 of 121 windows against 17 of 37.
- **No flip in a wave's last 4 s**: a flip moves a stack 14-20 yd, and 11 of 18 late ones left members out of the burst.
  A shift moves it 7.5 at most.
- **A shifted stack is one spot, kept for the wave**: no ring fits between the goo and a fixed player 8 yd off, and a
  walk back can land on the burst. With the fixed player out of reach the rest still move, and keep their stack.
- **Killing Spree is held on a spore stand.**

### Malleable Goo

- **Run at 6.5 yd, stand at 7.5, live 8.5 s from the throw**, the farthest stand's flight. A stand under goo waits it
  out.
- **Inside a wave goo landing over 2.5 s past the burst waits for it**: two throws moved bots off their stack, 2-3 short
  of Inoculated.

### Pungent Blight

- **The raid cover is dealt on the raw hit, on every cast**, a personal button on the bot's own Inoculated: cut by the
  lowest stack on the map, the cover drew both on 2 of 6 casts. `ExpectedDamage` ignores aura 229.
- **Its class nodes are held all fight**: Aura Mastery's 2 min cooldown fits both casts, 2:16 apart, only if spent
  nowhere else. The paladin knowing it holds the shadow aura, as it doubles only its caster's own.
- **A global cooldown cover's holder casts nothing else from the deal**: each of 6 missed Divine Sacrifices came from a
  paladin pressing a spell just before the window.
- **Nobody heals ahead of it**: it killed none of the 3050 it hit in 60 pulls, and the shared
  [prediction](../README.md#predictive-tank-healing-raidpredictivehealingh) saves nobody (decision 421), nor in item
  level 226 gear by replay.

## Layout

Stands are in `FestergutCommon.h` round his spawn (4267.92, 3137.26): slots 1-7 at 18 yd and 8-18 at 28.5 yd, behind and
beside him. Every one is navprobe-clean (`--nav 0x09`, settled z 360.385); `los` from each and its 3x3 neighbourhood at
1 yd to him and both tank spots is clear (657 rays); the walks between them are straight normal paths. Rings at 2-44 yd
(25 radii, 72 headings) all settle at 360.385 and see his spawn out to 42 yd (one heading blind at 44), so the derived
spots, the drag's 10-14.8 yd ring and shifted stacks kept within 40 yd, need no probe of their own. His gas valve and
door (shut all fight) lie past 44 yd and, placed, change none of it.

## Cheats

None ever.

## Known gaps

- Goo landing within 5 yd of the holder still hits him: the holder never moves. A goo near the holder that the shift
  can't clear within 6.75 yd of him leaves him out of the burst (`fg.closeshift` 2).
- One bot tank that is no paladin, with no human able to taunt, explodes at the 10th Gastric Bloat unless he dies first
  (about 150 s in).
- The drag's aim rests on a fit of his overshoot at the full chase stop (0.57 d + 2, its 80% band about 7.5 yd wide
  where he moved); `--drags` shows where each one left him.
- A paladin holder keeping its last button can fall under 25%, where its class nodes spend Lay on Hands or Divine
  Shield; the bubble hands him to the next on his threat list.
- A cancelled bubble leaves the holder suppressed on his threat list until its next hit or Consecration tick, and his
  once-a-second threat check in between can hand him to the next player for a swing. `--tanks` shows his target runs
  round each bubble.
- At 25 a far half dealt no spore (no spare but a tank or the holder) walks to the other half, 33 yd anchor to anchor.
- A bot walking to its stand or out of goo casts nothing, heals included (`--healers`): healers off a far anchor's first
  spot walk to their stack each wave (at 10 the second), and a goo flip mid-wave or a stack on slot 5 moves the planted
  ones too, leaving the tank unhealed for seconds.
- In the 8 s after a spore burst the holder takes Blighted Spores on top of his swings, the bot healers' load grows by
  over a third and the far stacks walk back to their slots, and above 50%, or under 2 Inhaled Blight, the heal pick
  weighs every member alike: at 25H most pulls that lose a tank lose the first there (`--bursts`).
- The opener's brake can't stop a Killing Spree already running: on `42a171ef9` one ripped him at 0:15 and died to one
  swing.
- Opening spots wait on every bot paladin's blessing plan: one that can't finish it, or a dead member nobody raises,
  keeps the raid on the leader to walk in at the pull. DC's engage from 42 yd still draws him 24 yd off his spawn,
  releasing the slots until the drag brings him back. DC's start step doesn't wait on the opening either: 7 valid pulls
  on `5d8570dba` engaged before the walk began, and one 25N raid on `ab30657c7` never left the drop (DC's prep 67.5 s
  against about 34; `fg.openwait` names the gate); one on `eb505e4c1` set out 3.7 s before the engage, its gate ready by
  then (`fg.openlead` and `fg.openheld` say when and after what).
- A pet reaching past 2 yd stops its owner's opening walk at the first ring slot it reaches: its clearance passes 28 yd,
  the ring's chords 28.02.
- The pet hold's 5 s cap frees pets even with no tank on him. Its buff hold beats the pet's first autocast only by bot
  update order (8-47 ms against 21-143 ms on `f6aff54e5`).
- Vile Gas on a spore carrier draws its stack, and one between two tanks hits both; a walk begun before the Vile Gas
  hold, a crowded one, or one after a cast outside its 5.5-11.5 s can still pass its victim.
- A positive channel (Divine Hymn, Hymn of Hope) still pins a stand walk.
- Until the pets go loose, about 2 s past a tank taking him, a bot healer within his reach (walking in past him, or on a
  slot his drift brought close) heals nothing. At 10 both healers' slots (1-3) lie inside his aggro range, so both can
  be held: on 10H his 0-stack swing hits 15-21k at about 1.7 and 4.1 s, the tank's worst 73% at 5.9 s.
- Goo landing on a stack after a bot has fired Nitro Boosts toward it turns the boost into a short walk (`347e9b710`,
  one 25H pull); `--guide` skips such a walk.
- At 25H a tank's buttons can be spent on its own health before a stretch at 3 Inhaled Blight (Icebound Fortitude at
  3:25 on `2ecfc013c`; Divine Protection at 1:21, one swing and Gastric Bloat at 2 stacks taking a paladin holder under
  25%, once on `ab30657c7` and twice on `eb505e4c1`), leaving the stretch 0-70% covered.
- Humans hold no duty.

## Test runs

Scenario `icc-festergut` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done (Marrowgar,
Deathwhisper, Gunship, Saurfang), Stinky left alive, the ICC zone buff off. The raid drops at (4267.7, 3095, 360.39), 42
yd south of his spawn, and DC engages him on the main tank, so he walks toward the door and the holder drags him back.
Two tanks and five healers at 25, two and two at 10.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks, all on one build.
25N, 10N and 10H are met; 25H only on `98994c87b` (clean A 10, B 8, C 8), not yet on one build with the rest.

25H, clean of 10 by roster design A/B/C, every wipe at the 5:00 berserk:

| Build | Clean | His health short | Note |
|---|---|---|---|
| `f89dd28f9` | 8/6/10 | | 236k, 230k and 239k damage a second |
| `f1cd37a61` | 2/1/8 | 0.1-5.9% | a fifth healer stands in for a damage dealer from here on; the melee 11-13k a second less |
| `f094c7a60` | 1/1/5 | 0.5-9.1% | the warrior and druid tanks out of stance |
| `f6aff54e5` | 1/6/7 | | melee on Giant Slayer |
| `2ecfc013c` | 5/5/9 | 0.3-1.4% | enchants fixed |
| `5d8570dba` | 0 of 3, 7, 1 of 1 | | a trailing pet engaged him early in 85 of 103 pulls |
| `852104884` | 3/7/9 | 0.3-1.7% | 7 pulls short of Inoculated |
| `347e9b710` | 3/6/9 | 0.1-2.7% | 6 healers dead to his melee at 0:01 |
| `ab30657c7` | 3/7/8 | 0.4-1.6% | no healer hit in the opening |
| `eb505e4c1` | 4/6/9 | 0.4-2.7% | Vile Gas on one player a cast in every pull |

25N kills 30 of 30, clean 10/10/10, on every build from `2ecfc013c` on but `5d8570dba`, where a pet started most pulls.
His health is 67.98M at 25H (52.57M at 25N), so a kill before the berserk takes about 227k damage a second; at 10H
17.77M and 59k. Regression checks `7f46b4b07` and `9aed8c1b4`: 60 of 60 kills at 25N and at 25H, no death. In lower gear
(item level 245, 226) over 2 killed by Pungent Blight in 30 pulls (`--ahead --window`) calls for heals before it.

10H on `f89dd28f9`: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`). Each bot healer walked 16 s a pull without
healing, both at once 6 s (26 and 11). The tank taking him at the swap (about 2:30) holds the whole second cycle.

**Open**, ranked:

1. 25H A and B at the berserk.
2. Opening spots missed in 2 of 60 pulls on `eb505e4c1`: a healer he turned to walking on into him, one 25N raid setting
   out 3.7 s before the engage.
3. A paladin holder's buttons spent under 25% at 2 Inhaled Blight, two 25H pulls.
4. Pungent Blight with no Divine Sacrifice, one 25H pull: the Divine Guardian paladin under 50% from its own Hand of
   Sacrifice at the deal, healed before the landing.
5. 10H tanks dead at 3 Inhaled Blight (4:10-4:13 on `f89dd28f9`, both kills), and one wipe after a healer died to his
   melee at 0:01.

**Next pulls should show:** every size at 8 or more clean per roster design on one build, 25H A and B killing him before
5:00, and `--guide` passing in every pull but the tank buttons of a paladin holder under 25% at 2 stacks. Standing
checks:

- `--opening`: no bot healer cast within 16.5 yd of him before the pets go loose, no tank dead in the first 5 s.
- `--drags`: few from 0:30 (82 a build's 30 pulls fell to 16).
- `--vilegas`: at 25 eight past his range at every cast, none inside.
- `--flips`: no far flip under 4 s before its burst, every moved stack whole at its burst.
- `--pins`: no walk held by Drain Soul or Mind Flay. `--healers`: at 10H both walking at once near 6 s a pull.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `fg.phase` | per bot | `spore` while any group member carries Gas Spore, else `normal` |
| `fg.slot` | per bot | 1-18 a slot, 19 the legs, 20-21 a tank spot; `0` released. Dealt before the pull, re-noted as the trace opens |
| `fg.stand` | per bot | The stand held now: `slot`, `leg`, `tank`, `close`, `far`, `far2`, `drag`, `gas`, `gassed`, `victim`, `none`; never an opening spot, held before the trace opens |
| `fg.gasdue` | raid-wide | `1` from 5.5 to 11.5 s past a spore burst until Vile Gas is cast |
| `fg.gashold` | per ranged and healer | While `fg.gasdue`: `hold` starting no stand walk, `crowded` walking anyway; `none` outside it |
| `fg.holderheal` | per holy paladin and discipline priest | `due` while it heals the tank he is on first, else `none` |
| `fg.openwait` | raid-wide | The opening gate's last reason, re-noted in the fight: `0` ready, `1` a dead member, `2` a fresh login, `3` a paladin's blessing, `4` a ritual portal, `5` never checked before the engage |
| `fg.openlead`, `fg.openheld` | raid-wide | Ms the opening gate had been ready at the engage (`0` never ready), and its last wait before that in `fg.openwait`'s numbers (`0` ready at its first check) |
| `fg.petsfree` | raid-wide | `1` once pets and bot healers may attack him |
| `fg.petbuffs` | per pet owner | `held` as its pet's buff autocasts go off, `free` as they come back |
| `fg.handwhy` | per non-holder paladin | What holds its Hand of Sacrifice: `idle` outside a stretch, `ready`, `dead`, `tank`, `los`, `health`, `spell`, `range`, `cooldown`, `mana` |
| `fg.carrier` | carrier → group | 1 close, 2 far (25: south half), 3 north half (25); `0` once the wave ends |
| `fg.leg`, `fg.sporespot`, `fg.sporespot2` | raid-wide | The melee leg, group 2's spore anchor, group 3's (25 only) |
| `fg.closeshift`, `fg.farshift`, `fg.farshift2` | raid-wide | Groups 1-3 (3 at 25 only): `1` shifted with the fixed player in the burst, `2` without him, `0` none |
| `fg.drag` | raid-wide | `1` while the holder walks him back, until he stops |
| `fg.goo` | per bot | A dodge's branch, or a goo wait's spread spot: `stand`, `spread`, `tight`, `goo` (the Vile Gas keepout waived), `none`; `out` between dodges while goo is live |
| `fg.target` | per bot | `boss`, `skull`, `brake` |
| `fg.swap` | per tank | `1` for the bot elected to taunt him |
| `fg.bloatclear` | per paladin tank | `1` while it is due to bubble Gastric Bloat off |
| `fg.brake` | per tank and damage dealer | `1` while braked |
| `fg.defensive` | per tank | The ladder's pick: a cast name, `covered`, `none`, `kept` saving the last button, `idle` outside a window |
| `fg.humancall` | per sender | The button or taunt a human tank was told to press |
| `fg.external` | per priest healer and non-tank paladin | `pain suppression`, `hand of sacrifice` or `guardian spirit` while due on the tank he is on, else `none` |
| `icc.cover`, `icc.personal` | per bot | Pungent Blight's raid cover and personal picks |

`tools/botobs/bosses/festergut.py --help` says what each flag prints; `--guide` holds each tactic against the rule it
states. Its banner names declared keys the pull never wrote.
