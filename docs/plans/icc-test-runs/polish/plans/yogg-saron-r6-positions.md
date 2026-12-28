# Yogg-Saron, round 6: shorter dodges from Malady and the Death Rays

Figures are a pull, seconds of all bots together, from window 252 (no Keeper, 30 pulls) and window 245 (Freya, 30), unless marked.
`measured`: from the traces. `replayed`: section 3.

## 1. Answer

- **Stand still for longer; no new places, all else as today.** Malady of the Mind is dodged only in its last 3 s, a Death Ray only when it is near or its present
  leg comes at the bot. Both go through the phase 2 spacing node.
- **Saves** (`replayed`): Malady walks 197 to 94 s (Freya 177 to 87), ray walks 147 to 74 s (130 to 66). With no Keeper that is
  about 47 s of casting for the ranged, 15 for the melee, 10 for the healers (walks saved times the page's casting rates).
- **It also spreads less fear:** Malady jumps 2.7 to 1.7 times (Freya 2.9 to 1.3), each worth 3 Sanity and 4 s of fear.
- **Costs:** less slack. Ray hits stay as today, 16 against 18 in 30 pulls (Freya 16 against 19); if bots react in 0.5 s instead of 0.25,
  19 against 18 (21 against 24).
- **It hardly shortens the kill.** Phase 2 runs on the portal clock, so expect under 5 s (`guess`). Half of the melee's "walks nobody
  needed" are walks to and from the brain room that have to happen; the reader should say so.

## 2. The layout

| Who | Place | Walks when | How far | Why |
|---|---|---|---|---|
| all on the platform | where they stand | Malady (63830 **or** 63881) has 3 s or less left and its holder is within 14 yd | nearest spot 15 yd from him | the jump picks someone within 10 yd **as the fear ends** |
| all on the platform | where they stand | a ray is within 9 yd centre to centre, or its present leg passes within 6 | nearest spot 11 yd from the ray, 8 from the leg | it burns 3 to 3.6 yd round itself, on straight 9 yd legs |

**Sources.** Malady: 63881 has a 10 yd radius and is cast by the feared player when the aura goes (`boss_yoggsaron.cpp:2414`,
Spell.dbc). 227 jumps measured: within 10 yd in 95%, 11.2 at most. Nobody within 10 yd: 4 jumps in 446 ends. Fears last 3.9-4.0 s. Rays: `boss_yoggsaron.cpp:1620`,
8 legs of 9 yd on a random axis, one every 1.625 s, 6 yd/s measured.

**What today's rules get wrong** (`measured`)

- Malady: at the start 7 bots stand within 15 yd and run a full 18 yd, the farthest of its candidates. Standing still, 2 would be in
  reach at the end.
- The rule reads 63830 only. Nobody dodges a jumped fear (63881): it jumps on in 48% of cases, the first one in 28%.
- The phase 2 dodge doesn't know Malady. It or the body detour gave the last walk of 76 of the 149 bots in reach as a first fear ended.
- Rays: the 9 yd trigger adds both sizes, so it fires at 11-12 yd, also for a ray moving away.

**Needs navprobe:** nothing. Every spot comes from the sweep used today, with the same limits (outside the 15 yd body ring, within 55 yd).

**Left alone**

- **Walk to the portals** (57 s of melee casting): it has to be walked whenever it starts. Leaving 3 s later wins a melee about half a cast
  a trip and brings it in 0.2 s later (`replayed`).
- **Illusion rooms** (52 s): the way from the landing to the first tentacle. Farthest first opens the door 3-4 s sooner (raid doc).
- **Phase 1 station** (68 s): 135 of its 176 s is the run in from the door. The rest is the way back after a cloud dodge, under 5 yd each.

## 3. Replay

Scripts and pickles in the lane's scratch folder `yogg-saron-r6`: `extract.py`, then `mal5.py` (Malady), `cal.py` (rays), `cal500.py` (rays, slower bots), `final.py`. All 60
pulls, ten a design and Keeper setting. A bot starts where it stood as the fear or the rays began, for rays also after each walk of another rule;
holders, rays and targets move as recorded.

| Median (range), walking s | No Keeper | Freya |
|---|---|---|
| Malady, recorded | 180 (67-251) | 158 (26-263) |
| Malady, today replayed | 197 (95-311) | 177 (98-265) |
| **Malady, last 3 s, 14/15 yd** | **94 (27-192)** | **87 (43-150)** |
| Rays, recorded | 153 (43-230) | 129 (0-232) |
| Rays, today replayed | 147 (58-200) | 130 (75-255) |
| **Rays, 9 yd and leg 6, clear 11 and 8** | **74 (20-106)** | **66 (36-128)** |
| Rays, 8 yd and leg 6, clear 10 and 7.5 | 58 (15-83); 40 hits at 0.5 s | 54 (28-103); 41 hits at 0.5 s |

- By design, no Keeper: Malady A 212 to 130, B 183 to 72, C 208 to 98; rays A 142 to 72, B 132 to 70, C 178 to 88. No pull walks more.
- Walks back into reach fall too: 46 to 19 s after Malady, 12 to 6 after rays. Casts cut for a ray: 11 to 6.
- **How close today's replay came:** Malady walking +9 and +12%, rays -4 and +1%. It gives 18 and 19 ray hits, recorded were 11 and 13.
- **Where it fails:** replayed today, a first fear jumps in 12% of cases; recorded, 28%. It plays each rule alone and
  misses others walking a bot back in. One node should remove most of that (`guess`), but the jumps may fall less than replayed.
- **Worse than today's replay:** one more jump in 220, 221, 244, 247 (no Keeper), 254 and 301 (Freya); one more ray hit in
  244, 259 and 296 (Freya).
- **Not shown:** both dodges at once, a Constrictor's grip, what the regained casts hit.

## 4. What to change in the code

Under `src/Ai/Raid/Uld/YoggSaron/`; nothing shared.

1. `Classes/YoggSaronActions.cpp:428`, `YoggSaronPhase2SpacingAction::Collect`: in phase 2 add a 15 yd circle round every **other** living
   group member on the platform whose 63830 or 63881 has 3000 ms or less left (`Aura::GetDuration`). Add it to `fallback` too.
   Let `OverridesWalkInFlight` (`YoggSaronActions.h:130`) answer true for it: 70 refused Malady walks lost to one in flight.
2. Same function: the ray circle 14 to 11 yd, and `set.clear` refuses a spot within 8 yd of the leg, from the ray to
   `movespline->FinalDestination()` while the spline isn't finalized (as in `MarrowgarColdflame.cpp:96`). It has to be joined with the Crush
   wedge's `set.clear`, and stays out of `fallbackClear`: the retry gives up rays.
3. `Classes/YoggSaronTriggers.cpp:281`, `YoggSaronPhase2SpacingTrigger`: read the same two tests at 14 yd, and at 9 yd (`GetExactDist2d`, not
   `FindNearestCreature`) or 6 yd of the leg. One helper in `Jobs/YoggSaronCommon.cpp` for trigger, cast cut and probe.
4. `State/YoggSaronTick.cpp:445` (cast cut) and `:232` (`yogg.deathray`): the same helper, or casts are cut for rays nobody dodges.
5. Remove the Malady node (`YoggSaronDefinition.cpp:94`), its trigger and action. The anti-fear node stays.
6. **Unchanged:** `YoggSaronRouteClearOfDeathRays` (14), `YoggSaronWalkMeetsDeathRay` (9) and `YoggSaronDeathRayNear` (14). The constants are shared
   today, so the dodge needs its own.
7. `tools/botobs/bosses/yogg_saron.py`: `WALK_JOBS` for the walks to enter and exit portal, the illusion room and the brain spot. The melee's
   figure falls from 5.2 to 2.6% (Freya 5.5 to 3.0): a correction, not a gain. A `--survival` line for section 5's figures.
8. Native test for the leg test: a ray passing, coming, leaving, standing.

## 5. How the test decides

| 30 pulls, no Keeper / Freya | Now | Aim | Back out |
|---|---|---|---|
| Walking under phase 2 spacing and Malady, median | 417 / 359 s | under 300 / 270 | over 370 / 330: it isn't worth its code |
| Malady jumps (63881) | 3.8 / 3.8 | under 2.8 | over 4.5: the Malady part |
| Raiders hit by a Death Ray, all pulls | 11 / 13 | the same | over 22: the ray part |
| Kills | 28 / 28 | 8 a design | a design under 8, with either line above crossed |

**Round 5's verdict** (`--survival`; its code is in both windows): works, keep it. No Keeper / Freya: kills 9, 9, 10 of 10 / 28; Guardians taken over 45 yd off 0.1 / 0.1
(were 3.0 / 2.1); raiders killed before the first tank 0.97 / 0.60 (1.73 / 0.63); repeated totem calls in no pull; back line's walks to a target 0,
to their place 86 / 89; B's saves beside a health button 2.3 of 4.1; first tank death +194 s in 6 pulls (line: +185). Heroism in trip 3 came in 6 of 8.
Not read: phase 1's length, Shadow Nova deaths.

## 6. For the user

No ruling in the way, no idea without a source.
