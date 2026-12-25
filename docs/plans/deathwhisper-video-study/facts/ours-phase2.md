# Our bots: phase 2 from 30 s after the break to the kill

**State: complete.** Measured over the 30 pulls of window 199 (`631_1166` to `631_1196` without 1178), 25H with the 30% zone buff, 3 tanks, 5 healers. 27
kills, wipes 1172, 1176, 1185. Pull ids are the last four digits, times count from the break. Phase 2 lasts a median 281 s in the kills. [p10-p90] in
brackets. "Calm" is phase 2 time with no wave up. **Inference** and **Estimate** are marked; replay figures are all estimates.

## TLDR

1. **Two things set the length: waves and threat.** Each wave costs her 3.3M damage, 18 s of the raid. Less than half is the adds' own health, the rest is
   walking and swapping.
2. **Threat is the hidden wall.** She sits on a tank with 5 Touch stacks 71% of the time, so its threat hardly grows. Any plan that keeps more bots on her
   stops at the 90% brake. Bots never use their own threat drops for it: warlocks started 4873 of 5262 braked seconds with Soulshatter ready.
3. **The blast walk is the biggest needless walk:** each set of shades sends a median 14 bots away from the victims while the shades are still rooted. About
   30% of all yards and 10-14k/s of damage. Starting at the unroot instead
   would cost about 25 more hits on bystanders in 30 pulls.
4. **All damage dealers leave her for every wave** (melee 100%, ranged 99%). Melee need 22 s to be back. A group of about 6 ranged bots clears a wave in 35 s,
   before the next one.
5. **Deaths in kills are 2.1 a pull: 25 of 56 by a fanatic on a non-tank, 24 by a dominated player.** 23 of the 25 fall in waves with two fanatics: the second
   one waits 6.3 s for a tank.
6. **Best order to build:** blast rule and threat drops first (292 to 258 s in the replay), then one wave plan: ranged group (240 s) or adds held at the
   middle (212-220 s).

## 1. Waves

182 waves of three adds, at 45, 90, 135 s and so on. The low door sends 2 fanatics and 1 adherent (1.52M), the high door 1 and 2 (1.41M).

**The rule.** `DpsPick` with `AddTier` (`src/Ai/Raid/ICC/Deathwhisper/`) puts any usable add ahead of her, at any distance, for every damage dealer once the
barrier is down. Melee and hunters pick `adherent` first, casters `fanatic` first, rogues 33% and death knights 11% `spot` (their interrupt duty).

| | Melee | Ranged |
|---|---|---|
| Leave her after the spawn | 0.2 s | 0.5 s |
| In reach of their add at 0-2 / 4-6 / later s | 0% / 39% / 40-63% | 14% / 78% / 90% |
| Output against their own calm rate with 3 / 2 / 1 adds up | .90 / .59 / .50 | .74 / .72 / .58 |
| Back on her | 22.1 s [17.4-29.1], 3 s after the last add (rogues 5.8 s) | 20.4 s |
| Time off her a wave | 21.7 s | 19.5 s |
| Walk in 30 s from the spawn | 133 yd | 63 yd |
| Full output again | about 10 s after the last add | about 10 s |

**Damage by time from the spawn, k/s** (5 s steps from -5 s):

| | -5 | 0 | 5 | 10 | 15 | 20 | 25 | 30 | 35 | 40 |
|---|---|---|---|---|---|---|---|---|---|---|
| All | 190 | 108 | 146 | 130 | 99 | 105 | 149 | 169 | 182 | 184 |
| On her | 191 | 84 | 44 | 33 | 43 | 93 | 147 | 169 | 182 | 185 |
| On adds | 0 | 24 | 102 | 96 | 55 | 12 | 2 | 0 | 0 | 0 |

- **Cost of a wave:** she loses 3.33M less over 30 s, 18 s of the raid. 1.46M (7.9 s) is the adds' health, 1.87M (10 s) is output lost to walking, swapping
  and ramp-up. Measured per bot the same gap is 2.1M [1.2-2.9M] below their own calm rates.
- **Overkill can't be seen** in these traces: the damage counter equals health lost (144.0k/s dealt, 111.7k on her + 32.2k on adds). The waste is the lost
  output above. DoTs and pets of those who left still give her 94% of their calm rate at 0-2 s, 34% at 4-6 s, 15% at 12-14 s.
