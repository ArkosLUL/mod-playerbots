# Festergut

Boss id 4, slug `festergut`, prefix `fg.`. Code: stem `Festergut` (`src/Ai/Raid/ICC/Festergut/`);
nodes `icc festergut` goo, bloat clear, pungent defensive, pungent cover, tank defensive, bloat swap,
brake, redirect, target, stand; multiplier `icc festergut brake`. Raid conventions:
[README.md](README.md). Core: `boss_festergut.cpp`.

## Mechanics

Ids are 10N/25N/10H/25H where they differ; the Spell constructor remaps a cast, so code matches the base
id through `GetSpellIdForDifficulty`. Inhaled Blight's heroic columns are empty and fall back to the
normal id of the same size. Gas Spore's aura 69279 has no row. His combat reach is 8, 20% more a stack of
Inhaled Blight (its scale aura), so a player's melee range from his centre is 10.83 yd, 15.63 at three
stacks. Every area spell here comes from a creature or reaches allies, so its radius is exact, centre to
centre.

| Ability | Script | Guide | Bots |
|---|---|---|---|
| Gaseous Blight 69157/69162/69164 | Putricide fills the room from his balcony at the pull: shadow every 2 s, three levels, each Inhale Blight a level less | Heal through | Generic heals; a paladin's Shadow Resistance Aura (`HookRows()`) |
| Inhale Blight 69165, Inhaled Blight 69166 (10), 71912 (25) | 3.5 s cast every 34 s from 25-30 s; each stack +25% (10) or +30% (25) damage and attack speed, three at most | Tank cooldowns: minor at 2 stacks, major at 3 | Holder spends a button at 2 once a cycle, keeps one up from 3 (`fg.defensive`) |
| Pungent Blight 69195/71219/73031/73032 | The fourth inhale event: 3 s cast, 42.9-45.1k / 48.8-51.3k / 63.4-66.6k / 73.1-76.9k shadow to everyone; takes his stacks and everyone's Inoculated; next Gas Spore 20-25 s later | Three Inoculated; Aura Mastery with Shadow Resistance Aura, shields; immunities | `GetRaidCover` and `GetRaidPersonalDefensive` on the cast, the hit cut 25% per Inoculated stack |
| Gas Spore 69278 (10), 71221 (25) → 69279 | 2 (10) or 3 (25) random players, first at 20-25 s, every 40-45 s; bursts at 12 s: Blighted Spores 69290/71222/73033/73034 on everyone within 8 yd of the carrier (1.95-2.05k / 2.9-3.1k / 2.9-3.1k / 3.9-4.1k shadow a second for 6 s); Inoculated 69291/72101/72102/72103 as it ends, 120 s, −25% shadow area damage a stack, three at most, one per 10 s | Groups stack on a carrier: WT10 melee with tanks and ranged; WT25 tanks, melee, ranged; a spare carrier moves to an empty group | Two groups at 10, three at 25, a deal per wave (`fg.carrier`, `fg.stand`) |
| Vile Gas 69240/71218/73019/73020 | From 30-40 s, every 28-35 s, held to 20 s after every spore. On a random player past his melee by 5 yd (14.5 yd from his centre) once 3 (10) or 8 (25) stand there, else anyone: everyone within 8 yd of it, then each victim within 8 yd of its allies, 3.9-4.1k / 4.9-5.1k / 4.9-5.1k / 6.3-6.7k every 2 s for 6 s and disoriented | Ranged and healers 8 yd apart | 18 slots, 10.4 yd apart, out past 14.5 yd; melee fill when too few stand out, players counted by spec |
| Gastric Bloat 72219/72551/72552/72553 | On his victim from 12.5-15 s, every 15-17.5 s: 9.8-10.3k / 12.2-12.8k / 12.2-12.8k / 14.6-15.4k nature, +10% damage done a stack, 100 s; at 10 Gastric Explosion 72227/72228 (10 yd, 29.3-30.8k) or 72229/72230 (everyone, 48.8-51.3k). School 40, no `SPELL_ATTR0_NO_IMMUNITIES`: Divine Shield 642 purges it on apply | Swap at 9 once the other tank's has dropped; the relieved tank stops attacking a while; a protection paladin can bubble it off (Wowhead) | Elected swap at 9 (`fg.swap`); threat brake (`fg.brake`); a paladin holder nobody can relieve bubbles (`fg.bloatclear`) |
| Malleable Goo (heroic) 72296 → 72297/72548/72549/72550 | Putricide, from his balcony (4324.8, 3166.0, 389.4), at a random player but his victim, from 15-20 s, every 15-20 s; lands where it stood at the throw after the 12 yd/s flight (46-97 yd to a stand, 3.9-8.1 s): 5 yd, 14.6-15.4k nature (72549/72550), 20 s swing and cast slow | Ranged dodge the circle; melee switch legs | Forced dodge, leg and far-anchor flips, spore stack shifts (`fg.goo`, `fg.leg`, `fg.sporespot`, `fg.sporespot2`, `fg.closeshift`, `fg.farshift`, `fg.farshift2`) |
| Berserk | 5 min | | |

