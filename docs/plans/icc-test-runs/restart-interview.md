# ICC restart interview

The ICC loop restarts with this interview, before any lane or window
(`raid-test-runs.md` § The loop, "Before round 1"). Ask the batches in order
with `AskUserQuestion`, up to 4 questions each, the recommended option first.
Record every answer as a new decision in `icc-test-runs.PLAN.md` § Decisions; a
number the user lets lanes tune gets `(lane may tune)` after its decision. Then
delete this file.

Sources: the open questions in `polish/*.md` § State, the gap lists in
`facts/*.md`, and the decisions in force each polish log lists. Marrowgar,
Rotface, Saurfang (decision 191) and Festergut (216) are done: their open
questions closed unbuilt and they get no number question. Deathwhisper,
Valithria and Sindragosa have no open lane question.

## Assumptions (the user may veto any)

- The 25H Tail Smash hits on Sindragosa (`facts/sindragosa.md`, Gaps 1) are a
  botched mechanic under decision 131: a lane fixes them without asking.
- Bugs the gap lists in each boss's `facts/` sheet name are botched mechanics
  under decision 131, fixed by a lane without asking: the Council's casts on
  idle princes (Gaps 5), the Blood-Queen's Whirl estimate and frenzy dispels
  (Gaps 3, 5), Valithria's voids avoided 6 s past their burn and the 10N Gut
  Spray dodge (Gaps 2, 3).
- Kept as built: the Council's Glittering Sparks hits several, yet one dispel
  each keeps up and no Sparks death came, so no Mass Dispel (Gaps 1);
  Valithria's Acid Burst can be kicked, but it killed one player in 20 pulls, so
  no kick job (Gaps 5); Deathwhisper's reanimated adds swing for a tenth, but
  their Shadow Cleave stays full, so the kill and pickup orders stay (Gaps 5).
- The gap facts that touch no decision are in the raid docs and need no answer:
  Putricide's Shadow-only bomb gas and plague tick, heroic bomb gas at -100%
  hit, the Shambling Horror's slow immunity and undispellable Frenzy,
  Sindragosa's 10-target Cleave, the Council's throw distances and trailing
  nuclei, the Blood-Queen's Berserk on Shroud and post-landing volley,
  Valithria's add timers and 30 s voids, Deathwhisper's unreachable shades and
  the confusion Polymorph lands.
- The Council and Blood-Queen questions rest on window 155 (`490b0daf0`); window
  156 (`50b75b0cb`) ran the same code. Recheck their figures on window 156
  before asking; ask as written if they hold.

## Batch 1: open lane questions

1. **Putricide, 10-man healers.** Decision 215 keeps two healers at their own
   spots, off the ooze stack. A 10-man raid has only two healers, so no healer
   would share an eruption there. Keep it that way at 10-man too? Recommended:
   yes, as built. The 10-man check will show whether eruption deaths rise.
2. **Council, 25H stand-in.** Outside Keleseth's phase his stand-in only walks
   for nuclei and back into healer reach (decision 154). In one 25H wipe
   (icch30) Keleseth hit healers from 0:06 while the stand-in stood 44-59 yd
   away and never came back. May the stand-in walk into taunt range when
   Keleseth sits on someone else? Recommended: yes, once he has been off it for
   5 s, one walk each time it loses him.
3. **Blood-Queen, first vampire.** The plan picks the damage dealer with the
   most threat at 8 s (decision 155). A ranged pick must walk 40-45 yd and
   missed the bite 2 of 6 and 2 of 4 times; a melee pick missed 1 of 54 and 3 of
   56. Plan only melee, and a ranged only when no melee is eligible, at every
   raid size? Recommended: yes. A ranged with more threat is passed over, but
   the bite is worth as much on a melee.
4. **Blood-Queen, the dais edge.** A Force of Nature treant summoned while she
   stood east of the tank spot fell off the dais and pulled Crimson Hall trash,
   the only 25H wipe (icch14). May the orchestrator navprobe the dais floor at x
   4628-4640, y 2760-2780, so bots hold Force of Nature while she stands past
   the real edge? Recommended: yes.

