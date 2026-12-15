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
Valithria and Sindragosa have no open lane question. Items 1 and 5-9 (Putricide,
the Lich King, Sindragosa) were answered on 2026-12-15, decisions 225-251, and
are removed; the other items keep their numbers.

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

## Batch 2: number lists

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

## Batch 3: the last number list and three gap questions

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