His 2 s swing before armour and Inhaled Blight: 35.2-48.5k / 57.5-79.2k / 54.4-75k / 81.9-112.8k
(level 83's 177 base plus 805 attack power / 14, times damage modifier 75 / 122.6 / 116 / 174.5 and the
2 s attack time).

His boss state moves to `IN_PROGRESS` only once Putricide reaches his balcony point, about 7 s in, so
the trace opens on the engage, his gate (`FgGate`) is open and live from his combat, and every bot rule
reads his combat, not the state, with the bot within 60 yd of his spawn (his boundary lies 55-63 yd off
it). He obeys taunt diminishing returns (`flags_extra` 0x80000 on all four entries). His boundary is x
4205-4325, y 3082-3195.

## Duties

- **Tanks**: one tank spot each, 6.5 yd from his spawn at 40° either side of west and 8.4 yd apart, so
  he turns to the holder without moving and goo on the free tank misses the holder; a third tank takes the
  legs, and while it holds him trades stands with the tank-spot tank carrying the most Gastric Bloat.
  Generic taunts are blocked while he fights. Once the holder carries 9 Gastric Bloat, or a non-tank
  holds him, the bot tank with the fewest stacks, at most 7, taunt ready in its form within 30 yd, taunts
  him, one on a tank spot before a third tank; nobody does while a taunt aura is on him, since one just
  landed and his victim catches up next update. A tank not holding him stops attacking him at 90% of the
  holder's threat, its pickers and its area damage within 14 yd of him held, until under 80%; a braked
  druid stays in bear form, which its non-combat nodes would drop with no target. A human partner is
  called to taunt when no bot can.
- **Damage dealers**: hold damage on him until a tank has held him 2 s (the ICC opener, `icc.opener`).
  Then the same brake as a tank's (`fg.brake`), past 100% of the holder's threat in his melee range or
  120% out of it, until 10 points under. Any braked bot drops to the non-combat engine with no target, so
  its follow and random moves are blocked, and its swing, Auto Shot or wand on him stops
  (`icc festergut brake`).
- **Redirects** (`icc festergut redirect`): bot hunters and rogues cast Misdirection or Tricks of the
  Trade on cooldown all fight, on the tank he is on, or the one taking him over: the elected taunter
  once the holder carries 9 Gastric Bloat, the caster of a taunt still on him. Never on anyone else; a
  rogue only within 20 yd. The generic redirect nodes are blocked, and the brake never holds the cast.
- **Nobody to take him** at 9 (one tank, or none able): a bot paladin holder free of Forbearance and
  61987 (either refuses the bubble, `spell_pal_immunities`) casts Divine Shield and cancels it as it
  lands (`fg.bloatclear`), at once when no other tank lives, else 6 s after the 9th stack; a human
  paladin holder is called to. No other class can: his stacks need 100 s to drop, and no damage
  dealer outlives his swing that long.