## Batch 2: the Lich King, and the first two number lists

5. **Lich King, the second winter.** 108 Remorseless Winter deaths at 25N on
   `f1cd37a61`, but pulls reached it in 1 of 60 on `72e8bfe59`. Leave it until
   phase two holds again? Recommended: yes, defer.
6. **Lich King, Plague Siphon.** Every time a Necrotic Plague ends, he gains a
   stack of +2% physical damage that lasts 30 s and refreshes with each new
   stack (`facts/the-lich-king.md`, Gaps 2). The bots dispel the plague onto
   adds, so each plague ends about five times. At 25H he reaches 47-81 stacks in
   8 of 10 pulls, and his median swing on the tanks goes from 45k at 0-9 stacks
   to 84k at 40-49. Options:
   - **End each plague away from everyone (Recommended):** the carrier walks 10
     yd clear of every unit, adds included, and is dispelled there before its
     first tick. Each plague then gives him one stack, not five, and damage
     dealers keep killing the adds (decision 11). Every difficulty (decision
     30): 25N reaches 13-40 stacks too.
   - The same, but at heroic only.
   - Keep passing the plague to adds, as the guides do.
7. **Putricide: which numbers may lanes tune without asking?**

   | Decision | Number | Recommended |
   |---|---|---|
   | 130 | the rooted mage blinks when its stack is over 20 yd off; the warlock teleports when its circle is 10 yd or more nearer | tune |
   | 199 | a kiter gets heal-first while fewer than 2 direct heals are on it, from at most half the other healers | tune |
   | 215 | two healers stay at their spots | ask: a job assignment |
   | 217 | no eat past 100 energy | ask: the server's cap |

   Options: the recommended rows (Recommended); all rows; none.
8. **Lich King: which numbers may lanes tune without asking?**

   | Decision | Number | Recommended |
   |---|---|---|
   | 11 | him held above 70% while a Shambling lives | ask: his phase line |
   | 33 | leftover spirits 12+ yd north of the spare tank's spot | tune |
   | 47 | priest shields from 8 s before each Infest | tune |
   | 119 | centre stack of 13 spots 6 yd apart | tune |
   | 146 | spread 3 s before Defile | tune |
   | 200 | the cover hunter within 30 yd of the Shambling | tune |
   | 218 | the free tank fetches a Shambling over 8 yd off, to within 5 yd | tune |

   Options: the recommended rows (Recommended); all rows; none.

## Batch 3: number lists

9. **Sindragosa: which numbers may lanes tune without asking?**

   | Decision | Number | Recommended |
   |---|---|---|
   | 83 | carriers hold at 3 Instability in phases 1-2 | tune, within the guides' 2-5 |
   | 211 | heroic healer carriers heal to 5 stacks | tune |
   | 117 | air tomb columns 10 yd apart | tune |
   | 141 | heroic carriers stop casting about 6.5 s before each Icy Grip | tune |
   | 171 | two or three held tombs kept for the 4th bomb | tune |
   | 197 | a healer stops its walk for a tank under 50% | tune |
   | 209 | the Cold escape 27-32 yd from the holder | tune |
   | 220 | five healers at 25H | ask: the raid's makeup |

   Options: the recommended rows (Recommended); all rows; none.
10. **Council: which numbers may lanes tune without asking?**

    | Decision | Number | Recommended |
    |---|---|---|
    | 23 | normal: healers walk to within 36 yd once the tank is over 20 yd off his spot | tune |
    | 153 | bots 16.5 yd or more from a waiting ball hold walks toward it up to 3 s | tune |
    | 163 | a prince owner rests at 6 Shadow Prison stacks | tune |
    | 185 | ranged take nodes 20-28 yd off Valanar while he is empowered | tune |
    | 161 | the 25H split returns as a question if paired swings kill Valanar's tank in over a quarter of pulls | ask: it decides the tanks |

    Options: the recommended rows (Recommended); all rows; none.