- **Deaths of adds:** adherent at 11.2 s [8.0-17.1], fanatic 16.5 s [12.3-22.0], whole wave 18.5 s [14.9-23.2]. One wave of 152 met the next one alive. They
  die 33-37 yd from her, about 11 yd from the add tank's door stand.
- **What a wave needs:** 1.46M in under 45 s is 33k/s, three ranged bots at their calm 12.3k/s with no loss. Allowing for walking and output loss, 5 to 6
  (replay c).
- **Nobody is near the door without walking:** at a spawn 2 of the ranged [1-4] are within 33 yd of the add tank's door stand, 7 [4-9] within 33 yd of the
  middle.

**How dangerous are adds that live longer?**

| Fanatic's age | 0-5 s | 5-10 | 10-15 | 15-20 | 20-25 | 25-30 | 30+ |
|---|---|---|---|---|---|---|---|
| Damage dealt a second | 1.0k | 2.4k | 3.4k | 3.3k | 2.8k | 3.6k | 10k (11 s of data only) |

- An adherent deals 1-1.5k/s up to 20 s, 1-3k later. So a held add is not much worse at 30 s than at 15 s, but data past 30 s is thin.
- A fanatic's swing lands for 11.4k on a tank and 20k on others (p90 31k, highest 56k). Its Shadow Cleave does 14-16k. The danger is who holds it, not how
  long it lives.
- At a spawn targets are random; at 2 s fanatics are on healers 55% of the time. A tank first has a fanatic at 2.5 s [0-10.4]. Adherents are never held by a
  tank in 60 of 268.
- **In low waves the second fanatic gets a tank only after 6.3 s (p75 9.6, p90 19.5), the first after 2.6 s. In high waves the one fanatic takes 0.2 s.**
  Damage dealers skip a fanatic no tank has held (`ldw.fresh`) in 18% of their time on adds.
- Casts, all of phase 2 in 30 pulls: Shadow Cleave 215, Necrotic Strike 189, Deathchill Bolt 110, Vampiric Might 49 (from 20-27 s of age), Curse of Torpor 44,
  Shroud 8 (from 32-39 s). A wave that lives 35 s will show more Vampiric Might, which needs its purge.
- **Dark Empowerment, Dark Transformation and Dark Martyrdom: none cast in phase 2.** The boss doc's "phase 1 only" holds.

## 2. Replays

**Model** (`sim.py`, `v2.py`, the 27 kills): 0.5 s steps. Each bot does its own measured calm rate on her and the measured output curve on adds (walk, swap,
ramp back). Tanks are flat. A bot at its threat ceiling does the measured braked rate, 3.1k/s against 11.7k/s free. The ceiling is fitted per pull and class
from when the brake really closed. "Drops" = Soulshatter (-50%, every 180 s), Feign Death (30 s, 1.5 s lost), Vanish (180 s) and Hand of Salvation (-18%, 120
s a paladin) on the highest braked dealers.

**Check first:** the replay of today gives 292 s against the real 281 s. Per pull it is off by a median +4 s [-9 to +23], correlation 0.92. Waves clear in 17
s (real 18.5). So **differences under about 10 s mean nothing**, and gains count against 292. The brake share is a little high (11.5% of time on her, real
about 8%). Not modelled: deaths, healing load, adds hitting people, shades changing with positions. Splash in (d) and (e) is assumed from phase 1's cleave
(below).

| Plan | Phase 2, s | Wave gone after | Braked time on her | with drops, s |
|---|---|---|---|---|
| Today | 292 [258-346] | 17 s | 11.5% | 270 |
| Today + blast rule from the unroot (P1) | 271 | 16 s | 17% | **258** |
| Today + ranged cap 1.05 | 271 | 17 s | 5% | 256 (and P1) |
| (a) only melee take waves | **382** | 37 s | 53% | 300 |
| (b) only ranged take waves | 298 | 25 s | 31% | 266 |
| (c) the 4 / 5 / 6 / 7 ranged nearest their cap | 274 / 278 / 280 / 287 | 44 / 40 / 35 / 31 s | 29-31% | 240 / 250 / 254 / 257 |
| (c) 6 ranged + P1 | - | 34 s | 18% | **240** (236 with the cap) |
| (d) add tank and 5k/s splash only | 268 | never, 36 adds left a pull | 49% | 213, not survivable |
| (e) adds at the middle, everybody switches | 271 | 15 s | 26% | 247 |
| (e) middle, nobody switches, splash | 268 | 44 s, 14 left a pull | 49% | - |
| (e) middle, 3 ranged and splash | 267 | 34 s | 39% | 216 |
| (e) the same + P1 | - | 30-37 s | 22% | **212**, 220 with half the splash |

