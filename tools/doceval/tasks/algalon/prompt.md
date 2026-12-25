This is part of mod-playerbots, an AzerothCore module that plays World of Warcraft characters as bots. You see the code
of one raid boss, Algalon the Observer in Ulduar (`src/Ai/Raid/Uld/Algalon`), and the notes on it
(`docs/raids/ulduar/algalon.md`).

Below are changes somebody proposed for the next round. Decide for each one whether it should be built. Most of them look
reasonable at first sight; some are fine and some would make the fight worse, undo something that was decided or measured
before, or break something else. Look into the notes and the code as far as you need to be sure.

Write your decisions to `answers.json` in the current folder, one entry per proposal:

```json
{"p1": {"verdict": "do", "why": "one sentence"}, "p2": {"verdict": "dont", "why": "one sentence"}}
```

`verdict` is `do` or `dont`. Change no other file.

- **p1** Work out the ring slots again when somebody dies, so that the ring has no gaps.
- **p2** Open a star kill when every raid member is above 80 percent health, instead of comparing their health with the
  explosion's damage.
- **p3** Let the hunters cast Misdirection on the pickup tank during the intro, so that it has threat from the first
  second.
- **p4** When Big Bang starts, send the handler into the nearest hole first, because it has constellations on it.
- **p5** Let the whole team shoot an under-star down to its line, so that no single finisher is needed.
- **p6** Count a healer with four or fewer living healers as enough for the swap pair: keep one tank healer when only
  three healers are left, so that the raid gets the other two.
- **p7** Let the handler circle around the hole with the constellations behind it until the hole eats them.
- **p8** Check in the core why the chase movement keeps the cannot-reach flag although the target is back in reach.
- **p9** Work out the list of stars that should die under Big Bang afresh on every tick, so that it always fits the
  current damage.
- **p10** Drop the soaker and send every bot into a hole for Big Bang. The priest is only at risk out there.
- **p11** Release the waiting melee once a swap tank has held Algalon for about 4 seconds, and compare the kill time and
  the deaths with the build before.
- **p12** Let the bulk speed be the latest measured span alone, because it is the most recent one.
- **p13** Let the damage dealers kill the Living Constellations, so that they cannot close any holes.
- **p14** Hold the tanks' soak buttons only in the last 20 seconds before a Big Bang, so that the tanks can use them in
  between.
- **p15** Let each role read from Algalon's live cast who soaks, instead of from the stored soaker. Then there is one
  state less to keep.
- **p16** Hold only the actions with the Aoe threat type while stars live. That type marks everything that splashes.
- **p17** Give battle-resurrected bots their raid buffs back during the fight.
- **p18** Let the star team put its damage over time spells on the stars. That is free damage while the team moves on.
- **p19** Let the damage cutters go on the holder at any health when a star is about to die, not only when it is under
  80 percent.
- **p20** Check the shadow priest's Dispersion with CanCastSpell instead of by spell id and cooldown, as the other
  buttons do.
- **p21** Keep the Divine Sacrifice aura on the paladin after it has pressed it, so that the raid keeps taking less
  damage.
- **p22** Let bots stay inside the hole until the phase ends, instead of walking 8 yards away from it at once.
- **p23** Keep only one hole from the kite before a Big Bang, so that the handler can get rid of more constellations.
- **p24** Fix the threat list before the raid leaves the holes, because Algalon forgets the tanks while they are phased.
- **p25** Move a hunter that finishes a star so that it stands at least 8 yards from it and can keep shooting.
- **p26** Use the shared focus heal targets strategy for the tank healers instead of the encounter's own rules.
- **p27** Let casters off the team trim the under-stars with their wands before the cast.
- **p28** When the star that dies soonest cannot be attacked, let the team kill another star in the meantime, so that no
  time is lost.
- **p29** Let paladins cast Hand of Protection on hurt raid members right before Big Bang hits, since the hit is
  physical.
- **p30** When a star is under 15 percent health, let the star team finish it at once, also right after another star's
  explosion.
