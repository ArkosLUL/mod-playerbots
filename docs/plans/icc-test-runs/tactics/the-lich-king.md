# The Lich King: animated guide tactics against the strategy

Guide: § "From the animated guide" of `build-icc-wt/_guides/text/the-lich-king.video.md`, frames in
`../img/video/the-lich-king/` (four-digit frame names below). Strategy: `src/Ai/Raid/ICC/LichKing/Jobs/`
(file names without that prefix), boss doc `docs/raids/icecrown-citadel/the-lich-king.md`. Core:
`boss_the_lich_king.cpp` line numbers. Positions are (bearing°, yd) from the platform centre C, as in
the boss doc's Layout. Window 156: build `50b75b0cb`, 30 pulls at 25N and 30 at 25H, all wipes; 25N
reached phase two in 28, the second winter in 1, phase three in none; 25H never left phase one.

## Tactic table

| Guide tactic (frame) | Strategy now | Server fact | Outcome | Window 156 |
|---|---|---|---|---|
| **Phase one** | | | | |
| Main tank holds him at the foot of the throne stairs, the melee on him (0046) | holder at (180, 12), `LichKingStands.cpp:35`; melee on him when no held Shambling (decision 11) | none | same | none seen |
| Ranged by the ice pillar beside him, healers at the centre ring's edge (0046) | ranged and healers on 13 spots 6 yd apart round (0, 8), `LichKingStands.cpp:38,68-97`, decision 119 | four ice shards 41 yd out, the two beside him at 137° and 223° (boss doc Mechanics) | different: Q4 | no Shadow Trap deaths at 25H; 25N phase one Infest: 4 killing casts |
| Off-tank takes the adds away, further along the ring's edge (0046, 0216) | free tank holds them at (160, 24), `LichKingCommon.h:116`, `LichKingStands.cpp:109-124`, decision 92 | none | same | add tank check fails 13 (25N), 28 (25H) of 30 |
| Infest: heal everyone above 90% at once (0046) | heal engine and the healer split, decision 96 | the damage over time falls off above 90%, grows ×1.15 a tick, not the guide's 25% (`:1847-1873`) | same | 25N: Infest killed 206 in 23 pulls |
| Power Word: Shield on everyone before each Infest (0046) | priests from 8 s before each Infest, phase one only, `LichKingInfest.cpp:35,147-158,269-302`, decision 47 | Infest every 22.5 s in phases one and two (`:1059-1061`) | different: Q2 | Infests that killed: 25N phase two 61, 58 of their 912 hits shielded; 25H phase one 69, 522 of 1,053 |
| Aura Mastery on Shadow Resistance Aura or Divine Sacrifice for Infest (0049) | cover rotation (Aura Mastery, Divine Sacrifice, Anti-Magic Zone, Divine Hymn, Tranquility) in phases one and two and on the heroic return, `LichKingInfest.cpp:45-46,171-203` | none | same | infest cover check fails 1 (25N), 0 (25H) |
| Drudge Ghouls: the off-tank takes them away (0131) | free tank picks loose adds; ghouls cleaved, `LichKingTargets.cpp:197-307`, decision 91 | 756k health at 25H (facts) | same | 25H ghoul melee 77 deaths in 27 pulls; ghouls check fails 9 |
| Shadow Trap squares: move to a free square when a trap lands (0137, 0216, 0219) | heroic: spots re-picked off a trap, walks kept out of its reach, `LichKingTraps.cpp:24,139` | armed after 5 s, set off within 3 yd (`:2056-2059`; `SpellInfoCorrections.cpp:3167`, `:3179`; facts Spells 73530, 74282) | same in effect; the squares are Q4 | no trap deaths at 25H |
| Never more than two Shamblings up (0227) | DPS kill each held Shambling; him held above 70% (line at 72%) while one lives, `LichKingTanks.cpp:40,486`, decision 11 | first at 15 s, then every 60 s (`:707`, `:1053`) | same | 25H: Shambling melee 368 deaths in 30 pulls, the 4th and later loose after tank deaths; 25N: one alive into the first winter in 7 pulls (`winter adds` check) |
| Enrage: dispel it or stun the Horror (0241) | Tranquilizing Shot and stuns, `LichKingControl.cpp:247,343`, decision 90 | Enrage 72143 dispel type ENRAGE; 11-14 s, then every 20-25 s (`:1796`, `:1824-1826`) | same | enrage check fails 1 (25N), 19 (25H) |
| Stun one Horror early to split two Horrors' Enrages (0241) | nothing | the random 20-25 s interval (`:1826`) already drifts them apart | n/a: the server works differently | none seen |
| Shockwave faced away from the raid (0301) | adds faced off the raid, decision 92; melee out of cones, decision 192 | 20 yd, 104° off 10N (facts) | same | Shockwave deaths 89 in 13 pulls (25N), 240 in 30 (25H) |
| Frenzy under 20%: tank cooldowns (text) | the free tank's defensive answers an Enrage or 40% health, not a Frenzy, `LichKingTanks.cpp:47` (boss doc Duties) | heroic only, no dispel type, 10 min (`:1801-1804`, facts Gaps 3) | missing: assumption 1 | 25H: 4.2 Frenzies a pull (facts) |
| Necrotic Plague: cleansed away from other players (0347) | phase one: carrier walked to an add and dispelled there; later phases: 12 yd clear of everyone, `LichKingPlague.cpp:25-28,91-180` | jumps to the nearest player, ghoul or Horror within 10 yd, the add tank too; each removal gives him a Plague Siphon stack (`:1876-2040`, facts Gaps 2) | different: Q1 | 25H: plague jumps killed 20 in 14 pulls, the plague 6 in 5 |
| First two plagues grown to 7-8 stacks on the add pile to kill the adds (0403, 0412) | every phase one plague goes to the adds; DPS kill the adds, decisions 11, 91 and 206 | 150k a stack per 5 s tick at 25H; a Shambling has 7.8M health at 25H, the 6M template (facts Creatures) times the server's 1.3 (polish State) | different: Q1 | 25H Siphon peaks 7-81 stacks (facts Gaps 2) |
| Stun a Horror the plague leaves Frenzied (0403) | a Frenzied Shambling gets the stun chain, `LichKingControl.cpp:243,343`; heroic melee DPS take it first, `LichKingTargets.cpp:272` | Frenzy lasts 10 min | same | none seen |
| **First transition** | | | | |
| Remorseless Winter: out of its 45 yd (0556) | winter slots at 51 and 57 yd, `LichKingStands.cpp:61-66,441` | 45 yd | same | Remorseless Winter 12 deaths in 3 pulls (25N) |
| Three groups about 20 yd apart against Pain and Suffering (0605, 0612) | two clusters: tanks and melee from 0°, ranged from 60° (20.5° on 10N), `LichKingStands.cpp:61-66` | 104° cone at 25N, 10H and 25H, 25° at 10N (facts) | n/a: the server works differently; groups about 25° apart at 45 yd share one 104° cone | Pain and Suffering 5 deaths in 2 pulls (25N) |
| Ice Sphere: assigned ranged kill them (0638) | off 10N a third of the ranged, hunters first, guard the tank cluster; ranged kill the sphere nearest its target, boss doc Duties | Ice Burst 10 yd when a player is within 4 yd (boss doc Mechanics) | same | 25N: Ice Burst 21 deaths in 5 pulls, Ice Pulse 5 in 3 |
| The sphere's target runs out of its group (0638) | everyone holds their winter slot | Ice Pulse 5 yd round its target every 3 s; Ice Burst 10 yd | missing: assumption 2 | as above |
| Misdirection or Tricks of the Trade puts each Raging Spirit on its tank (0705) | taunted once unrooted; redirects only onto the holder while the caster attacks him (boss doc Rules) | taunt lands; stun, snare and interrupt don't | different: Q3 | 25N: first DPS on a spirit after a median 12.6 s; 108 deaths after its tank died |
| The spirit's tank faces it away (0711) | held on the ring's rim facing out, `LichKingSpirits.cpp:22,82` | Soul Shriek 15 yd, 104° (60° at 10N) | same | 25N first winter: 42 of 171 Soul Shrieks hit past the tank, 58 died |
| Quake: kill the last Ice Sphere without touching it (text) | ranged kill a leftover sphere (boss doc, `GetLkTarget`) | a sphere still knocks its target off | same | none seen |
| Don't walk back in front of the spirit (text) | the walk in from the Quake hold has no cone check (boss doc Known gaps) | as above | missing: assumption 3 | 25N phase two: 69 of 123 Soul Shrieks hit past the tank, 107 died |
| Bring the leftover spirit to the centre (text) | held 16 yd north of the free tank's spot, at (4, 20), `LichKingStack.cpp:33-50`, decision 33 | as above | different: Q3 | as above |
| **Phase two** | | | | |
| He is tanked in the centre (0746) | holder at (0, 3), free tank at (20, 4), `LichKingStack.cpp:33-50` | none | same | none seen |
| Stack tight off to one side until all three Val'kyr pick (0837) | stack round (180, 5), boss doc Layout | a pick comes 2.5 s after the summon, never a tank | same | valkyr split check fails 10 (25N) |
| Drag him along with the Val'kyr (0842) | drag toward the first carrier, up to 32 yd, decision 87 | none | same | valkyr drag check fails 8 (25N) |
| Stun rotation: Hammer of Justice, two Holy Wraths, then an Infernal or Cheap Shot (0851) | one stun in flight per carrier from Hammer of Justice, Holy Wrath, Kidney Shot, Bash, Concussion Blow, Shockwave, Shadowfury, War Stomp, `LichKingControl.cpp:59-72,343`; no Infernal, decision 93; no Cheap Shot, which needs stealth | stuns land, roots don't; every stun in that list and the Infernal's (22703, cast by Inferno itself, not by an aura) share one diminishing-returns group (full, half, a quarter, then immune), of the guide's stuns only Cheap Shot has its own (`SpellMgr.cpp:191`, `:291`; `Spell.cpp:3260`; spell family flags read from the server DBC); Inferno 10 min cooldown (server DBC 1122) | different: Q5 | 25N: 13 players dropped off the platform in 8 pulls |
| The carry breaks at 54% (0916) | heroic buckets while the carrier is above 50% | breaks at 50% (`:2434-2468`) | n/a: the server works differently | none seen |
| A warlock with Demonic Circle near the edge gets picked and teleports back (text) | warlocks lay a circle at their stack node and teleport back after the wave, decision 88 | drop points 64-68 yd out; whether Teleport reaches a circle that far off is unchecked | missing: not proposed until that range is checked | edge casters check fails 2 (25N) |
| A released hunter turns and uses Disengage with Slow Fall (text) | hunters Disengage toward their node after the wave, decision 88 | none | n/a: only a real player turns in mid-air | none seen |
| Life Siphon: taunt the siphoners (1011) | heroic: the free tank taunts each siphoner, `LichKingValkyrs.cpp:391` | tauntable once at its spot (`:2541`) | same | none seen (25H never reached phase two) |
| Defile: the target moves out at once, everyone stays out, spread (1027, 1041, 1106, 1136, 1156) | the target runs, others step away, spread 3 s before, `LichKingDefile.cpp:29-55,411`, decisions 86, 146 | grows with each player it hits (boss doc Mechanics) | same | 25N: Defile 11 deaths in 1 pull; defile spread check fails 2 |
| Bad lineup: the Defile target leaves the Val'kyr stack at once (text) | the target runs off the stack | the core keeps a Defile 4 s (10-man) or 5 s (25-man) off a Val'kyr summon (`:1096-1115`, `:1150-1152`) | same | none seen |
| A healer taken by a Val'kyr uses a healthstone (text) | the generic bot AI uses one at critical health, `src/Ai/Base/Strategy/UsePotionsStrategy.cpp:34` | none | same | none seen |
| Enhancement and retribution off-heal while a healer is carried (text) | healer split, decision 96 | none | n/a: only a real player switches to off-healing | none seen |
| A holy paladin uses Divine Shield just before a pick (text) | nothing | the search skips tanks, carried and searched players and the Defile target (`:2691-2752`); whether immunity stops the grab is unchecked; Divine Shield 5 min cooldown (server DBC 642) | missing: Q5 option 3 | none seen |
| Soul Reaper: tank cooldowns by the chart; an Aura Mastery or Divine Sacrifice from an Infest just before covers its first hit (1446, 1506) | the holder's own button on each Soul Reaper plus one external, `LichKingTanks.cpp:409`, decisions 119, 174, 190 | Soul Reaper waits while its target is out of melee (`:1132-1139`) | same | 25N: Soul Reaper 18 deaths in 12 pulls; reaper cover check fails 7, reaper swap 3 |
| The tank steps out of melee so Infest or Defile come before Soul Reaper (1446) | the holder stays at (0, 3) | as above | n/a: only a real tank times it | none seen |
| Push to 40% with no Val'kyr up; kill any still carrying (text) | to the edge from 43% once the wave is dead, push from 41%, `LichKingValkyrs.cpp:38-52`, decision 123 | living Val'kyr despawn at 40% (boss doc Decisions) | same | 25N: push and edge walk checks fail 1 each |
| **Second transition** | | | | |
| Wait on the jagged spurs at the 45 yd edge, cross when the channel ends, enter phase three with two spirits left (1731, 1756) | the second winter reuses the first's layout, its stands held at 42 yd while the ring is down (boss doc Layout, Known gaps) | the ring is down from the first Quake until the second winter's cast restores it (boss doc Mechanics); not seen in a pull | missing: deferred by restart-interview item 5 | 25N reached the second winter in 1 pull |
| **Phase three** | | | | |
| Tanked at the edge, cleaved while the spirits die, the raid out of Soul Shrieks (1845) | sides at (270, 32) and (90, 32); leftovers first | none | same | none seen (no pull reached phase three) |
| Harvest Souls: start it with everyone healthy, shielded or under heal-over-time (1811) | nothing before the cast | heroic: 6 s of 4k a second, then Frostmourne | missing: assumption 4 | none seen |
| Inside Frostmourne: Aura Mastery on Shadow Resistance Aura or Divine Sacrifice against Harvest Soul's 2k a second (1826, 1836) | covers held in phases one and two, dealt on the heroic return only, `LichKingInfest.cpp:171-203` | 2.5k (10H) or 4k (25H) a second during the 6 s channel, 2k a second inside (boss doc Mechanics, Harvest Souls) | missing: assumption 5 | none seen |
| Kill the Wicked Spirits; move as one behind a leader away from Spirit Bombs (1933, 2006) | heroic leader dodge and ranged on Wicked Spirits, `LichKingFrostmourne.cpp:27-31,97` | bombs fall at random spots and on players, none on a spirit's death (`:1211-1212`, `:3515-3518`) | same | none seen |
| No deaths coming out of Frostmourne (2058) | raid cover on the heroic return | +500% damage for 15 s per death, stacking | same | none seen |
| Vile Spirits: the off-tank taunts or pulls them in (2131) | nothing | pacified and flying, grip-immune but not taunt-immune (facts Creatures, Immunities); each chases a random player put on 20% of its health as threat (`:2857-2859`); whether a taunt turns one is unchecked | missing: decision 94 waits for pulls that meet them | none seen |
| Soak them one at a time with absorbs, Dispersion or Divine Shield (2131) | one soaker with an immunity, `LichKingVile.cpp:92`; Divine Sacrifice when one reaches the raid, decision 95 | only players within 5 yd set them off (70534) | same | none seen |
| A Frost Trap in the centre, him kited over it to the far side (2147) | a trapper, and the side flipped at each cast, `LichKingVile.cpp:147,239` | none | same | none seen |
| Army of the Dead in the trap with Icy Touch to gather them (2147, 2148) | army held, decision 94 | as the guide says, the army's ghouls never set them off (70534 player-only); they chase by threat (`:2857-2859`), so ghouls and Icy Touch could gather them; unchecked in pulls | missing: decision 94 waits for pulls that meet them | none seen |
| Typhoon to delay them (2148) | knockbacks held, decision 94 | not knockback-immune (facts Immunities) | missing: decision 94 waits for pulls that meet them | none seen |

