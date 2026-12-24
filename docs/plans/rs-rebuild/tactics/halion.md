# Halion: tactics

For the interview and the boss lane. Server facts and the audit are in `../facts/halion.md`, floor and sight in
`../facts/probes-halion.md`, guide tags in `../rs-rebuild.SOURCES.md`. Video keys: lower case (`bdk, add, hunter, rogue, healer`,
`10H`, `25N`, wipe 1 and 2) are explained in `../facts/video-halion-physical.md`, capitals (`TT, IH, OH, HU, RO, MT`) in
`../facts/video-halion-twilight.md`. All but `25N`/`MT` and `10H` are 25-man heroic. "Outside" is the physical realm, "inside" the
twilight realm. Cheats are named by their trace key, code by its place under `src/Ai/Raid/RS/Halion/`.

**Compass.** +x is north, +y is west. An angle of 0° points north and grows counter-clockwise: 90° west, 180° south, 270° east. The
room's centre C is (3156.04, 533.27), z about 72.9 everywhere. Halion faces south (-x), so his left flank is east (-y) and his right
flank west (+y). The beams turn clockwise: their angle falls. Distances run from C unless a row says otherwise.

**The fight here.** Phase one outside to 75%, phase two inside to 50%, then both realms at once. Berserk 8 min after the pull. Boss
health on this server is 1.3 times the original: 14.5M / 52.6M / 19.9M / 76.1M (10N / 25N / 10H / 25H). Adds come on 25H only. Normal
has one beam inside, heroic two at right angles.

## Who does what

One code path. Only the number of players per job changes.

| | 10N | 10H | 25N | 25H |
|---|---|---|---|---|
| Tanks, healers, damage dealers | 2, 2, 6 | 2, 3, 5 (**Question 2**) | 2, 5, 18 | 3, 5, 17 (**Question 2**) |
| Outside in phase two | physical tank | physical tank | physical tank, 1 healer | physical tank, Ember tank, 1 healer |
| Outside in phase three | tank, 1 healer, 3 | tank, 1 healer, 3 | tank, 2 healers, 9 | 2 tanks, 2 healers, 11 |
| Inside in phase three | tank, 1 healer, 3 | tank, 2 healers, 2 | tank, 3 healers, 9 | tank, 3 healers, 6 |

- **Physical tank:** main tank. **Twilight tank:** first assist tank. **Ember tank** (25H): second assist tank.
- **Healers:** paladin and Discipline outside first; druid, Holy and shaman inside first. Each realm needs one who removes magic or
  curses; both take Combustion and Consumption off, so any healing class will do.
- **Damage dealers:** melee inside, ranged outside. Too many melee for the inside: rogues, cats and death knights go out first, as they hit
  the Embers hardest. Too few: hybrids and hunters fill up.

## Tactic table

