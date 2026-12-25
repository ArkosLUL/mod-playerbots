# Maexxna: proposed play

Audit: [../audit/maexxna.md](../audit/maexxna.md). Facts: [../facts/maexxna.md](../facts/maexxna.md). Guide tags as in
[anub-rekhan.md](anub-rekhan.md). +y is west: the wall with the cocoons is in the west and north-west. She reaches 20 yd, so a spell with
30 yd range hits her from 51 yd off her centre.

**The fight here.** 3.26M health on 10, 9.88M on 25, no berserk. A fixed 40 s round: wrap at 20 s, spiderlings at 30 s, spray at 40 s.
Frenzy under 30%. Estimated kill 2:15 to 2:45, so three or four sprays.

| # | Mechanic | Guides | What our server does | What our bots do today | Proposed play |
|---|---|---|---|---|---|
| 1 | Where she is tanked | Tank faces her east or south-east, away from the raid (`wt25, wt10`) | Spawn (3511.4, -3921.6), looks west at the entrance | Where the tank stops | At her spawn. Main tank runs through her to the south-east side at the pull and stands still |
| 2 | Tanks | One (`wt25`) | - | Second tank chases spiderlings | One tank on her, no swap. The second one collects spiderlings beside the ranged and takes her if the first dies |
| 3 | Pull | Raid waits until she is turned (`wt25`) | Poison Shock first at 10 s | - | Damage starts when she looks away from the raid or after 5 s |
| 4 | Poison Shock | Only the tank in front (all) | 90° cone, 31.5 yd, every 10 s | `rear flank` | Melee behind her at 9 to 12 yd from her centre. No flank rule |
| 5 | Web Wrap | Ranged near the wall at maximum range kill the cocoon at once (all) | 1 / 2 players, cocoon 6 s after the throw, 5k / 12.6k health | Ranged, with a target that flips | All ranged stand between her and the wall. The nearest 2 (10) or 3 per cocoon (25) switch, hunters first, walk 5 to 18 yd while the cocoon forms, then back to her |
| 6 | Spiderlings | Slow or root, area damage, dead before the spray (all) | 8 at her centre 10 s before each spray, 6.3k / 12.6k health | Off tank alone | Ranged and healers stand within 8 yd of each other, so the spiderlings come to one place. Frost Nova, Earthbind Totem or Frost Trap there, area damage from everybody in range. No cocoon is left for them |
| 7 | Web Spray | HoTs, shields and a defensive on the tank before it (all) | 34k melee on the stunned tank on 25, 5.5k on everyone | Nothing | From 5 s before: tank to full, all HoTs, Power Word: Shield, Sacred Shield. One tank button at each spray 1 s before it: own, own, then Pain Suppression or Hand of Sacrifice |
| 8 | Necrotic Poison | Dispel at once; Cleansing Totem or Abolish before the spray (all) | -75% / -90% healing on the tank, 5 s before the first spray | Class nodes | First duty of one paladin, druid or shaman, above every raid row. Cleansing Totem in the tank's reach, Abolish Poison on him 5 s before each spray |
| 9 | Frenzy | Don't let a spray fall into it; defensives (all) | About 90k in one spray on 25 | Nothing | **Question 1** |
| 10 | Heroism, cooldowns | Silent | - | At the pull | With question 1: at the start of the last 30% |
| 11 | Target order | Cocoon, spiderlings, her (all) | - | Mixed | Player's skull, own cocoon duty, spiderlings in reach, her |
| 12 | Wrapped healer or tank | Free fast (`wt25`) | Never the player she attacks | - | A healer's cocoon first |
| 13 | Interrupts | None | Nothing to interrupt | - | None |
| 14 | After a wipe | - | Spiderlings go with her reset | No state | Round clock in the raid state, dropped on reset |

## Questions for the user

**1. How should the raid take her last 30%?** Below 30% Maexxna hits much harder and faster. Every 40 seconds her Web Spray stuns everyone, the
tank and the healers too. On 25 players the tank takes about 34,000 damage during a normal spray. During a spray in her Frenzy he
takes about 90,000, and nobody can heal him. The guides say: don't let the two fall together. Our 25-player raid needs about 40
seconds for the last 30%, and there are 34 free seconds between two sprays.

- **A. Wait for the spray, then use everything (recommended).** If the raid gets her to 32% and the next spray is less than 20
  seconds away, everyone stops damaging her until that spray is over. Then Heroism and all cooldowns go off, and the raid tries to
  kill her before the next spray. This costs up to 20 seconds. The tank still keeps his strongest cooldown for the case that it takes longer.
- **B. Never stop.** Heroism goes off at the pull. The tank and the healers cover the one spray in Frenzy with two big cooldowns
  together, for example Shield Wall and Pain Suppression. This is faster, but one missing cooldown kills the tank.

On 10 players a spray in Frenzy costs the tank only about 26,000, so there I would use B in both cases.

## Assumptions

1. She stays at her spawn. Moving her 34 yd closer to the wall would save the ranged a walk of 5 to 18 yd per cocoon, but she would have to be dragged and
   turned again. The places for that are checked (below) if a pull shows cocoons dying too late.
2. Melee never leave her for a cocoon; it hangs 20 yd above the floor.
3. Tank druids and warriors use their stun-proof buttons before the spray, never as an answer to it.

## Places (z settled by navprobe with `--nav 0x09`; the floor is a bowl, always give the z)

| Who | Where | Checked |
|---|---|---|
| Main tank | (3507, -3933) z 302.6, 12 yd south-east of her centre | On mesh at (3506, -3934) and (3509, -3932); sight from healers, ranged and melee clear |
| Melee | (3513, -3910) z 296.4, 12 yd behind her | 3x3 grid on mesh |
| Ranged | (3522, -3876) z 294.6, 47 yd from her centre | 3x3 grid on mesh; sees her and all seven wall points; 39 to 54 yd from them |
| Healers | (3517, -3897) z 294.6, 38 yd from the tank | 3x3 grid on mesh; sight to tank and ranged clear |
| Other version: her centre / tank / ranged / healers | (3510, -3888) 293.6 / (3502, -3898) 292.8 / (3524, -3864) 296.0 / (3518, -3871) 294.9 | On mesh, path from her spawn 34 yd, all 11 sight lines clear, wall points 32 to 48 yd from the ranged |

## Numbers a lane may tune

- Cocoon crew 2 / 3 each; group width 8 yd; tank button 1 s before the spray; HoT lead 5 s; stop line 32%, longest wait 20 s.
