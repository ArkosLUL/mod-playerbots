# Halion 25 heroic from the inside: the tank and the healers of recorded kills

Fifteen kills, read 2026-12-25 for the [study](../halion-video-study.PLAN.md), against our window 225 ([ours](ours.md)). Frames are in
`D:/OBSRecordings/halion-study/frames/`, named `<id>-MMSS` or `<id>-<what>`; the scripts are in `scripts-inside/` there. Times are video time unless "fight"
is written. **Inference** = not shown directly. **Estimate** = read off a camera or derived. Only kills are filmed, so the worst luck of these raids is
missing here.

## TLDR

1. **The dragon hits them as hard and as often as us; they are full again sooner.** The next big hit finds their tank under 80% in 5% (phase two) and 8%
   (phase three) of cases, ours in 20% and 16%. Back at 90% after a hit in phase two: median 0.7 to 1.3 s against our 2.0 s, one in ten 1.6 to 2.3 against 4.9
   s.
2. **A holy paladin goes inside at the start of phase two in all ten raids whose healers can be read.** Wherever the tank's buffs can be read too (six), he
   has Beacon of Light and Sacred Shield. The paladin heals the raid, not the tank: 3 of 143 Holy Lights aimed at him. Beacon copies each one, overhealing
   included.
3. **Beside the paladin another healer casts straight on the tank**, about half of the time: a restoration shaman in odC and dJx, Earth Shield on the inside
   tank. In odC the two put 18 to 20k a second, overhealing included, on a tank who loses 8k.
4. **Something weakens the inside dragon in all 8 raids whose debuffs can be read**, four of them with a death knight tank: a retribution paladin's
   Vindication or a warrior's Demoralizing Shout.
5. **Between volleys the group stands 107 to 114° off the mouth, during one 92 to 112°** (four raids, Estimate; ours 86°). One of them stands at 90° in phase
   two and lives. A raid that counts parries had nine by melee in the 107 s of phase two and five in phase three.
6. **Not every volley gets a cooldown** (5 of 6, 7 of 10, 6 of 9). On the way in the tank gets two at once. All reach phase two before the third meteor lands.

## 1. Sources

| Key | Video | Raid, server | Inside tank | Seen from |
|---|---|---|---|---|
| Tk | `TkXva7EOwzo`, same kill `-xTG_8WRJOU` | Blizzard Classic, 2024-01 | protection paladin, 58.6k | the tank, with commentary |
| pz | `pzEzCOCtA5I` | Blizzard Classic, 2024-01 | blood death knight, 62k | the tank, combat text names each healer |
| odC | `odCIOoNHkdc` | Warmane, upload 2026-01 | blood death knight, 58.4k | the tank, the best screen: healers, parries, auras by caster |
| H0K | `H0KU0kcZmIg` | Warmane, SayNoToTryhard, 2023-06 | blood death knight, about 63k | the tank |
| Hk8 | `Hk8U__Rk63k` | 2023-06 | blood death knight, 62.2k | the tank |
| Cyg | `Cygv-G8P1Mo` | Warmane, HOGWARTS, 2022-11 | protection warrior, 57.9k | the tank |
| MTP | `MTPb4C2gLZk` | retail, 2010 | bear, 66.7k | the tank |
| 6Ng | `6NgafSTHmg0` | TrueWoW, 2022-04 | protection warrior, 64k | the holy paladin inside |
| d2w | `d2wj5NZRCjA` | Warmane, no zone buff, 2024-09, Halion 64.4M | death knight, about 60k | the holy paladin inside, one of only 2 healers |
| RXD | `RXD2lxPZiDA` | retail, Vigil, 2010-07 | protection paladin, 59.3k | a holy priest inside |
| dJx | `d-JxX_XiHRk` | Warmane, SayNoToTryhard, 2023-02 | bear | the restoration shaman inside |
| KnI | `KnIhO_ImJuw` | Blizzard Classic, 2024-01 | not seen | a holy paladin outside all fight |
| 0Bg | `0BgIT_IiDzc` | Warmane, SoulShatter, 2022-01 | not seen | a restoration shaman outside |
| | `BZn2-E90YF0`, `B_MqdjWh6hM` | Warmane 2023, retail 2010 | | Discipline priest, priest; overview only |

Halion has 58.6M unless noted, ours 76.1M. On Blizzard's 2024 servers the Embers' damage buff was broken; that touches the outside, not this sheet.

## 2. The inside tank's health

Read ten times a second off his bar, after absorbs. A hit = 10% of his health or more. Ours is read the same way, from our traces.