### Phase one, physical realm

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 1 | Where he is tanked | In the middle, never moved or turned: 9 of 9 kills and the heroic guides. Seven guides tank him at the edge | Main tank 15 yd south (`HalionPhysicalActions.cpp`). `hal.root` roots Halion | A tank within 20.8 yd never makes him move. Snares and roots don't hold him | Tank at (3141.05, 532.55), 15 yd south (-x), alone in front, standing still. If the dragon has left the middle, his tank walks him back. **`hal.root` goes** |
| 2 | Pull and threat | One tank; `healer`, `hunter` misdirect to him | `hal.threat`: a million threat if he isn't on the tank | Takes taunts, with diminishing returns. The flame ring shuts 5 s after the pull | Everybody within 45 yd of C before the pull. Misdirection and Tricks on the tank (`RaidRedirectThreat`), damage held by `RaidOpener`, a taunt when he leaves the tank. **`hal.threat` goes** |
| 3 | Tank damage | A cooldown 5-9 s after most meteor impacts (5 of 5) | `hal.tankaura`: Pain Suppression on every bot tank all fight | A swing every 1.5 s for about 7k / 20k / 9k / 35k (estimate, 10N / 25N / 10H / 25H); breath every 10-12 s for 17-22k / 26-34k / 26-34k / 39-51k. On 25H a swing, a breath and a cleave together are about 100k | One own cooldown at a time, `NextTankDefensive`: on normal when he falls under half health, on heroic already when a breath begins and he is under 70%. On 25H the strong ones wait for the add waves (row 10). When none is left, one external (Pain Suppression, Hand of Sacrifice, Guardian Spirit), never two at once. A human tank gets `CallHumanTankDefensive`. Fire resistance aura. **`hal.tankaura` goes** |
| 4 | Raid's place, cones | One tight ball on a flank, melee and ranged together, 14-22 yd out (7 of 7 on 25H); his left flank at the pull in 7 of 9. Never in front: parried swings speed him up | A line from him to one of two points, 20-30 yd out for ranged. `hal.breathbarrier`: immunity for every non-tank during a breath | Breath 24° wide, **60° on 10N**; tail from 139° off his facing; cleave only within 10 yd of the tank. 95° to 130° off his facing nothing directional hits | One ball round the **east spot** (3161.8, 519.4) or the **west spot** (3161.8, 547.1): 15 yd out, 112° off his facing, radius 5 yd, melee on his side of it, nobody beyond 20 yd. East at the pull. If he turns, the ball follows his facing. **`hal.breathbarrier` goes** |
| 5 | Meteor on the raid | The ball crosses under him to the other flank and stays there (7 of 7 on 25H, most guides), over in 3-5 s. `25N` sidesteps; `10H` doesn't move | Whole raid runs 43 yd between two points through his tail: 6.1 s of the 6.5 s warning | Marked at once, impact 6.5 s later, radius 12 yd, 19-21k normal, **75-85k heroic** | The ball crosses between the east and the west spot when the marker lies within 20 yd of it: 28 yd, 4 s, every member 95-130° off his facing, ending at least 17 yd from the marker. It stays there until the next one. A marker elsewhere (tank, a carrier at the rim) moves nobody else. Instants while running |
| 6 | Flame lines | Stand between two arms (`25N`); an arm crossed hunter's group at 6:48 | Nothing. Tanks have ground avoidance vetoed (`HalionPhysicalMultipliers.cpp`) | Four arms at right angles, reaching 46-48 yd in 2.5 s, 25 s long, 5k / 5k / 8.5k / 12k a second. Their directions are the marker's facing, readable for the whole 6.5 s | Each member picks its place in the new ball away from the four arm lines; about 9% still see a flame land on them and sidestep within the ball. The tank sidesteps too. No blanket veto of ground avoidance |
| 7 | Meteor on the tank | Never filmed. Guides: run through the dragon (`wt`), back up 15 yd (`tth`) | Runs 30 yd north through the dragon, turning breath and cleave through the raid, with `hal.nitro` | Any player can be the target: 1 in 10 in phase one on 10-man, 1 in 5 in phase three | He steps 14 yd to the inner diagonal on the side away from the ball: (3150.9, 542.4) if it stands east, (3150.9, 522.7) if west. Right after the impact he takes (3146.0, 537.5) or (3146.0, 527.6), 7 yd from the burning marker. For about 4 s Halion's tail points at the ball: a 2 s stun at worst. The other way it would be his mouth. **`hal.nitro` goes** |
| 8 | Fiery Combustion, the run | Straight out to the fire wall on the raid's own flank, back at once (9 of 9). Patches at 40-44 yd | Runs 47 yd to one of two corners with `hal.nitro` and takes the debuff off itself, `hal.combustionoff` | 15-18 s, then every 25 s, never on his current target. 4,000 per 2 s, one stack more each time. The blast hits all within 12 yd and throws them about 36 yd. The patch lasts 60 s; on heroic it leaves a stacking burn | To the nearest free slot at 40 yd on his own flank: east (3140.7, 496.3), (3171.3, 496.3), (3184.3, 505.0); west (3140.7, 570.2), (3171.3, 570.2), (3184.3, 561.6). Free means no live patch within 12 yd. 25-31 yd, 3.6-4.5 s, 3 stacks. Out of the patch and back to the ball at once. **`hal.nitro` goes**; engineers use their own boots (`UseNitroBoosts`). The Ember tank runs too; his helper (row 11) holds the Embers meanwhile, as wipe 2 began with him 8 s away |
| 9 | Fiery Combustion, the dispel | On arrival, 4-7 s after the debuff; one named dispeller; some clear themselves (`aestu`) | Every cure of the whole raid is vetoed until the carrier stands on its corner. `hal.humancombustion` clears humans | Every friendly dispel reaches 40 yd. Magic and curse removal both work | A veto for **that carrier only** until he is within 3 yd of his slot. Then he clears himself if his class can, else one named dispeller within 40 yd does. If he hasn't got there after 8 s, bots within 12 yd of him step away and he is dispelled where he stands. **`hal.combustionoff`, `hal.humancombustion` go** |
| 10 | Adds, who holds them (25H) | Living Inferno on Halion's own tank by Misdirection, 0-3 s after the impact, 7 of 7. Embers on a second tank inside the ball, 26-28 yd away | Both add actions return false (`HalionAddsActions.cpp`). `hal.addthreat`: a million threat | Inferno: immune to taunt, passive for 3 s, 24-32k raw every 2 s. Every 2 s it strengthens each Ember within 15 yd by 30% of health and damage. Embers can be taunted, 12 at most per wave | Each hunter's Misdirection goes to the **physical tank** right after the impact, and the hunters open on the Inferno. Rogues' Tricks go to the **Ember tank**, who stands in the ball and collects with area threat and taunts. The physical tank takes a strong cooldown as the Inferno reaches him. Stray Embers are taunted or gripped away from the Inferno. No Misdirection ready: the ranged wait until he has hit it for 2 s. **`hal.addthreat` goes** |
| 11 | Adds, killing them (25H) | Ranged on the Inferno (dead in 20-27 s), melee area damage on Embers and Halion together (25-47 s). Both wipes: old Embers alive at the next meteor | Only by raid icon. `hal.addbuff`: Empowered Blood, +100% damage and haste for everybody outside while an add lives | One wave is 1.08M + 12 x 263k = 4.2M, or 106k a second until the next | Ranged: Inferno first, then Embers. Melee: area damage in the ball, where Embers and Halion are both in reach. An Ember with Awaken Flames dies first. In phase one the twilight tank and in phase three one more melee help the Ember tank. The old wave dead before the next meteor is the goal, and `halion.py` reports it. **`hal.addbuff` goes: Question 1** |
| 12 | The push to 75% | Nobody holds damage; 6 of 7 go in with Embers alive. Two guides stop at 77% to clear | Nothing | Changes at 75%, whatever lives | No stop. Row 13 handles the rest |