- **(a) fails on threat:** ranged that stay on her sit at the brake half of the time.
- **A fixed group picked by guid is worse than today** (334-340 s, all 30 pulls), since the bots at their cap stay on her. The group must be those nearest
  their cap: the wave then works as their break from her.
- **Every plan that keeps more bots on her gains 10-25 s alone and 40-80 s once threat is fixed.** Fix threat first.
- Splash: a melee bot's output with 1 / 2 / 3 / 5 enemies within 8 yd of its target is 1.10 / 1.28 / 1.41 / 1.50 of its calm rate, ranged 1.10 / 1.22 / 1.27
  (phase 1, same bots).

| Walking of all 25, estimate a pull (today 16.8k yd) | Yards |
|---|---|
| Waves: extra per wave 34 yd a melee bot, 24 yd a ranged bot | about 2.5k (15%) |
| Blast clearing for rooted shades | about 5.0k (30%) |
| Healer stand between the doors | about 1.2k (7%) |

## 3. Shades and other dodges

1854 shades, 62 a pull. Victims: ranged 45%, healers 23%, melee 20%, tanks 12%. Speed 5.25 yd/s, 2 s rooted, 5 s of chase.

| Per shade | |
|---|---|
| Distance to its victim at the spawn | 7.0 yd [2.4-12.4], within 10 yd in 72% |
| At the unroot | 22 yd [15.1-33.9], under 10 yd in 3 shades of all |
| Nearest after the unroot | 14.2 yd, under 10 yd in 2% |
| Victim runs | 36.4 yd [26.9-46.1]; needed about 22-24 (Estimate: chase 24.5 + 6 yd blast margin - spawn distance), **12-14 too many** |
| Ends | 30 yd from her; 30% of ranged out of spell range (6.9 yd back), melee 47 yd and 7.2 s back |
| Victim's damage in 12 s | melee 39%, ranged 70% of calm |
| Blasts in the window | 12 in 30 pulls (4 on druid tanks), 1 death (1188) |
| Help spent a pull | Nitro 19.9, casts cut 21.6, Divine Sacrifice 0.4, own escape 0.1 |

**Bystanders.** `BuildHazards` (`Jobs/DeathwhisperHazards.cpp`) adds a blast circle of 22.5 yd round the victim whenever the shade is within 10 yd of it,
**also while the shade is still rooted at its spawn**. 72% of shades spawn that close, so each set sends a median 14 others away [6-19]. The boss doc rejected
"clear whenever a shade is in the blast radius" because it would send the raid walking every 12 s; the 10 yd rule does nearly that today.

| Bots told in calm time, 11 s from the spawn | Damage | Walk |
|---|---|---|
| Melee told "blast" / told nothing | 131k / 147k | 29.6 / 11.1 yd |
| Ranged told "blast" / told nothing | 127k / 147k | 16.9 / 0 yd |

**What the walk while it is rooted buys** (corrected, `ldw/blastdelay.py`): in the 12 blasts 33 bystanders stood within 20 yd; with every bystander 2 s behind its
real path it is 58, 47 with 1 s. That is 25 more hits of about 18k in 30 pulls and one more death (1188). Three blasts came 2.2-2.6 s after the spawn and carry 18
of the 25; the other nine came 3.7-6.7 s after it.

**Other dodges:** Death and Decay is 3-6% of the yards of each role and killed 4 people in 30 pulls; needed. Fanatic cleave stands: melee 7% of their yards,
89% of it in waves (525 yd a pull); needed while melee fight fanatics, gone if they stay on her. Dark Martyrdom and Deformed dodges: none in this part.

**What orders the walking, yards a bot a minute:**

