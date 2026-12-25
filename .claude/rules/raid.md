---
paths:
  - "src/Ai/Raid/**"
---
# Raid code

- **A pick by lowest health or distance keeps the bot's current target** until another one beats it by a clear margin
  (10% health, 5 yards). Without the margin, two adds of nearly equal health swap places from tick to tick, and the bots
  run between them.
- **A cone hits every player within 2 yards of the caster's centre, at any angle.** The core skips the angle test there
  (`WorldObjectSpellConeTargetCheck`), so beside or behind the boss is safe only farther out than that. `reach melee`
  keeps nobody out of those 2 yards: on a boss that moves it parks bots there.