- **Drag**: once he stands 3.5 yd off his spawn outside a spore wave, a bot holder walks past his spawn,
  on the far side from him, by the distance his chase stops at: both combat reaches plus 0.5, 10 yd and
  14.8 at three Inhaled Blight (`fg.drag`, stand `drag`). He follows a tank past his melee range, so he
  stops on his spawn. The spot is fixed as the drag begins; it ends once he has stopped within 2.5 yd, or
  stopped, not mid-cast, with the holder parked on it, or when a wave starts, where the holder keeps its
  tank spot.
- **Tank defensives** (`fg.defensive`, physical only): the holder spends one button at 2 Inhaled Blight
  once a cycle (a cycle ends at each Pungent Blight), and one whenever none runs from 3; any tank under
  40%. A tank down to one ready button keeps it under 3, and at 3 spends it only under 70% (`kept`).
  Class nodes stay held until 25%. A human holder gets the same windows and rule as calls
  (`fg.humancall`).
- **Melee**: both stand on one leg, 7 yd out south-east or north-east, behind him whichever tank he faces;
  `fg.leg` flips to the other once goo lands within 8.25 yd of the one in use and the other is clear. The
  legs release once he stands 3.5 yd off his spawn, until the drag brings him back.
- **Ranged and healers**: one latched slot each (`fg.slot`), released once he is 10 yd off his spawn
  (reach stays blocked on a slot, so a holder would watch him walk out of range).
  Healers take 1, 2, 3, 8, 9, 10 first; from there both tank spots and all but two or three slots are in
  40 yd. While fewer than 3 (10) or 8 (25) stand out, bots on slots plus players in ranged or healer specs,
  melee fill the free ones, nearest the legs first. Reach and spell movers are held on a stand, heal reach
  is not.
- **Spores**: per wave, the tanks and melee are the close group, stacking on the anchor between the tank
  spots. The ranged and healers stack at 10 as one far group on slot 1 east of him or 5 north
  (`fg.sporespot`); at 25 as two halves by slot (a player without one by where it stands): south, x
  below his spawn's plus slot 1, on slot 4 or 11 (`fg.sporespot`), north on slot 5 or 12
  (`fg.sporespot2`). Each anchor flips like the legs once goo lands within 10.75 yd. Close first, then
  each far group, a group with no spore takes the one nearest its anchor off a group with two (never a
  tank off the close group, never the holder); a group still without one stacks with the other far half,
  else the close group, and the close group with the first far group carried. A bot carrier stands on
  its anchor, everyone else on a 2.5 yd ring round it; a group carried only by the holder rings round
  him, one carried only by players round the first of them. A swap inside the wave deals again. The
  holder never moves.
- **Stack shift**: goo within 10 yd of the close stack, or of a far stack the flips can't move (both anchors
  fouled, or ringing a player), sends the whole group onto one spot 7.5 yd clear of every impact
  (`fg.closeshift`, `fg.farshift`, `fg.farshift2`): the nearest to its stack within 6.75 yd of its fixed
  player (the player it rings, else for the close group the holder), so his burst still lands; failing
  that the nearest clear spot within 12 yd, the fixed player left out (value 2). It holds for the wave
  unless goo fouls it or the fixed player walks 7.25 yd off it. With no clear spot at all the group goes
  back to its stack and dodges one by one.
- **Malleable Goo**: a bot other than the holder within 6.5 yd of a live impact interrupts its cast and
  walks, forced, to its own stand if that is 7.5 yd clear, else to the nearest clear spot, a ranged one
  8.5 yd from everyone (so one Vile Gas still takes one player) outside a spore window. A stand under goo waits until the impact ages out.
- **Pungent Blight**: during the cast the raid cover is dealt on the lowest Inoculated stack on the map,
  its class nodes held over the lead-in; each bot asks for its own button on its own stacks, so a bot
  short of Inoculated takes an immunity or a healthstone.
- **Targets** (`fg.target`): a player's skull, else him; a braked bot nothing.

