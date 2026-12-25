# Festergut

Boss id 4, slug `festergut`, prefix `fg.`. Code: stem `Festergut` (`src/Ai/Raid/ICC/Festergut/`);
nodes `icc festergut` goo, tank external, bloat clear, pungent defensive, pungent cover, sacrifice heal,
tank defensive, bloat swap, tank stance, pet hold, brake, redirect, target, stand; multiplier
`icc festergut brake`. Raid conventions: [README.md](README.md). Core: `boss_festergut.cpp`.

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
| Inhale Blight 69165, Inhaled Blight 69166 (10), 71912 (25) | 3.5 s cast every 34 s from 25-30 s; each stack +25% (10) or +30% (25) damage and attack speed, three at most | Tank cooldowns: minor at 2 stacks, major at 3; externals at 3 | Holder spends a button at 2 once a cycle, keeps one up from 3 (`fg.defensive`); a priest's external on him at 3 (`fg.external`) |
| Pungent Blight 69195/71219/73031/73032 | The fourth inhale event: 3 s cast, 42.9-45.1k / 48.8-51.3k / 63.4-66.6k / 73.1-76.9k shadow to everyone; takes his stacks and everyone's Inoculated; next Gas Spore 20-25 s later | Three Inoculated; Aura Mastery with Shadow Resistance Aura, Divine Sacrifice, then Divine Hymn; shields; immunities | `GetRaidCover` on the raw hit, `GetRaidPersonalDefensive` on it cut 25% per own Inoculated stack |
| Gas Spore 69278 (10), 71221 (25) → 69279 | 2 (10) or 3 (25) random players, first at 20-25 s, every 40-45 s; bursts at 12 s: Blighted Spores 69290/71222/73033/73034 on everyone within 8 yd of the carrier (1.95-2.05k / 2.9-3.1k / 2.9-3.1k / 3.9-4.1k shadow a second for 6 s); Inoculated 69291/72101/72102/72103 as it ends, 120 s, −25% shadow area damage a stack, three at most, one per 10 s | Groups stack on a carrier: WT10 melee with tanks and ranged; WT25 tanks, melee, ranged; a spare carrier moves to an empty group | Two groups at 10, three at 25, a deal per wave (`fg.carrier`, `fg.stand`) |
| Vile Gas 69240/71218/73019/73020 | From 30-40 s, every 28-35 s, held to 20 s after every spore cast: 8 s past its burst, up to 11 behind his own casts. On a random player past his melee by 5 yd (14.5 yd from his centre, 16.1, 17.7 and 19.3 at one to three Inhaled Blight) once 3 (10) or 8 (25) stand there, else anyone: everyone within 8 yd of where it stands at the cast (7.7 yd off was hit, 9.1 not), then each victim within 8 yd of its allies, 3.9-4.1k / 4.9-5.1k / 4.9-5.1k / 6.3-6.7k every 2 s for 6 s; 69248 disorients it at half speed for 6 s, wandering up to 2.8 yd (`ConfusedMovementGenerator`'s 4 yd box) | Ranged and healers 8 yd apart | 18 slots, 10.4 yd apart, 1-7 at 18 yd, 8-18 at 28.5; ranged fill 11-18 first; melee fill when too few stand out, players counted by spec; neighbours step clear (stand `gas`) |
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

He aggroes a level 80 player within 23 yd, centre to centre in 3D (`Creature::CanStartAttack`):
`detection_range` 20 on all four entries plus a yard a level he stands over the player, and as a boss
(`type_flags` 108) he counts 3 over any; `Rate.Creature.Aggro` 1, combat distance 0, no
`MoveInLineOfSight` override. The stand code reads `GetAggroRange` and `m_CombatDistance` live.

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
  called to taunt when no bot can. A bot warrior tank out of Defensive Stance, or druid tank out of bear
  form, takes it at once in the fight (`icc festergut tank stance`), above the stand walk.
- **Pets**: a bot's pets stay passive from the engage until a tank has held him 2 s, at most 5 s
  (`fg.petsfree`), then the target pick sends them at him. Their buff autocasts (Furious Howl, Rabid,
  Fire Shield) stay off as long (`fg.petbuffs`): a passive pet still casts them in combat, and their
  threat, before a tank has any, turns him to the pet. A hunter's `pet acid spit`, which has the pet
  cast on its owner's target, is held as long.
- **Damage dealers**: hold damage on him until a tank has held him 2 s (the ICC opener, `icc.opener`).
  Then the same brake as a tank's (`fg.brake`), past 100% of the holder's threat in his melee range or
  120% out of it, until 10 points under. Bot healers count as braked until the pets go loose
  (`fg.petsfree`), kept out of `fg.brake`; one within his reach then (his melee range for it, the 2.66
  yd moving leeway and `FG_OPENING_MARGIN`, `InFgReach`) holds every spell, heals included. Any braked
  bot drops to the non-combat engine with no target, so its follow and random moves are blocked, and its
  swing, Auto Shot or wand on him stops (`icc festergut brake`).
- **Redirects** (`icc festergut redirect`): bot hunters and rogues cast Misdirection or Tricks of the
  Trade on cooldown all fight, on the tank he is on, or the one taking him over: the elected taunter
  once the holder carries 9 Gastric Bloat, the caster of a taunt still on him. Never on anyone else; a
  rogue only within 20 yd. The generic redirect nodes are blocked, and the brake never holds the cast.
- **Holder heal** (decision 58, `icc festergut holder heal`, `fg.holderheal`): once the pets go loose,
  within 8 s of a spore burst while he has 2 or 3 Inhaled Blight, a holy paladin or discipline priest bot
  heals the tank he is on first while it is under 50%, with the raid's throughput heal, below the stand
  walk and never while its Pungent Blight cover is pending.
- **Nobody to take him** at 9 (one tank, or none able): a bot paladin holder free of Forbearance and
  61987 (either refuses the bubble, `spell_pal_immunities`) casts Divine Shield and cancels it as it
  lands (`fg.bloatclear`), at once when no other tank lives, else 6 s after the 9th stack; a human
  paladin holder is called to. No other class can: his stacks need 100 s to drop, and no damage
  dealer outlives his swing that long.
- **Drag**: once he stands d yd off his spawn, d over 3.5, outside a spore wave, a bot holder walks past
  his spawn on the far side from him, to his chase stop (both combat reaches plus 0.5: 10 yd, 14.8 at
  three Inhaled Blight) less his overshoot, (0.57 d + 2) / 1.57, yet at least 1.5 yd past his chase
  range and never short of his spawn (`fg.drag`, stand `drag`). The spot is fixed as the drag begins; it
  ends once he has stopped within 2.5 yd, or stopped, not mid-cast, with the holder parked on it, or
  when a wave starts, where the holder keeps its tank spot.
- **Tank defensives** (`fg.defensive`, physical only): the holder spends one button at 2 Inhaled Blight
  once a cycle (a cycle ends at each Pungent Blight), and one whenever none runs from 3; any tank under
  40%. A tank down to one ready button keeps it under 3, and at 3 spends it only under 70% (`kept`).
  Class nodes stay held until 25%. A human holder gets the same windows and rule as calls
  (`fg.humancall`).
- **Tank externals** (`fg.external`): at 3 Inhaled Blight, while the tank he is on carries none of them,
  one bot casts Pain Suppression, else Hand of Sacrifice, else Guardian Spirit on it; the next goes as it
  ends. Priest healers cast the priest ones; Hand of Sacrifice comes from a paladin that isn't a tank, at
  70% health or more, retribution before holy; then the nearest. A spell only in a bot's inactive talent
  spec doesn't count: `spell id` still resolves it, the cast fails. The generic `hand of sacrifice on
  party` is held all fight. While a Hand of Sacrifice is on him, every other bot healer keeps its own HoT
  on that paladin: Renew, Rejuvenation or Riptide (`icc festergut sacrifice heal`). Each bot paladin
  notes what holds its Hand back (`fg.handwhy`).
- **Melee**: both stand on one leg, 7 yd out south-east or north-east, behind him whichever tank he faces;
  `fg.leg` flips to the other once goo lands within 8.25 yd of the one in use and the other is clear. The
  legs release once he stands 3.5 yd off his spawn, until the drag brings him back.
- **Ranged and healers**: one latched slot each (`fg.slot`), released once he is 10 yd off his spawn
  (reach stays blocked on a slot, so a holder would watch him walk out of range); before the pets go
  loose, only one inside his reach (`InFgReach`) is released.
  Healers take slots by stand-still rank (holy paladin, holy priest, shaman, discipline priest, the rest):
  at 25 4, 5, 6, 2, 7, 3, 1, 8, 9, 10, the first two planted on the far anchors' first spots; at 10 1, 2,
  3, 8, 9, 10. From each, both tank spots and all but two to five slots are in 40 yd. The ranged take
  11-18, then 9, 10, 8, then 4-7, so 3 (10) or 8 (25) stand past Vile Gas's range at three Inhaled
  Blight, where the 18 yd ring, at 25 the healers', falls inside it. While fewer than 3 (10) or 8 (25) stand out, bots on slots plus players
  in ranged or healer specs, melee fill the free ones, nearest the legs first. Reach and spell movers are held on a stand, heal reach is not.
- **Vile Gas step**: a bot other than a tank within 12 yd of where a Vile Gas victim stood as it was cast
  on (8 yd, its 2.8 yd wander and a yard) steps to the nearest spot within 8 yd clear of every such spot,
  until no gas is left (stand `gas`). Inside a spore wave only while the gas ends 3 s before the first
  Gas Spore runs out, so the step can rejoin its stack. The cast is caught as it goes out (an
  `AllSpellScript` hook), 1.5 s before its missile lands; from then until its gas ends a victim that carries no
  spore takes no spore stand, so a cast just before a wave can't draw its stack: a ranged or healer one
  holds the spot it was cast at (stand `gassed`), where the step reckons its pulses; a tank or melee keeps
  its own stand.
- **Vile Gas hold** (`fg.gasdue`, `fg.gashold`): from 5.5 to 11.5 s past a spore burst until Vile Gas is
  cast, a ranged or healer bot outside a spore wave with no member or held stand within 8.5 yd
  (`FG_SPREAD_KEEPOUT`) starts no stand walk, so a walk back from a goo wait can't cross its neighbours as
  it is cast.
- **Opening spots** (between pulls, within 60 yd of his spawn, `InFgRoom`): once every member on the map
  lives, none is in login's 5 s buff grace, no bot paladin has a blessing left to cast and no warlock's
  Ritual of Souls portal stands (at most 10 s), and while the
  group leader is in the room, a bot whose slot lies his aggro range plus 3 yd (`FG_OPENING_MARGIN`) or
  more from him walks to it before the pull: straight where that walk keeps the same clearance and each
  pet's (its aggro range plus its reach, the 2 yd follow distance and 1 yd, `FG_OPENING_PET_MARGIN`),
  else to the slot nearest its own that it can reach so, one at a time. At level 80 these are slots
  8-18. The rest walk in at the pull; until then a duty bot without an opening spot keeps only follow
  movement (`icc festergut opening still`), so no buff or heal walk to a far slot enters his range,
  unless it targets him.
  From then on `ritual of souls` is held. `fg.openwait` carries the gate's last reason into the fight,
  `fg.openlead` how long it had been ready, `fg.openheld` the wait it ended.
- **His non-tank victim before the pets go loose** (stand `victim`): a bot other than a tank stops where
  it stands, its walk in included, and walks back there only past 2.5 yd, until a tank takes him.
- **Walks**: a stand or dodge walk takes a new spot mid-walk at once, and re-issues one stalled 500 ms
  past its last issued move (a Killing Spree or a chase moved the bot off it). It breaks a channel
  pinning it that is harmful (Drain Soul, Mind Flay) or a Ritual of Souls; a positive one pins it.
- **Nitro Boosts**: in the fight, a bot other than his holder walking to a stand more than 15 yd off
  (`FG_NITRO_FROM`) boots as it sets off.
- **Spores**: per wave, the tanks and melee are the close group, stacking on the anchor between the tank
  spots. The ranged and healers stack at 10 as one far group on slot 1 east of him or 5 north
  (`fg.sporespot`); at 25 as two halves by slot (a player without one by where it stands): south, x
  below his spawn's plus slot 1, on slot 4 or 11 (`fg.sporespot`), north on slot 5 or 12
  (`fg.sporespot2`). Each anchor flips like the legs once goo lands within 10.75 yd, never in a wave's
  last 4 s (`FG_FLIP_CUTOFF_MS`), and between waves goes back to its first spot (1 at 10, 4 and 5 at
  25) whenever that is clear. Close first, then each far group, a group with no spore takes the one
  nearest its anchor off a group with two (never a tank off the close group, never the holder, the bot
  whose slot is its group's anchor last); a group still without one stacks with the other far half,
  else the close group, and the close group with the first far group carried. A bot carrier, or the bot
  whose slot the anchor is, stands on its anchor, everyone else on a 2.5 yd ring round it; a group
  carried only by the holder rings round him, one carried only by players round the first of them. A swap
  or a lost carrier (a death) inside the wave deals again; carriers dropping out at the burst (the rest
  within 1 s of theirs) keep the deal and stay carriers until the wave clears. The holder never moves.
  Killing Spree is held on a spore stand.
- **Stack shift**: goo within 10 yd of the close stack, or of a far stack the flips can't move (both anchors
  fouled, ringing a player, or the wave's last 4 s), sends the whole group onto one spot 7.5 yd clear of
  every impact (`fg.closeshift`, `fg.farshift`, `fg.farshift2`): the nearest to its stack within 6.75 yd
  of its fixed player (the player it rings, else for the close group the holder), so his burst still
  lands; failing that the nearest clear spot within 12 yd, the fixed player left out (value 2). It holds
  for the wave unless goo fouls it or the fixed player walks 7.25 yd off it. With no clear spot at all
  the group goes back to its stack and dodges one by one.
- **Malleable Goo**: a bot other than the holder within 6.5 yd of a live impact interrupts its cast and
  walks, forced, to its own stand if that is 7.5 yd clear, else to the nearest clear spot 12 yd off every
  other Vile Gas victim's spot (`FG_GAS_KEEPOUT`; inside a spore wave only under the Vile Gas step's
  rule, waived when none clears), a ranged one 8.5 yd from every member and every held stand (so one
  Vile Gas still takes one player) outside a spore window, a Vile Gas victim 12 yd from them in or
  out of one. A
  stand under goo waits until the impact ages out; a ranged bot waiting within 8 yd of a member or a
  held stand walks to that spread spot. Inside a spore wave an impact landing (from Putricide's balcony
  at 12 yd/s, `FG_GOO_SPEED`) more than 2.5 s past the burst (`FG_GOO_BURST_LEAD_MS`) is ignored by
  dodges, shifts and flips until the burst.
- **Pungent Blight**: during the cast the raid cover is dealt on the raw hit, Aura Mastery to the
  shadow aura's holder, elected among paladins knowing it (`HookRows()`); its class nodes stay held all
  fight. A bot dealt a cover on the global cooldown (Divine Sacrifice, Divine Hymn, Tranquility) holds its
  other spells from the deal until it casts it. Each bot asks for its own button on its own stacks, so a
  bot short of Inoculated takes an immunity or a healthstone.
- **Targets** (`fg.target`): a player's skull, else him; a braked bot nothing.

Stands are in `FestergutCommon.h` round his spawn (4267.92, 3137.26): slots 1-7 at 18 yd and 8-18 at
28.5 yd, behind and beside him. Every one is navprobe-clean (`--nav 0x09`, settled z 360.385); `los` from
each and its 3x3 neighbourhood at 1 yd to him and both tank spots is clear (657 rays); the walks between
them are straight normal paths. Rings at 2-44 yd (25 radii, 72 headings) all settle at 360.385 and see his
spawn out to 42 yd (one heading blind at 44), so the derived spots, the drag's 10-14.8 yd ring and shifted
stacks kept within 40 yd, need no probe of their own. His gas valve and door (shut all fight) lie past
44 yd and, placed, change none of it.

## Decisions

| Choice | Source | Alternative |
|---|---|---|
| Swap at 9, taunter at most 7 | WT25, Wowhead; script: 100 s at 15-17.5 s a stack, so a tank relieved at 7-9 is clean before its partner gets there, while at 6 both tanks can sit at 6 together | 8 for a second taunt try |
| One elected taunt, generic taunts blocked | taunt diminishing returns | |
| Threat brake on every tank not holding him, 90% hold, 80% free | Wowhead "stop attacking for a while", WT25 off-tank over-aggro; Deathwhisper's brake | Full yield, ~100 s idle |
| Opener and a damage dealer brake 10 points under where he turns (110% in melee range, 130% out) | DC engages him on a tank 42 yd off, and Intercept or Death and Decay landed before any tank threat; arms and fury warriors passed the tank at 4-23 s; his 25H swing kills a damage dealer outright; the 5:00 berserk leaves no damage to spare | Putricide's 90/80% on every non-holder |
| Bot healers braked until the pets go loose | the ICC opener holds damage dealers only, and a healer's own target pick is `dps assist`: on `852104884` three 25N healers walking past him to slots 2 and 6 swung at him at 1.3 s, as his drift 10 yd off his spawn dropped their slots, and died to his next swing; in 12 pulls a healer was his first victim at 0.17-0.34 s, right after its `dps assist` | The shared opener holding healers on every ICC boss |
| A non-tank he is on before the pets go loose stops where it stands | DC's tank has no threat at the engage, so a healer walking in with Nitro Boosts can be his first victim: on `eb505e4c1` in 15 of 60 pulls, still walking in, 17-25 yd off, when a tank took him at 0.95-1.24 s; one reached 15.7 yd at 1.27 s and died to his swing at 1.4 s | Its slot walk runs on |
| Before the pets go loose a slot outside his reach outlasts his drift, and a bot healer inside his reach holds every spell | his zone-wide combat puts every healer on his threat list while the tank's threat is low: on `347e9b710`, with the swing held, the slot-6 shaman walking in 11-14 yd from him cast Riptide as his drift dropped the slots at 1.2-1.4 s, and his melee landed 30-100 ms later in 7 pulls; slot 6 lies 24 yd from his drifted spot | Heals exempt (r11) |
| A stand or dodge walk breaks a harmful channel | on `347e9b710` Drain Soul held two warlocks on a spore stack into a Vile Gas cast, one 7 s past the wave's end; across 60 pulls walks began 1.5-2.2 s late after Mind Flay 119 times, up to 10 s after Drain Soul 92 | Only Ritual of Souls |
| A Vile Gas victim's goo dodge keeps 12 yd off everyone | its area is picked at the cast, but its wander and pulses go round where it stands: on `347e9b710` an 8.5 yd spread dodge left one 8 yd from a tank its gas then hit twice | The 8.5 yd spread, between waves only |
| Inside a wave, goo landing over 2.5 s past the burst waits for it | it flies 4-7 s: on `347e9b710` two throws 0.8-1.2 s before a burst, landing 4-5 s after it, moved bots off their stack, 2-3 short of Inoculated, and both late close shifts on `852104884` landed 4.1-4.8 s past theirs | Live from the throw |
| Two spore groups at 10; at 25 the far group in south and north halves | WT10; Wowhead (melee and tanks collapse together); the user: one far stack had the ranged walk up to 37 yd (moving 33-39% of a window); a half's anchor is at most 21 yd from its slots, 27 from slot 8 | WT25's third tank group; one far stack at 25 |
| A group with no carrier collapses on the other far half, else the close group, ranged into melee included | script: Vile Gas held 20 s past every spore | Wowhead: ranged never collapse into melee |
| Misdirection and Tricks on cooldown on the holder, or the tank taking him over, never a damage dealer | the user: redirected threat keeps damage dealers under the brake as raid damage grows; the generic picks follow the main tank and a rogue's top melee, so on `fbd076c73` 55% of Misdirections and 41% of Tricks reached the holder, 27% of Tricks a damage dealer | Generic picks; Tricks' 15% on a melee |
| Goo 5 yd, run at 6.5, stand at 7.5, live 8.5 s from the throw | DBC 72297 row 2197; the farthest stand's flight | Each impact's own flight |
| Pungent Blight's cover on the raw hit, every cast; a personal button on the bot's own Inoculated | the video guide: Aura Mastery and Divine Sacrifice on every cast, a player short of three stacks on his own button; `ExpectedDamage` ignores aura 229. Cut by the lowest stack on the map, the cover drew both on 2 of 6 casts in the four newest 25-man pulls of `f89dd28f9` | The hit cut by the lowest stack on the map |
| Nobody heals ahead of Pungent Blight | the shared [prediction](../README.md#predictive-tank-healing-raidpredictivehealingh) (decision 421) saves nobody: on `7f46b4b07` and `9aed8c1b4` it killed none of the 3050 it hit in 60 pulls each at 25N and 25H, 99 in 100 of them at 94% health or more before it and 3007 at three Inoculated, the lowest left with 44% and 30%. Replayed with health and heals scaled to item level 245 and 226 it still kills none, the lowest at 42 and 37% (25H 27 and 20%) | Heals and shields before its cast ends on those it would kill |
| Raid cover class nodes held all fight | Aura Mastery's 2 min cooldown fits both Pungent Blights, 2:16 apart, only if spent nowhere else | Held over the hit's lead-in |
| A global cooldown cover's holder casts nothing else from the deal | the cover goes out from 1.5 s before the landing (`RAID_COVER_WINDOW_LEAD_MS`), a global cooldown long, and Pungent Blight's hit ends as it lands: on `2ecfc013c` each of 6 Divine Sacrifices missed came from a paladin pressing a spell within 0.25 s before the window, its retry at the cooldown's end at or past the landing | The shared window led further, for every raid |
| The Vile Gas victim takes no spore stand from the cast, a spore carrier excepted; a ranged or healer one holds its cast spot | its area is picked at the cast, but 69248's disorient and the 2 s pulses go round where it stands at the landing: on `2ecfc013c` 6 casts 0.3-1.8 s before the seventh wave took 4-6 players each as their victims walked into their stacks; once landed it can't walk anyway, and its gas ends 7.5 s into the 12 s wave. On `ab30657c7` a victim cast on alone at a goo wait's spot walked home to slot 5, and the neighbour stepping off the cast spot took two pulses | The stack steps off its victim; its slot |
| No stand walk by a spread ranged or healer bot from 5.5 to 11.5 s past a burst until Vile Gas is cast | on `ab30657c7` 338 of 366 casts came 20.0-20.2 s after the Gas Spore cast, 18 at 21-23 s behind his own casts; both shared 25H casts were a slot-5 healer back from a goo wait, one cast mid-walk 3.9 and 7.7 yd from its neighbours (4 hit) | Walk back at once |
| The holder heal as one window: 8 s past a burst, 2-3 Inhaled Blight and the holder under 50% together | decision 58; on `ab30657c7` a paladin holder at 23% after a burst at 2 stacks spent Divine Protection (decision 71) and had nothing at 3; over 189 25H bursts the holder fell under 50% in 67 | Two windows, more of the raid heal spent on the tank |
| A paladin knowing Aura Mastery holds the shadow aura | Aura Mastery doubles only its caster's own aura | The cheapest paladin |
| Pain Suppression, Hand of Sacrifice, Guardian Spirit on the tank at 3 Inhaled Blight, one at a time | the video guide's externals at 3 stacks, Hand of Sacrifice by the user; the stretch runs about 30 s against their 8, 12 and 10 s | Priests only |
| Hand of Sacrifice from a retribution paladin first, at 70% or more, HoTs on it from the other healers | it moves 30% of his hits onto the paladin until the paladin's own health is spent, about 4 s at 25H, so the user keeps HoTs on it; a holy paladin's cast costs the holder heals; every design has a retribution paladin | A holy paladin first |
| Generic `hand of sacrifice on party` held all fight | on `f1cd37a61` it went at 3:35, its 2 min cooldown then out for the second stretch at about 3:55 | |
| The first two healers planted on the far anchors' first spots at 25, by stand-still rank | the video guide plants a holy paladin on each ranged stack point; every design has one, so a holy priest takes the second; a walking healer heals nothing | Healers nearest the tanks first |
| Slots past his aggro range plus 3 yd taken before the pull, the rest walked in at it | the user: his 5:00 berserk decides 25H, and on `f1cd37a61` the ranged first hit him 0.8-9.3 s in; slots 1-7 lie inside his 23 yd | No opening stands |
| Opening walks keep each pet's clearance too | a pet follows its reach plus 2 yd off its owner's left (3.5 yd parked, up to 4.2 walking): on `5d8570dba` walks re-aimed each tick along the bot's own 26 yd dipped a hunter's Worm or a mage's Water Elemental to 22.3-23.3 yd, engaging him before DC's start step in 85 of 103 pulls; at 27.5 yd the ring's 28.02 yd chords still pass | The bot's own clearance |
| Opening spots only once no bot paladin has a blessing to cast, everyone alive, the leader in the room | a greater blessing needs a member of the class within 40 yd, slots 15-18 lie 48-57 yd from DC's drop, and DC waits up to 60 s for blessings; a hold with the leader gone would strand the bots | Walking out at once |
| Before the pull a bot off a spot keeps only follow, unless it targets him | single buffs (30 yd) walked to a far slot stop within his 23 yd | Reach kept |
| Opening spots wait up to 10 s on a standing Ritual of Souls portal, then hold new rituals and break a pinning one | `join ritual of souls` is a movement action the opening rules hold, so a ritual begun near the opening stalled with its warlock channelling off its slot to about 8.5 s into the fight: on `2ecfc013c` 11 of 12 opening misses, rituals running into the fight in about 26 of 60 pulls; where two helpers clicked within 0.6 s of the cast, the ritual was done before the opening | ToC's staging guard: no ritual at all |
| Nitro Boosts on any fight stand walk past 15 yd but the holder's | the user: spend them where a run decides a death, keep routine walks off them; here the deaths are the 25H berserk and a holder healed late while healers walk; a booted holder overruns the drag's 7 yd/s model, and a pre-pull walk costs no damage | None (none spent on `f1cd37a61`) |
| Legs at 135°, 7 yd, released 3.5 yd off his spawn | his 10.83 yd melee range; behind him for either tank | Legs derived from where he settles |
| Heal reach kept on slots | the spread is 55 yd wide; the heal pick adds 30 to a member past 38.5 yd, so a healer walks only for one 30 points lower than everyone in reach; slot 1 reaches every stand, slots 2 and 3 all but two each, 4 and 5 all but three, 6 and 7 all but five, each pair covering the other's | Held, as Saurfang does |
| Lust on the pull: no burst window hook, so the generic lust goes once a tank has held him 3 s | the video guide; a 5 min DPS race | Lust at 3 Inhaled Blight |
| Pets passive until a tank has held him 2 s, freed at 5 s regardless, `pet acid spit` held as long | on `f094c7a60` the opening spots put pet owners inside his range, their first pick sent the pets at him and they hit at about 0.07 s, before DC's tank had threat: a pet held him first in about 50 of 62 pulls; the cap keeps a raid with no tank on him from losing its pets. `pet acid spit` commands the pet past its passive state: on `ab30657c7` a Worm's Acid Spit at 0.31 s had him on it at 1.5 s, before a paladin tank 41 yd off | Opening spots dropped |
| A bot tank takes its stance or bear form above the stand walk | the stand walk claims every engine pass to the tank spot (about 7 s), and Taunt needs Defensive Stance, Growl bear form: on `f094c7a60` warrior-and-druid pulls left him on pets, melee and healers until about 7.5 s, killing melee, and the lust, waiting for a tank held 3 s, went at 10.6-12.9 s | |
| A goo dodge keeps 12 yd off other Vile Gas victims' spots, inside a spore wave only under the Vile Gas step's rule, waived when nothing clears | on `5d8570dba` 3 of 8 shared casts at 25H were a leg melee's goo dodge 7.2 yd from a slot-7 victim, all between waves; inside one the keepout would take a dodger off a gassed carrier's burst | Gas ignored |
| Vile Gas neighbours step clear, the victim stays | the victim is disoriented and can't walk; on `f094c7a60` a neighbour 9.2-10.7 yd off took the third pulse in 15 of 23 shared casts, the victim having wandered 2.8 yd toward it | Slots 14.5 yd apart |
| Drag past 3.5 yd toward his chase stop beyond his spawn, short by his overshoot, its spot fixed, done once he stops within 2.5 or, not mid-cast, by the parked holder, never in a spore wave | core chase ([pitfalls](../../engine/pitfalls.md)): he starts once the holder passes both reaches plus 0.5, then heads for its near point, at 11 yd/s to its 7, until a 400 ms recheck finds it still. So he gains 0.57 yd for each yard it walks past that range, and a holder parked at the full chase stop pulled him 0.43 d + 2 yd past his spawn by least squares, 0.57 d + 1.9 at the median (60 pulls of `0f8518b8e`: 12 of 117 drags from 0:30 ended within 2.5 yd), the next drag back as far, up to 19 a pull; a fixed 9 yd leaves him short from one Inhaled Blight and unmoved from two; his cast only pauses the chase; a holder leaving the close stack costs the tanks Inoculated | Legs derived from where he stands; done at 2.5 while he walks; the full chase stop |
| A tank's last ready button kept for 3 Inhaled Blight, spent there under 70% | both guides: the major cooldown at 3; the 40% rule at 1 and the window at 2 left 25H holders nothing at 3, where his swings take a tank from 70% to dead in about 1.2 s | Spend in every window |
| A far anchor back on its first spot between waves | A walking healer heals nothing. On `42a171ef9` 10H a goo flip latched the far anchor on slot 5 for 129 of 190 spore windows. From the second window on (the first always opens on slot 1), each healer walked 4.1 s a window there against 2.2 on slot 1, both at once 2.1 s against 0.7, and the tank fell under 40% in 70 of 121 against 17 of 37 | The flip kept until goo fouls the other anchor |
| No far anchor flip in a wave's last 4 s, the shift taking the goo | a flip moves a stack 14.4 yd at 25 (19.9 at 10), a shift off one impact 7.5 at most: on `852104884` at 25H 11 of 18 flips 1-3 s before the burst left stack members out of it (up to 5 of 9), none from 3.4 s on more than one; 5 of 7 pulls short of Inoculated followed one | Flips all wave |
| A shifted stack is one spot, kept for the wave | no 2.5 yd ring fits between the 7.5 yd goo clearance and a fixed player 8 yd off; Vile Gas is held for the window; a walk back can land on the burst | Members dodge one by one and wait the impact out |
| A shift that can't keep its fixed player in still moves the rest | the others keep their stack | Leave the group to dodge |
| Third tank holding him trades stands with the relieved tank | his facing and the close stack follow the tank spots | Third tank on the close anchor, inside goo reach of both spot tanks |
| Players count toward Vile Gas's quota by spec | a position count flaps melee in and out as players move | Players past 14.5 yd |
| Ranged on the 28.5 yd ring first | at three Inhaled Blight only it stands past Vile Gas's 19.3 yd: on `0f8518b8e` 7 stood there, and 37 of 72 casts at three stacks landed inside, on the melee leg in three 25H wipes; every cast with the quota met took a player past it | The 18 yd ring first, nearer the far spore anchors |
| Paladin bubble at 9, cancelled as it lands, 6 s late while another tank lives | Wowhead; kept up, the immunity suppresses the holder and he turns to the next on his threat list; the next stack lands 15-17.5 s after the 9th | Bubble kept up |

## Cheats

None ever.

## Known gaps

- Goo landing within 5 yd of the holder still hits him: the holder never moves. A goo near the holder
  that the shift can't clear within 6.75 yd of him leaves him out of the burst (`fg.closeshift` 2).
- One bot tank that is no paladin, with no human able to taunt, explodes at the 10th Gastric Bloat unless
  he dies first (about 150 s in).
- The drag's aim rests on a fit of his overshoot at the full chase stop (0.57 d + 2, its 80% band about
  7.5 yd wide where he moved); `--drags` shows where each one left him.
- A paladin holder keeping its last button can fall under 25%, where its class nodes spend Lay on Hands
  or Divine Shield; the bubble hands him to the next on his threat list.
- A cancelled bubble leaves the holder suppressed on his threat list until its next hit or Consecration
  tick, and his once-a-second threat check in between can hand him to the next player for a swing.
  `--tanks` shows his target runs round each bubble.
- At 25 a far half dealt no spore (no spare but a tank or the holder) walks to the other half, 33 yd
  anchor to anchor.
- A bot walking to its stand or out of goo casts nothing, heals included (`--healers`): healers off a far
  anchor's first spot walk to their stack each wave (at 10 the second), and a goo flip mid-wave or a stack
  on slot 5 moves the planted ones too, leaving the tank unhealed for seconds.
- In the 8 s after a spore burst the holder takes Blighted Spores on top of his swings, the bot healers'
  load grows by over a third and the far stacks walk back to their slots, and above 50%, or under 2
  Inhaled Blight, the heal pick weighs every member alike: at 25H most pulls that lose a tank lose the
  first there (`--bursts`).
- The opener's brake can't stop a Killing Spree already running: on `42a171ef9` one ripped him at
  0:15 and died to one swing.
- Opening spots wait on every bot paladin's blessing plan: one that can't finish it, or a dead member
  nobody raises, keeps the raid on the leader to walk in at the pull. DC's engage from 42 yd still draws
  him 24 yd off his spawn, releasing the slots until the drag brings him back. DC's start step doesn't
  wait on the opening either: 7 valid pulls on `5d8570dba` engaged before the walk began, and one 25N
  raid on `ab30657c7` never left the drop (DC's prep 67.5 s against about 34; `fg.openwait` names the
  gate); one on `eb505e4c1` set out 3.7 s before the engage, its gate ready by then (`fg.openlead` and
  `fg.openheld` say when and after what).
- A pet reaching past 2 yd stops its owner's opening walk at the first ring slot it reaches: its
  clearance passes 28 yd, the ring's chords 28.02.
- The pet hold's 5 s cap frees pets even with no tank on him. Its buff hold beats the pet's first
  autocast only by bot update order (8-47 ms against 21-143 ms on `f6aff54e5`).
- Vile Gas on a spore carrier draws its stack, and one between two tanks hits both; a walk begun before
  the Vile Gas hold, a crowded one, or one after a cast outside its 5.5-11.5 s can still pass its victim.
- A positive channel (Divine Hymn, Hymn of Hope) still pins a stand walk.
- Until the pets go loose, about 2 s past a tank taking him, a bot healer within his reach (walking in
  past him, or on a slot his drift brought close) heals nothing. At 10 both healers' slots (1-3) lie
  inside his aggro range, so both can be held: on 10H his 0-stack swing hits 15-21k at about 1.7 and
  4.1 s, the tank's worst 73% at 5.9 s.
- Goo landing on a stack after a bot has fired Nitro Boosts toward it turns the boost into a short
  walk (`347e9b710`, one 25H pull); `--guide` skips such a walk.
- At 25H a tank's buttons can be spent on its own health before a stretch at 3 Inhaled Blight
  (Icebound Fortitude at 3:25 on `2ecfc013c`; Divine Protection at 1:21, one swing and Gastric Bloat
  at 2 stacks taking a paladin holder under 25%, once on `ab30657c7` and twice on `eb505e4c1`),
  leaving the stretch 0-70% covered.
- Humans hold no duty.

## Test runs

Scenario `icc-festergut` ([raid test runs](../../systems/raid-test-runs.md)): the lower spire set done
(Marrowgar, Deathwhisper, Gunship, Saurfang), Stinky left alive, the ICC zone buff off. The raid drops at
(4267.7, 3095, 360.39), 42 yd south of his spawn, and DC engages him on the main tank, so he walks
toward the door and the holder drags him back. Two tanks and five healers at 25, two and two at 10.

**Done** by the rule: 8 of 10 clean per roster design at 25N and at 25H, then the 10N and 10H checks,
all on one build. 25N met on `e01f91cf8`, `fbd076c73`, `0f8518b8e`, `98994c87b`, `f89dd28f9`,
`f1cd37a61`, `f094c7a60` and `2ecfc013c` (`f6aff54e5` clean in all 19 pulls the instance reset left);
25H on `98994c87b` (clean A 10, B 8, C 8); 10N on `42a171ef9` and `f89dd28f9`; 10H on `f89dd28f9` (clean
A 10, B 9, C 10). Not yet on one build: `f89dd28f9` ran 25H B 6, `f1cd37a61` A 2 and B 1, `f094c7a60` A
1, B 1 and C 5, `f6aff54e5` A 1, B 6 and C 7, `2ecfc013c` A 5 and B 5, `5d8570dba` A 0 of 3 and B 7,
`852104884` A 3 and B 7, `347e9b710` A 3 and B 6, `ab30657c7` A 3 and B 7, `eb505e4c1` A 4 and B 6,
and `42a171ef9`, with `98994c87b`'s Festergut code, 10H A 7.

**Baseline** `f1cd37a61`, 30 pulls at 25H: clean A 2, B 1, C 8, kills A 5, B 2, C 8. His health is
67.98M at 25H (52.57M at 25N), so a kill by the 5:00 berserk takes about 227k damage a second. Every
wipe came at the berserk, 0.1-5.9% of his health short; deaths: Gaseous Blight after it 473, his melee
37, Blighted Spores 11, Gastric Bloat 4, all at a median 5:01-5:03. One tank died before it (1:57), where
over `0f8518b8e`, `98994c87b` and `f89dd28f9` 32 of 47 pulls that lost one lost the first in the 8 s
after a spore burst. The loss is damage: from DC `f291be0` a fifth healer stands in for a damage dealer
at 25, and against `f89dd28f9` (clean A 8, B 6, C 10 at a median 236k, 230k and 239k a second) the raid
had dealt A 14.2M, B 14.1M, C 13.9M by 1:00 against 15.0, 14.5 and 15.0, the melee 11-13k a second less,
the ranged flat; 25N kills took a median 4:15 against 4:02. Drags from 0:30 fell from 82 on `0f8518b8e`
to 17 and 16 by `f89dd28f9`, and Vile Gas on a player inside at 3 Inhaled Blight from 22 of 53 casts to
0 and 2.

`f094c7a60`, which also took an upstream merge, 30 pulls at 25H: clean A 1, B 1, C 5, kills A 1, B 1,
C 7, every wipe at the berserk 0.5-9.1% short; deaths Gaseous Blight 578, his melee 49, Blighted Spores
14, Gastric Bloat 14. At 25N clean 10, 10, 9 at a median 4:19; his melee killed 7 in 6 pulls, about 4 s
in, while the warrior and druid tanks stood out of stance.

`f6aff54e5`, melee still on Giant Slayer (no use in ICC; replaced in `802b91e8b`), 28 pulls at 25H the
instance reset left: clean A 1 of 8, B 6, C 7 of 10, kills A 3, B 7, C 8; deaths Gaseous Blight 414, his
melee 25, Blighted Spores 14, Gastric Bloat 6. At 25N 19 kills, no death, a median 4:18.

`2ecfc013c`, the enchant fix in, 30 pulls at 25H: clean A 5, B 5, C 9, kills A 6, B 7, C 10, every
wipe at the berserk 0.3-1.4% short; deaths Gaseous Blight 263 (13 pulls), his melee 18, Gastric Bloat 8,
Blighted Spores 7. At 25N 30 kills, clean 10, 10, 10, one death (a healer to his melee at 0:01).

`5d8570dba`: a trailing pet engaged him before DC's start step in 85 of 103 pulls (see Decisions), so 4
of 30 25N and 14 of 30 25H pools had a valid pull. 25H clean A 0 of 3, B 7 of 10, C 1 of 1, kills 23
of 47, every wipe at the berserk; deaths Gaseous Blight 690 (27 pulls), his melee 56, Gastric Bloat
12, Blighted Spores 8. At 25N 56 kills, no death.

`852104884`, the opening walks keeping pets' clearance, every pull valid: 25H clean A 3, B 7, C 9, kills
A 4, B 8, C 9, every wipe at the berserk 0.3-1.7% short; deaths Gaseous Blight 270, his melee 18,
Blighted Spores 9, Gastric Bloat 8, Pungent Blight 3 (players a late flip left out of a burst). At 25N
30 kills, clean 10, 10, 10; three healers died to his melee at 0:01 (see Decisions).

`347e9b710`, bot healers braked and no far flip in a wave's last 4 s, every pull valid: 25H clean A 3,
B 6, C 9, kills A 4, B 7, C 9, every wipe at the berserk 0.1-2.7% short; deaths Gaseous Blight 290 (13
pulls), his melee 27 (6 healers at 0:01), Blighted Spores 11, Gastric Bloat 4, Pungent Blight 2.
Short of Inoculated in 2 pulls (7 on `852104884`). At 25N 30 kills, clean 10, 10, 10, one healer dead
to his melee at 0:01.

`ab30657c7`, slots kept out of his reach and healers in it held until the pets go loose, every pull
valid: 25H clean A 3, B 7, C 8, kills A 6, B 7, C 9, every wipe at the berserk 0.4-1.6% short; deaths
Gaseous Blight 300 (14 pulls), his melee 16, Gastric Bloat 5, Blighted Spores 5, Pungent Blight 2; no
healer hit in the opening, none short of Inoculated. At 25N 30 kills, clean 10, 10, 10, no death.

`eb505e4c1`, the Vile Gas hold, pet Acid Spit held and the holder heal, every pull valid: 25H clean
A 4, B 6, C 9, kills A 6, B 7, C 10, every wipe at the berserk 0.4-2.7% short; deaths Gaseous Blight
274 (13 pulls), his melee 20 (a healer walking in at 0:01), Gastric Bloat 7, Blighted Spores 5; Vile
Gas on one player a cast in every pull. At 25N 30 kills, clean 10, 10, 10, no death.

**10H baseline** `f89dd28f9`, 30 pulls: clean A 10, B 9, C 10 (A 7, B 8, C 8 on `42a171ef9`). His
health is 17.77M, about 59k a second for the berserk. Deaths: his melee 13, no Gaseous Blight (38 and 32
on `42a171ef9`). Each bot healer walked 16 s a pull without healing, both at once 6 s (26 and 11). The
tank taking him at the swap (about 2:30) holds the whole second cycle.

**Regression checks** `7f46b4b07` and `9aed8c1b4`: 60 of 60 kills at 25N and at 25H, no death. In lower gear
(item level 245, 226) over 2 killed by Pungent Blight in 30 pulls (`--ahead --window`) calls for heals before it.

**Open**, ranked:

1. 25H A and B at the berserk: short of his health by 0.4-2.7% on `eb505e4c1`, A 4 and B 6 clean.
2. Opening spots missed in 2 of 60 pulls on `eb505e4c1`: a healer he turned to walking on into him
   (see Decisions), one 25N raid setting out 3.7 s before the engage (see Known gaps).
3. A paladin holder's buttons spent under 25% at 2 Inhaled Blight, two 25H pulls on `eb505e4c1` (see
   Known gaps).
4. Pungent Blight with no Divine Sacrifice, one 25H pull on `eb505e4c1`: the Divine Guardian paladin
   under 50% from its own Hand of Sacrifice at the deal, healed before the landing.
5. 10H tanks dead at 3 Inhaled Blight (4:10-4:13 on `f89dd28f9`, both kills), and one wipe after a
   healer died to his melee at 0:01.

**Next pulls should show:** 25N, 25H, 10N and 10H at 8 or more clean per roster design on one build;
25H A and B killing him before 5:00, no pull engaged before DC's start step, no warlock channelling
Ritual of Souls past the engage. `--guide` passing in every pull the opening spots (nothing but a tank
within 23 yd before the engage, no pet on him before a tank, his melee on no healer before the pets go
loose; the gate, its lead and its last wait named where a raid walks out late), Pungent Blight covers
with a Divine Sacrifice after a Hand of Sacrifice, Vile Gas spread but on a spore carrier or between
tanks and Nitro Boosts; tank buttons failing only where a paladin holder fell under 25% at 2 stacks;
Inoculated, Hand of Sacrifice, externals, stack points, lust, raid heal and swap as before;
`fg.gashold` `hold` notes 5.5-11.5 s past bursts; `fg.holderheal` `due` only after bursts;
`--flips` with no far flip under 4 s before its burst; `--opening` with no bot healer cast within 16.5
yd of him before the pets go loose, each non-tank he turned to then `(stopped)`, and no tank dead in
the first 5 s; `--pins` with no walk
held by Drain Soul or Mind Flay; `--goo` landings past their burst with no flip or shift before it.
Standing checks:
`--bursts` with each burst's holder at its lowest and its share of the bot healing; at 25H few drags from 0:30 (`--drags`), 8 past at every
25-man Vile Gas and none inside (`--vilegas`); at 10H both healers walking at once near 6 s a pull
(`--healers`), no tank death at 2 Inhaled Blight; no non-tank hit before a tank died, no damage dealer
dead in the first 30 s, damage dealers braked seconds per pull, three Inoculated on everyone at each
Pungent Blight, every swap at 9 with no explosion, no tank braked into a rip; at 25H no player hit twice
by one goo, no goo on a stand held, the far stacks flipped before a goo lands but in a wave's last 4 s,
every flipped or shifted stack whole at its burst (`--flips`).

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

`tools/botobs/bosses/festergut.py`: `--phases`, `--stands`, `--spores` (each window's carriers, where
each was sent, both far anchors, how many stood in each stack, the shifts), `--flips` (each far anchor
flip and stack shift inside a window that burst before the pull's end: its lead on the burst, the living
bots holding that stack's stand then, and those with no Blighted Spores within 1.5 s of it), `--healers`
(seconds each bot healer walked with no heal cast, and all at once, over the pull and each spore window
to 8 s past it, with its far anchor and the tank's lowest health), `--bursts` (the 8 s after each spore
burst: his stacks, the tank he was on at its lowest, the bot healers' healing on it of all, their
walking, tank deaths), `--goo` (impacts, each landing from the balcony at `FG_GOO_SPEED` against the
burst of the window it was thrown in, dodge branches, leg flips), `--pins` (stand walks, off the `move`
records, begun 1.5 s or more after their `fg.stand`, a raid-wide flip or shift (not a restated value),
the bot's own `fg.goo` or `fg.gashold`, its last sample within 2.5 yd of the walk's spot or the end of a
goo throw's 8.5 s within 7.5 yd of that spot restarting the clock, with the bot's last spell cast),
`--opening` (each bot healer until the pets go loose or a tank took him, whichever is later: its slot,
nearest yards to him, untriggered casts within `InFgReach`'s 16.5 yd in the snapshot before or after,
his melee on it; his non-tank targets then, `(stopped)` on a `victim` stand), `--targets`, `--tanks`
(his target runs, elections and their taunts, bubbles, brake time, drags, peak Gastric Bloat), `--drags`
(each drag's holder, his yards off his spawn as it began and ended, how far past it he ended, his walk,
the gap to the next),
`--defensives` (tank windows with the buttons cast, each stretch at 3 Inhaled Blight with its holder's
buttons and the tanks who died, calls to a human tank, each Pungent Blight's picks), `--race` (raid
damage by each minute against his health and the berserk, damage a second by role and in or out of spore
windows, non-tanks he hit before a tank died with pets apart, damage dealers' brake time, the yards he
walked and the drags from 0:30), `--vilegas` (each cast's Inhaled Blight, its range, how many stood past
it, its target in or out, the players hit; with `--race` and `--bursts` the `--summary`), `--redirects`
(each hunter's and rogue's casts against its cooldown, by target: the holder, the tank he turned to
within 3 s, another tank, anyone else; read off cast records), `--guide` (one line per guide or plan
tactic, pass or FAIL against the rule it states: the opening spots, each bot whose first slot lies 26 yd
or more from his spawn within 2.5 yd of it at the engage, a tank holding him, no non-tank hit before the
pets went loose (named) or a tank took him, whichever is later, no pet targeted before a tank (hits on
pets go untraced), and no non-tank bot or pet within 23 yd of his spawn in a snapshot before the engage,
the nearest named, the `fg.openwait` gate named when a bot was off its slot, a ready one with
`fg.openlead` and `fg.openheld`; lust, the planted stack
points (a `gas` step left out), Inoculated (stacks landing before Pungent Blight does count, its own
removal recorded inside the cast doesn't; a cast the pull's end cuts off doesn't; a burst under 6 s
before the landing lowers the three due by one, shown as `at 2`), the swap, tank buttons and externals
at 3 Inhaled Blight with what `fg.external` called; each stretch's first Hand of Sacrifice with the
other healers' HoTs on its paladin and the paladin alive, a stretch without one naming each paladin's
last `fg.handwhy`; Pungent Blight's covers and raid heal (a cast the pull's end cut off before it landed
skipped), Vile Gas spread; Nitro Boosts used, each reaching 12.5 yd or more from where it fired within 5
s, a walk cut by the pull's end or a death or turned by the bot's own goo dodge skipped, none by the
tank he is on (a non-tank he flickered to doesn't count); not in `--summary`), `--cheats`, `--ahead` (members
Pungent Blight killed, the health it left the rest, and the shared part's figures on tank deaths and healing;
with `--window <reports or traces>` over a set of pulls, against the old ones). Its banner
names declared keys the pull never wrote, sparing `fg.goo` on normal, `fg.sporespot2` and `fg.farshift2`
on 10-man, and `fg.bloatclear` without a paladin tank.