11. **Blood-Queen: which numbers may lanes tune without asking?**

    | Decision | Number | Recommended |
    |---|---|---|
    | 155, 189 | the first vampire planned at 8 s and standing on group 1's spot from then | tune |
    | 156 | a bite target over 3 yd off pauses its stand walk | tune |
    | 224 | damage dealers braked at 85% of the planned vampire's threat, released at 80% | tune |
    | 114 | Pact walks past 20 yd keep Nitro Boosts | tune |
    | 35 | melee groups behind her and at ±60° and ±120° | ask: the layout |
    | 40 | 25H done at 8 kills of 10 | ask: the done rule |

    Options: the recommended rows (Recommended); all rows; none.
12. **Deathwhisper: which numbers may lanes tune without asking?**

    | Decision | Number | Recommended |
    |---|---|---|
    | 57 | a fanatic's tank presses its weakest defensive from 60%, other tanks from 35% | tune |
    | 41 | healers within 40 yd of the tanks | ask: their heal range |

    Options: the recommended rows (Recommended); all rows; none.

## Batch 4: the last number list and three gap questions

13. **Valithria: which numbers may lanes tune without asking?**

    | Decision | Number | Recommended |
    |---|---|---|
    | 144, 158 | damage dealers take suppressers from 80 yd of her | tune |
    | 194 | a heroic portal healer at 25+ stacks keeps clear of group bursts | tune |
    | 201 | ranged wait 30-35 yd out toward their doors between waves | tune |
    | 202 | a refresh under 6 s of Vigor, the carrying cloud 13 s or more in | tune |
    | 208 | the stack cap 30; each heroic Nightmare Cloud left unburst hits her for 8k at 25H every 3 s (`facts/valithria-dreamwalker.md`, Gaps 4) | tune, within the user's 30-35 |
    | 223 | a capped dreamer joins from 11.5 s with another dreamer within 8 yd | tune |

    Options: the recommended rows (Recommended); all rows; none.
14. **Blood-Queen, Aura Mastery at the Whirl.** The Whirl's bolts and splashes
    are shadow and arcane, and a two-school hit is resisted by the lower of the
    two, so Aura Mastery does nothing for them
    (`facts/blood-queen-lana-thel.md`, Gaps 2): 13.4% resisted without it, 12.1%
    with it. In all 20 pulls a bot spent it on the second Whirl, where it only
    trims Shroud of Sorrow's ticks, as it does at a Pact. Options:
    - **Pacts only (Recommended):** Aura Mastery leaves the Whirl cover for the
      Pacts (decision 81); the Whirls keep their other cooldowns.
    - Keep it on the Whirls for Shroud's ticks.
15. **Deathwhisper, freeing a shade's victim.** A victim slowed by Frostbolt
    Volley (4.9 yd/s) can't outrun its shade (5.25), but the slow is a magic
    snare that a dispel or Hand of Freedom removes. A shade also despawns
    without a blast when its victim Feign Deaths, Vanishes or goes immune
    (Divine Shield, Ice Block, Hand of Protection)
    (`facts/lady-deathwhisper.md`, Gaps 3-4). At 25H 140 of 697 victims were
    still slowed when their shade started to chase, and 2 of the 3 blasts in 10
    pulls hit slowed victims; 25N had no blast. Options:
    - **Dispel first (Recommended):** a shade's slowed victim comes first for
      magic dispels and Hand of Freedom; no cooldown spent.
    - Dispel first, and the victim also uses its own escape when the shade
      nears.
    - Neither: three blasts in 10 pulls.
16. **Deathwhisper, slowing the Deformed Fanatic.** Its immunities cover root,
    not stun or snare (`facts/lady-deathwhisper.md`, Gaps 6), yet the stun
    rotation takes Cult Fanatics only (decision 213) and the kite answers its 4
    yd/s with hops alone (decisions 65, 179). The kite failed no pull on
    `490b0daf0`; the Deformed Fanatic killed 2 players in 10 25H pulls, none at
    25N. Options:
    - **Slow it during the kite (Recommended):** ranged snares on it while it
      chases, so the kiter hops less.
    - Slow it and stun it in the rotation.
    - Neither: the kite holds.
