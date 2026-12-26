# Mimiron: older rounds

Rounds 1-43: `git show 0d6a8c262^:docs/plans/raid-test-runs/polish/history/mimiron.md`.

## Round 44 (base 9c5770c57)

**Data.** `w198-mimiron.md`, `w199-mimiron.md` and their 60 traces (`603_*_mimiron_17977*.ndjson`), all read by script,
1197 and 1213 also singly. Only proposal 11 was built.

**Verdict on r43: held.** Per `--mines`, 90 pulls before it against these 60: ranged standing hits clear of the band 40 → 2,
melee P4 77 → 22 and P1 111 → 6, P4 standing mine kills 13 → 2, P4 mine deaths 46 → 23 (0.51 → 0.38 a pull).

**The study's figures, checked.**

- Hold: 95 of 119 P2 deaths fall 50-80 s in (1.6 a pull); Divine Sacrifice in P2 in 22 of 60 pulls, 25 casts at 50-84 s,
  9 pulls within 17 s of the beams; Hand Pulse 0.69 a kill; no caster died within 15 s.
- **Wrong: "nothing is given up" in P4.** 34 of 59 pulls that reached P4 spent one before its first beams ended. The job
  now keeps it for the slots. Deaths in that stretch: 15 in those 34 pulls, 5 in the other 25, so the early casts did
  not prevent much, but it is the cost to watch.
- The transfer didn't endanger the caster: it moved at most 3.2k a cast, nothing in 83 of 95. After 8 casts he fell under
  30% (`603_1197` 69 → 13, `603_1213` 58 → 8), to direct Hand Pulse, Heat Wave and Rapid Burst hits, the transfer long
  off. The class path cancels it 100-550 ms later, once after 10 s; `FinishRaidCover` does within 1 ms in all 97
  Blood-Queen casts checked, also when Divine Guardian's rows follow only 60-400 ms later.
- A phase 1 class cast was still on cooldown as P2's beams ended in 7 of 305 pulls (`603_172`, `603_200` of these 60).
  Of 52 handover casts after P2 and P3, one, in H3, was still on cooldown for P4's.

**Why not +6 s.** Raid damage in P2 per 6 s, from the beams' end: 323k from −0.5 s, 133k from +6, 339k from +12. P2
deaths peak at +12 to +18 s (43), and raid health goes 98 → 75 → 81 → 66% at 0, +6, +12, +18. A cast at −0.5 reaches 90%
of the raid, at +12 about half: the bomb escape has spread it.

**The fix** (Mimiron files only; `Jobs/MimironRaidCover.cpp`, node `mimiron raid cover trigger` at `ACTION_EMERGENCY + 8`,
over critical heals). Rules in the raid doc, § Phase 2 is a healing race.

| Slot, from the beams' end | Phase 2 | Phase 4 |
|---|---|---|
| 1 | −0.7 s, closes +3.4 | +0.5 s, closes +6.5 |
| 2 | +11.7 s, closes +16.2 | +6.5 s, closes +13 |

A slot closes unused if nobody can cast. With one paladin the first slot takes his cast; if he is under 50% health then,
the second is still open to him. The class node is held from the pull on, all but the rest of P2 and P4 after the last
slot. That gives up its rare phase 1 cast (13 in 305 pulls); a handover cast would find it on cooldown anyway. The
low-health hold stays for Divine Hymn and Power Infusion, and for Divine Sacrifice after P2's last slot.

**Next window should show** (`--sacrifice`; baseline is class casts only):

| Measure | Baseline | Wanted | Back out |
|---|---|---|---|
| Pulls with a job cast 43-49 s into P2 | 0 | 8 of 10 | |
| Dead 50-80 s into P2, a pull | 1.6 | under 0.8 | |
| Caster dead within 15 s | 0 in 95 | 0 | any two in 60 pulls: raise the 50% floor to 70 |
| Damage transfer off the caster | 0.1-0.6 s, once 10 s | 0.0 s on every job cast | |
| Second P2 cast: bots with Divine Guardian | none | half the living | under a third: back to +6 s |
| Hand Pulse deaths in P4, a kill | 0.69 | not above 0.7 | above 0.7: P4 slots off |
| Dead in P4 before its first beams end | 20 in 59 | not above 20 | above 30 in 60: P4 hold off, slots stay |

**Question for the user.** On design A the holy paladin takes P4's first cast, and 6 s later his spell is on cooldown, so
the main tank, who holds the MK II, takes the second. "Never by the tank holding a boss when another paladin has it" is
read as "has it ready". Is that right, or should A use one cast in P4? *Recommended:* keep two. Until now A's main tank
cast it in P4 in 15 of 20 pulls without dying within 15 s, and now the damage transfer comes off at once.

**Shared code:** none changed; `RaidDefensive.cpp` is only called.

## Round 45 (window 213 on `d7cf9fb65`, 30 valid pulls)

**Verdict on round 44.** 26 kills of 30 (52 of 60 before), A 9, B 8, C 9 of 10, clean 22, report median 9:07 (9:04), 203
deaths (417 in 60). `--sacrifice`:

| Measure | Now | Before | Line |
|---|---|---|---|
| P2 job cast, after the phase starts | 44.1 s, 30 of 30 pulls | none | 8 of 10: met |
| Dead 50-80 s into P2, a pull | 0.8 | 1.8 (window 199) | under 0.8: at it |
| Caster dead within 15 s | 0 in 77 job casts | 0 | held |
| Second P2 cast: bots covered | 56% (10 casts, A) | none | over a third: held |
| Hand Pulse deaths in P4, a kill | 1.31 | 0.59-0.69 | over 0.7: **back out the P4 slots** |
| Dead in P4 before its first beams end | 15 in 30 | 20 in 59 | 30 in 60: at it |

Three kills carry 24 of the 34 (7, 8 and 9 dead). In `603_139` 7 were dead before the first beams ended, with the spell
kept for the slots; in `603_140` and `603_149` they fell within 15 s of the beams, under Divine Guardian. A pull, Hand
Pulse killed 2.8 as before.

**Done by it:** P4's slots, its caster rule for the tanks holding parts and its hold are out (`MimironRaidCover.cpp`); the
class node casts freely in P4, as before round 44. P2 is unchanged.

**Next window should show:** P2 as now, Hand Pulse back at 0.7 a kill or fewer.