## Questions

### Q1. Phase one: where each Necrotic Plague ends, and who kills the adds

This rewrites restart-interview item 6 (Plague Siphon) and answers the revisit that decision 206
left open. It adds the guide's way as an option and drops the "heroic only" option: decision 30
gates only mechanics that exist on heroic alone, and the Siphon builds at 25N too.

**Recommended: end every plague away from everyone, and keep the damage dealers on the adds.**

Necrotic Plague lands on a random player. When it leaves that player (a dispel, its 15 s running
out, or the carrier's death), it jumps to the nearest player, Drudge Ghoul or Shambling Horror
within 10 yd, the add tank included. A jump after it runs out or after its carrier dies adds a
stack (a dispel doesn't), and each stack deals 150k every 5 s at 25H (100k at 25N). Every time a plague leaves anyone, he also gains a stack
of Plague Siphon: +2% physical damage for 30 s, each new stack restarting the 30 s.

Today the bots walk each carrier next to an add and dispel it there, so the plague hops from add to
add, about five times per plague. At 25H he reaches 7-81 Siphon stacks, and his median hit on a tank
grows from 45k at 0-9 stacks to 84k at 40-49; 25N reaches 13-40 stacks. In window 156 every 25H
pull died in phase one, the best at 71%: Shambling melee killed 368 in 30 of 30 pulls, his melee 250
in 29, Shockwave 240 in 30, the later Shamblings running loose once a tank had died. Plague jumps
killed 20 players in 14 pulls, the plague itself 6 in 5.

The animated guide sends the first two plagues to the add tank's pile, lets them grow to 7-8 stacks
there to kill the adds, and dispels later plagues away from everyone. Here that is riskier than in
the guide: the jump reaches 10 yd, not 5, so the add tank and anyone at the pile can catch it, and
at 25H a single tick, 150k a stack, is more than a tank's health (a warrior tank had 58.7k on an
earlier build, boss doc Decisions). A Shambling also has 7.8M
health at 25H here, not the guide's 6M, so the plague takes longer to kill it. Two plagues grown to
8 stacks also give him about 16 Siphon stacks (+32%) early in the fight.

Decision 206 kept heroic phase one as built until heroic ran with the 30% zone buff (decision 205).
Window 156 ran with it, so the revisit is due now.

1. **End every plague away from everyone (Recommended).** The carrier walks more than 10 yd from
   every player and add and is dispelled there before the first tick, at every difficulty. Each
   plague then gives him one Siphon stack instead of about five, and nobody else catches it.
   Damage dealers keep killing each Shambling (decision 11). Why: his growing melee and the jumps
   feed the tank deaths that end the 25H pulls. Replaces decision 206.
2. **The guide's way.** The first two plagues grow on the add pile, later ones end away from
   everyone, and damage dealers stay on him while the plague and the add tank deal with the adds.
   Cost: at 25H a jump onto the add tank kills it at the first tick unless a curer removes it
   within 5 s; about 16 Siphon stacks early; and a Shambling the plague leaves under 20% Frenzies
   until it dies (heroic) and needs stuns. Replaces decisions 11, 91 (ghouls cleaved) and 206.
3. **Keep passing every plague to the adds**, as built.

For option 1: may lanes tune how far past the 10 yd jump range the carrier walks? Recommended: yes.

### Q2. Priest shields before Infest in phase two

**Recommended: shield before every Infest in phase two as well.**

Infest hits the whole raid every 22.5 s in phases one and two. Anyone left below 90% health then
takes damage every second, growing each tick, until healed above 90%. A shield that soaks the hit
keeps the player above 90%, so that damage falls off at once. In phase one, priests shield the raid
from 8 s before each Infest (decision 47); in phase two they don't.

In window 156 at 25N, Infest killed 206 players in 23 of 30 pulls, almost all in phase two. There,
61 Infests killed someone: of the 912 players they hit, 58 had a shield, and 310 died while carrying
it. In phase one, with shields, 4 Infests killed anyone. The animated guide shields the whole raid
before every Infest.

1. **Shield before every Infest in phase two too (Recommended)**, at every difficulty, since Infest
   exists at all four. Cost: priests' global cooldowns and mana in phase two, the shadow priest's
   damage on the Val'kyr included. Widens decision 47 to phase two; its 8 s lead stays, and
   restart-interview item 8 already asks whether lanes may tune it.
2. **Keep shields in phase one only**, decision 47 as it is.

### Q3. Raging Spirits: threat redirects onto their tank, and the leftover's place in phase two

**Recommended: redirect threat onto each spirit's tank, and keep holding leftover spirits north
(decision 33).**

In each winter, Raging Spirits appear as copies of random players. A tank taunts each one and holds
it facing away. Damage dealers wait until it has stood 3 s at its tank, then keep their threat under
90% of the tank's. In window 156 at 25N, a tank took 84 of the 85 spirits, after a median 3.3 s,
but the first damage dealer hit one only after a median 12.6 s. Spirits killed 291 players: Soul
Shriek 152 in 27 of 30 pulls, their melee 139 in 28. 108 of those deaths came after the spirit's
tank had died.

The animated guide puts Misdirection (hunters) or Tricks of the Trade (rogues) on the spirit's tank,
so the tank starts with a big threat lead and damage dealers can hit hard sooner. Today the bots
use both only on the tank holding the Lich King, and only while the caster attacks him: on an
earlier build (`42a171ef9`), redirects onto other players turned a spirit onto them 39 times.

The guide also brings a spirit still alive after the winter to the centre, to be cleaved with him.
Decision 33 holds it 16 yd north of the second tank's spot instead. Soul Shriek is a 15 yd cone of
104° here (60° at 10N): on an earlier build (`347e9b710`), a spirit on his tank at the centre hit
100 players in 12 casts and killed 67. In window 156's phase two, 69 of 123 Soul Shrieks hit someone
besides the tank, and 107 players died.

1. **Redirects onto spirit tanks, leftovers stay north (Recommended).** In each winter, a hunter or
   rogue attacking a Raging Spirit casts Misdirection or Tricks of the Trade on that spirit's tank,
   so damage dealers hit harder before the 90% limit stops them. Skipped at 10-man, where no design
   has a hunter or rogue. Cost: both may still be on cooldown when phase two starts. Keeps
   decision 33; narrows the rule that sends redirects only onto his tank (boss doc Decisions).
2. **Redirects as above, and leftovers on him at the centre.** Replaces decision 33.
3. **Keep both as built.**

### Q4. Phase one positions for ranged and healers

**Recommended: keep the current centre stack.**

The animated guide puts the 10 ranged by the ice pillar beside him and the 5 healers at the edge of
the centre ring, in a 2×2 grid of squares; when a Shadow Trap lands in a square, its players move to
a free one. Our ranged and healers stand on 13 spots 6 yd apart, 8 yd north of the centre
(decision 119), and a bot by a trap moves to a clear spot.

In window 156, Shadow Traps hit one player in 30 25H pulls and killed nobody, and only 4 phase one
Infests killed anyone at 25N. Phase one deaths come from the Shamblings: Shockwave killed 240 at
25H and 89 at 25N, their melee 368 and 39, and the add tank check (a Shockwave hitting someone
besides its target) fails in 28 of 30 25H pulls and 13 at 25N. At 25H, 88 of those extra hits
came from a Shambling on the add tank and 87 from one that had turned onto a damage dealer or
healer. The pillars stand 41 yd out on both sides of the throne; the one on the add tank's side is
about 21 yd from the add tank's spot, at the edge of a Shambling's 20 yd Shockwave.

1. **Keep the centre stack (Recommended)**, decision 119: the deaths point at the Shamblings'
   tanking, not at where the ranged and healers stand.
2. **The guide's layout:** ranged by the pillar away from the add tank, healers at the centre ring's
   edge, in squares. Navprobe can't read this platform (a gameobject floor, boss doc Mechanics), so
   the new spots stay within the 44 yd the Layout allows. Replaces decision 119's stack.

### Q5. Val'kyr: the warlock's Infernal stun (decision 93)

**Recommended: keep decision 93, no Infernal.**

In phase two, each Val'kyr grabs a player and flies to the platform's edge; one that gets there
drops its player to their death, at every difficulty (on heroic, unless it was first brought to 50%
health). The bots keep one stun at a time on each carrier, from Hammer of Justice, Holy Wrath,
Kidney Shot, Bash, Concussion Blow, Shockwave, Shadowfury and War Stomp. Decision 93 left out the
warlock's Inferno "for now, revisited later". In window 156 at 25N, Val'kyr still dropped 13
players off the platform in 8 of 30 pulls; the polish log has not found why yet.

The animated guide adds an Infernal, a 2 s stun where it lands, on one Val'kyr each wave, and the
assignment sheet gives waves 1, 2 and 3 to different warlocks. The guide puts it after Hammer of
Justice and two Holy Wraths, counting it as a second stun group that lands at full length there
(frame 0851). On our server it isn't. Stuns of one group on the same Val'kyr shorten each time:
full length, then half, then a quarter, then none land until 15 s after the last one ends. The
Infernal's stun is in the same group as Hammer of Justice, Holy Wrath and every other stun the bots
use (`SpellMgr.cpp:291`: a stun not cast by an aura). Of the guide's stuns only Cheap Shot, which
needs stealth, has its own group (`SpellMgr.cpp:191`). In the guide's slot the Val'kyr would
already be immune to it. Inferno has a 10 min cooldown (server spell data), so each warlock gets
one per pull. Every design has three warlocks, at 10-man too.

1. **Keep decision 93 (Recommended).** Why: here the Infernal can only fill a gap when no other stun
   is ready, and it then uses up one of the carrier's shortening steps for a 2 s stun. Finding why
   the 13 players were dropped comes first.
2. **The Infernal as a backup stun.** In waves 1-3, a different warlock each wave drops Inferno on a
   carrier that no other stun holds and that isn't immune yet. Cost: every later stun on that
   Val'kyr is shorter; what the summoned Infernal does to the warlock's own demon is unchecked.
   Replaces decision 93.
3. **A holy paladin's Divine Shield just before a Val'kyr summon**, so it can't be picked. Divine
   Shield has a 5 min cooldown (server spell data), so it covers about one wave in six. Unchecked
   whether the immunity stops the grab. Can go with option 1 or 2; replaces no decision.

## Assumptions

1. Heroic: a tank holding a Shambling that Frenzies (under 20%) uses its defensive, as on an Enrage.
2. An Ice Sphere's target steps along the ring, away from other players and outside 45 yd, once its
   sphere is within 10 yd (lane may tune).
3. The walk from the Quake hold into phase two keeps out of a leftover Raging Spirit's Soul Shriek
   cone (15 yd; 104°, 60° at 10N).
4. Heroic: priests shield the raid before each Harvest Souls, with decision 47's lead.
5. Heroic: the raid cover rotation also covers each Harvest Souls into Frostmourne, as it covers
   the return.