### The change at 75%

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 13 | Leftover adds (25H) | The two tanks and a healer finish them while the raid goes in | The raid waits until all adds are dead, plus 5 s, with no upper limit (`HalionPhaseThree.cpp`) | The empty twilight realm waits: no timer runs, nothing heals. Only the berserk clock costs. An Inferno alone would keep two tanks busy for over a minute (estimate) | The whole raid kills on until the Inferno is dead and at most 3 Embers live, 20 s at the most. Then everybody but the outside team goes in |
| 14 | Who stays out | Two tanks and one paladin healer (4 of 5); `IH` no healer; `10H` only the second tank | The main tank | Nothing happens outside once the adds are dead | See "Who does what". 10-man sends both or all three healers in, where they are needed. The outside team buffs up and stands ready from 52% |
| 15 | Going in | Twilight tank alone for 1-3 s under Pain Suppression or Hand of Sacrifice (4 of 4), then all at once, damage 4 s after him | First tank, the others 1 s later, by `portal->Use`, with `hal.portalbarrier`: 5 s of immunity | The first player in becomes his target, and **every timer counts from that moment**: breath 10-15 s, first Consumption 20 s, first beam 21 s. Entering takes Combustion off and drops the patch at the portal | The twilight tank gets HoTs, a shield and one external, enters and takes his place. The raid follows 2 s later, damage goes through `RaidOpener`. All use the portal by the client's own packet, from within 7 yd. A Combustion carrier runs out first (row 8). There is no beam for 21 s, so nobody needs protection. If a human twilight tank isn't in after 15 s, the next free tank goes. **`hal.portalbarrier` goes** |