| Role | Total | Largest orders |
|---|---|---|
| Melee | 232 | reach melee 42%, blast 23%, set behind 8%, shade 8%, cleave 7%, Death and Decay 6%, reach spell 5% |
| Ranged | 112 | reach spell 39%, shade 27%, blast 25%, Death and Decay 4%, cleave 3% |
| Healers | 150 | healer stand 38%, blast 25%, shade 21%, flee 7%, Death and Decay 3% |
| Tanks | 159 | blast 24%, reach melee 22%, door stand 21%, shade 15%, middle 11% |

She walks 49-69 yd a minute herself and stands a median 6 yd from the middle (p90 10.1).

## 4. Reach walks and the healer stand

- **`reach melee`:** 53% of its yards go to adds in a wave, 42% to her. By what came before: 20% of all of it is back to her after a dodge, 11% after a `reach
  spell`.
- **`reach spell`, ranged:** 69% to adds in a wave, 22% to her. By what came before: 55% of all of it starts after a dodge. So a ranged group of 6 and the
  blast rule cut most of both (Inference).
- **Healer stand:** 49% of its yards in calm time, 42% right after a dodge, 13% in a loop with `flee`: a healer inside about 9 yd of her flees, the stand
  pulls it back. Cause: the add tank waits 32 yd from the middle at alternating doors, while the stand asks for every tank within 35 yd. Only a spot within
  about 14 yd of the middle reaches both doors and her tank, inside her melee and the blasts. **An add tank waiting nearer the middle ends most of this walk**
  (P5), without touching the stand's rule.

## 5. The brake and the bots without a target

