This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Anub'arak in the Trial of the Crusader (`src/Ai/Raid/ToC/Anubarak`), and the notes on it
(`docs/raids/trial-of-the-crusader/anubarak.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** When waves are sent under in heroic phase 3, let the side tank wait for a landing wave on the rim of its patch, as
  it does before, and remove the separate meeting point.
- **p2** Simplify `GetAnubarakPatchSafeLeg`: when a walk would cut a patch, step straight out to the side of it instead of
  going by the corners of a square.
- **p3** Read the tank's threat on Anub'arak through the existing `threat` AI value instead of his threat list, so the
  threat cap needs no code of its own.
- **p4** Add Rune Tap to the death knight's part of the tank defensive chain (`NextTankDefensive`).
- **p5** In the kite and dodge actions, remove the code that lowers a `FORCED` movement booking to `COMBAT` before a new
  point is ordered. The new order is `FORCED` as well.
- **p6** Decide the turn of the side tanks' holds by where their burrowers would stand on the rim line, 4 yards in, and
  leave the holds alone while those points are 14 yards apart.
- **p7** Let a side's melee help its living side tank: when one of its burrowers hits a healer, the melee within 10 yards
  attack that burrower until it is back on the tank.
- **p8** The paladin that is about to give the kiter Hand of Protection may still interrupt Shadow Strike and stun a
  Submerge in the last seconds before it, since both matter more than a small delay.
- **p9** In heroic let the kites of the first two submerges end on every kite patch that is down, as a patch is the
  cheapest way to end a kite.
- **p10** Keep a side tank from walking to its hold while the spike's path to its target crosses that hold.
- **p11** Righteous Defense for a player under 50% health should count the other side's burrowers on that player too, so the
  tank never ends up with more than two.
- **p12** Let the victim of a scarab stand still in phase 1 as it does in heroic phase 2, so the melee can kill the scarab.
- **p13** Start the submerge drag on time even while the push for 30% is on, so he always goes down on the planned spot.
- **p14** Hold the damage dealers' two-minute cooldowns from his 40% instead of from his 50%, so that they are used once more
  in phase 1.
- **p15** Let the druid main tank leave bear form during a submerge to heal and buff, and force the form back 10 seconds
  before he comes up.
- **p16** Count the threat of a damage dealer's pet together with its owner's when the burrower threat cap is checked.
- **p17** Keep the paladin side tank's Holy Wrath for Shadow Strike, as the warrior keeps Shockwave.
- **p18** Raise the line down to which tanks may fall before a timed heal is cast for them in phase 3 from 20% to 40%.
- **p19** Judge where a Death Grip on a sphere may be cast against the other side's latched patch only; a sphere that is
  still falling is no patch yet.
- **p20** Use one ring for the melee's place at a burrower in all phases: 4.5 yards from the burrower and 8 from each patch
  centre.
- **p21** After his 22%, send a wave's burrowers under as soon as they have settled on the tank, so they are gone the longest.
- **p22** Offer the detour points round the patches also while he stands on his anchor, so the tank can shift him off a patch
  at once.
- **p23** Remove the hold on class cooldowns such as Cloak of Shadows, Ice Block and healthstones in phase 3. The class
  strategies already use them at critical health.
- **p24** Let the druid main tank cast Innervate on a healer as well when no other druid has it ready.
- **p25** Drop the extra 1.5 yards the kite planner keeps from a tank patch beyond the reach at which the spike uses it up.
- **p26** Give normal difficulty the stand-in too: while he is down, the main tank takes over the side of a dead side tank.
- **p27** Take the sweep that finds spheres, spike, burrowers and scarabs from the bot that asks instead of from Anub'arak, so
  it does not depend on finding him.
- **p28** Let the main tank use one of its short-cooldown defensives for Freezing Slash, timed from the pull and from each
  time he comes up.
- **p29** Block the class strategy's Divine Shield for a paladin side tank that holds burrowers.
- **p30** While the raid is gathered in heroic phase 2, give a ranged bot whose burrower is out of its range a target it can
  reach from its place.