Stands are in `FestergutCommon.h` round his spawn (4267.92, 3137.26): slots 1-7 at 18 yd and 8-18 at
28.5 yd, behind and beside him. Every one is navprobe-clean (`--nav 0x09`, settled z 360.385); `los` from
each and its 3x3 neighbourhood at 1 yd to him and both tank spots is clear (657 rays); the walks between
them are straight normal paths. Rings at 2-44 yd (25 radii, 72 headings) all settle at 360.385 and see his
spawn out to 42 yd (one heading blind at 44), so the derived spots, the drag's 10-14.8 yd ring and shifted
stacks kept within 40 yd, need no probe of their own. Gameobject collision isn't in navprobe's sight.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Swap at 9, taunter at most 7 | WT25, Wowhead; script: 100 s at 15-17.5 s a stack, so a tank relieved at 7-9 is clean before its partner gets there, while at 6 both tanks can sit at 6 together | 8 for a second taunt try |
| One elected taunt, generic taunts blocked | taunt diminishing returns | |
| Threat brake on every tank not holding him, 90% hold, 80% free | Wowhead "stop attacking for a while", WT25 off-tank over-aggro; Deathwhisper's brake | Full yield, ~100 s idle |
| Opener and a damage dealer brake 10 points under where he turns (110% in melee range, 130% out) | DC engages him on a tank 42 yd off, and Intercept or Death and Decay landed before any tank threat; arms and fury warriors passed the tank at 4-23 s; his 25H swing kills a damage dealer outright; the 5:00 berserk leaves no damage to spare | Putricide's 90/80% on every non-holder |
| Two spore groups at 10; at 25 the far group in south and north halves | WT10; Wowhead (melee and tanks collapse together); the user: one far stack had the ranged walk up to 37 yd (moving 33-39% of a window); a half's anchor is at most 21 yd from its slots, 27 from slot 8 | WT25's third tank group; one far stack at 25 |
| A group with no carrier collapses on the other far half, else the close group, ranged into melee included | script: Vile Gas held 20 s past every spore | Wowhead: ranged never collapse into melee |
| Misdirection and Tricks on cooldown on the holder, or the tank taking him over, never a damage dealer | the user: redirected threat keeps damage dealers under the brake as raid damage grows; the generic picks follow the main tank and a rogue's top melee, so on `fbd076c73` 55% of Misdirections and 41% of Tricks reached the holder, 27% of Tricks a damage dealer | Generic picks; Tricks' 15% on a melee |
| Goo 5 yd, run at 6.5, stand at 7.5, live 8.5 s from the throw | DBC 72297 row 2197; the farthest stand's flight | Each impact's own flight |
| Pungent Blight hit cut by Inoculated | `ExpectedDamage` ignores aura 229 | Raw damage, a cover on every cast |
| No opening stands | stands inside his aggro radius pull him; every stand is seconds from the pull | Stands at the door |
| Legs at 135°, 7 yd, released 3.5 yd off his spawn | his 10.83 yd melee range; behind him for either tank | Legs derived from where he settles |
| Heal reach kept on slots | the spread is 55 yd wide; the heal pick adds 30 to a member past 38.5 yd, so a healer walks only for one 30 points lower than everyone in reach; slot 1 reaches every stand, slots 2 and 3 all but two each, each covering the other's | Held, as Saurfang does |
| Lust free | neither guide times it; a 5 min DPS race | Lust at 3 Inhaled Blight |
| Drag past 3.5 yd to his chase stop beyond his spawn, its spot fixed, done once he stops within 2.5 or, not mid-cast, by the parked holder, never in a spore wave | core chase: past his melee range he walks to both reaches plus 0.5 off a tank, a fixed 9 yd leaves him short from one Inhaled Blight and unmoved from two, and a moving victim re-paths a walking chase, so a drag ended while he walks carries him past his spawn and a re-aimed one back; his cast only pauses the chase; a holder leaving the close stack costs the tanks Inoculated | Legs derived from where he stands; done at 2.5 while he walks |
| A tank's last ready button kept for 3 Inhaled Blight, spent there under 70% | both guides: the major cooldown at 3; the 40% rule at 1 and the window at 2 left 25H holders nothing at 3, where his swings take a tank from 70% to dead in about 1.2 s | Spend in every window |
| A shifted stack is one spot, kept for the wave | no 2.5 yd ring fits between the 7.5 yd goo clearance and a fixed player 8 yd off; Vile Gas is held for the window; a walk back can land on the burst | Members dodge one by one and wait the impact out |
| A shift that can't keep its fixed player in still moves the rest | the others keep their stack | Leave the group to dodge |
| Third tank holding him trades stands with the relieved tank | his facing and the close stack follow the tank spots | Third tank on the close anchor, inside goo reach of both spot tanks |
| Players count toward Vile Gas's quota by spec | a position count flaps melee in and out as players move | Players past 14.5 yd |
| Paladin bubble at 9, cancelled as it lands, 6 s late while another tank lives | Wowhead; kept up, the immunity suppresses the holder and he turns to the next on his threat list; the next stack lands 15-17.5 s after the 9th | Bubble kept up |

