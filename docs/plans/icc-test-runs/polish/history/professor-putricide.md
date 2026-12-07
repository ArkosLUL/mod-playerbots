# Polish history: Professor Putricide

Older rounds of [the polish log](../professor-putricide.md), oldest first.

## Round 1 (build `71cd04ca2`)

**Read:** both window reports (25n job 3, 25h job 4) and all six traces:
iccn1 A `631_3_professor-putricide_1796636680`, iccn2 B `631_4_…_1796636688`,
iccn3 C `631_11_…_1796590507`, icch1 A `631_22_…_1796591696`, icch2 B
`631_1_…_1796636672`, icch3 C `631_2_…_1796636666`.

**Deaths by the blow:**

- 25N A 2:55: Eruption 13, Expunged Gas 8, Transformation 8, melee 2.
- 25N B 7:08: melee 20, Eruption 7, one each Expunged, Transformation,
  Adhesive, Bloat.
- 25N C 6:08: melee 14, Eruption 10, Transformation 4, Slime 2, Goo 1.
- 25H A 2:38: Expunged Gas 11, Transformation 8, Eruption 8, melee 2.
- 25H B 2:23: Eruption 13, Transformation 9, Bloat 4, melee 2, Plague 1.
- 25H C 2:10: Expunged Gas 10, Eruption 7, Transformation 6, Bloat 5.

**Picked: Ooze Eruption, the stack arriving late.** A stack walk is a
combat walk; the stand's walk back books the same priority, and
`IsWaitingForLastMove` refuses an equal priority until the booking lapses.
`IccPutricideWalkAction::WalkTo` (`PutricideActions.cpp:62-85`) lowered a
booking only for the bot's own walk spot, so a stacker coming off its slot
waited. `--walks` over the six: 448 of 476 refused stack walks held 1-3 s,
almost all behind the stand. 25N A, victim Icnbap at 0:48.0: 13 walking, 13
held up. 25H C, Ichdar at 0:50.2: 12 walking, 11 held up; healer Ichdac's
stack moves were `r=wait`, `hpr` combat, from `hms` 2711 at 0:50.35 until
0:53.07, the eruption at 0:54.28.

**Fix:** `WalkTo` takes `takeOver`; with it, a booking of the walk's own
priority is lowered a step for the call and restored if the move fails.
Kite, plague and stack pass it (`PutricideActions.cpp:199, 224, 240`);
stand, dodge and abomination don't.

**Second, independent and small: the spit.** `PutricideAbomination.cpp:199-210`
spat on the first unslowed cloud in range. 25N A spat at 1:17.59 on a cloud
0.1 s old with no victim; the transition's Tear Gas landed at 1:18.31 and
held it, so Icnbal's bloat began at 1:37.34 unslowed, and Expunged Gas at 1:46.29 caught Icnbal at 6 stacks,
24 hit, 8 died. 25H C spat at 1:17.85 on no victim and at 1:39.38 on a
chase at 2 stacks. Fix: a cloud qualifies only with a victim above 2 stacks
(`CloudRepicking` false) and without Tear Gas 71618
(`SPELL_PP_TEAR_GAS_CREATURE`, `PutricideCommon.h`).

**Reader:** `--bursts` (the `--summary`) lists each eruption and Expunged Gas
with hits, deaths, damage range, victim and stacks; `--walks` counts refused
encounter walks by the walk holding them and stackers held up per victim;
`--abom` lists each spit cast with its cloud's chase. 26 tests pass.

**Next window should show:** `--walks` stack walks "held up" near 0 and few
stack, plague or kite rows held by the stand; `--bursts` more sharers per
eruption and fewer deaths from them in P1-P2; `--abom` every cloud spit
"chasing … at" 3 or more stacks, none "no victim"; on 25N no Expunged Gas
above 3 stacks on the first P2 kite.

**Previous verdict:** none, first round.