| | Phase | Seconds | Hit every | Hit, median / one in ten | At 95% or more | Under 50% | Back at 90%, median / one in ten |
|---|---|---|---|---|---|---|---|
| Tk | 2 | 77 | 3.3 s | 23k / 30k | 64% | 1% | 0.9 / 1.9 s |
| pz | 2 | 83 | 2.9 s | 23k / 30k | 47% | 1% | 1.3 / 2.3 s |
| odC | 2 | 76 | 3.2 s | 26k / 32k | 59% | 3% | 0.9 / 1.9 s |
| MTP | 2 | 105 | 2.7 s | 18k / 28k | 65% | 0% | 0.8 / 1.6 s |
| Cyg | 2 | 100 | 2.9 s | 21k / 31k | 69% | 2% | 0.7 / 1.7 s |
| 6Ng | 2 | 80 | 3.5 s | 20k / 29k | 66% | 0% | 0.9 / 2.2 s |
| RXD | 2 | 73 | 2.9 s | 20k / 30k | 69% | 3% | 0.8 / 1.8 s |
| **Ours, 18 pulls** | 2 | 1949 | 3.7 s | 21k / 32k | 47% | **6%** | **2.0 / 4.9 s** |
| Tk | 3 | 218 | 3.6 s | 20k / 32k | 52% | 9% | 1.6 / 4.0 s |
| pz | 3 | 136 | 3.3 s | 22k / 32k | 55% | 5% | 1.3 / 3.3 s |
| odC | 3 | 122 | 2.7 s | 23k / 32k | 58% | 4% | 1.1 / 2.5 s |
| MTP | 3 | 262 | 2.9 s | 19k / 31k | 55% | 2% | 0.9 / 2.5 s |
| Cyg | 3 | 222 | 3.4 s | 17k / 28k | 72% | 1% | 0.8 / 2.0 s |
| 6Ng | 3 | 260 | 3.9 s | 22k / 31k | 59% | 5% | 1.4 / 2.9 s |
| RXD | 3 | 67 | 2.8 s | 22k / 28k | 59% | 4% | 0.8 / 2.3 s |
| H0K | 3 | 225 | 2.8 s | 28k / 36k | 60% | 12% | 1.2 / 2.6 s |
| d2w, two healers | 3 | 105 | 3.9 s | 25k / 33k | 42% | 10% | 2.0 / 4.5 s |
| **Ours, 15 pulls** | 3 | 1022 | 3.7 s | 24k / 34k | 45% | **8%** | **1.9 / 4.9 s** |

H0K has a number over the bar, plus or minus 5%. Hk8's bar is read only to 2.5%: 0.8 s back at 90% in phase two, 1.0 in phase three.

**Bursts, all tanks but d2w together** (`burst.py`):

| | Phase two: theirs / ours | Phase three: theirs / ours |
|---|---|---|
| 55k or more in 3.2 s | one every 19 / 29 s | one every 18 / 21 s |
| Worst 3.2 s | 82k / 105k | 108k / 92k |
| **Hits that land with him already under 80%** | **5% / 20%** | **8% / 16%** |
| He gains health, a second | 7.5k / 6.0k | 7.3k / 6.5k |

So a fall like "80% to dead in 3.2 s" is within the normal load of this dragon. They live through it because a burst nearly always starts from full and big
heals land in the middle of it (Inference). The **first** heal after a hit comes no later here than there: median 0.5 s here, 0.2 to 0.9 s there. Ours just
does not fill him.

Health, lowest value in each second:

| Stretch | |
|---|---|
| pz 2:00 to 2:20 | 100 75 75 54 66 68 60 60 48 79 100 100 99 99 100 85 64 86 44 65 |
| Cyg 3:25 to 3:45 | 70 70 94 82 94 98 52 59 91 100 100 100 75 52 51 83 57 58 100 58 |
| odC 3:35 to 3:55 | 59 96 100 89 100 100 100 100 41 44 47 79 43 89 90 100 62 84 60 100 |
| H0K 4:00 to 4:20 | 52 42 41 92 39 69 38, under 35, 31 100 100 100 100 68 82 100 100 87 92 82 |

**Raw hits.** pz: swings of 20 to 33k that went through, plus up to 16k absorbed, so about 27 to 37k; breath about 25k after nearly half is resisted
(`pzEzCOCtA5I-heals`). odC 27 to 32k (`-hits`), H0K 26 to 36k (`-0408`). Ours without a cooldown: 38k median, 45k one in ten, and 33k while something weakens
the dragon. In theirs something always does (section 4).