**Brake** (`ldw.brake`, on at 90% of her top tank's threat, off under 80%, `Jobs/DeathwhisperBrake.cpp`).

- **Who:** 12.8% of ranged time, 7.9% while on her; melee 2.2%. Warlocks 21.6%, priests 19.1%, druids 15.9%, hunters 8.2%, mages 7.0%, shamans 0.2%. 46% of
  the ranged bots are never braked, the worst are braked 50-67% of their time on her (warlocks in 1183, 1187, 1190, 1194).
- **How far from pulling her:** she leaves her tank at 130% of its threat for a bot outside melee reach. Ranged stand within 10.5 yd of her 4% of the time. So
  a braked ranged bot stops with 40 points unused. She was on a tank 99.5% of the time.
- **Direct cost:** braked ranged do 3.1k/s, not 11.7k/s: 6.6k/s on her, 6%, about 14 s.
- **Larger, indirect cost:** the tank she is on has 5 Touch stacks 71% of the time (0% threat; Inference from the core's -20% a stack). The top tank's threat
  grows ever slower (as time to the 0.74). It allows a warlock about 9.7k/s [7.6-12.5k by pull] at 120 s, while a warlock can do 10.6-12.3k. That pull figure
  explains the length: 1k/s more allowed threat goes with 13 s less, 1k/s more raid damage with 1.3 s less (27 kills, r2 0.63; Inference).
- **Why the tanks are slow:** she stays on one tank for long, tanks swap twice a pull. Tanks deal her 3.6k/s (death knight), 4.0k (paladin), 4.8k (warrior)
  while they hold her. The add tank stands idle by its door about 60% of the phase and hits her for 0.5k/s from there.
- **Drops nobody uses:** the class nodes for Soulshatter, Feign Death and Invisibility answer the generic "medium threat" trigger, which asks for two
  attackers on the bot, never the brake. Braked spans over 3 s that began with the drop ready: warlocks 4873 of 5262 s, hunters 1183 of 1188 s, mages 1435 of
  1549 s. Priests (1571 s) and druids (959 s) have none of their own. Hand of Salvation goes only to a dealer capped on a fanatic (`ldw.salv`): 5.5 a pull,
  0.9 on a braked bot, while 3-4 paladins could give about two each.
- **Raising the cap for ranged alone** wins back about 1.9 / 2.6 / 3.3 / 3.8k/s of the 6.6 at 1.0 / 1.05 / 1.1 / 1.15 (Estimate).

**Ranged without a target:** 12.4% of ranged time, 10.1% of ranged damage. Not idle. A Polymorph or Hex on a dominated player, Feign Death or Disengage
empties the bot's selection, and it keeps casting on her at 80-90% of its normal rate (mages 9.6k of 11.8k). The pick note says `boss` all along. Real loss
under 1k/s. Counted properly, ranged give her 65% of their damage, not 52%.

## 6. Deaths

| Cause, from +30 s | 27 kills | 3 wipes |
|---|---|---|
| Fanatic on a non-tank | **25** | 13 |
| Dominated player | **24** | 7 |
| Her melee on a non-tank | 4 | 8 |
| Frostbolt Volley | 1 | 34 |
| Her melee on a tank | - | 8 |
| Adherent | - | 4 |
| Death and Decay | 1 | 3 |
| Shade blast | 1 | - |
| Fanatic on a tank, a Frostbolt | - | 3, 1 |

- **Fanatics:** 13 of the 25 are healers, mostly under a fanatic no tank ever held. The rest are casters who took it off its tank 8-18 s after the spawn. 23
  of 25 fall in low waves (two fanatics), where the add tank takes one and the other waits (section 1).
- **Dominated players:** Lava Burst 7, Holy Shock 5, the rest Arcane, melee, Consecration. The kill comes 7.3 s [2.6-10.5] after the control began, mostly
  after a Polymorph, Fear, Hex or Cyclone broke or ran out; about 11 had no control on the killer. 548 victims in 30 pulls, first control after 1.6 s (p90
  5.2), none at all for 21.
- **Her melee on non-tanks:** all four in kills 31-63 s after the break, while tanks still build threat.
- **Wipes:** 1172 a dominated paladin killed melee at 1:01-1:05, healers died 3:52-4:45, volleys finished it from 5:27. 1176 lost healers at 1:40, 3:04, 3:08
  and 3:50, then volleys. 1185 met her berserk at 6:49. Volleys kill a raid whose healers are gone; they are not the first cause.
- Damage taken a second: Volley 16.2k, her melee 4.2k, Death and Decay 1.4k, fanatic swings 1.0k, dominated Consecration 0.5k, adherents 0.4k, blasts 0.1k.

## 7. Proposals, ranked

Seconds are replay figures against 292; below 10 s is noise. **P4 and P5 are alternatives**; both need P2 to pay.

**P1. Start the blast clearing at the shade's unroot, not at its spawn.**
- Today: bystanders leave the 22.5 yd round a victim from the moment a shade within 10 yd is summoned. Change: the blast circle appears only once the shade is
  unrooted.
- Gain: -21 s alone; output lost 10-14k/s. Sure about the walk, fairly sure about the seconds. The price is about 25 more hits on bystanders and one
  death in 30 pulls (section 3): those in the 3 blasts right after the unroot were hit
  today too.
- Walking: about -5.0k yd a pull (-30%): melee -70, healers -45, tanks -40, ranged -35 yd a minute. The largest walking cut here.
- Touches: boss doc row "Heroic blast clearance stays at the shade within 10 yd of its victim"; decision 66 in spirit.
- Back out: over 30 pulls more than 24 shade blasts (12 today), more than 90 hits on bystanders (40) or more than 4 blast deaths (1).

**P2. Answer the brake with threat drops.**
- Today: a braked bot stops. Change: a braked warlock casts Soulshatter, a braked hunter Feign Death, a rogue Vanish; paladins' Hand of Salvation goes to the
  dealers nearest the brake in phase 2, first those without a drop of their own (priest, druid, mage).
- Gain: -22 s alone, -34 s with P1, and it is what makes P4 and P5 pay. Fairly sure of the direction, less of the seconds: resisted Feigns and lost casts are
  guessed.
- Walking: none. Hunters lose about 1.5 s a Feign, and Feign Death is then less often free as a shade escape (0.1 a pull today).
- Touches: the 90% brake row stays; `ldw.salv` and decision 214, whose text ("damage dealers held by the threat cap") already allows it; boss doc row "Hunters
  Misdirect ...".
- Back out: her melee on non-tanks kills more than 8 in the kills over 30 pulls (4 today), or braked ranged time does not fall below 8% (12.8%).

**P3. Give the second fanatic of a low wave its own tank.**
- Today: the one add tank takes both, the second after 6.3 s. Change: for a low wave the boss tank she isn't on (or the add tank by a hunter's Misdirection
  cast as it spawns) takes the second fanatic until it dies, then goes back.
- Gain: up to about 0.7 deaths a kill (20 of 25 late fanatic deaths, Estimate). Seconds: about 0, dealers stop skipping it 18% of the time.
- Walking: one tank walks about 32 yd and back in every second wave, about 200 yd a pull; none in the Misdirection version, which is therefore the first to
  try.
- Touches: decision 61 and row "Three bot tanks at 25", decisions 13 and 14, row "Phase 2: her tank walks her to the room's middle".
- Back out: deaths to a fanatic on a non-tank not below 13 in the kills over 30 pulls (25), or her on a non-tank more often than today's 0.5% of the time.

**P4. A small ranged group takes the waves, melee stay on her.**
- Today: all 17 or so damage dealers go. Change: the 6 ranged nearest their threat cap take the wave (hunters included), melee and the other ranged stay on
  her. Interrupts and stuns on the adds keep their duties. Everyone joins if two fanatics are loose or the wave is over 30 s old (a safety net, not replayed).
- Gain: -12 s alone, **-52 s with P1 and P2 (292 to 240)**. Waves live 35 s instead of 18.5. Medium sure: longer-lived adds have thin data past 30 s.
- Walking: less. Melee stop walking 133 yd a wave, and the cleave stands and most `reach melee` go: about -1.5 to -2k yd a pull (Estimate).
- Touches: row "Kill order by school, melee on adherents and casters on fanatics" (phase 2 would leave it to the group), decision 42 only in spirit (it is
  about phase 1).
- Back out: a wave alive at the next spawn in more than 5 waves of 30 pulls (1 of 152 today), or more than 30 deaths to adds in the kills (25).

**P5. Hold phase 2 adds at the middle, beside her.**
- Today: the add tank waits 32 yd from her at the next door. Change: it waits about 12 yd from the middle on the door's side, brings the wave to her front as
  phase 1 does, three ranged take the adds, area damage and cleaves do the rest.
- Gain: with P1 and P2 **-72 to -80 s (292 to 212-220)**. Least sure: the splash is taken from phase 1, and longer runs for the adds to the tank are not
  modelled.
- Walking: most saved of all: no wave walks for melee, no healer stand walk between doors: about -3.5k yd a pull (Estimate), on top of P1.
- Risks: Shadow Cleave (14-16k) inside the melee, so the tank must turn them away from her back; area damage stops for Dominate Mind holds near a dominated
  player; splash threat.
- Touches: decision 13 and row "25H phase 2: the add tank waits at the door of the next wave"; decision 212 is its phase 1 model. It drops the guide's
  interceptor.
- Back out: Shadow Cleave hits on melee above 5 a pull (2.3 today: 68 in 30 pulls, half the pulls none), deaths to adds in the kills above 30 (25), or phase 2
  not 30 s shorter than P1 and P2 alone.
- **Ask the videos first:** if raids never hold phase 2 adds near her, take P4.

**P6. Ranged brake at 105% instead of 90%, release at 95%.** Fallback for P2 only.
- Why: she leaves a tank for a bot outside her reach only at 130%. Gain: -21 s alone, 2 s on top of P1 and P2. No walking. Spells in flight are the risk.
- Touches: row "Damage dealers hold fire at 90% of the top tank's threat". Melee and bots within 10.5 yd of her keep 90%.
- Back out: as P2.

**Looked at and left:** shorter shade runs (12-14 yd too many a victim, but today's margin is what keeps blasts at 12); better legs toward her; another
control order for dominated players (24 deaths; Dominate Mind is studied in `ours-phase1.md`); class interrupts or a waiting cast on the no-target gap (under
1k/s).

## 8. What only videos of real raids can answer

- Where phase 2 heroic waves are held: at the door, or brought to her? How far are the adds from her when they die?
- How many leave her for a wave and which classes; do melee ever go? How long do waves live?
- Who takes the second fanatic of a two-fanatic wave?
- How her tanks keep threat against Touch: swaps by position, hunters' Misdirection onto which tank, how often do dealers Feign or Soulshatter?
- Do bystanders move at all when a shade appears beside someone else, or only the victim?

Scripts and caches for these figures: `C:/Users/boss2/AppData/Local/Temp/claude/s/442140456418/scratchpad/ldw-p2/` (`lib.py` loads a pull, `sim.py` and
`v2.py` the replays).