### Phase two, twilight realm

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 16 | Holding the dragon | In the middle, facing his tank, who stands 16-18 yd out | 15 yd out. `hal.twiroot` roots him, `hal.teleport` puts him home from 3 yd on, `hal.twithreat` and `hal.twifixate` bind him | He appears at (3156, 533.8) with an empty threat list. Within 20.8 yd he doesn't follow | Tank 16 yd out, starting south (-x), always between 14 and 19 yd. Real threat, Misdirection and Tricks on him, a taunt if needed. **`hal.twiroot`, `hal.teleport`, `hal.twithreat`, `hal.twifixate` go** |
| 17 | Raid's place | One clump on one flank, melee, ranged and healers together, 12-27 yd out. Left flank 6 videos and nearly all guides, right flank 4 kills | A slot 95° off the tank, melee 18 yd, ranged 25 yd. Spare tanks stand **on** the tank, in breath and cleave | The same cones as outside, breath in shadow. Shroud reaches 40 yd | One clump on his **left** flank, 90° from the tank, centre 20 yd out, melee in its inner half, ranged and healers in the outer. The place is measured from his facing, so it turns with him. Everybody but the tank belongs to it |
| 18 | Twilight Cutter | Nobody moves while the orbs idle. The tank waits for the middle of a gap, starts 1-4.5 s before the beams, walks at their pace, stops with them. The raid follows in small steps, from 1 s before. Heroic: tank and raid in **neighbouring gaps**. Nobody crossed a beam and lived | Only the tank moves, 3 yd behind a beam, half a yard from being hit. Heroic: no rule for anybody else (`HalionTwilightActions.cpp`). The first beam is forecast from the wrong moment | First beam 21 s after the first victim, then every 29 s for 9 s, turning clockwise at 7.5-9° a second, 74° in all. Hit within 2.5 yd of the line every 0.3 s: 14-16k normal, **42-48k heroic**. The orbs' places are readable all the time | *Tank:* once an idle gap has him in its middle, at most 4 s before the beams, he goes with it at its own pace (2.3 yd/s at 16 yd) and stops with the beams. *Raid:* stands and casts as long as the arm behind it is more than 6 yd from its last member, then moves on in short steps. *Everybody* has the same beam check: beams first, then cones, then place. No path may cross a firing beam. Normal runs the same code with one beam and a wider gap. The clock starts at the first victim |
| 19 | Soul Consumption | Straight out on the raid's side to near the orbs' circle, dispelled after about 4 s at 2 stacks, straight back. With beams on, inside the raid's own gap | Runs to 46 yd, onto the orbs' own circle, with `hal.nitro` and `hal.consumebarrier` (immunity on heroic), and clears itself, `hal.consumptionoff`; `hal.humanconsumption` for humans. Below 75% health he stands still in phase three. Healers walk to him | Every 20 s, the first one 1 s before the first beam. Patch 60 s; on heroic it slows by 50%. A firing orb hits 27-33k every half second within 10 yd | Orbs idle: out to 40 yd in his own gap. Beams on: to 35 yd, in the half of the gap that leads, and he keeps walking with it. Never within 12 yd of a live patch or a phase three portal. Dispel as in row 9, then back at once. Heroic: Hand of Freedom from an inside paladin as he is dispelled, and a shield or HoT from the healer who dispels; druids shift out. Nobody walks to him. **`hal.consumebarrier`, `hal.consumptionoff`, `hal.humanconsumption` go** |
| 20 | Dusk Shroud | A tight clump, so every heal reaches everybody; one raid cooldown called in beam two (`RO`) | Nothing, hidden by the barriers | 1.5k / 1.5k / 2k / 3k a second on every player before resistance | Shadow resistance aura from an inside paladin (`RaidResistAura` picks one per school and doesn't know realms yet), or the priest's Shadow Protection. `RaidDefensive` covers one volley each: Aura Mastery, Divine Sacrifice, Divine Hymn, Tranquility. On 10-man the healers save theirs for volleys that fall together with a Consumption |
| 21 | Twilight tank's damage | A cooldown for nearly every beam (`TT`) | `hal.tankaura`; `hal.rescue`: immunity when a tank is at half health | As outside, in shadow for the breath. A volley forces him and his healers to walk | One cooldown per volley, 0-3 s before it, by `NextTankDefensive`, the external when none is ready. Healers put HoTs and shields on him before each volley. **`hal.rescue` goes** |
| 22 | Twilight tank dies | Not filmed | The next living tank inside; nobody follows from outside | The body lies outside; only somebody outside can raise him. He stays outside then | The physical tank goes in at once while outside is empty. The raised tank takes the outside. In phase three see row 27 |

### The change at 50%

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 23 | Picking Halion up outside | He wakes right in front of the waiting tank, who hits him first. One tank fell to 24k health in the first seconds (`bdk`). Misdirection in `10H` | `hal.rescue`: heroic tanks outside immune from 51% to 46% | He wakes with an empty threat list and goes for the first who hits him. If one realm deals nothing in the first 7 s, or in any 10 s after, both dragons heal 2% | From 52% the physical tank stands at (3141.05, 532.55), full, with HoTs, and hits him at once. One strong cooldown in the first 3 s. He deals the damage that stops the heal, alone if he has to. Arriving damage dealers go through `RaidOpener` (at most 5 s). On 10-man he is without a healer for about 8 s: he takes his two strongest cooldowns one after the other. **`hal.rescue` goes** |
| 24 | Leaving | Together in the pause after a beam, 3-9 s after it ends, 13-16 players within 3 s (25H) | With 1.2 s to spare before a beam, else `hal.portalbarrier`. `hal.realmexit` takes the realm aura off | Leave portals only exist from 50% on, west (3156.04, 568.27) and east (3156.04, 498.27), 35 yd out. The enter portals stand north and south. Leaving takes Consumption off and drops the patch at the portal | The leavers go to the nearer of the two if they get there 1.2 s before the next beam, else they walk the volley with the clump first. A Consumption carrier stays until he is clean. Portal by the client's packet; if he is still inside after 1 s, again. Outside they form the ball on the flank they come out on. **`hal.realmexit`, `hal.portalbarrier` go** |

### Phase three

| # | Mechanic | Guides and videos | What the bots do now | What our server does | Proposed play |
|---|---|---|---|---|---|
| 25 | Outside | Phase one again, with 14-17 players on 25H. First meteor 28-30 s after the change | As phase one | Meteor and Combustion go on. With 5 players outside a meteor is on the tank 1 time in 5 | Rows 1-11 as they are. On 10-man a carrier runs from the ball as before; the healer dispels him |
| 26 | Inside | Phase two again. 25H: 8-10 players, melee and three healers. 10-man: two healers in (`totemz, medpri, wowth`); `10H` had one in and two out | As phase two | Beams every 29 s, Consumption every 20 s, Shroud on everybody | Rows 16-22 as they are. On 10H two healers inside, as the Shroud hits all five there and only the tank is hit steadily outside |
| 27 | Deaths, empty realm | Nobody changes realm, except once to replace two dead (`add`). Raised players stay | Nothing | Whoever dies inside lies outside. An empty realm heals both dragons 2% every 10 s | An outside druid raises. The raised player goes back in north or south between two volleys, if the inside lost a tank or healer or has fewer than two damage dealers. If a realm has no tank left, the Ember tank fills it, else the strongest plate wearer with cooldowns |
| 28 | Patches in both realms (heroic) | All at the rim, on the raid's flank, nobody plans them visibly. Guides: beside old ones, or round the room in one direction | Two corners outside, 46 yd inside | Every patch lies in both realms for 60 s: up to six at once | Both carriers read the same list of live patches. Outside takes the slots of row 8. Inside takes any point at 35-40 yd in its gap, 12 yd from every patch and portal. The slots stay 15 yd away from all four portals |
| 29 | Corporeality | 40-60 nearly always, 30-70 at the extremes. "Slow" is called in one raid only and changes nothing visible | Half the damage dealers stop at 40, all at 20 or lower (`HalionPhaseThreeMultipliers.cpp`) | Checked every 10 s, one step at a time. The realm that hits harder gets a tougher, weaker dragon, so it corrects itself. A split within 1.4 : 1 stays at 40-60 with nobody stopping | Nobody stops. If a realm's own dragon reads 30 or less, half the damage dealers of that realm leave him alone until he is back at 40; on 25H they turn to the adds meanwhile. At least one player hits in each realm in every 10 s. Tanks get a cooldown when their own dragon reads 70 or more |
| 30 | Heroism | Phase three in every kill where it can be seen, one for each realm. Most guides name phase two | The generic rule: at the pull | A Heroism does not cross realms. It locks each player out for 10 min | Phase three. Each realm's own shaman casts it once its dragon is on the tank and no volley is due within 5 s. With one shaman only: at 52%, right before the split, for everybody. The generic rule is off for this fight |
| 31 | The end | Kills with a full wave standing | Nothing | Either dragon's death ends it, adds included. Berserk at 8 min | Below 4% everybody on his own dragon, adds only by splash. In the last 40 s before the berserk also |

## Every cheat and what replaces it

None stays, not even behind the `raid` cheat setting.

| Key | Today | Instead |
|---|---|---|
| `hal.threat`, `hal.twithreat`, `hal.twifixate`, `hal.addthreat` | A million threat, a fixate | Tank hits first, taunts, Misdirection, Tricks, a short opener (2, 10, 16, 23) |
| `hal.tankaura` | Pain Suppression on all tanks, all fight | Own cooldowns in turn, externals, resistance auras (3, 21) |
| `hal.rescue` | Immune tanks at the 50% change and at half health | The tank is ready before the change and starts it with a cooldown (21, 23) |
| `hal.addbuff` | +100% damage and haste while adds live | Removed. The adds are held apart and cleaved (10, 11), **Question 1** for the clock |
| `hal.nitro` | Free speed for carriers and the tank | Removed. The longest run is 31 yd in 4.5 s (7, 8, 19). Own boots of engineers stay |
| `hal.combustionoff`, `hal.consumptionoff` | The bot clears itself without a spell | A real dispel on arrival (9, 19) |
| `hal.humancombustion`, `hal.humanconsumption` | The server clears humans | Bots dispel humans by the same rule (9, 19) |
| `hal.breathbarrier` | Immune to breaths, and to beams and fire meanwhile | Places outside every cone (4, 17) |
| `hal.consumebarrier` | Immune while carrying Consumption | A 20 yd walk in the own gap, dispel, Freedom, a shield (19) |
| `hal.portalbarrier` | Immune at the portals | Enter in the first 21 s, leave between volleys (15, 24) |
| `hal.realmexit` | Strips the realm aura | The portal used the way a client does it, repeated if it failed (24) |
| `hal.root`, `hal.twiroot`, `hal.teleport` | Roots both dragons, moves one home | A tank inside 20 yd never moves him (1, 16) |

## Where a filmed tactic fails here

| Filmed | Here | So |
|---|---|---|
| Phase one in 1:31-1:38 with two meteors; kills at 6:52-7:51 | 1.3 times the health: *computed* three or four meteors at 200-230k a second, and the filmed pace ends after the berserk | **Question 1**. Adds have to die in phase one too, they can't be outrun |
| Going into the realm with Embers alive | More waves, less gear, Embers of 263k | Kill first, 20 s at the most (13) |
| Halion's tank also holds the Inferno, hit for 26-28k | A swing is about 35k on 25H, *estimated* | Same tactic, a strong cooldown for each wave. The first trace decides: if he dies there with cooldowns used, the twilight tank takes the Inferno in phase one, 15 yd from the ball. Phase three would need a new answer |
| First beam about 30 s after the entry | 21 s, and the first Consumption 1 s before it | The tank must stand and the clump must be formed within 15 s |
| Beams at 10° a second | 8.2° | Slower walk. Pace is read from the orbs, never from a constant |
| Portals about 24 yd out | 35 yd, and the leave portals only from 50% on | Leavers need about 4 s. A healer can't be sent out just before 50% (`wracnel`) |
| Corporeality every 15 s | Every 10 s | No calls to slow down: they come too late and cost damage |
| A raised player stays inside (`TT`) | He is raised outside | He uses the enter portal (27) |
| The Inferno taunted (`subtle`) | Immune to taunt | Misdirection (10) |

## Questions

### Q1. Heroic: how do our raids beat the 8 minute limit?

Eight minutes after the pull Halion goes berserk and kills the raid. Two things make that limit hard on heroic. Bosses here have 30% more health
than in the original game. And on 25-man heroic every meteor brings adds with 4.2 million health together. Today a cheat doubles the damage of the
bots outside while those adds live. That cheat goes.

A 25-man heroic raid needs about 230,000 damage a second for the whole 8 minutes. The raids on video did about 170,000 in this fight. Our heroic
test raids did 230,000 to 239,000 on Festergut, with the 30% buff of Icecrown and without having to walk. A 10-man heroic raid needs
about 42,000. Ours did 59,000 or more on Festergut with the buff, so roughly 45,000 without it. Normal is no problem on either size.

The 30% buff exists only in Icecrown. In Ruby Sanctum your own raids don't have it.

- **A (recommended): heroic test raids get the same 30% buff here.** You decided the same for Icecrown heroic, and your live settings
  stay as they are. 10-man heroic comes within reach. 25-man heroic stays tight and may still run out of time. If clean pulls show that, B is the next
  step. The weak side: a kill in a test doesn't prove that your own raid can do it without the buff.
- **B: Halion loses the extra 30% health on heroic,** as Flame Leviathan already does. 25-man heroic then needs about 180,000 a second, 10-man
  32,000. It helps your own raids too. But it changes a setting of the live server, and without the buff 25-man is still tight.
- **C: both.** The surest way to see heroic kills, and the furthest from what a normal player would face here.
- **D: neither.** The bots learn to play heroic cleanly, and we accept that 25-man heroic ends at the 8 minute limit and 10-man heroic often does.

### Q2. Heroic: a third tank on 25-man and a third healer on 10-man?

For Icecrown you chose two tanks for nearly every boss and two healers on 10-man. Halion on heroic doesn't fit that well.

On 25-man heroic three things need a tank at the same time: Halion outside, his twin inside, and up to 12 small adds outside. All seven kills on
video and nearly all guides for this size use three tanks. On 10-man heroic the last phase splits the raid into two groups of five, and
everybody inside takes damage all the time. Nearly every guide takes three healers there, and so does the one kill on video.

- **A (recommended): three tanks on 25-man heroic, three healers on 10-man heroic.** Normal stays as in Icecrown. It costs one of 18 damage dealers on
  25-man and one of six on 10-man. So 10-man heroic has to reach its 42,000 a second with five, which works with the buff of question 1 and
  hardly without it.
- **B: three tanks on 25-man heroic, but still two healers on 10-man.** 10-man keeps six damage dealers. Each group then has one single healer, and when he has to
  run out with a debuff or dies, his group has nobody.
- **C: change nothing.** On 25-man a damage dealer in plate has to hold the small adds. No raid on video does that, and both filmed
  wipes began with small adds left alive.

## Assumptions

1. **No cheat stays**, for the reasons in the table above. What isn't known until a pull is whether 25H tanks live without the free Pain
   Suppression.
2. **Middle of the room, dragon never moved.** Every kill does it. At the edge the tank stands in fire (`wirx`).
3. **The raid crosses under him at a meteor on every size**, not only on 25H. The short sidestep of `25N` is 17 yd to a safe place out of
   melee reach here, so it saves 1 s and costs the melee more.
4. **Inferno on Halion's own tank, Embers on another.** They have to stay 15 yd apart, so one tank can't hold both. Misdirection is the only
   sure way, as it can't be taunted.
5. **Ranged on the Inferno, melee area damage on the Embers.** The guides disagree, all kills do it this way.
6. **Up to 20 s of adds at 75%.** The kills go in at once and leave them to two tanks. Those tanks would need over a minute for an Inferno here, and
   waiting costs nothing but time.
7. **Left flank inside.** Both flanks kill. On the left a bot that lags behind drifts towards the tail, which stuns; on the right towards
   the mouth, which kills.
8. **No damage stop for corporeality.** Three schools in the guides; the server's own rule balances it, and a full stop heals him.
9. **Nobody changes realm to balance damage.** No kill does it. The split is set once, by class, and the first windows show whether a fixed number
   has to change.
10. **Heroism in phase three**, against most guides, with all readable kills. Phase two has no adds and passes without it.
    The one at Baltharus locks the raid out for 10 min, which two more bosses and the trash normally take
    (`baltharus-the-warborn.md`, assumption 5).
11. **No healer outside in phase two on 10-man.** Nothing hits there, and 10N has only two.
12. **Humans.** A human does the job he is already doing, and the bots fill the rest: a human tank keeps the dragon he holds, a human on either side
    counts for that side. A human's skull wins over every target rule. If he stays put with Combustion or Consumption, the bots step away from
    him and dispel him after 8 s. No tactic waits for a human longer than 15 s.
13. **Bots read things a player can't see:** the marker's facing and the exact angle of the orbs. Players see the first arms and the orbs themselves, so
    this replaces eyes, not skill.
14. **Heroic test raids wear Icecrown heroic items,** as the filmed raids do. The Icecrown pools may not wear them, so Ruby Sanctum needs its own
    pools. The figures in question 1 come from the weaker gear.
15. **Not enough hunters or shamans.** Without a Misdirection the physical tank meets the Inferno with area threat and the ranged wait.
    Without a shaman there is no Heroism.

## Numbers a boss lane may tune

- Tank 15 yd out in phase one, 16 yd inside (14 to 19) `(lane may tune)`
- Ball: centre 15 yd out, 112° off his facing, radius 5 yd `(lane may tune)`
- Marker within 20 yd of the ball: cross `(lane may tune)`
- Carrier slots at 40 yd, 35 yd under beams, 12 yd from patches and portals `(lane may tune)`
- Dispel within 3 yd of the slot, or after 8 s `(lane may tune)`
- 75%: 3 Embers, 20 s; raid 2 s after the tank; next tank after 15 s `(lane may tune)`
- Clump inside: 90° from the tank (85° to 105°), centre 20 yd out `(lane may tune)`
- Beams: tank starts at most 4 s early, raid moves when the arm behind is 6 yd away, 1.2 s to spare at the portals `(lane may tune)`
- Outside team ready from 52%; Heroism with one shaman at 52% `(lane may tune)`
- Corporeality: hold back at 30 or less, tank cooldown at 70 or more `(lane may tune)`
- Everything on the dragon below 4% or in the last 40 s `(lane may tune)`
- 25H split: 6 damage dealers inside, 11 outside `(lane may tune)`

## What the probes showed

Every place above has floor at z 72.9, every walk is direct and every sight clear: the tank's meteor steps (14 and 7 yd), the crossing
(28 yd), the carrier slots (25 to 31 yd, in sight of the ball) and the ways from the leave portals (22 yd). Table in
`../facts/probes-tactics.md`.