**How low, how fast back.** Tk 17% at 7:05 with the dragon at 70% corporeality. odC from 100% at 4:22 to 29% at 4:26 (`-0422`). H0K 35% at 4:08, saved by a
Lay on Hands for 39k at 4:09 (`-0408`). d2w 10% at 3:02, full at 3:04 (`-0302`). RXD 7% in phase three.

## 3. Who heals him, and how

**Where the healers are**

| | Holy paladin(s) | Inside, phase two | Inside, phase three | Outside, phase three |
|---|---|---|---|---|
| 6Ng, 5 healers | one, **inside from 1:45 to the kill** | paladin, shaman, druid, Discipline | paladin, shaman | druids, Discipline |
| d2w, 2 healers | one, inside to the kill | paladin, shaman (Inference) | paladin alone | shaman |
| odC, 4 healers | two, one a side | paladin, two shamans | paladin, one shaman | shaman, paladin |
| pz, 5 healers | two, one a side (raid note, `-0205-assignments`) | not read | paladin, Discipline, shaman | paladin, priest |
| Tk | two, one a side | paladin, Discipline, druid | the same three | paladin, others not read |
| Cyg, 6 healers (`-chat`) | two, one a side | paladin, druid, two shamans, Discipline | paladin, druid, shaman | paladin, shaman, Discipline |
| dJx | one inside to the kill | paladin, shaman, others not read | paladin, shaman | not read |
| RXD | one inside (video description) | paladin, holy priest, druid | not read | not read |
| H0K | several; the one who calls each volley is inside | not read | the same paladin | not read |
| 0Bg | two, one a side (raid frames, Inference) | paladin, druid, shaman | not read | paladin, shaman |

**Both raids known to have a single holy paladin (6Ng, d2w) send him inside for good.** KnI shows the other half: the paladin who stays out has nothing to do
in phase two there either (no cast from 1:55 to 3:12), then 15 to 25 Holy Lights per 30 s outside.

**What the holy paladin does** (cast bar, and the mouse at the start of each cast)

| | Holy Lights in 30 s | Median gap | On the tank | Where Beacon is |
|---|---|---|---|---|
| 6Ng, phase two, 73 s | 11 to 16 | 1.5 s | 1 of 35 (`6NgafSTHmg0-casts-p2`) | inside tank from 1:45, outside tank before |
| 6Ng, phase three, 78 s | 11 to 16 | 1.5 s | 2 of 45, one spell apart, with him at 35k (`-casts-p3a`) | inside tank |
| d2w, phase two, 50 s | 15 to 23 | 1.25 s | 0 of 38 (`d2wj5NZRCjA-targets-p2`) | inside tank |
| d2w, phase three, 43 s | 15 to 18 | 1.25 s | 0 of 25 (`-targets-p3`) | inside tank |
| KnI, outside | 15 to 25 | 1.2 s | not counted | a tank |

KnI 4:20 shows the copy in numbers: "+0 <21267>" on himself, all of it overhealing, and "+20254" on the Beacon tank at the same time (`KnIhO_ImJuw-0420`).

**What arrives on the tank, by healer** (combat text on his screen; it merges heals and does not mark overhealing)

| | Holy paladin | Second healer | Others | He loses |
|---|---|---|---|---|
| pz, 1:35 to 2:45 | 7.0k a second, 67% of all, in lumps of 20 to 71k | shaman 1.7k | Discipline 1.1k plus shields | 8.4k |
| odC, 2:00 to 2:28 (`-heals`) | **10.6k** | **shaman 9.3k**, 5 to 10 heals per 6 s | second shaman 0.7k, a paladin 0.5k | 8.1k |
| odC, 3:07 to 3:36 | **10.1k** | **shaman 7.9k** | 0.4k | 8.6k |

