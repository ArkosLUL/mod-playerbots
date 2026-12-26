# Sindragosa round 44: one tomb pair a bot, and no backing off once the tombs are let go

All modes (the user's feedback of 2026-12-26 on a 25H recording, plan decision 451). Two changes, each able to come out alone.

**Measured on window 241's 30 25H pulls** (`7bb049ffc`, 60 air phases, six tombs in three pairs each; scripts `hop.py`,
`hopsum.py`, `stay.py`, `perbomb.py` in `C:/Users/boss2/AppData/Local/Temp/claude/4e3815b0e3fef148/fd2ca691-4a3e-4009-ba39-dc5273ee9f0c/scratchpad/window241/sinfb/`, run
`python -X utf8 -I hop.py <window report> <out.pkl>`, then the others on the .pkl):
- From the tombs' landing to the 4th blast (23.2 s) a damage dealer walks 6.1 s and 38 yd. 581 of 825 change pair at least
  once, 180 twice or more: 46% of the melee's and 41% of the ranged's next-bomb hides are at another pair.
- Such a change is a 1.8 s (melee) or 2.4 s (ranged) walk, staying at the pair 0.3 to 0.7 s. Damage from marker to blast,
  changed against stayed: melee 65k/82k at bomb 2, 49k/62k at 3, 41k/44k at 4; ranged 41k/62k, 31k/58k, 28k/32k. About
  214k an air phase, 7% of what brings six tombs to 10%.
- The tombs still make it: 302 of 360 at 12.5% or less before the 4th blast, by a median 0.9 s; median health at blasts 1 to 4
  91, 61, 26, 11%. After it a tomb goes in a median 1.5 s, the last of six in 2.0 s, and the ground starts 5.4 s after it.
- Damage lands on the own tomb, its partner, another pair: melee 55/14/31%, ranged 27/22/51%. So the ranged need no walk to
  spread their damage, only another target.
- Staying at the first pair, with the ranged free to choose their target, brings all three pairs to 10% in 52 of 60 phases
  (rates as recorded); the 8 short are short because the first pick is uneven: the emptiest pair gets 1.4 melee and tanks,
  the fullest 3.9.

## 1. One pair for all four bombs

`UpdateBombHide` (`Jobs/SindragosaWalks.cpp`) picks a hide anew at every marker by tomb health a taker (`share`,
`BOMB_HIDE_KEEP`). Instead:
- **Bomb 1** deals the pairs: melee and tanks even over the pairs, by what they deal if a cheap measure exists, else by count;
  ranged fill the rest; healers the pair that keeps their duty's targets in reach. Among equals the shortest walk. Beaconed
  bots are not dealt, and a pair without a hide in time is not dealt either.
- **Bombs 2 to 4** hide behind a tomb of the bot's own pair, whichever covers from this marker with the shortest walk (a tomb
  within 3 yd of the marker still doesn't count, the 1 s margin stays).
- **It leaves its pair** only when the pair gives no hide in time, or, melee only, when both its tombs are at their floor and
  another pair's are not: then once, to the pair with the most health left a melee, with the next marker's walk.
- The ranged go on shooting whichever tomb `AirTombPick` gives them, in any pair.
This changes decision 142's "bomb hides over every held tomb" from a new deal at each bomb to one deal: say so in the boss doc
(§ Beacons, splash and bombs). Replay the rule on the 30 pulls before you build it and put the result beside the figures above.

## 2. After the 4th blast nobody backs off a tomb

`airHold` in `UpdateWalks` ends with `st.released`, so the class rows "enemy too close for spell" (`flee`) and "enemy too
close for auto shot" (`disengage`, `flee`) fire on the tomb a ranged bot stands 3.5 yd behind. 143 of 443 ranged stays (40 of
45 shadow priests, 62 of 146 warlocks, 24 of 82 hunters with Disengage) and 130 of 224 healer stays did, 8.6 yd each, and the
ranged dealt 16.9k in the next 2.5 s against 27.9k for those who stayed.
- Ranged and healers keep their place, no `flee`, Disengage or Blink, until the last air tomb is gone. Melee and tanks move as
  now (melee to the next tomb, the tank to T).
- Until then the hold may not stop a cast. Check that nothing else keyed on `owned` or `airHold` waits longer by it.
- **A hunter's release pick** (`AirTombPick`, `released`) skips a tomb inside the shooting minimum while one outside it stands
  in sight. The recorded hunter (trace `631_115_sindragosa_1798315399`, bot `Icijaj`, 306.6 to 308.1 s) was given tombs 920
  and 923, 3.5 and 3.1 yd off, stood 1.5 s without a shot and disengaged, while 918, 921 and 922 stood 16 to 18 yd off. Look
  whether the same holds for its picks before the 4th blast (`hide`, `tomb`, `lead`).
- The warlock of the same trace: `Icijak`, `flee` at 307.1 to 308.1 s, 3.5 yd from tomb 922.

## Must stay

Tombs held at 10% until the 4th blast (356, 359), the triangle of pairs (336), beacon places, tank places, leaps only from Icy
Grip and toward the dodge place (367, 382), no healing from inside a block (358).

## The reader

`sindragosa.py` prints these figures in `--air` and pools them in `--window`: walk seconds and pair changes a damage dealer,
tombs at 12.5% before the 4th blast, the last tomb's time after it, class backing off between the 4th blast and the last tomb.

## Aims (25H and 25N, 30 pulls each)

Window 241b's 30 more 25H pulls on the same build give the same figures but for the two named.

| figure | window 241, 25H | aim | take the change out if |
|---|---|---|---|
| pair changes a damage dealer an air phase | 0.94 | 0.2 or fewer | - |
| walk, tombs' landing to the 4th blast | 6.1 s | 4.5 s or less | - |
| tombs at 12.5% before the 4th blast | 302 of 360 (241b: 278 of 359) | 320 of 360 | under 260 (1) |
| tombs broken early, deaths to Frost Bomb | measure them first | no more | more than half as many again (1) |
| ranged and healers backing off after it | 273 of 667 | 0 | - |
| last of six tombs gone after it | 2.0 s (241b: 2.1) | 1.7 s or less | over 2.4 s (2) |

The log's State still lacks round 43's verdict: window 241 met every aim of it and it all stays (decision 448); the figures are
in `docs/plans/icc-test-runs/icc-test-runs.PLAN.md` § window 241 and decision 448. Write it with this round.