## Cheats

None ever.

## Known gaps

- Goo landing within 5 yd of the holder still hits him: the holder never moves. A goo near the holder
  that the shift can't clear within 6.75 yd of him leaves him out of the burst (`fg.closeshift` 2).
- One bot tank that is no paladin, with no human able to taunt, explodes at the 10th Gastric Bloat unless
  he dies first (about 150 s in).
- The drag rests on the core's chase stop distance; `fg.drag` spans, `--stands` and `--race`'s walk line
  show whether each one ends.
- A paladin holder keeping its last button can fall under 25%, where its class nodes spend Lay on Hands
  or Divine Shield; the bubble hands him to the next on his threat list.
- A cancelled bubble leaves the holder suppressed on his threat list until its next hit or Consecration
  tick, and his once-a-second threat check in between can hand him to the next player for a swing.
  `--tanks` shows his target runs round each bubble.
- At 25 a far half dealt no spore (no spare but a tank or the holder) walks to the other half, 33 yd
  anchor to anchor.
- Humans hold no duty.

## Test runs

Scenario `icc-festergut` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done
(Marrowgar, Deathwhisper, Gunship, Saurfang), Stinky left alive, the ICC zone buff off. The raid drops at
(4267.7, 3095, 360.39), 42 yd south of his spawn, and DC engages him on the main tank, so he walks
toward the door and the holder drags him back. Two tanks and four healers at 25, two and two at 10.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks.
25N met on `e01f91cf8` and `fbd076c73` (clean A 10, B 10, C 10); 25H not yet.

