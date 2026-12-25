# Raid positions

- **A cone hits every player within 2 yards of the caster's centre, at any angle.** The core skips the angle test there
  (`WorldObjectSpellConeTargetCheck`), so beside or behind the boss is safe only farther out than that. `reach melee` keeps
  nobody out of those 2 yards: on a boss that moves it parks bots there.