**The second healer.** dJx's shaman has the mouse on the tank in about 13 of 32 s in phase two and 18 of 32 in phase three (Estimate) and casts Lesser Healing
Wave one after another; Chain Heal goes to the raid (`d-JxX_XiHRk-casts`). In odC that shaman's Earth Shield is on the inside tank in 31 of 31 samples from
1:20 on in which the list is not cut off, and Ancestral Fortitude (10% less physical damage, from a shaman's critical heals) nearly always
(`odCIOoNHkdc-auras`). RXD's holy priest does it less: about 18 Flash Heals in 330 s, 16 of them on the tank, else instant spells.

**What this means for our main proposal.** It holds, in a simpler form: the paladin need not aim at the tank. Inside, with Beacon on the inside tank, each
Holy Light on anybody lands on him. Our core copies the full heal, overhealing included (`spell_pal_light_s_beacon`, `GetHealBeforeTakenMods`), but not when
the target is the Beacon holder himself. So the bot has to keep casting when everyone is full, on anyone but the tank. No Halion file of ours mentions Beacon;
the bots pick its target in `PaladinTankToBeaconValue`.

## 4. What weakens the dragon

| | Tank | Attack power debuff on the inside dragon | Seen |
|---|---|---|---|
| pz | death knight | Vindication, not his own; on his short watch list beside Sunder Armor | 19 of 19 samples from 1:42 on, 7 to 11 s left (`-debuffs`) |
| odC | death knight | Vindication; two paladins deal damage inside | 9 of 9, 8 to 10 s left (`-debuffs`) |
| Hk8 | death knight | Vindication, by a small icon | about 7 of 10 |
| H0K | death knight | Demoralizing Shout, so another warrior's | 9 of 9 inside (`-debuffs`) |
| Cyg | warrior | Demoralizing Shout | 28 s left at 2:32 (`-0232`) |
| 6Ng | warrior | Demoralizing Shout | 8 of 8 from 3:48, not at 2:30, 2:59, 3:20 (`-debuffs`) |
| MTP | bear | Demoralizing Roar, with a timer on his screen | in every overview picture from 1:20 on |
| Tk | paladin | Vindication, his own | 8 of 12 (`-debuffs`) |

Ours: 0% with a warrior or death knight tank. Curse of Weakness was not seen anywhere.

## 5. Where the group stands, and parries

**Angle off the line from the dragon to the tank**, middle of the group's feet, **Estimate**, plus or minus 10°. The floor is worked out from the round marker
under the dragon; odC has a second, larger ring, and the two agree within 1%. Sheets: `<id>-angles`, for odC `-angles-p2` and `-angles-p3`.

| | Side | Between volleys | During a volley |
|---|---|---|---|
| odC, phase two | left | 81, 88, 89, 89, 96, 115: median 89 | 70, 88, 90, 94, 98, 102: median 92 |
| odC, phase three | left | 104, 110, 111, 114, 114, 116, 117, 120: median 114 | 80, 87, 88, 92, 95, 103, 110: median 92 |
| Tk | right | 105, 115, 115 | 108, 108, 112, 118, 120: median 112 |
| pz | right | 98, 100, 105, 108, 118, 120: median 107 | 105, 122 |
| Cyg | left | 97, 98, 104, 108, 110, 110, 110, 113, 118, 118: median 110 | 93, 95, 97, 97, 98: median 97 |
| **Ours** | | **86 in phase two, 85 in phase three, over all times** | |

- Healers, ranged and melee stand in one clump, 25 to 40° wide. So some melee stand in front in most raids; only odC in phase two has half the clump there.
- odC and Cyg slip forward by 15 to 20° during a volley. Tk holds about 110° throughout.
- Tank and group stand in neighbouring gaps here too. A group at 105 to 110° therefore rests 15 to 20° further from its beam than the tank from his
  (Inference). Our tank at 30° and group at 34° give 90° plus those 4. The beams' own angle cannot be read, they run above the floor.

**Four raids watch parries.** Tk's tank: "our bloody kept dying to parry haste from our melee like during cutters", "melee get like slightly in front they get
parried", "so I figured I would just come down here", in "an expertise hard cap set and then as much EHP as I could". KnI has a warning "PARRY! MOVE TO SIDE!"
(`-0005`). odC keeps a *Parry-Haste* meter open. dJx lets an addon write each parry into raid chat, with name and count.

| Parries by Halion | Of the tank | Of everyone else | |
|---|---|---|---|
| dJx, phase two, 107 s | 4 | **9**, five of them one player | at most one swing in seven sped up by others (Estimate) |
| dJx, phase three, 168 s | 2 | **5**, one of them the holy paladin | (`d-JxX_XiHRk-chat`) |
| odC, whole fight, 4:20 | 13 | at least 30: one rogue 12, a death knight 8 | (`odCIOoNHkdc-parry`) |

Ours in phase two: 44 to 74% of his swings come early once three or more melee stand in front.

## 6. Cooldowns

**Going in:** Hand of Sacrifice and Pain Suppression in Cyg (both 1:52) and H0K (1:41, 1:46); Hand of Sacrifice and his own Icebound Fortitude in odC (1:18).

| Volley | odC (`-auras`) | H0K (`-volleys`, `-externals`) | Cyg, only what others cast (`-externals`) |
|---|---|---|---|
| 1 | Blood Armor (his set bonus) | Vampiric Blood | none |
| 2 | **none** | none | none |
| 3 | Vampiric Blood, Blood Armor | none | none |
| 4 | Icebound Fortitude, Aura Mastery | Vampiric Blood | Hand of Sacrifice |
| 5 | Vampiric Blood, Blood Armor | Icebound Fortitude, Lay on Hands just before | Aura Mastery, Divine Sacrifice |
| 6 | Hand of Sacrifice, 5 s in, after he fell to 29% | Anti-Magic Shell, Vampiric Blood at its end | Aura Mastery |
| 7 | | none | Hand of Sacrifice |
| 8 | | Anti-Magic Shell | Lay on Hands, 4 s in |
| 9 | | Icebound Fortitude | Hand of Sacrifice, Divine Sacrifice |
| 10 | | Anti-Magic Shell, Divine Sacrifice | not read |

Cyg's own Shield Wall and Last Stand were not read, so "none" there means nothing from others. pz writes one paladin cooldown per volley into the raid note:
Aura Mastery, Divine Sacrifice, then Aura Mastery three times, by three paladins (`-0205-assignments`). Tk: "each one of these cutters we're gonna want to
cooldown"; seen are Divine Protection at 4:26 and 6:42 and six Divine Sacrifices by three paladins. In phase three H0K got two casts from others that were for
him or the raid (4:09, 6:45), Cyg eight in 3:40.

## 7. The clock

Fight time, his health in percent, plus or minus 1. Heroism is readable only in odC: 3:26, at 24%. Meteors come at 0:20, 1:00 and 1:40; the count is by the
clock, only odC's one is seen.

| | 0:30 | 1:00 | 75% | 1:30 | 2:00 | 2:30 | 50% | 3:00 | 4:00 | 5:00 | 6:00 | 7:00 | Kill | Meteors, phase one |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| d2w (64.4M) | | | | 64 | 50 | 38 | 2:00 | 28 | 5 | | | | 4:12 | |
| odC | 85 | 75 | **0:54** | 65 | 54 | 43 | 2:10 | 33 | 8 | | | | 4:20 | **1** |
| pz | 87 | 79 | 1:17 | | 66 | 54 | 2:44 | 45 | 28 | 9 | | | 5:30 | 2 |
| Hk8 | 88 | 81 | 1:31 | 75 | 69 | 59 | 3:04 | 51 | 36 | 21 | 9 | | 6:34 | 2 |
| Tk | 90 | 83 | 1:28 | 75 | 69 | 58 | 2:53 | | 35 | 20 | 9 | | 6:34 | 2 |
| Cyg | | | 1:40 | 78 | 72 | 63 | 3:20 | 54 | 40 | 28 | 16 | 2 | 7:09 | 2 |
| H0K | 90 | 83 | 1:36 | 78 | 71 | 61 | 3:17 | 53 | 38 | 25 | 12 | 2 | 7:10 | 2 |
| dJx | 91 | 83 | 1:40 | 76 | 71 | 61 | 3:18 | 53 | 39 | 25 | 15 | 4 | 7:20 | 2 |
| 6Ng | 89 | 81 | 1:20 | | 68 | 58 | 2:57 | | 36 | 26 | 16 | 5 | 7:24 | 2 |
| MTP | 92 | 85 | 1:41 | 77 | 73 | 65 | 3:30 | 58 | 44 | 33 | 23 | 12 | **7:58** | 2 |

MTP goes in as the third would be marked and wins at the edge of the Berserk.

## 8. Deaths

Tk dies in the same second as Halion. In RXD the dragon looks at another death knight from 4:20 to 5:10; whether the tank had died and was raised is not
readable. In 0Bg a priest inside is dead at 2:50 and alive again at 4:40. No other inside tank dies, so no video here shows what a raid does after it.

## 9. What these videos cannot show

- Which spells land on the tank (only who and how much), and how much of it is overhealing, except in KnI.
- Whether a parry really sped up a swing. Swing times cannot be read to a tenth.
- The beams' angle on the floor, so how far behind a beam anyone rests stays an Inference.
- Expertise in numbers: only Tk's tank says it, for his own gear.
- Why the two-healer raid (d2w) lives. Its tank is as badly off as ours in phase three (10% under 50%, one in ten 4.5 s to 90%), but only for 105 s.
