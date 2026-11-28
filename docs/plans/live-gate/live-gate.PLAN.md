# Live-only encounter gate: open items

`BossStateGate` now opens a definition only while its boss is `IN_PROGRESS`. Items that must run
outside the fight opt in with `e.BetweenPulls(where, define)`, and per-instance wipe resets run in
`e.OnFightEnd`. The rules live in [docs/raids/README.md](../../raids/README.md) ("Encounter
definitions"). Code: `ba5d5a178` (framework), `70379252c` (Ulduar, ICC and Thaddius items), and the
commit after it (default gate switched to fight-only, docs).

This answers an upstream maintainer's review of the framework draft PR #2876: the old default kept
every unkilled boss open on all trash, which gave back what upstream's Gruul gating (#2751) had saved.

## Open

1. **In-game check, on the user's go only.** Worldserver rebuild (`worldserver-rebuild` memory), then
   raid test windows. Ulduar: Flame Leviathan, XT-002, Iron Assembly, Hodir, Freya, Thorim, Mimiron,
   Vezax, Algalon. ICC: Gunship, Deathwhisper trash, Festergut, Rotface, Svalna, Valithria,
   Sindragosa, the Lich King, the Blood-Queen. Naxx: Thaddius. In the traces, confirm:
   - staging still happens before the pull: Algalon's formation, Thaddius's split, cannons manned,
     Sindragosa's fly-in and the Lich King's intro stands, FL boarding;
   - resistance auras are up before the pull;
   - state resets after a forced wipe (Thorim, the Blood-Queen, Iron Assembly);
   - no boss item fires on trash away from its boss.
2. **The number for the maintainer.** pmon before/after on a trash segment; the recorder needs the
   user's explicit go.
3. **Port to the PR branches, on the user's word.** #2876 takes `ba5d5a178`'s framework part and the
   default-gate switch; #2877 (EoE) needs `MalygosGate`'s third member; #2986 (Ulduar) is due for a
   full re-export anyway; #3064 (ToC) needs `ToCGate`'s and `ToCRaidWideGate`'s third member. Any PR
   text waits for the user's go-ahead on its wording.

## Behaviour changes to watch in item 1

- Festergut's and Rotface's gates open on the boss in combat, so their live-only multipliers (brake,
  ooze splash, self cure) start at the pull instead of about 7 s in.
- Algalon's fight-end reset also releases the pet splash hold after a kill.
- Thorim's `resetDone` now clears only while Thorim is in combat, not while he is only damaged.
- Wide `where` radii: Auriaya's 263 yd reaches Hodir's room and Kologarn's hall, Thorim's 200 yd
  includes Hodir's room. The triggers' own range checks keep them inert there; tighten if pmon shows
  a cost.
- Deathwhisper's Dark Reckoning dodge runs within 70 yd of her spawn between pulls, which covers
  both Deathspeaker High Priests (about 47 yd out).
