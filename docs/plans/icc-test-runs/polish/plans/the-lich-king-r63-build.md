# The Lich King round 63: heals over time before each Infest

Scenario `icc-lich-king`, 25 heroic first, one code path for every size and difficulty. The tactic is the user's (decision 467 in
`docs/plans/icc-test-runs/icc-test-runs.PLAN.md`): build it as written.

**Read first:** `docs/raids/icecrown-citadel/the-lich-king.md` § Infest and § Healers; `src/Ai/Raid/ICC/LichKing/Jobs/LichKingInfest.cpp` (`ShieldWindow`,
`GetLkInfestShieldTarget`) and `LichKingHealers.cpp` (`GetLkSplitHealTarget`, `AssignHealers`). Where your own reading of the code or the traces contradicts
this plan, yours wins, and the report says so.

**The change, while `lk.infest` is `1`:**

1. A druid healer puts Rejuvenation and a holy or discipline priest puts Renew on members who have neither a shield nor a heal over time that still runs
   when the Infest lands; a shaman uses Riptide the same way whenever it is ready. One spell a member, so two healers never pick the same one: share the
   members out between the healers in reach.
2. Order of the members: first those a priest cannot shield before the landing (Weakened Soul lasts past it and no absorb is up), then those last in the
   shields' own order, which is the highest health points, since the priests start from the lowest.
3. Wild Growth, Circle of Healing and Chain Heal wait in the last seconds before the landing, so that they are ready right after it. Not while a member in
   reach is under half health.
4. The priest's shield still comes first: Renew fills the time while Power Word: Shield cools down. The holy priest wands 3.4 times in this window today.

**Limits:**

- Healers with the role `Tanks`, healers named in `healsAhead` and the healers of a Harvest Soul's victim take no part, except where the raid has no other
  healer (10-man): then only while every tank in reach is above `AlmostFullHealth`.
- An Infested member still under half health comes before any new heal over time, and so does every spike answer and save.
- A healer under 25% mana takes no part (lane may tune). Late in phase two healers stand at 4 to 52% mana, and one Rejuvenation or Renew costs about a sixth
  of base mana, so print the casts and the mana before and after.
- A healer on a walk that a mechanic asked for keeps walking: all three spells are instant, so none may stop a walk.
- Members carried by a Val'kyr are hit too: they count while they are in reach and sight.
- His strategy alone (442): the druid's `blanketing` strategy and the class healing code stay as they are. Nothing is gated on difficulty (30). No talent
  changes (439). A real player counts as a member who may get a heal, never as a healer to rely on.

**What was measured** (window 257, 30 pulls at 25 heroic, rounds 60 and 61, no tanks, 12 or more alive; scripts and data in
`C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window259/hot/`: `hot.py` collects, `sum.py` and
`pre.py` print, `h257.pk` holds the hits):

| Cover when the Infest lands | Hits | Dead | Infest up, median |
|---|---|---|---|
| shield | 8,346 | 0.46% | 1.0 s |
| no shield, Rejuvenation | 1,230 | 0.24% | 2.0 s |
| no shield, any heal over time | 2,191 | 0.87% | 2.0 s |
| neither | 3,392 | 2.39% (3.69% after 5:00) | 3.0 s |

81 of the 138 dead had neither. An Infest finds 8 members without a shield, 5 of them with nothing. In the 8 s before it the druid casts Rejuvenation 1.6
times, Nourish 1.5, Wild Growth 0.9; the holy priest Renew 0.9; the shaman Riptide 0.8, Chain Heal 1.2. The hit takes a median 30% of maximum health. This
is a correlation: who had a heal over time may also have stood closer to the healers.

**Reader:** `the_lich_king.py --window` prints, for all Infests and for those with 12 or more alive: members with a shield, with a heal over time only, with
neither, and the deaths and the median time Infest stays up in each group; the preparing casts an Infest by spell; healer mana at the first Quake, at each
Val'kyr wave and at the end of phase two; whether Wild Growth, Circle of Healing and Chain Heal land within 2 s after the hit. Take the counts over from
`hot.py` rather than write them again. The figures above are the baseline: print the reader's own for the same 30 pulls once and say where they differ.

**Aims for the next window** (yours may be tighter, never looser), 30 pulls at 25 heroic:

- members with neither: 5 an Infest → 1.5 or fewer;
- Infest deaths in phase two with 12 or more alive: 96 → 60 or fewer;
- Out: those deaths stay above 85, or tank deaths before 6:15 rise by more than 4 in 30 pulls, or healer mana at the end of phase two falls by more than 10
  points against the baseline.
