# Comment drafts (post only on the user's go)

## #2985: reply to brighton-chi

Thanks for going through all of it, I know it's a lot to review.

You're right about the gate, that was a real hole. It's fixed in #2876 now: a boss's rules only open while that boss is in progress, so trash and the time between pulls just pay the gate check. The few steps that have to run between pulls, like walking the raid to its spots, opt in on their own and only use cheap checks.

For the overlapping helpers, which one do you want kept for each pair, `EncounterHelpers::IsTauntAction` or `Family::Taunt`, and `IsDpsCooldownAction` or `BurstCooldowns`? I'll switch the other one over.

## #2986: update comment (optional)

Synced with my fork. Each boss has its own folder now (see the description), and a boss's shared fight state is only written by its tick. What plays differently since the last push:

- Flame Leviathan: riders cover every turret and the stun from any seat, a ranged gunner stays on every Demolisher, kites and chopper rides steer around the fire, and bots board without a raid leader.
- Ignis: the main tank keeps hitting him while it drags him to his spot.
- Razorscale: ranged don't walk back into Devouring Flame.
- Kologarn: the bot running from the Eyebeam stays on the walkway.
- XT-002: a healer goes to a far bomb carrier first, carriers park in the bomb's last seconds, XT is walked back to the tank spot after a bomb drags him off, bombs and sparks stay out of the melee, and hunters shoot the Heart from outside its reach.
- Assembly of Iron: dead Meltdown tanks get a battle res and walk back, ranged spread around the floor holes, and tank defensives are saved and come back once Steelbreaker is dead.
- Auriaya: the off-tank opens on the Sentries and they die one at a time on it. Without an off-tank, DPS aren't held on them.
- Hodir: Storm Power is shared from one pulse, bots use Nitro Boosts to reach a Storm Cloud and hop to shed Biting Cold, ranged stay on a usable fire, and the fight state resets after a wipe.
- Thorim: the gauntlet squad stays together behind a bot or player leader, kills the Colossus before the Giant and doesn't stall. In phase 2 melee keep their ring spots and step out of Blizzard, Lightning Charge and Frost Nova, and tanks save their big cooldowns for the late swaps.
- Freya: the add tank stays alive with healer cover, a loose Snaplasher gets kited, low lashers and Eonar's Gift die first, bots keep clear of Nature Bombs, and Army of the Dead goes down next to the ranged.
- Mimiron: the fire stays in a pocket by the wall between phases, bots dodge every Rocket Strike, Water Spray, Frost Bomb, Bomb Bot and mine within heal reach, the off-tank takes the Bomb Bots, and the three parts come down together.
- General Vezax: in hard mode the raid saves damage cooldowns for the Saronite Animus, the Shadow Crash and Mark dodges stay in reach, and the interrupt goes to a bot that can cast it.
- Yogg-Saron: Guardians stay on the tanks and fresh ones get a saved taunt, the brain team gets a healer and leaves in time, phase 3 draggers live until the heal, and ranged switch to Yogg under 12% with Heroism.
- Algalon: stars die on Big Bang's timing, two black holes are kept free for the raid, constellations stay off the holes and healers, and paladins hold him after Berserk with Divine Shield.

## #3064: update comment (optional)

Synced with my fork. Each encounter has its own folder now (see the description), and a boss's shared fight state is only written by its tick. What plays differently since the last push:

- Northrend Beasts: bots dodge the worms' Spew at its full reach and stay out of Icehowl's crash pools, nobody pulls a worm off its tank, toxin runners leave at once and walk around the pool, and ranged stop chasing far snobolds.
- Lord Jaraxxus: nothing.
- Faction Champions: bots read the melee champions at their real reach, kite slowed Taurens early, disarm the Hunter and an iced Tauren hitting a non-tank, dodge Bladestorm, and keep CC and Chains of Ice up. A cat druid casts Cyclone and Roots when there's no Balance druid, Repentance gets dispelled, and kite hops stay in healer reach.
- Twin Val'kyr: the raid stacks by a portal, pulls and orbs are safer, essences are clicked the way the updated core expects, warrior and druid tanks taunt from the pull, and Pacts get swapped when there's no Bloodlust.
- Anub'arak: on heroic, side tanks are picked by how they take burrowers, back up to the patch rim and save cooldowns for the late wave and phase 3. Late waves get sent under while he's submerged, burrowers don't pile up or heal to full, and bots in reach stop Shadow Strike in its last 2 s. A human side tank is healed like a bot and told where to hold its burrowers.