**Baseline** `fbd076c73`, 30 pulls at 25H: clean A 3, B 1, C 3 (A 6, B 2, C 6 on `e01f91cf8`, before
the opener and the damage dealers' brake). His health is 67.98M at 25H (52.57M at 25N), so a kill by the
5:00 berserk takes about 227k damage a second; the raid's median was A 219k, B 207k, C 216k, and his
berserk kills the raid with Gaseous Blight. Deaths: Gaseous Blight past the berserk 400 (70140) and 116
(70137), his melee 117, Vile Gas 32, Gastric Bloat 18, Blighted Spores 16, Pungent Blight 6, Gastric
Explosion 4. No damage dealer died in the first 30 s (7 in 4 pulls on `e01f91cf8`); the brake held
damage dealers about 22 bot-seconds a pull, about 0.5-1% of his health. From 0:30 he walked 66 yd and
was dragged 10 s a pull on average: a drag ended while he walked sent him past his spawn and the next
back, up to 22 drags and 401 yd in one pull, and every pull with three or more wiped. On both builds the
holder had no button left in 74 of 119 stretches at 3 Inhaled Blight (30 ended in a tank death), its
last spent under 40% at 1 or in the window at 2. On `e01f91cf8` the ranged moved 33-39% of spore
windows (13% otherwise), the raid dealing up to 11% less a second there. Hunters cast Misdirection 427
times of the 646 their cooldown allowed, 55% on the holder and 39% on the other tank; rogues Tricks of the
Trade 571 times, 41% on the holder, 30% on the other tank, 27% on a damage dealer.

**Open**, ranked:

1. Damage short of the berserk, B most. In place, unjudged: the drag fix, the split far group at 25,
   the redirects.
2. Tank deaths to his melee at 3 Inhaled Blight, 1:38 to 2:10 and 3:54 to 4:27 (the first tank death
   fell in the first stretch in 10 of 30 25H pulls); a death hands him to damage dealers. Past the
   buttons, healing is unread.
3. Vile Gas through the melee leg at 2:11-2:15, several Vile Gas 73174 at once: four 25H C pulls and
   one 25N C pull lost melee to it.

**Next pulls should show:** `--race` (in `--summary`) with him walking a few yards from 0:30, at most one
drag, raid damage by 5:00 above the baseline, and damage a second in spore windows nearer the rest;
`--spores` with three stacks a window at 25, `far` and `far2` about even; `--redirects` with each hunter
and rogue near its cap, every cast on the holder or the taker; `--defensives` with the holder casting a
button in each stretch at 3 Inhaled Blight and fewer tank deaths in them; 25N still clean. Standing
checks: no non-tank hit before a tank died, no damage dealer dead in the first 30 s, damage dealers
braked seconds per pull, three Inoculated on everyone at each Pungent Blight, every swap at 9 with no
explosion, no tank braked into a rip, no second player hit by a Vile Gas; at 25H no player hit twice by
one goo, no goo on a stand held, the far stacks flipped before a goo lands, every shifted group
Inoculated at its burst.

## What a trace answers

| Key | Shape | Says |
|---|---|---|
| `fg.phase` | per bot | `spore` while any group member carries Gas Spore, else `normal` |
| `fg.slot` | per bot | 1-18 a slot, 19 the legs, 20-21 a tank spot; `0` released |
| `fg.stand` | per bot | The stand held now: `slot`, `leg`, `tank`, `close`, `far`, `far2`, `drag`, `none` |
| `fg.carrier` | carrier → group | 1 close, 2 far (25: south half), 3 north half (25); `0` once the wave ends |
| `fg.leg`, `fg.sporespot`, `fg.sporespot2` | raid-wide | The melee leg, group 2's spore anchor, group 3's (25 only) |
| `fg.closeshift`, `fg.farshift`, `fg.farshift2` | raid-wide | Groups 1-3 (3 at 25 only): `1` shifted with the fixed player in the burst, `2` without him, `0` none |
| `fg.drag` | raid-wide | `1` while the holder walks him back, until he stops |
| `fg.goo` | per bot | A dodge's branch: `stand`, `spread`, `tight`, `none`; `out` between dodges while goo is live |
| `fg.target` | per bot | `boss`, `skull`, `brake` |
| `fg.swap` | per tank | `1` for the bot elected to taunt him |
| `fg.bloatclear` | per paladin tank | `1` while it is due to bubble Gastric Bloat off |
| `fg.brake` | per tank and damage dealer | `1` while braked |
| `fg.defensive` | per tank | The ladder's pick: a cast name, `covered`, `none`, `kept` saving the last button, `idle` outside a window |
| `fg.humancall` | per sender | The button or taunt a human tank was told to press |
| `icc.cover`, `icc.personal` | per bot | Pungent Blight's raid cover and personal picks |

`tools/botobs/bosses/festergut.py`: `--phases`, `--stands`, `--spores` (each window's carriers, where each
was sent, both far anchors, how many stood in each stack, the shifts), `--goo` (impacts, dodge branches,
leg flips), `--targets`, `--tanks` (his target runs, elections and their taunts, bubbles, brake time,
drags, peak Gastric Bloat), `--defensives` (tank windows with the buttons cast, each stretch at 3 Inhaled
Blight with its holder's buttons and the tanks who died, calls to a human tank, each Pungent Blight's picks),
`--race` (raid damage by each minute against his health and the berserk, damage a second by role and in
or out of spore windows, non-tanks he hit before a tank died with pets apart, damage dealers' brake time,
the yards he walked and the drags from 0:30; the `--summary` section), `--redirects` (each hunter's and
rogue's casts against its cooldown, by target: the holder, the tank he turned to within 3 s, another tank,
anyone else; read off cast records), `--cheats`. Its banner names declared keys the pull never wrote,
sparing `fg.goo` on normal, `fg.sporespot2` and `fg.farshift2` on 10-man, and `fg.bloatclear` without a
paladin tank.
