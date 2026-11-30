# Polish history: Algalon the Observer

## Round 1 (2026-11-22, build 61011f323, DC 5443dbc)

**Data.** Window 7, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head
61011f323 --pulls 10`); window 6's one pull (`603_2_algalon-the-observer_1795299361`, uld1 roster,
wipe 4:31 at 55%) read for comparison only.

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-104356-42` | `603_42_…_1795344339` | wipe 4:05, Ascend 3:58.7, boss 59% | 32: star explosion 12, Algalon loose 8, Constellation Barrage 4, Black Hole DoT 4, Algalon on tank 2, Cosmic Smash 1, Dark Matter in Big Bang 1 |
| uld2 | `tr-20261122-104717-43` | `603_43_…_1795344541` | wipe 3:54, Ascend 3:47.7, boss 64% | 32: star explosion 15, loose 5, on tank 3, Cosmic Smash 3, Barrage 2, Dark Matter in Big Bang 2, Black Hole DoT 1, Dark Matter stray 1 |
| uld3 | `tr-20261122-103352-39` | `603_39_…_1795343736` | wipe 4:26, Ascend 4:20.4, boss 53% | 33: star explosion 14, loose 11, on tank 4, Barrage 3, Cosmic Smash 1 |

Bots who died twice (soulstone, Reincarnation) count twice. No DC veto row inside a pull. What started
each wipe:

- uld1: two stars 1.8 s apart at Big Bang 2's cast start (3:24.9 killed, 3:26.7 drained), 11 dead
  with 3 healers; both swap tanks died 3:41 and 3:45, then he was loose.
- uld2: the holder died at 3:08.7 (126k taken in 6 s, both tank healers alive 18.6 yd off), the
  partner took him at 4 stacks and the 5th phased it, the bear handler died at 3:15; then two stars 3.0
  s apart at the cast start (3:23.7 drained, 3:26.7 killed), 10 dead.
- uld3: the holder died at 2:10.7 (103k in 6 s, no cutter), the bear at 2:37.1 (70k in 1.6 s; its
  second tank healer 52 yd off on a meteor dodge); one tank left, 5th stack at 3:57.4, loose 10 s, and a
  deadline kill at 4:03.7 went off on 16 under the line (11 dead).
- window 6: the holder died at 2:24 (143k in 6 s), four more tank deaths 3:40-4:03, loose 23 s.

**Stop rules.** Not polished (three wipes). First round.

**Picked: a paced star kill kept into another star's death at Big Bang 2** (21 of the 41 star
explosion deaths, uld1's wipe trigger). Bug.

- uld1: at 3:02.5 the team opened star 1653 at 81% (`starwindow open`). At 3:03.8 the under-star 1655
  was released early at 25% (`underdrop early`) and from 3:04.7 drained 1 %/s to its death at 3:26.7,
  0.1 s before the cast. The team kept 1653 for 22 s at 3.5 %/s (planned 5.5-9) and killed it at 3:24.9.
- uld2: at 2:57.0 the team opened 1642 at 86% as a deadline kill while 1606 drained unattended to its
  planned death at 3:23.7 ("1606 26% 25s"). The kill ran 2.9 %/s and landed at 3:26.7, 0.2 s into the
  cast and 3.0 s after 1606.
- Cause, `StarWindow` keep-or-drop (`UldEncounter_Algalon.cpp`, the `focus && !focus->under` block): a
  kill continues if its finish is clear or if dropping wouldn't help, and the dropped star was modelled
  dying anywhere from `StarDeathAt(min(slope, 5 %/s))` to the drain. For a kill slower than 5 %/s that
  span starts at the kill's own finish, so whenever the finish collided the dropped span collided too
  and the kill was always kept. The due star it collided with (1655, 1606) was never reached.
- A dropped star only carries its slope while casts in flight and DoTs land: 1655 left at ~37% lost
  ~15% in 2.2 s, then drained 1 %/s; the doc's own figure is 22% in 3.8 s.
- Replaying the rule on both traces (per second, 4 s slope, blackouts from the `starplan` notes): the
  old rule kept every tick; the new one drops 1653 from 3:06 (72%) and 1642 from 3:05-3:07 (68-70%),
  when their finish first meets the other star's death. Both drop spans then sit near a meteor
  blackout, which is why meteors are ignored for a kill that itself lands on an explosion or Big Bang.

**Fix** (Algalon files only): `DroppedDeathMs`, a dropped star keeps its slope (capped 5 %/s) for
`ULDUAR_ALGALON_STAR_DROP_CARRY_MS` 4 s, then drains; the keep test uses it as the dropped span's early
end, and `StarCollision` gets a `meteors` flag so a kill colliding with another death or Big Bang
drops when the dropped span only meets a meteor. Unchanged: a star with no more than 4 s of its slope
left (20% at most) still reads as dying within the carry, so low stars keep as before; 10 and 25-man
share it.

**Not picked.**

- Tank deaths (9, plus 24 loose deaths after them): the holder took 66-161k in the last 6 s, 40-88k in
  the last 2 s, with every healer alive and unphased in 9 of 14 tank deaths (window 6 included). A
  healing and gear limit, not a strategy bug (Q2).
- Paced kills run 2.2-5.0 %/s against the 5.5-9 %/s the planner assumes, so planned finishes slide;
  the slow end could follow the measured speed. Left for a later round, after this fix is judged.

**Damage (no deaths needed to wipe).** Before anyone died (uld1 to 2:16, uld3 to 2:01) Algalon lost
0.22-0.25 %/s; at that rate phase 1 alone takes 320-365 s of the 360 s enrage, so no kill is possible
at this gear even deathless. The uld3 roster dealt ~160k raid DPS on XT-002 and ~108k here before its
first death. The two DPS death knights per pool did 2.1-3.4k against 5-7k for the other melee, and
about half the other melee on XT-002 too (a shared class issue). Melee spent 21-95% of the 15 s before
each cast on `algalon.spot=nearhole`, 22 yd off a hole, not on him.

**Questions for the user.**

- Q1: Algalon's enrage is out of reach at ilvl 226 even with no deaths (above). Gear the Algalon pulls
  higher (pools regeared to ~239 for its window, or a fourth uld pool), or keep 226 and accept that
  rounds judge mechanics only and the stop rule can't be met? Recommendation: regear to ~239 for
  Algalon's pulls; it also eases the tank deaths (Q2).
- Q2: tanks die to his burst with their healers on them. A 5th healer at 25 (DC comp, as Iron Assembly
  got) costs a DPS the enrage can't spare. Recommendation: no 5th healer now; revisit after Q1.
- Q3 (shared code, another lane): DPS death knights run at about half the other melee on every boss
  read. Recommendation: a separate lane on the DK rotation.

**Next window should show** (`algalon.py --stars`, `--verdict`): no paced kill (`killed`, window
`open` or `deadline`) dying within 8 s of another star's death or in a Big Bang cast's first second
(window 7: uld1 3:24.9/3:26.7, uld2 3:23.7/3:26.7); star explosion deaths around Big Bang 2 near zero
(window 7: 11 and 10). Watch that a dropped star is not reopened and dropped again (`--stars` "over
one switch per star"), and that one left at 40-70% is later killed by a deadline rather than drained
into a meteor. A drop runs on into the due pass, whose no-clear fallback can take the same star back as
`deadline` when the due star it collided with has no clear finish yet (uld1 at 3:06: 1655 still inside
the 3:05.5 meteor's blackout): a `deadline` on the kill's own star right after its `open`, with the other
star going off within 8 s, means the drop changed nothing.

## Round 2 (2026-11-22, build 1b45df985 with round 1, DC 2ce3824)

**Data.** Window 9, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head
1b45df985 --pulls 10`). Window 7's three traces and window 6's `603_2` reread for the Big Bang
aftermath only. Roster death knights still had ~25 of 71 talent points.

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-140312-21` | `603_21_…_1795356295` | wipe 4:09, Ascend 4:06.3, boss 58% | 33: loose 17, star explosion 5, Constellation Barrage 5, on tank 3, Cosmic Smash 2, Black Hole DoT 1 |
| uld2 | `tr-20261122-140633-22` | `603_22_…_1795356498` | wipe 5:48, Ascend 5:45.2, boss 40% | 32: loose 16, star explosion 5, Cosmic Smash 4, Barrage 4, on tank 2, Black Hole DoT 1 |
| uld3 | `tr-20261122-141741-26` | `603_26_…_1795357166` | wipe 4:02, Ascend 3:59.0, boss 56% | 33: star explosion 16, loose 9, on tank 4, Barrage 2, Cosmic Smash 1, Black Hole DoT 1 |

What started each wipe:

- uld1: three explosions 10-11 s apart before Big Bang 1: the shelter kill (1:30.6), under-star 1584
  taken `urgent` at 0% after a stray hole ate the only hole (1:41.4), under-star 1585 drained (1:51.3,
  raid min 35%, 3 dead, 2 of them healers). Both had been over-cut: the bulk took 1584 from 38.8% to
  20% in 7 s with 5.5% splash (Explosive Shot, Haunt), and both were released `early`. The holder died at
  2:07.2 (40 k in 6 s, 9 k healed), the next at 2:15.8; the last tank ate the 5th stack at 3:26.1.
- uld2: in Big Bang 2's hide the tank Uldyaa walked 37.7 yd to its hole across a meteor and died to it
  (3:30.6); the other two died to swings at 4:49.9 (152 k in 6 s, 126 k healed) and 4:53.6 (the partner,
  3.7 s after taking him), both tank healers alive, then loose; Big Bang 3's under-star went off 0.3 s early on 7 runners (4 dead).
- uld3: the holder died at 2:26.5 (116 k in 6 s, 80 k healed). Uldzaa left Big Bang 2's void at ~37% and
  one swing killed it (3:37.6). A `deadline` kill opened at 3:34.8 landed 3:43.7, 9.2 s after the hit, on
  14 under the line (raid min 28%): 12 dead, and both remaining tanks took 8.6 k and 15.7 k from it and
  died to swings within 4.2 s.

**Stop rules.** Not polished (three wipes; a kill isn't expected on 226 rosters, user 2026-11-22). The
failure picked below is new.

**Verdict on round 1: held.** No `killed` star in window 9 died within 8 s of another star's death or
in a Big Bang cast's first second; every pair under 8 s was under-stars inside a cast. Star explosion
deaths 41 → 26, inside Big Bang 2's cast 11 and 10 → 1, 0, 0. Watch items: no `deadline` right after an
`open` on the same star. But uld2's 1636 was dropped and retaken 6 times from 3:06.8 to 3:20.5
(`deadline`/`prebang` alternating), reached the cast at 17% and was killed 5.3 s after the hit (1 dead):
a star not yet the focus is planned at 5.5-9 %/s, the focus at its own slope (~3.7 %/s), so each
retake lands clear on paper and on the Big Bang window once measured.

**Picked: a due kill landing in Big Bang's aftermath** (13 of window 9's 26 explosion deaths, uld3's
wipe trigger). Bug: the raid-health gate counts phased bots because "the gate opened 1.6 s after a hit
with the raid drained, 7 dead", and the blackout is meant to last "until the raid is back out of the
void", but the due branch opens "whatever the raid's health" and the blackout ends 3 s after the hit.

- The void's 62169 DoT leaves most of the raid under the line after every hit (scratch `raidhp.py`,
  8 traces, 18 hits). After Big Bang 1, raid near full strength: under the 21.5 k line median ~18 of 25
  at +0..+12 s, 14-22 at +14 s, back toward the usual 1-7 (median, 20+ alive, away from hits) by +18-20
  s; under 14 k (what a covered explosion lands) ≤ 3 by +16 s in every hit with no explosion inside it
  but uld1's (loose boss). Explosions within 15 s after a hit: 7 in 8 pulls, 20 dead; within 10 s, 4
  explosions, 18 dead, against about 1 per paced explosion elsewhere (round 1's collisions left out). The planned kills among them: uld3
  3:43.7 (+9.2 s, 12), uld2 3:39.9 (+5.3 s, 1), window 7 uld2 3:43.2 (+8.7 s, 4), `603_38` (uld1, before
  round 1) 3:45.4 (+11.2 s, 1).
- uld3 at 3:34.8 (`starplan`: `1640 31% 29s, 1639 48% 45s | smash+prebang -8..3 | smash 17..26 | smash
  42..51`): 1639's drain death sits in the 42..51 meteor blackout, and `SerialDue` (rank 2: 32 s + 15 s
  of blackouts ≥ 45 s) puts the serial line at 45 s, so 1640 (own death at +29 s, clear) is due too;
  its `FinishBand` 5.4..7.6 s clears the 3 s tail and the gap, so `StarWindow`'s due branch
  (`UldEncounter_Algalon.cpp`, the `if (!due.empty())` block) opened it with the raid drained.

**Fix** (Algalon files only): in the due branch, while anyone is under the explosion line
(`RaidAffordsExplosion` false) and within `ULDUAR_ALGALON_STAR_VOID_RECOVERY_MS` 16 s of the last hit, a
candidate whose finish band starts inside that span is blocked (`algalon.starwindow=recovery`) and is
never the no-clear fallback. A star's own drain death is not judged against the span, so it makes no
star due. Unchanged: open kills (already gated on raid health), the keep test, `urgent`, `SerialDue` and
the plan's blackouts. 10 and 25-man alike (62169 is not difficulty-mapped). Replayed on window 9 by
hand: only uld3's 3:34.8 kill changes (held until its finish clears 3:50.5; 1640 is then killed or
drains at 4:03.8, clear); uld2's 1636 is held too but drained 2 s after it would have died anyway; no
pull opened a kill in the 16 s after Big Bang 1.

**Not picked.**

- Loose deaths (42) follow the tank deaths (10): 3 to burst with healers alive (uld2 4:49.9, 4:53.6;
  uld3 2:26.5), 2 after a star killed healers (uld1), 1 to a meteor on the hide walk (uld2), 1 on the
  void exit (uld3 3:37.6), 2 after the 3:43.7 explosion (uld3), 1 alone at 5 stacks (uld1). The user's
  answer stands (no 5th healer).
- Under-stars over-cut before Big Bang 1 (uld1's chain): the bulk ran 1584 well past its band's top in
  7 s, with splash. Independent, not small; next candidate.
- The 1636 flip-flop above: paced kills ran 2.2-5.0 %/s in window 9 (median ~3.4) against the 5.5 %/s
  slow end. Letting the slow end follow the team's measured speed touches every keep, open and due
  decision, so not a small second fix; candidate after the over-cut.
- Death knights died to explosions with Anti-Magic Shell and Icebound Fortitude ready and unpressed
  (uld3 3:43.7 Uldzam, uld2 5:00.6 Uldyam; Uldyai with Anti-Magic Shell): 3 deaths, not traced yet.
- Damage: 0.24-0.27 %/s before the first death (window 7: 0.22-0.25).

**Questions for the user.** None.

**Next window should show** (`algalon.py --stars`, `--verdict`): no `killed` star explosion within 16 s
after a Big Bang hit (window 9: uld3 3:43.7 at +9.2 s, 12 dead; uld2 3:39.9 at +5.3 s); `recovery` in
the `algalon.starwindow` timeline after hits. Watch that the held kills don't bunch up: no two explosions
within 8 s, and no due star drained onto a meteor (`drained`, window `smash`), in the 16-45 s after a hit.

## Round 3 (2026-11-22, build 697052475 with round 2, DK rosters re-specced)

**Data.** Window 10, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head
697052475 --pulls 10`). All 13 Algalon traces on disk reread for the star explosions (scratch `explo.py`,
`carried.py`).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-174354-31` | `603_33_…_1795369536` | wipe 4:07, Ascend 3:59.9, boss 55% | 32: loose 10, star explosion 9, Constellation Barrage 7, on tank 5, Cosmic Smash 1 |
| uld2 | `tr-20261122-180659-34` | `603_36_…_1795370922` | wipe 5:43, Ascend 5:36.8, boss 44% | 31: loose 10, star explosion 9, Barrage 5, on tank 4, Cosmic Smash 2, Black Hole DoT 1 |
| uld3 | `tr-20261122-175236-32` | `603_34_…_1795370059` | wipe 7:27, phase 2 at 6:18.6 (20.1%), Berserk 6:25.8, boss 13% | 33: phase 1 4 (star explosion 3, Barrage 1); after Berserk 29 (loose 21, on tank 6, Big Bang 1, Unleashed Dark Matter 1) |

What started each wipe:

- uld1: a stray hole ate the only hole, so `urgent` killed 1584 with a meteor live (1:47.2, 2 dead); Barrage
  killed 2 ranged and a healer by 2:14; the holder died at 2:21.7 (81 k in 6 s, 52 k in 2 s), a healer to a
  deadline kill with 5 under the line (2:57.5); four tank deaths 3:18.7-3:40.3, then loose. A constellation
  ate the raid's only hole 0.9 s before Big Bang 2's hit (3:33.7), `urgent` put the ranged on 1641 at 23%,
  and the kill went off at 3:41.2, 6.6 s after the hit, on 14 under the line: 6 dead.
- uld2: 3 deaths before 4:09. A `deadline` kill opened at 4:13.5 on 1636 at 8.4% to beat a meteor; the team
  took it +0.2 %/s beyond the drain in 4.1 s and it went off with the marker live and 12 under (4:17.7, 4
  dead); tank deaths 4:24.5-5:12.3, then loose.
- uld3: 4 deaths in phase 1, three to `deadline` kills landing 5.5-7.8 s after a meteor impact with 9-12
  under. The raid reached phase 2 7.2 s before Berserk: 0.227 %/s on him over phase 1.

**Stop rules.** Not polished (three wipes; the stop rule is waived on 226 rosters). Rounds 2 and 3 both
target the aftermath, two rounds so far.

**Verdict on round 2: held.** No due kill went off inside the 16 s after a hit but uld2's 2:19.8 at +15.9
s, whose band started just past the span (1582 at 4%, 0.8 s from its drain death, 0 dead). `recovery`
shows in uld2 at 2:11.6, 3:40.1 and 5:05.3-5:07.9. Watch items: no two explosions within 8 s outside the
casts' under-stars; no due star drained onto a meteor in the 16-45 s after a hit. The aftermath still cost
6 (window 9: 13), through a path round 2 left open: uld1's 3:41.2 kill was taken by `urgent` in the cast
and kept after it as `open`.

**Picked: a kill carried from the Big Bang cast into its aftermath** (6 of window 10's 21 explosion
deaths, the largest single explosion). Bug: round 2's rule is that no kill lands in the void's aftermath
while anyone is under the line, but only the due branch checked it.

- uld1: `algalon.holes` 0 and `algalon.urgent` 1 at 3:33.690, focus 1641 (23%) from then to its death at
  3:41.241; `urgent` 0 at 3:34.734 and the window `open`. The hit was at 3:34.630; 16-19 under the line
  and 10-15 under 14 k at +0..+6 s (`raidhp.py`).
- Cause, `StarWindow` (`UldEncounter_Algalon.cpp`): during the cast it returns `bigbang` and clears the
  focus, so only `urgent` (no hole, cast due or running, which overrides everything) can hold a kill
  across the hit. At the cast's end the keep test (the `focus && !focus->under` block) kept it on a clear
  finish; the recovery check sat in the due branch only, and the open branch's raid-health gate never
  ran. In 13 traces this is the only focus held across a hit (`carried.py`).

**Fix** (Algalon files only): `recovery` and `drained` move to the top of `StarWindow`; the keep test
drops a kill picked before the last cast ended (`focusSinceMs` before `lastBigBangEndMs`) while the raid
is drained and its finish starts inside the span. The due branch then holds it as `recovery` and opens it
once its finish lands past the span; kills opened after the hit keep the old keep test, so a reopened star
isn't dropped again. 10 and 25-man alike. Replay on uld1: dropped at 3:34.7 (forecast 3:39-3:41); the
drain alone ends it at 3:56.7, 1 s after a meteor, so it's due, and from about 3:47.6 (walk left out) its band fits
between the span's end (3:50.6) and that meteor's blackout (3:51.7): 4 under the line at +16 s against 16
at +6 s. Nothing else in the 13 traces changes.

**Not picked.**

- Tank deaths (9) and the loose deaths after them (20): uld1's five took a median 81 k in 6 s, 48 k in
  2 s. The user's answer stands (no 5th healer).
- Paced kills landing soon after a meteor: across the 13 traces, `deadline`/`open` kills within 9 s after
  an impact were 18, 29 dead (11 with deaths, median 8 under the line), against 17 elsewhere outside the
  aftermath, 24 dead (8 with deaths, 11 of them round 1's collision, median 3 under). The blackout ends
  5 s after the impact. Lengthening it moves every due and serial deadline; next candidate.
- uld2's 1636: a `deadline` kill the team barely touched (one member walking in from 57 yd, the others on
  Mind Flay and Drain Soul). Same family as the slow paced kills (2.2-5 %/s against 5.5-9 planned).
- Barrage 13: 5 before the first tank death, 8 in the collapse.

**Probe keys never emitted in window 10.** None is dead code:

- `algalon.call`: raid warnings to humans; `SendAlgalonCall` returns before the note with no real player
  in the group. Never in 13 traces.
- `algalon.handover`: the holder handing him over for want of a defensive applies only to a tank soak
  (`DefensiveHandoverDue` needs no disperser latched); every Big Bang here was a shadow priest's Dispersion
  soak. Never in 13 traces.
- `algalon.nitro`: needs a bot with Nitro Boosts on its boots at the cast start; no 54861 aura in any of
  the 13 traces, so no roster bot wears them.
- `algalon.speed`: Aspect of the Cheetah or Sprint on a hide run already late; fired in 3 older traces
  (`603_2`, `603_37`, `603_39_…_1795351067`); no hunter or rogue in window 10 ran late with it ready.

**Questions for the user.** None.

**Next window should show** (`algalon.py --stars`, `--verdict`): no `killed` explosion within 16 s after a
Big Bang hit (window 10: uld1 3:41.2 at +6.6 s, 6 dead). A kill `urgent` takes in a cast and still alive
at its end is dropped right after the hit while the raid is under the line (`algalon.focusstar` 0, window
`recovery`, or `raidhp` while the star isn't due), then killed once its finish clears the span or nobody is
under the line. Only 1 of 13 pulls had such a carry, so the window may
not exercise it; then judge by the aftermath alone. Watch that the dropped star doesn't drain onto a
meteor (`drained`, window `smash`).

## Round 4 (2026-11-22, build ebe746ad1 with round 3)

**Data.** Window 11, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head
ebe746ad1 --pulls 10`). All 16 Algalon traces on disk reread for hole losses and kite crosses (scratch
`stray.py`, `eatz.py`, `cross.py`, `taunthold.py`).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261122-203346-21` | `603_21_…_1795379730` | wipe 5:09, Ascend 5:06.6, boss 43% | 34: star explosion 12, loose 8, Constellation Barrage 7, on tank 5, Big Bang 1, Cosmic Smash 1 |
| uld2 | `tr-20261122-202222-19` | `603_19_…_1795379045` | wipe 5:25, Ascend 5:22.3, boss 44% | 31: loose 12, star explosion 10, on tank 6, Barrage 2, Cosmic Smash 1 |
| uld3 | `tr-20261122-202824-20` | `603_20_…_1795379407` | wipe 4:34, Ascend 4:31.7, boss 55% | 32: star explosion 13, Big Bang 8, Barrage 4, on tank 4, loose 3 |

What started each wipe:

- uld1: a constellation diving on the healer Uldxad took the hole 11 yd from the tank slot at 3:16.5, 10 s
  before Big Bang 2's cast; both swap tanks were then 57-62 yd from any hole (`noshelter`), with no button
  left: Uldxaa died to the hit, Uldxaz 0.1 s later to the under-star going off at the strip. Tank deaths
  4:29-4:48, then loose.
- uld2: the holder died at 3:03.1 (146 k in 6 s, 63 k healed, both tank healers alive), the bear at 3:12.3; a
  `deadline` kill on 1633 at 11% (its drain death sat on a meteor) went off at 4:14.6, 10.9 s after the
  previous explosion with 13 under the line: 9 dead. Tank deaths 4:48-4:55, then loose.
- uld3: no hole at Big Bang 2. The kite took the stock from 3 to 1 at 2:45-2:55 (31-41 s before the cast,
  outside the reserve), then two constellations on the healer Uldzad closed the last two holes at 3:21.5 and
  3:25.4. `urgent` killed a star at 3:31.2 in the cast (2 dead); Uldzad's constellation followed it into the
  new hole at 3:32.2, `urgent` killed another 1.5 s after the first (9 dead), and the hit took 8.

**Stop rules.** Not polished (three wipes; waived on 226 rosters). The failure picked below is new.

**Verdict on round 3: held**, by the aftermath; the carried kill itself wasn't exercised. No `killed` star
went off within 16 s after a hit (window 10: uld1 +6.6 s, 6 dead). The only `urgent` spans (uld3
3:25.7-3:32.9) went off inside the cast, so no kill was carried across a hit. One explosion in an aftermath:
uld1 3:39.8 (+5.2 s, 1 dead, 18 under), under-star 1635 at 14.1% at the cast against its 4.0-9.6% band,
draining into it; round 2 and 3 leave drains alone.

**Failures by deaths** (97): tank burst 15 and loose 23 (the user's answer stands); star explosion 35 =
outside the casts on a drained raid 21 (uld2 4:14.6 9, uld1 4:20.7 4 and 4:50.8 3, five singles), Big Bang
2 without a usable hole 12, other casts 2; Big Bang 9 (all Big Bang 2 without a hole); Barrage 13 (mostly
in the collapse); Cosmic Smash 2.

**Picked: Big Bang 2 without a usable hole** (21: uld3 19, uld1 2; it started two of the three wipes).
Wave 3 wakes 20 s before Big Bang 2's cast; its constellations go to healers on healing threat and dive
across the room, and in every pull one took the hole Big Bang 2 needed: uld2 3:14.3 (1594, 7 yd from the
tank slot, on Uldyae), uld1 3:16.5 (1612, 11 yd from it, on Uldxad), uld3 3:21.5 and 3:25.4 (on Uldzad).
In the 13 older traces, constellations on someone other than the handler closed holes too, but at Big Bang
2 only inside the cast (a chased bot leading one into its hole). Three parts:

- Bug: the handler leaves a constellation over 5 yd up alone ("no hole takes one"), but the core takes one
  up to 7.5 yd up: `npc_living_constellation::SpellHit` ignores 65509 when `GetDistanceZ > 5`, which
  subtracts both combat reaches (model 28741 has none, so 1.5; the Black Hole's 28460 is 1.0 since
  `2026_11_06_01`), and 65509 (target 7, entries) picks non-players in 2D (`Spell.cpp`
  `WorldObjectSpellAreaTargetCheck`). Holes closed at +6.4 (uld3 2:30.9), +7.2 (uld1 3:16.5), +7.2 (uld3
  3:21.5; +7.7 a second earlier), each the eater's last snapshot before the close.
- Bug (the kite flag): uld1's handler stood still in `cross` 4 × 12.6 s (2:11.5, 2:26.2, 2:41.6, 2:57.0) on
  hole 1617. The cross spot (1660.3, -273.9), 40 yd out at bearing 46°, came back from the floor check
  within 2 yd of the handler (no `move` row, no `stuck` note: the only path through the action that fits);
  uld2's cross to (1657.5, -275.2), 37 yd out at 48°, walked. No roster bot stood past 37.1 yd at bearings
  40-50° in 16 traces. After the stall timeout the same hole was picked again, and kite-first kept the
  handler off loose ones meanwhile: C1537 sat low on the healer Uldxad from 3:10.3, taunted at 3:18.8.
- Plan: one class taunt every 8 s can't take three diving at once, and a taunted one goes back to its
  healer: 15 of 27 taunts on constellations in window 11 held under 15 s. Question Q4.

**Fix** (Algalon files only): `ULDUAR_ALGALON_CONSTELLATION_LOW_Z` 5 → 7.5; a stage or cross spot that
`ValidateFloorPoint` moves over 2 yd refuses its hole to the kite for the rest of the pull
(`kiteRefusedHoles`, read by `KiteableHole`), so the kite takes another hole or the handler taunts loose
ones (`algalon.kite` `stuck`, then `nohole` or `taunt`). No extra floor checks: the moved spot is the one
already validated. 10 and 25-man alike. Replay on window 11: no death changes. uld1's 3:16.5 constellation
was over 7.5 yd a second before it closed the hole; with 1617 refused at 2:11.5 the kite moves to 1615
(56 yd from the hold spot) and the handler takes C1537 at 3:10, but Big Bang 2 still finds the tanks
57-62 yd from a hole.

**Not picked.**

- Explosions outside the casts on a drained raid (21): uld2's 4:14.6 was a `deadline` opened 8.3 s after an
  explosion, its own death 1 s after a meteor; due kills skip the raid-health gate by design. Twin stars
  (1632 and 1633, 48% each at 3:34.7) left two explosions 11 s apart. Next candidate, with round 3's meteor
  blackout.
- uld1's under-star 1635 above its band at Big Bang 2 (1 dead after the hit).
- Tank deaths and loose: as before.

**Window flags.** Kite runs "3 of 11 ended with a constellation eaten": mostly the reader's count, since a
run is any unbroken `taunt`/`stage`/… stretch (3 s taunt-only stints, hand-offs while tanks died), and it
credits a run with holes closed by constellations on others; uld3's handler kited 3 into holes and uld2's 5.
The real bug was uld1's stalled crosses (fixed).
Melee on `algalon.spot=stage` for 97-100% of the intro: not a bug, the design: he is unselectable for the
26 s intro, the stage spots keep melee out of his reach when he picks a random victim at its end (0 inside
his reach in all three pulls), and a pair tank had him within 0.3 s.

**Questions for the user.**

- Q4: wave 3's constellations dive on healers 20 s before Big Bang 2 and take its holes. (a) Keep two holes
  out of the kite from 60 s before each Big Bang (now one from 30 s); (b) a second taunter: the swap tank
  not holding him taunts constellations off healers in the 30 s before a Big Bang; (c) both.
  Recommendation: (a) now: one constant, and uld3 would have kept a hole (the kite's eats at 2:45 and 2:55
  left 1); the cost is one more constellation's Barrage until the cast. (b) only if the hole by the tank
  slot keeps going (uld1, uld2).

**Next window should show** (`algalon.py --constellations`, `--holes`): no `cross` or `stage` stretch of
12 s with the handler standing still (window 11: uld1 4 × 12.6 s); a hole the floor check refuses reads
`stuck`, then the handler kites another hole or taunts. Constellations between 5 and 7.5 yd up count as
low: taunted and kited like the rest. Big Bang 2's hole losses won't change until Q4 is answered.

**User answer (2026-11-22) to Q4:** (a): keep two holes out of the constellation kite from 60 s before
each Big Bang.

## Round 5 (2026-11-23, Custom `b21cda8ee`; round 4 merged, not built)

**Data.** No new pulls. Round 4's "window 11" pulls are window 12's (build `ebe746ad1`; window 11 ran no
Algalon). Replay read windows 10 (uld1 `603_33`, uld2 `603_36`, uld3 `603_34`) and 12 (uld1 `603_21`, uld2
`603_19`, uld3 `603_20`); deaths by mechanic per pull are in rounds 3 and 4 (scratch `replay.py`,
`bb2deaths.py`). Stop rules, verdict and ranking skipped: no pulls on round 4.

**Built: the user's Q4 (a).** From 60 s before each Big Bang through its cast the two holes nearest the hold
spot are kept out of the kite (was one from 30 s): `ULDUAR_ALGALON_KITE_RESERVE_SECONDS` 60,
`ULDUAR_ALGALON_KITE_RESERVED_HOLES` 2. `ReservedHoles` returns 2 in that span, so the handler kites a held
one, or taunts from `behind`, only with a third hole up; `IsRaidShelterHole` (fewer than 2 holes nearer the
hold spot, ties by guid) replaces `RaidShelterHole` in `KiteableHole` and the gather's kite-hole keep.
`urgent` keeps its 30 s. Reader: `kite_blocked` counts a taunt only with more than 2 holes inside 60 s of a
cast (test added). 10 and 25-man alike, nothing keyed on a real player.

**Replay on Big Bang 2.** From the real stock 60 s before the cast: a hole a constellation on the handler
ate at its kite hole is kept while 2 or fewer stood, else the kite takes the spare nearest it; every other
loss (dives on healers, the handler's constellation eating a hole off its kite hole) happens to the same
hole if it is still there. Tanks reach about 43 yd in the cast (`603_36`: `noshelter` at 45-46 yd).

| Pull | Holes at the cast, now → rule (yd from the tank slot) | At the hit | Deaths, cast to hit + 16 s | What changes |
|---|---|---|---|---|
| w10 uld1 | 1 (59) → 2 (59, 69) | 0 → 1 (69) | 19: loose 7, star explosion 6, Barrage 4, on tank 2 | kite at 3:09.5 kept; a hole survives the 3:33.6 dive, so no `urgent` and no 3:41.2 kill (6 dead) |
| w10 uld2 | 2 (49, 52) → same | 2 → 2 | 1: Cosmic Smash | none |
| w10 uld3 | 3 (28, 37, 71) → 4 | 3 → 4 | 0 | kite at 2:29.6 kept; a tank hole either way |
| w12 uld1 | 3 (62-65) → same | 2 → 2 | 4: star explosion 2, Big Bang 1, on tank 1 | none: the hole 11 yd from the tank slot went to a dive on the healer Uldxad (3:16.5) |
| w12 uld2 | 1 (61) → 2 (51, 61) | 1 → 2 | 0 | kite at 2:33.5 kept |
| w12 uld3 | 0 → 1 (50) | 1 → 2 | 19: star explosion 11 (`urgent` kills in the cast), Big Bang 8 | kite at 2:45.7 takes the spare at 58 yd, at 2:55.7 kept; the raid has a hole, no `urgent` |

So the raid keeps a hole it lost in w12 uld3 (at the cast) and w10 uld1 (at the hit); no pull gains one in
the tanks' reach, since dives on healers took the near holes (w12 uld1, w12 uld3: Q4 (b)'s case). Big Bang 1:
w10 uld3 (1:50.0) and w12 uld2 (1:42.5) keep a kite hole, 2 holes at the cast instead of 1. Cost: 4 of 6 pulls
hold one more constellation into Big Bang 2 (one Barrage every 5 s; it follows the handler into its hole);
Barrage deaths in the minute before Big Bang 2: 1 in 6 pulls.

**Left alone.** The handler's held constellations ate a hole off its kite hole: w10 uld1 1:44.1 (the only hole,
12 s before Big Bang 1, round 3's `urgent` at 1:47.2), w10 uld2 3:10.0 (the reserved hole), w12 uld2 3:31.7 (in
the cast). The reserve doesn't cover these, and the handler now holds them twice as long.

**Questions for the user.** None.

**Next window should show** (`algalon.py --holes`, `--constellations`, `--bigbang`): no `algalon.holelost kite`
in the 60 s before a cast while 2 or fewer holes stood; holes at Big Bang 2's cast at least window 12's (3, 1,
0), unless dives on healers took them; `urgent` before Big Bang 2 near zero. Watch: `stray` losses eaten by a
constellation on the handler, Barrage deaths before Big Bang 2 (windows 10 and 12: 1), and round 4's checks
(no 12 s `cross`/`stage` stills; constellations 5-7.5 yd up kited).

## Round 6 (2026-11-23, build 1fa3c332c: round 5 and the shared PickDefensive fix)

**Data.** Window 14, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head 1fa3c332c
--pulls 10`). All 19 Algalon traces on disk reread for stars going off in a Big Bang cast (`--bigbang`,
`--stars`); scratch `hiders.py` (each hider's hide notes, run, phase and death per cast) and `replay.py`
(`AlgalonHideSlackMs`, `HideRoute` and `FindSmashDetour` re-run per hider per snapshot, each hole's real pulse
phase from its 62168 applications).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-105934-29` | `603_29_…_1795431677` | wipe 4:43, Ascend 4:36.3, boss 47% | 33: star explosion 13, loose 9, on tank 6, Constellation Barrage 5 |
| uld2 | `tr-20261123-105813-28` | `603_28_…_1795431596` | wipe 4:31, Ascend 4:24.0, boss 54% | 32: loose 16, star explosion 6, on tank 6, Barrage 2, Dark Matter stray 1, Big Bang 1 |
| uld3 | `tr-20261123-110656-30` | `603_30_…_1795432119` | wipe 3:54, Ascend 3:48.1, boss 56% | 31: star explosion 13, loose 9, on tank 3, Cosmic Smash 3, Barrage 2, Dark Matter in Big Bang 1 |

What started each wipe:

- uld1: nobody died before Big Bang 2. Under-stars 1636 and 1637 (4.2% and 4.7% at the cast) went off on one tick
  at 3:30.64, the under window's first (hit − 4.0 s), 0.56 s after the cast's three meteors: 15 unphased bots
  hit, 12 dead, 3 of them healers. Tank deaths 3:52-4:29, then loose.
- uld2: the holder died at 2:53.2 (106 k in 6 s, 47 k healed, both tank healers alive); the partner, still on 4
  stacks from 2:38, got him back on threat and the 5th phased it at 2:54.9; the handler took him 3.9 s later from
  20 yd off its slot (2 dead) and died at 3:00.1, the third at 3:12.3. A constellation on the handler (3:15.8)
  and a stray (3:25.9) took the near holes: Big Bang 2's three stood 38-64 yd from the raid, 1 dead to the hit.
  Tank deaths 3:41-4:00, loose 22 s.
- uld3: the holder died at 2:36.4 (97 k in 6 s); a `deadline` kill went off with 10 under the line (3:10.6, 2
  dead); the next holder died at 3:15.2 and he was loose 16.5 s, the shadow priest among the dead. With no
  disperser both under-stars were released `nosoak` at 3:19.8 (11%, 20%): 1638 went off in Big Bang 2's cast
  (3:31.67, hit − 2.9 s) on 12 bots, 6 dead, and 1637 drained into the aftermath (3:40.7, +6.1 s, 9 under, 5
  dead).

**Stop rules.** Not polished (three wipes; waived on 226 rosters). The failure picked below is new.

**Verdict on round 5: held.** No `algalon.holelost kite` in the 60 s before a cast with 2 or fewer holes standing
(uld2's at 3:15.8 left 3); holes at Big Bang 2's cast 3, 3, 4 (window 12: 3, 1, 0); `urgent` never set. Watch
items: Barrage deaths before Big Bang 2 1 in 3 pulls (uld3 1:48.8; windows 10 and 12: 1 in 6); round 4's checks
hold (parked 3.0-5.8 s, `stuck` fired in uld2, no 12 s still). The holes didn't save Big Bang 2: uld1 had its
near hole and lost 12 to the under-stars; uld2's three stood far from the raid.

**Failures by deaths** (96): tank burst 15 and loose 34 (Q2 stands); star explosion 32 = in Big Bang 2's cast on
hiders 18 (uld1 12, uld3 6), a released under-star drained into the aftermath 5 (uld3), `deadline` kills on a
drained raid 3 (uld3 3:10.6 2, uld2 3:15.9 1), Big Bang 1's cast 1 (uld2), the collapse 5; Barrage 9; Cosmic
Smash 3 (uld3, in Big Bang 2's hide); Big Bang 1; Dark Matter 2.

**Picked: stars going off in Big Bang 2's cast on hiders** (18). Bug: the hide means every hider to be in 1.5 s
before a star dies in the cast (`UnderHideExtraMs`); two paths leave them out.

- uld1, the meteor wait. Big Bang 2's three meteors land 4.5 s before the hit, 0.4-0.6 s before the under window
  opens. A hider whose walk crosses one and can't be phased 0.5 s before it waits for the impact while that
  leaves its walk plus 1.5 s before the hit, "star under or not" (doc). Uldxah, Uldxai, Uldxal (17 yd from hole
  8914 after dodging to (1637.4, -340.6)) missed that early slot by 20-270 ms on the cast's first ticks, waited
  from 3:27.2, ran at 3:29.0 once the crossing test cleared by 0.1 yd, lost 34-53% of their health to the
  meteors 11.0-11.2 yd off, and were 5-6 yd from the hole when the stars went off; Uldxaf and Uldxar waited until
  3:29.4 and 3:29.8. Uldxab, Uldxag, Uldxas, Uldxav ran at the cast on the detour 12 yd round the meteors and
  died 14-21 yd short. Hole 8914 pulsed at cast +3.04 and +4.04; the stars went off at +4.04. The doc's case
  for waiting, "out under a star it still gets the cover or its button", failed: two stars on one tick (14-18 k
  each after resistance), and Anti-Magic Shell, Cloak and Ice Block are held through the cast (4 died with one
  ready).
- uld3, a released star. `UnderHideExtraMs` counted `under` stars only, so 1638 draining into the cast after its
  `nosoak` release added no margin: the near hiders set off on the base margin (cast +4.0..+5.2 s), and 7 were
  still running and 3 waiting when it went off at +5.07.

The replay reproduces 11 of uld1's 12 dead hiders' waits and detours (Uldxae ran 1.4 s late in the trace).

**Fix** (Algalon files only, `UldEncounter_Algalon.cpp`):

- `CastStarDeathMs` (`:2782`): the earliest drain death in the cast among under-stars and any star dying by the
  hit + 0.6 s; `UnderHideExtraMs` stretches from it, so a released star draining into the cast gets an
  under-star's +3 s (stretched, at most 4 s).
- `AlgalonHideSlackMs` (`:4118`): the meteor wait is skipped when it leaves the hider out at that star (wait,
  walk and 1.5 s past its death) and going round gets it in sooner, or, with no way round, straight gets it
  phased first (a pulse in hand) with no meteor landing on its walk before the hole; it then runs on its route's
  slack. A bot going last keeps the old rule. The review added the two last terms: without them any detour
  skipped the wait (a tank on one too long for the hit could drop to `noshelter`), and a straight walk could cross
  a landing meteor. The replay of all 35 casts with a star going off in them is unchanged by them.

10 and 25-man alike; with no star dying in the cast both rules are unchanged. Replay: in uld1, Uldxah, Uldxai
and Uldxal run straight at +0.91, in at +2.66, phased by the +3.04 pulse, before the impact (+3.48) and the
stars (+4.04): 3 saved. Uldxaf, Uldxar and Uldxad go round at +0.40, in at +3.05-3.42, phased by the +4.04
pulse, the stars' own tick (in the trace the explosion came 1 ms first): not counted. The east group (22.8-25.8
yd at the cast after the meteors landed on their spots) can't be in by +3.04 on any route. In uld3, 13 of 15
hiders are phased at +2.98..+4.98 against the star at +5.07 (now +5.98; Uldzaz on its detour isn't, Uldzag's
hole shows no pulse); of the dead, Uldzan, Uldzaf and Uldzaw make it. The other 10 Big Bang 2 casts on disk:
one hider changes (`603_2`'s Uldxaq, 0.3 s sooner on the same detour). Cost: when a released star drains into a
cast, hiders spend 3-4 s more in the void (62169 at 1.3-1.9 k/s, Dark Matter).

**Not picked.**

- The aftermath drain (uld3 3:40.7, 5 dead): drain deaths aren't made due (round 2), and the release came 7 s
  before the cast with him loose and no disperser.
- `deadline` kills on a drained raid (uld3 3:10.6 with 10 under, uld2 3:15.9 with 11): due kills skip the
  raid-health gate by design (round 4).
- uld1's east group: Big Bang 2's meteors landed on the `nearhole` spots east of the only near hole, and the
  dodge left them 24-26 yd out, too far for a star on the window's first tick. Under-stars on that tick are the
  bulk's overshoot (4.2-8.4% at the cast against the 4.0-9.6% band, 19 traces).
- uld2's Big Bang 2 holes far from the raid (1 dead, 9 bots 43-64 yd from any hole).
- Tank deaths and loose: Q2 stands.

**Questions for the user.** None.

**Next window should show** (`algalon.py --bigbang`, `--verdict`): with a star going off in Big Bang 2's cast,
no hider still `wait` past a meteor's impact in it, and the star's hit list mostly tanks on `hold`/`noshelter`
rather than `run`/`wait` hiders (window 14: uld1 15 hit, 12 dead; uld3 12, 6). A star released before a cast
and draining into it moves the hiders' runs 3-4 s earlier. Watch: Cosmic Smash deaths in Big Bang 2's hide
(window 14: uld3 3) and hiders "brought back inside 15 yd by the impact", and Dark Matter deaths while phased in
a Big Bang (window 14: 1).

## Round 7 (2026-11-23, build 523b2f60f with round 6)

**Data.** Window 15, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head 523b2f60f
--pulls 10`). All 25 Algalon traces on disk reread for star kills against the last meteor impact and for druid
tanks' forms (scratch `alg7/`: `smashhp2.py` raid under the line round each impact, `bins.py`/`opened.py` kills by
time after the impact and when the team was put on them, `bearform.py` Dire Bear Form spans against
`algalon.tankrole`, `power.py` mana per snapshot).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-131238-22` | `603_22_…_1795439661` | wipe 4:53, Ascend 4:46.3, boss 45% | 33: loose 13, Constellation Barrage 8, star explosion 7, on tank 5 |
| uld2 | `tr-20261123-131258-23` | `603_23_…_1795439681` | wipe 5:09, Ascend 4:56.4, Big Bang 3 with no hole, boss 48% | 32: loose 15, star explosion 6, on tank 6, Barrage 3, Big Bang 1, Cosmic Smash 1 |
| uld3 | `tr-20261123-131700-24` | `603_24_…_1795439922` | wipe 4:57, Ascend 4:50.6, boss 45% | 31: loose 14, star explosion 8, on tank 4, Barrage 3, Cosmic Smash 2 |

What started each wipe:

- uld1: nobody died before a `deadline` kill landed 5.8 s after a meteor (3:10.6, 8 under the line, 1 dead). Uldxaz
  died at 3:55.9 (74 k in 6 s, 27 k healed, its tank healer 11 yd off); 1631's `deadline` kill landed 5.0 s after
  the next meteor (4:01.0, 15 under, 3 dead, a healer among them); tank deaths to 4:15.4, then loose 17.5 s, 15 dead.
- uld2: the holder died at 3:04.9 (122 k in 6 s, 67 k healed, its tank healer 4 yd off); Big Bang 2 killed Uldyaj
  (hide `none`, 51 k). Tank deaths 4:23.9-4:40.5 with the tank healer alive 16-26 yd off, loose 14 s, and Big Bang
  3 found no hole and no soaker.
- uld3: the holder died at 2:15.6 (110 k in 6 s). Its replacement, the bear druid Uldzab, couldn't take him at
  Uldzaa's 4th stack (3:09.4, see the second fix), so the 5th phased Uldzaa at 3:25.9; a released under-star went off
  3.05 s into Big Bang 2's cast on 6 runners (3 dead, Uldzal to it and a meteor), the other under-star killed Uldzav;
  Uldzab died at 3:37.7 (`noshelter`, 31 k from the hit), Uldzaa at 3:53.5 and to a kill landing 6.6 s after a
  meteor (4:02.7, 2 dead); loose 15.4 s from 4:33.6, 16 dead.

**Stop rules.** Not polished (three wipes; waived on 226 rosters). The failures picked below are new.

**Verdict on round 6: held.** In Big Bang 2's cast no hider was still waiting at an impact (all three pulls:
nobody). Stars going off in the cast hit nobody in uld1 (window 14: 15 hit, 12 dead), none went off in uld2's,
and in uld3 the released 1655 hit 6 runners (3 dead, plus Uldzal to the meteor on its walk; 1654 under killed
Uldzav): it died at cast +3.05 s (hit − 4.95) after 5.3% splash (Uldzak's Piercing Shots 2.6%, Wild Quiver 1.8%)
released it `early` at 13% 10.8 s before the cast. The stretch fired (every hider gone by cast +1.1 s), but from
the `nearhole` spots 22 yd out nobody is in before hit − 5. Star deaths on hiders in Big Bang 2's cast 18 → 4. Watch
items: Cosmic Smash deaths in the hide 1 (uld3 Uldzal; window 14: 3); hiders the hide brought back inside 15 yd of
an impact: uld3 Uldzal 10.2, Uldzab 12.2, Uldzaf 12.5, uld2 Uldyab 14.8; Dark Matter deaths while phased 0 (window
14: 1).

**Failures by deaths** (96): tank burst 15 and loose 42 (Q2 stands; uld3's late swap inside it, below); star
explosion 21 = kills landing 5-10 s after a meteor impact 8 (uld1 3:10.6 1 and 4:01.0 3; uld3 3:12.1 1, 4:02.7 2,
4:31.6 1), in a Big Bang cast on hiders 5 (uld3 Big Bang 2 4, uld2 Big Bang 1 1), the collapse and others 8 (uld1
4:14.7 3, uld2 4:17.7 2 and 4:36.7 2, uld2's `urgent` shelter kill 1); Barrage 14 (13 after the first tank death);
Cosmic Smash 3; Big Bang 1.

**Picked: star kills landing in a meteor's aftermath** (8, and in every pull). Bug: the strategy holds a kill
while anyone is under the explosion's line, but a due kill skips that gate (round 4) and the meteor blackout ends 5
s after the impact, so it lands on a raid the meteor just drained.

- The meteors' damage: 45 impacts away from Big Bang with no explosion from −12 to +20 s (25 traces) leave a
  median 15 of 25 under the line at +2 s, 11 at +4, 9 at +6, 6 at +8, 4 at +10, 2 at +12 (3 before the impact);
  under 14 k, a mean of 1 at most, so deaths come when an explosion lands on top of it.
- Kills outside casts and the void's aftermath, by when they landed after the impact: +5..+8 s 27 kills, 31
  dead (median 8 under the line); +8..+10 17, 8; +10..+12 12, 7; +12..+15 3, 1. Of those landing +4..+12 s, 32 were
  opened after the impact (36 dead) and 26 before it (13 dead), the deadly ones within 2 s of it.
- uld1 at 3:05.871 (`starplan`: `1603 17% 16s, … | smash -5..3 | prebang+smash 19..31`), 1.0 s after the impact:
  1603 is serial due (`SerialDue`: 16 s plus the 3 s blackout cover its death), and the due branch of `StarWindow`
  (`UldEncounter_Algalon.cpp`, the `if (!due.empty())` block) opens it on the first tick its `FinishBand` clears the
  blackout's end, impact + 5 s: it landed at +5.8 with 8 under. uld1 4:01.0, uld3 3:12.1 and 4:02.7 opened the same
  way 0.2-1.7 s after their impacts.

**Fix** (Algalon files only): `InSmashRecovery`, `ULDUAR_ALGALON_STAR_SMASH_RECOVERY_MS` 10 s. A due or open kill
whose finish band starts 5-10 s after an impact still to land, or within 10 s of the last impact while anyone is
under the line, is held (`algalon.starwindow=smashrecovery`), and a held due kill is never the no-clear fallback.
Unchanged: the keep test (a kill under way), due-ness and `SerialDue` (a drain death keeps the 5 s), `urgent` and
the Big Bang `recovery`. 10 and 25-man alike (one meteor at 10: the landed-impact hold lifts once nobody is under the
line; the upcoming one costs a kill 5 s of room). Replay by hand at the real kill speeds: uld1's 1603 opens about
3:10.5 and lands about 3:15 (its own death 3:21.9, Big Bang 2's blackout from 3:24.9); 1631 (11.8%, own death
4:07.9) goes off about 4:06-4:08 instead of 4:01.0, and 1630 (own death 4:19.9, inside the 4:16.9 meteor
blackout) then has 4:14-4:16.9 after the gap, tight (its real kill took 5.3 s); uld3's 1610 lands from 3:14.9 (own
death 3:20.9) and 1653 (27%, own death in the 4:17.3 blackout) in 4:06.1-4:17.3 instead of 4:02.7. Deaths saved
can't be counted (no trace has these raids at +10 s without the explosion on them); the curve says 4 under the line
at +10 against 8-15 at the real landings.

**Second fix: a tank druid stays in bear form** (independent, one rule). Bug: the swap partner can't take him.

- uld3: Uldzab, roster C's spare tank, went caster at 2:04.818 (`caster form` OK, ~86% mana) and healed (`rejuvenation
  on party`, `regrowth on party`) to 0.95% mana by 2:32.3, 0.4-9% to 3:17.6. In the pair from 2:15.8 (`yield`),
  `take` at 3:09.547 for Uldzaa's 4th stack: `dire bear form` PREREQ/FAILED every tick to 3:22.3, `algalon phase
  punch swap action` FAILED at 3:10.3 and 3:21.3 (Growl needs bear form); it shifted at 3:23.481 (11.6% mana) and
  Growled at 3:25.952, after the 5th stack phased Uldzaa (3:25.900), 0.6 s before Big Bang 2's cast.
- 14 pulls had a druid tank; it was out of bear form when `take` came in 3 (all uld3): window 9 `603_26` 8.9 s
  late, window 14 `603_30` 14.9 s late (he was loose 16.5 s, the shadow priest among the dead, so Big Bang 2 had no
  disperser: round 6's uld3), window 15 13.9 s late. Elsewhere it was already in form or 0.5-2.5 s late.
- Cause: the generic druid nodes (`caster form` is the prerequisite of the party heals; `CastCasterFormAction`
  shifts out while mana is above `MediumHealth`), shared class code.

Fix: `algalon tank form hold`, a `Block` on `caster form` for tanks while he is engaged (`UldDefinition_Algalon.cpp`).
Dire Bear Form's own `caster form` prerequisite is vetoed but the re-pushed shift skips prerequisites (`Engine.cpp`
`PushAgain`), so the shift still goes. A druid in caster form at the pull still heals until its first shift (1:27 in
every pull). 10 and 25-man alike; a human druid is untouched.

**Not picked.**

- Tank deaths and loose: Q2 stands (every tank death the reader checked had a tank healer alive and unphased 4-33 yd
  off).
- Stars in Big Bang casts on hiders (5): uld3's 1655 was released `early` after a hunter's Piercing Shots and Wild
  Quiver took 5.3% in 20 s, then couldn't be killed before the cast (`gap`, `prebang`, `under` flipping 3:18-3:24);
  Piercing Shots is a talent bleed the no-DoT guard doesn't see. Next candidate.
- Personal buttons ready and unpressed at 4 explosion deaths (Uldxaq Ice Block 4:01.0, Uldyah Ice Block 1:33.7, Uldyal
  Shadow Ward 4:19.4, Uldzag Cloak of Shadows 4:02.7), and uld2's `urgent` shelter kill (1:33.7) went off with no
  cover and three Aura Masteries ready: not traced.
- uld2's Uldyaj killed by Big Bang 2 on hide `none`: not traced.

**Questions for the user.**

- Q5 (shared code, another lane): a spare bear druid leaves bear form to heal and can run itself out of the mana to
  shift back; Algalon now blocks that, other bosses don't. Recommendation: a druid lane to keep tank druids in form
  in boss fights.

**Next window should show** (`algalon.py --stars`, scratch `alg3/explo.py`'s `after-smash` column): no `killed`
star (`deadline`/`open`) going off 5-10 s after a meteor impact with anyone under the line (window 15: uld1 +5.8 s 1
dead, +5.0 s 3; uld3 +7.2 s 1, +6.6 s 2, +9.9 s 1; uld2 +7.7 and +8.2 s, 0), and `smashrecovery` in the
`algalon.starwindow` timeline after impacts. Watch: no due star drained into the next meteor's blackout because its
kill was held (`drained`/`chewed` with "a meteor live"), no two explosions within 8 s, no due kill pushed into Big
Bang's `prebang`. With a druid tank: no `dire bear form` FAILED run while its `algalon.tankrole` is `take`, Dire Bear
Form (9634) up from its first shift on, and its swap within 2 s of the 4th stack (window 15 uld3: missed, 5th stack
at 3:25.9).

**Review.** The hold for an impact still to land lifted at the planned impact (marker + 4.8 s), but the hit comes
-0.06 to +0.41 s after it (median +0.16, 203 waves in 25 traces, `smash_waves`), and the 250 ms tick lands in that
gap about half the time: with nobody under the line yet, a held kill opened then and the keep test carried it to
impact + 5 s. Fixed: an impact counts as still to land for its marker's 5.5 s (`MARKER_LIFETIME_MS`). Left: the
serial deadline doesn't count the 5 s hold (round 3: lengthening the blackout moves every due and serial deadline); the
watch above covers it. No druid tank cast Rebirth or Innervate in any of the 14 pulls with one, so the form block
costs only its party heals.

## Round 8 (2026-11-23, build 8bc2a82d3 with round 7 and the shared ReadyTankDefensive fix d70101432)

**Data.** Window 17, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head 8bc2a82d3
--pulls 10`). All 25 Algalon traces on disk reread for the explosions after Big Bang 2 and the star team's time
(scratch `alg8/`: `postbb2.py`/`leftover.py`/`wave3.py` explosions, leftovers and wave fates after Big Bang 2,
`spacing.py` explosions against the previous one and the meteors, `drainsrc.py`/`hpcurve.py` raid under the line,
`healmana.py` healer mana, `teamtime.py`/`teammoves.py`/`movedist.py` the team's walking, `holdsim.py` the spot rule
replayed on the real star tracks).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-150716-11` | `603_11_…_1795446539` | wipe 5:45, Ascend 5:42.4, boss 33% | 34: loose 12, Constellation Barrage 8, star explosion 6, on tank 4, Cosmic Smash 3, Big Bang 1 |
| uld2 | `tr-20261123-150455-10` | `603_10_…_1795446431` | wipe 5:39, Ascend 5:36.5, boss 41% | 32: loose 12, Barrage 8, star explosion 6, on tank 5, Dark Matter in Big Bang 1 |
| uld3 | `tr-20261123-151158-12` | `603_12_…_1795446821` | wipe 5:09, Ascend 5:06.5, boss 46% | 30: loose 14, on tank 7, star explosion 7, Black Hole DoT 1, Barrage 1 |

What started each wipe:

- uld1: one death (the holder, 1:45.1, 109 k in 6 s, its tank healers 29-33 yd off) before Big Bang 2. Of wave 3's two
  leftovers, 1645's `deadline` kill landed 4:05.2 (4 under the line, 0 dead) and 1644 drained 2.1 s after the 4:21.5
  meteor (4:23.6, 17 under, 5 dead, 2 healers); Barrage took 2 more, Big Bang 3 the holder on `noshelter` (36 yd from a
  hole), then tank deaths 5:13.7-5:27.4 and 23.5 s loose.
- uld2: one death before Big Bang 2. 1635's `deadline` kill landed 9.8 s after a meteor with 15 under (4:05.8, 2 dead,
  a healer), its twin 1636 drained 2.2 s after the next (4:23.8, 20 under, 4 dead); Barrage killed the tank Uldyaa
  (4:51.0), the holder died 4:53.4, loose 14.8 s.
- uld3: the holders died 2:13.2, 2:36.5, 3:01.5 (104-138 k in 6 s, both tank healers alive); a released under-star's
  kill (3:15.5, 7 under, 1 dead) landed 8.0 s before wave 2's 1601 drained (3:23.5, 11 under, 2 dead); the one
  leftover 1634's kill landed 4:09.2 with 13 under (3 dead); tank deaths to 4:47.5, loose 16.2 s.

**Stop rules.** Not polished (three wipes; waived on 226 rosters). The failure picked below is new.

**Verdict on round 7.**

- Meteor aftermath: held on the kills it targeted. No `deadline`/`open` kill landed 5-9 s after an impact (window
  15: 7, 8 dead); two landed at +9.3 (uld1, 4 under, 0 dead) and +9.8 s (uld2, 15 under, 2 dead), opened 3.4-4.3 s
  after the impact as the hold lifted (uld1 nobody under then, uld2's band starting 0.01 s past impact + 10 s).
  `smashrecovery` in the timeline: 25.0, 19.2, 2.8 s. The watch item hit: the hold moved the first of wave 3's two
  leftovers to 4:05, and the second, whose own death sits on the 4:21 meteor, drained onto it (uld1 5 dead, uld2 4).
  Explosion deaths between Big Bang 2 and 3: 6, 5, 3 (window 15: 6, 4, 3).
- Bear form: held. Uldyab and Uldzab stayed in Dire Bear Form from the 1:27 shift to their deaths (one re-shift after
  a rez), no `dire bear form` FAILED, `algalon tank form hold` vetoed caster form 8 and 5 times.
- Shared ReadyTankDefensive (d70101432): not exercised. No `algalon.handover` row in any pull: every Big Bang was a
  Dispersion soak but uld3's third (no disperser, a paladin soak with the pair dead), and `DefensiveHandoverDue` needs
  a tank soak. Nothing to go back and forth.

**Failures by deaths** (96): tank burst 16 and loose 38 (Q2 stands); star explosion 19 = wave 3's leftovers after Big
Bang 2 14 (uld1 5, uld2 6, uld3 3), uld3's pre-Big Bang 2 pair 3, Big Bang casts 2; Barrage 17 (5 within 30 s after the
leftovers' explosions, 12 in the collapse); Cosmic Smash 3; Big Bang 1; Dark Matter 1; Black Hole DoT 1.

**Picked: wave 3's leftovers after Big Bang 2** (14, and the start of the uld1 and uld2 wipes). Bug: the team is meant
to work a star from a spot of its own, but the spot followed the star and the team spent a third of its star time
walking.

- Structure: wave 3 spawns at 136.5 and drains to death at 236.5, 1.6 s after the meteor at 234.9 (T0 + 30.9 + 25.5 k),
  in every pull. After Big Bang 2's hit (188.5) the aftermath, the 209.4 meteor and its `smashrecovery` leave
  219.4-230.9 clear: one explosion fits, two only 8-11.5 s apart. 25 traces: one wave-3 star left after Big Bang 2 cost 1.5 dead
  a pull (8 pulls), two 6.2 (13), whether the second was killed 11-14 s after the first (9, 3, 1, 4, 2, 4 dead, before
  round 7) or drained onto the meteor (5, 4, 0).
- Two are left when the bulk lands only one of the two wave-3 under-stars it planned: the other is released `late` 8-14
  s before the cast at 38-70% (12 of 25 traces; window 17 uld1 1645 at 66%, uld2 1636 at 70%). Bulk median +0.4 to +3.0
  %/s beyond the drain over a pull (planned +5); both need ~+3.1 (~94% extra by cast − 5 s, less wave 2's kill). The
  two pulls that landed both ran +2.8 and +1.8.
- The team's star damage per second is far under its damage on him: uld1's mage 2.1 k against 7.1 k, warlock 4.1
  against 6.8, hunter 4.2 against 5.6 (snapshot `dealt` by target). Over its focus time a member walked 14-57%
  (median 37%) and cast at the star 8-60% (`teamtime.py`, 3 pulls). Moves: 80-111 a pull by `algalon raid position
  action` on `star` (median 8.6 yd, star 29-32 yd off) and 27-51 by `reach spell` (star 37-40 yd off).
- Cause, `StarTeamSpot` (`UldEncounter_Algalon.cpp`): a star wanders up to 25 yd round its spawn (`MoveRandom(25.0f)`)
  at a median 2.5 yd/s, and the spot sat 25 yd from it, so it moved with the star; the raid position action re-walked
  each time it drifted 4 yd (`ULDUAR_ALGALON_SLOT_TOLERANCE` × 2), about every 1.9 s a member, and `CanCastSpell`
  refuses a cast while moving. With the star back within 28 yd of the slot the spot was the slot, another walk.
- Replay (`holdsim.py`, the real star tracks of windows 15 and 17, 6 pulls, 1838 s of member focus time): the current
  rule gives 28% walking and 44% castable time (still and in range, less 1 s per broken cast), against the 42% cast at
  the star the traces show. Holding while the star is 12-28 yd off: 22% walking, 54% castable, walks 427 → 269 (8 yd:
  56%; 16 yd: 52%; the standoff past the hold barely matters).

**Fix** (Algalon files only): `StarTeamSpot` holds a ranged team member where it stands (`algalon.spot=starhold`)
while its focus star is `ULDUAR_ALGALON_STAR_TEAM_HOLD_MIN` 12 to 28 yd off, it is unphased, in the room and 13.5 yd
clear of him; otherwise as before. 12 yd keeps the hold off the kill's 7 yd clearance (5 yd for a kill under way).
Unchanged: the `nearhole` spot before Big Bang (checked first), dodges, the planner. 10 and 25-man alike; humans are
never on the team.

**Not picked.**

- Tank deaths and loose: Q2 stands (uld3's seven took 104-146 k in 6 s with both tank healers alive).
- Opening the second leftover inside the 8 s `gap`: it would land 8-11 s after the first, worse than the 11-14 s that
  killed 3.8 a pull before round 7; with two leftovers no timing wins.
- uld3's pair: at 3:10 the fallback took 1636 to land 5.8 s before 1601's drain death, since 1636's own death sat in
  Big Bang 2's prebang blackout. Design.
- Healer mana: one healer per pool was under 15% by 4:00 (Uldxae, Uldyaf, Uldzae), so the raid stayed under the line
  10-15 s after a meteor (uld2 15 at +9.8 s, uld3 13 at +13.3 s, against the round 7 curve's 4 at +10).
- The team's other casts on the focus (12-27%: buffs, Mana Shield, Hunter's Mark) and the bulk planned at min(measured,
  6) %/s: not traced.

**Questions for the user.**

- Q6: if wave 3 still leaves two stars after Big Bang 2 in most pulls with this fix, add a fourth ranged to the 25-man
  star team from wave 3's spawn to Big Bang 2's cast? It costs one damage dealer on him for ~45 s a cycle.
  Recommendation: judge this fix first; add the member only if two leftovers stay the rule.

**Next window should show** (`algalon.py --stars`, `--formation`, scratch `alg8/teamtime.py`, `leftover.py`): the
team walking about 30% of its focus time (window 17: median 37%), `algalon.spot=starhold` most of its star time, the
bulk beyond the drain above window 17's median +1.7 to +2.3 %/s, fewer `late` releases before Big Bang 2 (window 17:
2 of 3) and wave-3 stars left after it (2, 2, 1), and explosion deaths between Big Bang 2 and 3 (6, 5, 3). Watch: a kill
dropped or flipping because a holding member stood within 5 yd of its star, team members in his reach, and `reach
spell` walks on `starhold`.

**Review.** The cause holds on window 17: 80-111 raid position walks on `star` a pull, and stars move at 2.5 yd/s 80%
of the time (mean 2.0). The walking range above read 27-57% but `teamtime.py` gives 14-57%, median 37%; the replay's
current rule gives 28% where the traces show 37%, so its 6-point cut puts the hold near 30%, not 20%. `teamtime.py`
counts each proc or triggered spell as a 1 s cast at something else (34075 Viper, 15258 Shadow Weaving, 15290
Vampiric Embrace, 31818/57946 Life Tap), so its cast-at-star share undercounts and the 12-27% other casts are mostly
those. Watch too: a member holding far from its ring slot can stand farther from a hole than the old spot let it,
since `FarHoleSpot` measures from the slot (team members on `noshelter` at a Big Bang).

## Round 9 (2026-11-23, build 99188e0f1 with round 8)

**Data.** Window 19, one valid pull per pool (`raidtest.py report --boss algalon --raid uld --head 99188e0f1
--pulls 10`). All 28 Algalon traces on disk reread for under-star releases and what lands on a star after the team
leaves it (scratch `alg9/`: `teamspot.py` team walking and `starhold` share, `holdwatch.py` round 8's watch items,
`timeline.py` boss health, roles alive and healer mana every 20 s, `explokind.py`/`aftersmash.py` explosions by
release and by time since the meteor, `early.py`/`overcut.py`/`inflight.py`/`leave.py` what took a star under its
band, `offfocus.py` team damage on stars it wasn't on, `dotcasts.py` DoT casts on stars and the action behind each).

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261123-172938-18` | `603_18_…_1795455081` | wipe 4:18, Ascend 4:15.6, boss 54% | 34: loose 14, star explosion 12, on tank 5, Constellation Barrage 2, Dark Matter in Big Bang 1 |
| uld2 | `tr-20261123-172536-16` | `603_16_…_1795454839` | wipe 4:27, Ascend 4:25.0, boss 58% | 31: loose 13, on tank 6, star explosion 6, Cosmic Smash 3, Barrage 2, Black Hole DoT 1 |
| uld3 | `tr-20261123-172657-17` | `603_17_…_1795454920` | wipe 7:10, Berserk 6:26, Ascend 7:07.6, boss 32.5% | 33: loose 19, star explosion 5, on tank 5, Dark Matter in Big Bang 2, Black Hole DoT 1, Big Bang 1 |

What started each wipe:

- uld1: under-star 1582, released `early`, went off at 1:54.5 on 17 under the line, 5.0 s after under-star 1584 (4
  dead, healers Uldxad and Uldxae among them, both brought back). Before Big Bang 2 wave 2's 1603 was killed at
  3:15.6 (7 under, 1 dead), then the released wave-3 under-star 1645 went off 1.0 s before the cast (3:25.6, 14
  under, a meteor live, 4 dead with Uldxad and Uldxae again) and 1647 in the cast on the running healer Uldxab:
  one healer left, the three tanks died 3:40.0-3:48.1, loose 27 s, 17 dead.
- uld2: the holder Uldyaa died at 3:02.0 (92 k in 6 s, both tank healers alive 26-28 yd off), Uldyab at 3:09.9,
  Uldyaz at 3:15.6; `urgent` (no hole left) killed wave 2's 1602 at 3:15.1 (5 under, 2 dead); loose from 3:16, and
  the wave-3 leftover 1634 drained at 4:03.4 with him loose (4 dead).
- uld3: 10 dead by 3:33.5 (wave 2's 1604 drained 13.6 s after a meteor with 7 under, 3 dead; the holder Uldzaa at
  3:24.9, 88 k in 6 s), then nobody for 3 min; Berserk at 6:26.1 with healer mana at 16/3/1/1%, the pair died
  6:38.8-6:49.1 (Uldzab 230 k in 2 s), loose.

**What made uld3 last to 7:10.** It lost no healer and only one tank before Berserk. Both wave-3 under-stars went
off inside Big Bang 2's cast (no leftover), and every later star went off in Big Bang 3's or 4's cast or 0.5 s after
its hit, on 6 bots at most and 0 dead, so after 3:18.5 no explosion hit the raid outside a Big Bang. The bear
Uldzab and the blood DK Uldzaz then held him with all four healers up, the two tank healers putting 87-88% of their
healing on the pair (uld2: 75-83%). It still had no kill in reach: 57.9% at 3:26, 34.1% at Berserk, 32.5% at the
end. uld1 instead lost three healers to stars by 3:31.5 and its tanks within 17 s; uld2 lost its holder to burst at
3:02.

**Stop rules.** Not polished (three wipes; waived on 226 rosters). The failure picked below is new as a pick (rounds 2
and 7 named it the next candidate).

**Verdict on round 8: partly held.**

- Walking cut as forecast: the team walked 31, 27, 25% of its focus time (window 17: 36, 33, 37), `starhold` covered
  47, 60, 59%, cast at the star 38, 38, 44% (window 17: 41, 31, 34).
- Bulk not faster: +2.3, +1.9, +1.8 %/s beyond the drain (window 17: +1.7 to +2.3).
- `late` releases before Big Bang 2 1 of 3 (uld1 1646 at 70%; window 17: 2 of 3); wave-3 stars left after it 1, 2, 0
  (2, 2, 1); explosion deaths between Big Bang 2 and 3 2, 4, 0 (5, 6, 3), all in collapses with him loose. uld2's two
  were never under-stars: the planner put one of three under at the spawn, the team measured slow.
- Watch items: holding members within 5 yd of the focus star 4.5 s of 598 s on `starhold`, in his reach 2.1 s, 5
  `reach spell` walks on `starhold` (uld3), no team member on `noshelter`.
- Q6 not asked again: two wave-3 stars survived Big Bang 2 in one pull of three (uld2), and neither was an under-star;
  round 8 set "in most pulls".

**Failures by deaths** (98): tank burst 16 and loose 46 (Q2 stands); star explosion 23 = under-stars released `early`
going off before the cast 9 (uld1 1:54.5 4 and 3:25.6 4, uld3 1:56.5 1 in Big Bang 1's cast before anyone hid), wave
2's star in the 16-20 s before Big Bang 2's hit 6 (1, 2, 3), wave-3 leftovers in collapses 6 (uld2 4, uld1 2),
under-stars in casts 2 (a running healer, a tank on `hold`); Barrage 4; Cosmic Smash 3; Dark Matter 3; Black Hole
DoT 2; Big Bang 1 (after Berserk).

**Picked: under-stars over-cut below their band and released `early`** (9, and the start of uld1's wipe). Bug: the
plan means only the bulk's own casts to land on an under-star, stopped at its line ("a spell landing after the line is
1-2% of a 4-5 tick band"), but three kinds of damage the plan doesn't count land after the team leaves one.

- 28 traces: 31 `early` releases, 55 dead (26 went off outside a cast, 34 dead; 5 inside, 21). After the bulk finished
  a star (172 times) a median 1.3-2.2% beyond the drain landed in the next 3 s, p75 3.8-4.5%, up to 9-19%; 12 went
  `early`. The team put 27% of a star a pull on stars it wasn't on, 18.4% on under-stars: Shadow Bolt 4.9, Explosive
  Shot 2.7, Arcane Blast 2.4, Auto Shot 1.9, Piercing Shots 1.1, Corruption 0.5.
- uld1 1645: at 3:09.205 a `deadline` kill on 1603 took the team off it at 29%, 3.5% above its line, and 10% landed in
  1.6 s: three Explosive Shot ticks (cast 50 ms before the switch, 2.3-2.4% each), an Arcane Blast finishing 0.19 s
  after it (2.24%), a Shadow Bolt in flight (2.29%), an Auto Shot (0.78%). Released at 17% at 3:10.8 (it needed 18.8 s
  of drain), it went off 1.0 s before the cast. `StopCastsAtLine` (`UldEncounter_Algalon.cpp:2804`) interrupts a cast
  on an under-star only at the line, so one at a star the team left above it runs on. Window 7 uld1 `603_42` 1655: an
  Arcane Blast landed 1.15 s after an `open` kill took the team, 6.6%; `early` at 25%, 10 dead at 3:26.7.
- uld1 1582: Uldxak's Corruption (1:25.0, refreshed by Everlasting Affliction off the bulk's Shadow Bolts) ticked 5.2%
  after the bulk finished it at 1:33.8: `early` at 19% at 1:38.5. It came from `corruption on attacker`: the target
  guard (`UldMultipliers_Algalon.cpp:96`) judged a spell named `current target` on the bot's current target, but
  `CastDebuffSpellOnAttackerAction` keeps that name and overrides `GetTargetValue()` ("attacker without aura"). 6
  Corruption casts on stars in 28 traces, all from it (one an unlogged repeat of an OK row); window 12 uld1 `603_21`
  1675: 6.5%, `early` at 10%, 3 dead; window 19 uld3 one more (Uldzal).
- Explosive Shot is a periodic dummy (aura 226, 1 s) casting 53352 with the aura's amount, +16% ranged attack power
  from `spell_bonus_data`, so neither the DoT guard's `MostlyPeriodic` nor `PendingPeriodicHp` (`:360`) sees its two
  later ticks: 1.5% or more of what landed in 5 of the 14 releases within 3 s of a leave.

**Fix** (Algalon files only):

- `StopCastsAtLine`: a bot's cast, channel or wand on an under-star that isn't the focus is interrupted at once (it was
  only at the line), the group's skull excepted as in `AlgalonMayDamage`. The bulk's own finish is unchanged.
- `AlgalonTargetGuardMultiplier`: every damage spell is judged on `action->GetTarget()`, the same unit as before for a
  plain `current target` spell; positive spells on another target stay unjudged.
- `PendingPeriodicHp`: Explosive Shot's remaining ticks count, each its amount through `SpellDamageBonusDone` and
  `SpellDamageBonusTaken` for 53352, so the line and the bulk's work left net them out.

10 and 25-man alike (ticks valued by the core); humans' casts untouched; nothing keyed on a real player. Replay by hand:
1645 keeps the Arcane Blast (in progress at the switch) and stays under at ~19.2%; window 7's 1655 keeps 6.6% (31.6%);
1582 without the Corruption is ~24% at 1:38.5, above its ~21% release line. Not covered: projectiles a member
launched before starting its next cast (no longer its current spell), and splash on idle under-stars (below).

**Not picked.**

- Wave 2's star in the 16-20 s before Big Bang 2 (6, every pull): its kill or drain landed 10.3-13.6 s after the 3:05
  meteor with 5-7 under, where uld1 and uld2 had 0-4 under and at most one under 14 k in the 10 s before that meteor
  (uld3 9-10, after another star at 2:51). `SerialDue` leaves the 10 s `smashrecovery` hold out of its budget (round 7's
  review), so the star turns due too late to land before the meteor's blackout and is held to impact + 10 s. Before
  round 7 these landed 3:10-3:13 (4 dead in 6 pulls), since then 3:15-3:24 (8 in 6); the two landing before the
  meteor (2:54.6, 2:58.6) killed nobody. Next candidate; it moves every due and serial deadline and costs bulk time.
- Idle under-stars splashed under their band: uld1 1584 (4.9% in 21 s), uld3 1581 (6.4% in 32 s: Wandering Plague,
  Living Bomb, Fire Nova, Cleave, Consecration).
- Cosmic Smash in Big Bang 2's hide (uld2 3:30.3, 2 dead): the hide brought Uldyac back to 4.6 yd and Uldyau to 11.7.
- Tank deaths and loose: Q2 stands (uld2's six with a tank healer alive 17-26 yd off).

**Questions for the user.** None.

**Next window should show** (`algalon.py --stars`, `--collateral`, `--verdict`; scratch `alg9/early.py`,
`offfocus.py`): no `early` release within 3 s of a paced kill taking the team off that under-star (window 19: uld1
1645); no "DoT on a star" (window 19: uld1 and uld3, one each); team damage on under-stars it isn't on under window
19's 23.1, 15.7, 21.2% of a star; `early` releases under window 19's 4, 0, 2. Watch: bulk speed (interrupted casts are
lost time; window 19 +1.8 to +2.3 %/s), under-stars above their band at the cast (window 19: uld3 1631 at 12.5%),
`late` releases.

## Round 10 (2026-11-24, window 30 build 897faf0d8: round 9 and every shared change since)

**Data.** Window 30, one valid pull per pool (`window30-algalon.md`), plus window 21 (build 90400b39c, round 9;
`603_16/17/18_…_17954618xx`, unread by any lane) for the verdict. Scratch `alg10/`: `offfocus.py` (team damage on
idle under-stars, `early` releases against the team's last switch), `undersplash.py` (hits on idle under-stars in
the 25 s before each cast, by source), `castearly.py` (stars going off in a cast before hit − 4.6 s, all 37
traces), `starhits.py`, `starnear.py`.

| Pool | Run | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|---|
| uld1 | `tr-20261124-171319-30` | `603_30_…_1795540502` | wipe 2:36, him 74% | 31: star 11, loose 7, on tank 6, Barrage 3, Dark Matter in Big Bang 2, Black Hole DoT 1, Big Bang 1 |
| uld4 | `tr-20261124-171207-28` | `603_28_…_1795540431` | wipe 5:25, 38% | 33: loose 16, Barrage 6, star 5, on tank 3, Big Bang 2, Cosmic Smash 1 |
| uld2 | `tr-20261124-171711-33` | `603_33_…_1795540734` | wipe 6:12, 26% | 32: star 11, loose 7, on tank 6, Barrage 5, Cosmic Smash 1, Dark Matter 1, Black Hole DoT 1 |
| uld5 | `tr-20261124-171249-29` | `603_29_…_1795540471` | wipe 4:54, 43% | 31: loose 13, star 9, on tank 6, Barrage 3 |
| uld3 | `tr-20261124-171339-31` | `603_31_…_1795540521` | wipe 6:03, 34% | 33: star 11, loose 10, Black Hole DoT 6, on tank 6 |
| uld6 | `tr-20261124-171339-32` | `603_32_…_1795540522` | wipe 5:36, 42% | 32: Big Bang 13, star 7, loose 7, on tank 4, Barrage 1 |

What started each wipe:

- uld1: two stars at 1:57.58, 1.5 s into Big Bang 1's cast, on 22 runners: 11 dead, 4 healers (the pick). Tanks
  died 2:07-2:23, then loose.
- uld4: Big Bang 2's hide, holes 30-41 yd from the pair: Ulduaa ran through a meteor (7.6 yd) into an under-star,
  Ulduaz on `noshelter` with no button died to the hit. 5th stack on the last tank at 4:28, loose 10.5 s.
- uld2: the pair died to burst 5:27-5:54 with a tank healer alive; a `deadline` kill on 13 under the line, 8 dead.
- uld5: under-star 1644 went off 0.8 s before its window with a meteor live (3 dead): the bulk's Arcane Missiles put
  8.6% on it in 1.1 s at its line. Tank deaths 4:06-4:25, tank healer alive 15-26 yd off.
- uld3: a `deadline` kill on 5 under (3:12.4, 4 dead); 1666 went off 0.6 s into Big Bang 3's cast (3 dead), 6 more to
  the void's DoT after it; tank deaths from 5:32.
- uld6: a constellation on the handler (4:40.5) and one diving on the healer Uldwad (4:56.7) ate the near holes;
  Big Bang 3's only hole stood 44-73 yd out: 13 to the hit, 7 to two under-stars.

**Stop rules.** Waived (user, 2026-11-22). The pick is round 9's family, under-stars cut below their band, a second
round.

**Verdict on round 9: held** (w21 and w30, 9 pulls). No `early` release within 3 s of a paced kill taking the team off
(w19: 1); the 5 within 1 s of a switch all followed the bulk's own. No DoT on a star (w19: 2). Team damage on
under-stars it wasn't on: 14.3, 13.1, 3.1 (w21); 12.6, 13.7, 12.8, 9.3, 10.8, 13.8% of a star (w30), against 23.1,
15.7, 21.2. `early` releases 1, 2, 0 and 2, 1, 1, 0, 1, 0 (w19: 4, 0, 2). Watch items: bulk +1.6 to +3.0 %/s beyond the
drain (w21 uld2 +0.4); w21 uld3 1642 at 12.1% at Big Bang 2's cast; `late` releases 6 in w30's 6 pulls.

**Picked: stars going off in a Big Bang cast's first seconds, before anyone hid** (18 dead, 4 of 6 pulls; uld1's
wipe). Since round 6, 8 such stars in 18 pulls killed 23, every one an under-star cut below its band, all but one
within 16.4 s of the cast. For Big Bang 1 and 3 the meteor 8-10 s before the cast, its blackout and `smashrecovery`
close the last ~14 s, so a late `early` release drains into the cast with the raid out. Bug: two splash sources
reach stars past the hold.

- uld1 1585, under, 14.6% at 1:48.1 (inside its band), then the holder Uldxaz's Revenge for 3775 and 3952 (1:50.8,
  1:55.9), Living Bomb 2765, Wandering Plague 2178, Magma Totem 772: 1.6% at the cast against its 4.0-9.6% band, gone
  on 1584's tick. Revenge (57823) is single-target in the DBC; Improved Revenge (12799) adds a melee chain jump, 10 yd
  from him (`Spell::SearchChainTargets`) plus the star's size, and `revenge` was in no hold set.
- Felguard Cleave (47994: weapon damage, chain 2) is a PetAI autocast, which no bot action or multiplier sees: 1.4%
  of the 2.9% that took uld3's 1666 below its band at 4:41.7 (the bulk's last Arcane Blast had left it 1.4% above the
  bottom), 0.7% of uld5's 1585.
- Off-team hits on idle under-stars in the 25 s before a cast, 9 pulls, % of a star: pet Cleave 4.8, Revenge 4.5,
  Living Bomb 4.1, Wandering Plague 3.5, Consecration 3.1, Maul 1.3.
- uld1 1584 (`early` 38 s out, the bulk 8% past its line) had no slot: due from 1:31.9, but the 1:31.8 shelter kill's
  gap, then the 1:48 meteor's blackout and `smashrecovery` ran into the prebang.

**Fix** (Algalon files only):

- `AlgalonSplashHoldMultiplier`: `revenge` joins the chains, held while a star is within 15 yd of the bot or 20 yd
  of him. Revenge went out 0-22 times a pull, half with a star that near.
- `HoldPetSplash` (tick): a bot's pet with a star within 15 yd of it, or the same reach of its victim (the star it
  hits aside), has its non-positive area and chain autocasts switched off (`Pet::ToggleAutocast`), remembered per
  owner and back on once none is near, outside phase 1, or before the wipe reset; `algalon.petsplash`
  `off|on <spell>` on the owner. Humans' pets are left alone.
- Reader: `--collateral` counts the holds per owner (test added).

10 and 25-man alike. Replay: uld1's 1585 keeps 3.0%, 4.6% at the cast, inside its band, so 1584 goes off alone at
cast + 1.5 s with 3 under the line; uld3's 1666 keeps 1.4%, landing on its band's bottom at 4:41.7. Cost: the
Felguard's Cleave on him while a star is near (one within 20 yd of him 37-44% of the time stars lived), a few
Revenges.

**Not picked.** The leads in State: the bulk's overshoot at its line and in-band casts, the `gap` return, the
remaining splash, w21 uld2's late under-star (14 dead), uld4's tanks far from holes, uld6's holes (Q4 (b)).

**Questions for the user.** Q4 (b), carried in State, not yet asked.

**Next window should show** (`algalon.py --collateral`, `--verdict`, `--stars`; scratch `undersplash.py`): no Revenge
and no pet Cleave or Thunderstomp in "damage on stars, off the star team" (w30: Revenge 7.5-27.2 k in 4 pulls, pet
Cleave 3.5-16.1 k in 6); `revenge` among the splash hold vetoes; a "pet splash autocast held" line for each Felguard
warlock, with `on` rows after each `off`; fewer "fell below its band" verdicts (w30: 2) and stars going off in a cast
before hit − 4.6 s (w30: 4, 18 dead). Watch: him loose by threat (w30: uld4 once), the Felguard's damage on him.

## Round 11 (2026-11-24, window 32 build 36d7f19b9: round 10)

**Data.** Window 32, one valid pull per pool (`window32-algalon.md`); every pull's `--verdict`, `--deaths`,
`--collateral`, `--constellations`, `--holes`, `--bigbang`, `--stars`, `--loose`. Scratch `alg11/`: `gate.py`
(replays the r11 taunt gate on the 30 s before each cast), `bosshp.py` (his lowest health).

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | `603_12_…_1795545156` | wipe 5:14, him 44% | 34: loose 12, on tank 8, star 8, Big Bang 4, Black Hole DoT 1, Cosmic Smash 1 |
| uld4 | `603_7_…_1795545050` | wipe 5:27, 38% | 33: loose 14, star 7, on tank 6, Black Hole DoT 3, Cosmic Smash 2, Big Bang 1 |
| uld2 | `603_10_…_1795545151` | wipe 5:24, 38% | 31: star 12, loose 10, on tank 6, Barrage 2, Big Bang 1 |
| uld5 | `603_11_…_1795545151` | wipe 5:26, 45% | 30: star 8, Barrage 8, loose 8, on tank 5, Cosmic Smash 1 |
| uld3 | `603_9_…_1795545141` | wipe 4:16, 52% | 32: star 13, loose 7, on tank 6, Black Hole DoT 3, Cosmic Smash 2, Barrage 1 |
| uld6 | `603_8_…_1795545110` | wipe 4:10, 53% | 32: loose 20, on tank 4, star 3, Cosmic Smash 2, Barrage 2, Big Bang 1 |

What started each wipe:

- uld1: the pair died 3:26-3:57 (healed 42.8 k of 96.7 k in 6 s, both tank healers up), loose 9 s; stars on the
  drained raid 4:17 and 4:28 (8 dead); Big Bang 3 with the pair dead: the warrior soaker died, nobody unphased.
- uld4: a chewed star 4 s after Big Bang 2's hit on 16 under (2), a deadline kill 31 s after it on 11 under (4),
  tanks 4:09-4:10; Big Bang 3 with him loose 26.4 s, 17 dead.
- uld2: deathless to 4:09; star 6 (chewed, 3.0 s after 4:06.6's) on 15 under (5), an open kill at 4:26 on 15
  under (7), then the pair 4:31-4:44 and him loose 20.5 s.
- uld5: Barrage 2:18, 2:54, 4:08; a chewed star 9 s after 4:06.6's deadline kill on 17 under (5); the pair
  4:33-5:18.
- uld3: a deadline kill chewed at 3:21.7 and star 1611 drained 1.9 s later, 11-13 s before Big Bang 2: 17 dead.
- uld6: Big Bang 1's only hole 49-66 yd from all three tanks (`noshelter`); Uldwaz hit, both pair tanks dead
  2:07-2:11 (healed 14-15 k of 56-68 k); Uldwaa phased by a 5th Phase Punch at 3:26 (loose 11.8 s), then loose
  24.8 s from 3:41.8 (21 dead).

**Stop rules.** Waived (user, 2026-11-22).

**Verdict on round 10: held** in all three designs. Off the star team, no Revenge on a star in 6 pulls (w30:
7.5-27.2 k in 4); pet Cleave 1.8 k in uld5 only (w30: 3.5-16.1 k in 6), no Thunderstomp. A "pet splash autocast
held" line for every Felguard warlock (uld1 5, uld4 9 + a Thunderstomp 15, uld2 5, uld5 18, uld3 8, uld6 11),
`revenge` 5-10 vetoes a pull. Stars going off in a cast before hit − 4.6 s: 1 (uld2 1:57.5, nobody under the
line, 0 dead; w30: 4, 18 dead). Under-stars below their band 3 (w30: 2): Wandering Plague / Fire Nova / Magma
Totem (uld2), and two from the team's own casts (uld5 Shadow Bolt 5.1%, uld3 Arcane Missiles 2.4%).

**Picked: the user's Q4 (b)**, answered 2026-11-24 (build it this round). Constellations held healers through
the 30 s before 16 casts: 0.7-133.4 s of constellation time each (median 34.5 s), and 10 were on a healer when a
cast began (uld5 Big Bang 2: 4 on Uldvae; uld6 Big Bang 2: 3 on Uldwad, 2 on Uldwae; uld3 Big Bang 2: 1). A
healer holding one hides last and its dive can take the raid's near hole (w30 uld6, 20 dead); the handler's one
taunt per 8 s can't take three at once. The ranked worst, tank burst and him loose, is Q2's healing limit; the
star pairs are leads.

**Built** (Algalon files only):

- `GetAlgalonOffTankConstellation`: a swap tank that is not the handler, in the 30 s before a cast, picks the
  nearest active constellation on a healer within 28 yd, skipping the handler's selected target, whose straight
  path to it clears every hole by 7.5 yd (so the pull eats none). Only while its class taunt is ready and no swap
  can need it before its 8 s cooldown ends: the holder a pair tank, unphased, at 70% or more and 2 stacks or
  fewer; with no disperser latched, not within 23 s of the cast (the early swap's and handover's 15 s); not the
  soaker or backup, no swap or pickup due.
- `AlgalonOffTankTaunt` node at `ACTION_RAID + 6`, under the swap and pickup: casts the class taunt, notes
  `algalon.offtaunt` (the healer's guid). It never damages the constellation (target guard unchanged); at the
  cast the existing chased-bot hold sends it in last.
- Reader: `--constellations` prints, per Big Bang, constellation time on healers in the 30 s before, those on a
  healer at the cast, and the swap tank's taunts (test added).
- Doc: `docs/raids/ulduar/algalon.md` (constellations, the trace).

10 and 25-man alike; a human holder or healer changes nothing, and a human off-tank simply doesn't taunt.
Replay (`gate.py`, the gate without the path and range checks): with a healer holding one, the gate stood open
19.2 of 30.1 s before uld5's Big Bang 2, 23.5 of 25.5 s in uld2's, 19.0 of 29.7 s in uld3's, mostly shut by the
holder under 70%; shut in uld6's and uld1's Big Bang 3 with the pair dead.

**Questions for the user.** None.

**Next window should show** (`algalon.py --constellations`, `--verdict`): `algalon.offtaunt` taunts in the 30 s
before casts with a third tank handling; constellation time on healers there below w32's median 34.5 s per cast,
and "on a healer at the cast" near 0 (w32: 10 in 16 casts); fewer "a constellation loose on <healer>, not the
handler" verdicts. Watch: swaps late or a 5th Phase Punch (`--swaps`), pickups with the off-tank's taunt cooling
(`--loose`), a swap tank `noshelter` or hit at a cast while holding a constellation (`--bigbang`), holes lost in
the 30 s before casts (`--holes`).

## Round 12 (2026-11-24, window 34 build 6464b824a: round 11, rosters with professions)

**Data.** `window34-algalon.md`, one valid pull per pool; every pull's `--deaths`, `--verdict`, `--bigbang`,
`--stars`, `--collateral`, `--constellations`; window 32's six traces for the band count. Scratch `alg12/`:
`line.py` (each bulk leave against the exact band from the star's drain clock, the hits landing after it with
their cast start, the star at the cast), `finish.py`, `starhp.py`.

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 | `603_7_…_1795549549` | wipe 5:09 | 32: loose 15, star 8, Barrage 5, on tank 4 |
| uld4 | `603_8_…_1795549549` | kill 6:47 | 20: loose 8, on tank 6, star 3, Barrage, Smash, Big Bang 1 each (15 after Berserk) |
| uld2 | `603_11_…_1795549613` | kill 6:45 | 10: star 3, Smash 2, on tank 2, loose 2, Big Bang 1 (5 after Berserk) |
| uld5 | `603_9_…_1795549550` | wipe 7:16 | 33: loose 21, on tank 7, Smash 2, star, DoT, Big Bang 1 each (30 after Berserk) |
| uld3 | `603_12_…_1795549613` | wipe 4:23 | 32: star 14, loose 8, Smash 4, on tank 4, Barrage 2 |
| uld6 | `603_10_…_1795549592` | wipe 6:08 | 31: star 11, loose 9, Barrage 5, on tank 5, Smash 1 |

**Stop rules.** Waived (user, 2026-11-22). The kills (uld4 20 dead, uld2 10) are over the 5-death bar anyway.

**Verdict on round 11: held** in A, B and C. 15 `algalon.offtaunt` taunts in 17 casts (uld1 1, uld4 2, uld2 5,
uld5 2, uld3 2, uld6 3); constellations on a healer when a cast began 3 in 17 (w32: 10 in 16): uld2 Big Bang 1 and
3, uld6 Big Bang 2. Healer time in the 30 s before a cast: median 28.9 s (w32: 34.5), uld1 Big Bang 3 167.8 s with
the pair dead. No offtaunter was caught out at a cast; the two pair tanks hit unphased while holding a
constellation got theirs by threat.

**Picked: under-stars reaching the cast below their band** (`--stars` "at the cast": w34 9 of 31, 22 dead; w32 5).
Bug: the bulk stops at half a tick under the band's top (`StopLineHp`, `UldEncounter_Algalon.cpp:2561`) on the doc's premise that a spell landing after the stop is 1-2%, but the whole team's crossing volley landed 4-7%,
against 3.5-4.5 ticks of band under the line. `line.py` over the 32 bulk leaves: 30 were that volley (hits cast
before the star crossed), 2 a nibble inside the top half tick; 9 ended below the band, 8 of them volleys.

- uld6 1601: Arcane Blast 4.5% took it from 49.1% across its line to 44.6% (band 41..46], then a Shadow Bolt in
  flight 2.1% and an Auto Shot 1.9%: 3.6% at the cast. 1602: 1.0 s inside its top half tick, a hunter's Aimed Shot
  cast after the crossing plus an Auto Shot 4.8%: 3.1%. Both went off together 0.45 s before their window at
  1:59.6, killing the Dispersion soaker before its button and two runners.
- uld3 1863: a 5.1% Shadow Bolt crossed to 35.8% (band 35..40], Steady Shot and Piercing Shots: 3.6% at the cast,
  off 0.1 s before its window (3:29.6, 6 dead). 1862: a 5.0% Shadow Bolt to 22.7% (band 22..27], Death and Decay
  and Piercing Shots: released `early` at 13% (3:15.2), drained into the cast at 3:28.7 (9 dead).
- Bigger hits since the professions rosters: Shadow Bolt 5-6% crits.

**Fix** (Algalon files only):

- `HandOverFinish`, `ElectFinisher`, `ValidateUnderFinish` in `UnderBulkStar`: with 5 ticks or less above its line
  (`ULDUAR_ALGALON_UNDER_FINISH_TICKS`) the bulk star goes to one finisher, the team bot with the smallest hits
  (hunter, priest, shaman, druid, warlock, mage, the rest), while no finish runs and two members are able; the
  team takes the next under-star (the bulk gate stays open, it was running). The finish ends at the line, on a
  release, at the cast or with the finisher lost; a paced kill takes the finisher along and the finish resumes.
- `StarFocusOf`: each bot's own star for the team action, trigger and `OwnTargeting`, the target guard, the
  exclusions, `starhold` and `StopCastsAtLine` (the others' casts on the finish star cut at once, the
  finisher's at the line). Probes `algalon.finishstar`, `algalon.finisher`.
- Reader: `--stars` lists the finishes (finisher, health, what the rest of the team landed, the cast against the
  band) and counts under-stars below, in and above their band at the cast; the finisher on its finish star counts
  as on the focus in `--collateral`, the star groups and the team share. Tests added.
- Doc: `docs/raids/ulduar/algalon.md` (Stars, Bulk; The trace).

10 and 25-man alike (a team of 2 or 3); the team is bots only, so a human changes nothing. Replay by hand: uld6's
1601 is 4.6 ticks above its line at 1:18.2, so the mage's Arcane Blast landing at 1:18.5 is cut and the hunter's
1-2.9% shots finish it inside the band. Cost: one cut cast per other member per under-star, and the finisher's last
≤ 5% alone (3-5 s) beside the team's next star.

**Questions for the user.** None.

**Next window should show** (`algalon.py --stars`, `--verdict`): "bulk finishes" rows with a hunter finisher in
every pull; "at the cast, released early or not at all: N below their band" well under w34's 9 of 31; no
under-star going off in a cast before hit − 4 s (w34: uld3 Big Bang 2 15 dead, uld6 Big Bang 1 4). Watch: wave-3
`late` releases (w34: 4 of 6, left out of that count), under-stars `above` their band at the cast (w34: 0), a
finisher that never reaches its star, the bulk's median speed.

## Round 13 (2026-11-25, windows 36-37 build ce636f992: round 12)

**Data.** `window36-algalon.md` (six pools), `window37-algalon.md` (two more C pulls); every pull's `--verdict`,
`--deaths`, `--stars`, `--constellations`, `--tankheal`, `--defensives` (uld3 w36/w37, uld6 w37), `--bigbang`
(uld3 w37). Scratch `alg13/`: `tanks.py` (pair intake and healing per second held), `raidheal.py` (raid damage
against raid healing, P1's first 200 s), `barrage.py`, `bdeaths.py`, `team.py` (star team casts in a span),
`blocks.py` (Ice Block and Deterrence spans, now `--defensives`).

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 A | `603_12_…_1795555471` | kill 6:29 | 4: on tank 3, star 1 |
| uld4 A | `603_7_…_1795555345` | wipe 7:05 | 32: loose 22, on tank 6, star 2, Big Bang, Smash (30 after Berserk) |
| uld5 B | `603_11_…_1795555409` | kill 6:17 | 3: on tank 3 |
| uld2 B | `603_9_…_1795555376` | wipe 7:14 | 31: loose 21, on tank 6, star, Dark Matter, Big Bang, Smash (28 after Berserk) |
| uld3 C | `603_10_…_1795555409` | wipe 5:32 | 32 in P1: loose 18, Barrage 6, on tank 5, star, Big Bang, Dark Matter |
| uld3 C | `603_13_…_1795556082` | wipe 6:53 | 33: loose 15, on tank 6, Barrage 4, star 4, Black Hole DoT 3, Big Bang |
| uld6 C | `603_8_…_1795555346` | wipe 7:19 | 32: loose 21, on tank 6, 5 others (30 after Berserk) |
| uld6 C | `603_14_…_1795556082` | wipe 6:02 | 33 in P1: loose 13, star 6, on tank 5, Barrage 4, Dark Matter 3, 2 others |

**Stop rules.** Not polished: A (uld1, 4 dead) and B (uld5, 3) killed on ce636f992, C did not. Not stuck: C's
collapse is picked for the first time.

**Verdict on round 12: held** in A, B and C. Under-stars below their band at the cast 7 of 49 (w34: 9 of 31): A 1,
B 2, C 4 (uld6 w36); one went off early in a cast with a death (uld6 w36 5:00.6, 1 dead; w34 22). Finishes ran in
every pull. Above their band: 2 (w34: 0), both C's wave-3 star 7 at Big Bang 2 (uld3 w36 17.9%, uld6 w37 18.7%),
8-9 ticks over, never reached by a finish. A finisher that never touched its star: uld3 w37 (lead above).

**Picked: C's wave-3 under-star going off after Big Bang 2's hit.** uld3 w36 3:43.7 (hit + 9.1 s, 15 under, the
disc died to a Barrage 0.9 s later and the DK holder 2.5 s later: the collapse), uld3 w37 3:39.6 (hit + 5.0, 19
under, 2 dead), uld6 w37 3:40.6 (hit + 6.1, 7 under, 3 dead). In each the bulk stalled after the 3:14 deadline
explosion: star 7 +1.5 then +0.3 %/s (uld3 w36), +0.9 then +0.1 (uld6 w37), against +2-3.4 before it. Bug: two of
the three team members stop attacking at that explosion.

- uld6 w37: the arcane mage Uldwah, 91.9% of a ~20 k pool, under the 21.5 k top roll, so the personal node pressed
  Ice Block at 3:14.46 (`algalon.personal`); it sat the full 10 s to 3:24.46, no heal landing (`team.py`). The MM
  hunter Uldwak's class Deterrence (`low health`, 3.5 s after the hit) stopped its shots 3:17.99-3:22.99.
- uld3 w37: Uldzah Ice Block 3:14.42-3:24.43 the same way; uld3 w36: Uldzak Deterrence 3:16.4-3:21.4.
- Across the 8 pulls: 39 Deterrences (20 on team hunters), every one after the hit, never ahead of one; 8 node Ice
  Blocks, 5 the team mage's, each held 10 s. `ClaimAlgalonExplosionPersonal` (`UldEncounter_Algalon.cpp`) never
  cancels the immunity, and no rule holds the class Deterrence node.

**Fix** (Algalon files only):

- `BreakSpentIceBlocks` in the tick: a personal-node Ice Block (`personalBlocks`) comes off once its star has left
  the scan, no star explodes on the bot within 4.5 s (the press lead plus the stacking span), outside the Big Bang
  cast (the hide run already strips it) and unphased; probe `algalon.unblock`.
- `algalon deterrence hold` blocks the class `deterrence` node for unphased bots in phase 1 he is not hitting
  (its parry stops his melee; none in w36-37 was on his victim); phased (Dark Matter) and phase 2 keep it.
- Reader: `--defensives` lists each Ice Block and Deterrence a bot raised on itself unphased in P1, the star team's
  share and the broken ones; verdict for a team member held over 2 s. Test `IdleButtons`.
- Doc: `docs/raids/ulduar/algalon.md` (Cooldowns: personal buttons; The trace).

10 and 25-man alike; a human's Ice Block and Deterrence are untouched (the map holds only the node's presses, the
block is a bot rule). Cost: a mage out of its block is exposed to a Barrage it would have ignored, at the same
health it would leave the block with; a low hunter loses a deflect it has never pressed in time.

**Questions for the user.** None.

**Next window should show** (`--defensives`, `--stars`, `--verdict`): "Ice Block and Deterrence … in P1, unphased"
with no Deterrence and every node Ice Block `broken by algalon.unblock` within ~1 s of its star (w36-37: 5-20 s of
team time per pull); Big Bang 2's wave-3 under-stars in their band at the cast, and no explosion within 16 s after
Big Bang 2's hit (w36-37: 3 of 4 C pulls); C a kill with at most 5 dead, A and B again. Watch: a mage dying to a
Barrage right after its block breaks, the finisher that never touches its star, P1 length against Berserk.

## Round 14 (2026-11-25, window 38 build 008c167b4: round 13)

**Data.** `window38-algalon.md` (six pools); every pull's `--verdict`, `--deaths`, `--stars`, `--defensives`;
`--constellations`, `--holes` (uld6), `--tankheal` (uld4); `--stars` on windows 36-37's 8 traces for the leftovers.
Scratch `alg14/`: `kitepeek.py` (handler, holes and constellations each second), `starhits.py` (one star's hits,
casts and health), `killshot.py` (hits of 3%+ on under-stars), `dropped.py` (paced kills dropped with the star alive).

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths by mechanic |
|---|---|---|---|
| uld1 A | `603_1_…_1795559380` | wipe 7:00 | 34: loose 15, on tank 7, star 3, other 3, Barrage 2, 4 others (26 after Berserk) |
| uld4 A | `603_4_…_1795559380` | wipe 6:16 | 33: loose 21, on tank 5, Barrage 5, Smash, other |
| uld2 B | `603_2_…_1795559380` | wipe 4:54 | 31 in P1: star 11, Barrage 8, on tank 5, loose 5, Smash 2 |
| uld5 B | `603_5_…_1795559381` | wipe 4:37 | 31 in P1: loose 11, star 9, Barrage 6, on tank 4, Smash |
| uld3 C | `603_3_…_1795559380` | kill 6:36 | 2: on tank 2 (Berserk) |
| uld6 C | `603_6_…_1795559382` | wipe 6:33 | 32: loose 13, star 11, Barrage 5, on tank 3 |

**Stop rules.** Not polished: C killed (uld3, 2 dead), A and B did not on this build. Not stuck: wave 3's leftovers
were picked in r8 (team spot) and r13 (team stalls); this third pick is a plan question, so a fourth pick with Q6
unanswered and the failure still on top is `stuck`.

**Verdict on round 13: held** in A, B and C. No Deterrence pressed unphased in P1 (w36-37: 39). Node Ice Blocks broken
by `algalon.unblock` after 1.2 s (uld1), 6.1 (uld2), 2.1 (uld4), 0.6 (uld6); uld5's cut by the hide run. The five that
ran 10 s were all the class `ice block` node at critical health (uld3 3:42 right after an explosion, uld4 4:20,
uld2/uld6 in collapses, uld5 off the team). C's wave-3 under-star above its band at Big Bang 2: 1 of 2 C pulls (uld3
1873 at 14.2%, off at hit + 6.1 s, 11 under, 0 dead; w36-37 3 of 4).

**Picked: wave 3's leftovers after Big Bang 2** (22 dead, the start of both B wipes). Plan change, not a bug.

- Wave 3 spawned three stars in all six pulls (wave 2's star alive at P1 + 136.5 in each), so its four-star row in
  `docs/raids/ulduar/algalon.md` was wrong (fixed).
- Under-stars toward Big Bang 2, planned at the spawn / in all: uld1 2/2 (1917 `late` at 71%), uld2 1/1 (`nosoak` at
  3:07: the shadow priest died to a Barrage at 3:05), uld3 1/2 (1873 above its band), uld4 0/1 (`early`: Arcane
  Missiles 5.1% + Explosive Shot), uld5 1/1 (`early`: the finisher's in-flight volley), uld6 1/3 (1907 `late` at
  50%). Landed in the window: 4 of 18.
- Bulk beyond the drain (median per pull): +2.3, +1.8, +1.4, +1.2, +2.0, +1.8, planned +5. `BulkWorkMs` puts each
  wave-3 star at ~48% to its line plus a 3 s switch, against cast − 5 s = 39 s left at the spawn: two need +2.9.
  uld6 added its second and third mid-cycle after spans of +4.5 and +4.0; uld1's two came off wave 1's bulk.
- Wave-3 stars off after Big Bang 2's hit (spawn read off "on the drain alone"): uld1 4:05.0 (0 dead), 4:14.7 (10
  under, 3); uld2 4:19.7 (1), 4:23.7 (18 under, 9); uld3 3:40.6, 4:06.3 (9 under, 0); uld4 4:04.9, 4:15.9 (0); uld5
  3:49.75 (12 under, 5), 4:07.6 (9 under, 3); uld6 4:05.6 (1). The kills (uld3 here, uld5 w36) had two as well and
  lost nobody: deaths follow the raid's health when they go off.
- In most pulls three members can't take two wave-3 stars ~48% each plus wave 2's deadline kill in 39 s. No speed
  bug found: pull medians match r8-r9's +1.6 to +3.0 (r9: walking ~30%, casting at the star ~40% of focus time).

**Not picked** (one pull each, leads in State): uld6's raid holes eaten before Big Bang 1 (4 dead); uld2's fallback
deadline on a 90% star; uld5's finisher overshoot and the 1838 kill at hit + 15.1 s; uld2's dropped paced kill.
Tank burst: Q2 stands (uld4: 95-104 k in 6 s, 30-37 k healed, the tank healers 19 yd off).

**Questions for the user.**

- Q6: on 25-man, from wave 3's spawn (P1 + 136.5 s) to Big Bang 2's cast (P1 + 180.5 s), add ranged to the star team,
  and how many? Wave 3's three stars should die under Big Bang 2. The team's speed decides how many the plan takes:
  two need +2.9 %/s beyond the drain and three members ran +1.2 to +2.3, so in 5 of 6 pulls two wave-3 stars were
  killed or drained between Big Bang 2's aftermath and Big Bang 3 on a drained raid (22 dead, both B wipes).
  One more member gives ~+1.6 to +3.1, two give ~+2.0 to +3.8. Cost: those damage dealers off him for ~44 s once per
  pull, about 3 s (one) or 6 s (two) of phase 1 against the enrage, partly repaid since the leftovers' deadline kills
  also take the team. The plan must then scale the speed it measured with three. Recommendation: two (five members),
  25-man only; 10-man unchanged.

**Next window should show.** No change this round: on this build, two wave-3 stars after Big Bang 2's hit in most
pulls again. Once Q6 is built: two wave-3 under-stars in Big Bang 2's window in most pulls, at most one wave-3 star
after its hit, explosion deaths between Big Bang 2 and 3 under window 38's 22, and P1 against 310-348 s.

## Round 15 (2026-11-25, no new pulls: window 38 build 008c167b4 still the newest)

**Data.** `window38-algalon.md` again; `--stars` focus spans on all six traces for the wave-3 spawn and Big Bang
1's last bulk span. No scratch scripts: the reader's focus spans now carry the team's size (below).

**Stop rules.** Not polished: on 008c167b4 only C killed (uld3, 2 dead). Not stuck: round 14 wrote the fourth pick
of wave 3's leftovers as a question, and the user answered it (Q6), so this round builds the answer instead of
picking the failure again.

**Verdict on round 14:** no change to judge (question only).

**Picked: Q6, wave 3's leftovers after Big Bang 2** (22 dead in window 38, both B wipes). Built as answered:

- `StarTeamReinforced` (`UldEncounter_Algalon.cpp:1159`): 25-man, the cycle toward Big Bang 2
  (`bigBangCount + 1 == …_STAR_TEAM_EXTRA_BIG_BANG`), outside the cast, and a living star first seen after Big Bang
  1's end. Wave 2 spawns at P1 + 76.5 s, before Big Bang 1's cast (P1 + 90), so the first star seen after its end
  (~P1 + 98) is wave 3's (P1 + 136.5; uld1, uld2, uld3 and uld6 opened their first wave-3 bulk at 2:42.6-2:42.9,
  P1 starting 0:26.1-0:26.3). It closes
  at Big Bang 2's cast, or earlier if every wave-3 star is dead.
- `ElectStarTeam` (`:1169`): fills the core (2/3) as before, then up to `…_STAR_TEAM_EXTRA_25` = 2 ranged only,
  kept in `starTeamExtras`; out of the window the extras leave and the core stays. 10-man unchanged.
- `TeamSpeed` (`:1229`): a measured speed's excess over the 1 %/s drain times team size now over team size when
  measured. The bulk's size is taken at its span start (`bulkFromTeam`, `:3355`; committed `:2965`), since the span
  ending at Big Bang 2's cast is committed after the team shrank; the paced kill speed's before `ElectStarTeam`
  (`:3305`), the team that worked the previous focus. Used by `BulkWorkMs` (`:2613`) and `FinishBand`'s fast
  bound (`:1507`). Outside the window the size is unchanged, so the scale is 1.
- Effect at the spawn: two wave-3 stars (~48% to the line each, plus a 3 s switch) fit cast − 5 s = 39 s from
  +2.91 beyond the drain; scaled 5/3 that needs +1.75 measured with three. Big Bang 1's last bulk span: uld3 +1.6
  (one at the spawn, the second once the 5-member speed commits at the first star's hand-off), uld6 +1.8 (two).
- Reader: `focus_rates` rows carry `team` (the `algalon.starteam` size at the span's start), `--stars` prints it
  per span and the bulk median per team size; test `test_each_focus_span_reads_the_star_team_size_at_its_start`.
- `docs/raids/ulduar/algalon.md`: wave-3 paragraph, the plan bullet and the star team paragraph.

Shared code: none.

**Watch.** The hand-off to the finisher stays at 5 ticks above the line; four members leaving a star instead of two
put roughly twice the in-flight damage on it (three: median 1.3-2.2%, p75 4-4.5%), so `early` releases of
wave-3 under-stars may rise. Extras also step off him for ~44 s once a pull: P1 length against window 38's
310-348 s.

**Next window should show.** `--stars`: focus spans at team 5 from ~P1 + 136.5 to Big Bang 2's cast, and their
bulk median against team 3's (expected +2.0 to +3.8 against +1.2 to +2.3); two wave-3 under-stars planned in most
pulls and in Big Bang 2's window, at most one wave-3 star off after its hit; explosion deaths between Big Bang 2
and 3 under window 38's 22 (uld1 3, uld2 10, uld5 8, uld6 1); wave-3 `early` releases not above window 38's two;
P1 not past 348 s. If `early` releases rise, the finish hand-off should scale with the team (a bug fix, not a
question).

## Round 16 (2026-11-25, window 46 build 37cc72a94: round 15)

**Data.** `window46-algalon.md`; every pull's `--verdict`, `--deaths`, `--stars`; `--defensives`, `--tankheal`,
`--tanks`, `--bigbang` on uld2, uld4, uld5, uld6; `--collateral` on uld3, uld4, uld6. Scratch `alg16/peek.py` (one
star's samples, hits and casts), folded into the reader as the early-release breakdown below.

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths (reader causes) |
|---|---|---|---|
| uld1 A | `603_1_…_1795602671` | kill 6:16 | 2: star 1, Barrage 1 |
| uld4 A | `603_4_…_1795602673` | wipe 6:52 | 34: loose 20, on tank 6, star 6, Smash, Big Bang |
| uld2 B | `603_2_…_1795602672` | wipe 6:36 | 32: loose 15, star 10 (9 after Berserk), on tank 5, Barrage 2 |
| uld5 B | `603_5_…_1795602674` | wipe 4:49 | 31: loose 15, on tank 6, Barrage 5, star 4, Big Bang |
| uld3 C | `603_3_…_1795602672` | wipe 5:09 | 33: loose 14, star 8, Barrage 6, on tank 4, Smash |
| uld6 C | `603_6_…_1795602675` | wipe 7:02 | 35: loose 21, star 7, Big Bang 3, Barrage 2, on tank, other |

**Stop rules.** Not polished: only A killed (uld1, 2 dead). Not stuck: the under-star hand-off was picked once
before (r12) and is the first pick of its margin.

**Verdict on round 15: held** for wave 3's leftovers after Big Bang 2. Team 5 bulk medians +3.4 (uld1), +4.2,
+2.7, +4.0, +2.8, +4.5 against team 3's +1.6 to +2.3. Wave-3 stars under Big Bang 2: uld1 2/3 (1879 `late` at 56%),
uld2 3/4, uld3 3/3, uld4 0/3, uld5 2/3, uld6 2/3. Off after its hit: 4 stars, 3 dead (w38: 22). A: uld1 held, uld4's
three went before Big Bang 2 instead (below); B held in both; C held in uld3, uld6's 1887 went `early` by splash.
P1 294-325 s where it ended (w38 310-348).

**Picked: under-stars released `early` after the finisher hand-off.** Bug. `HandOverFinish`
(`UldEncounter_Algalon.cpp:2873`) hands a bulk star over at 5 ticks over its line whatever the team's size;
`StopCastsAtLine` then cuts the leavers' casts, but no shot already flying, and a volley can cross the 5 ticks in
one 250 ms tick. `--stars` per early release (from its last sample over its band to the release):

- uld4 1844 (team 5): 46.2% at 2:53.937 (5.5 ticks over), Mind Blast + Explosive Shot to 41.9% by the next tick,
  hand-off 2:54.266; then Lightning Bolt 4.8% and Shadow Bolt 2.6% flying, 33.5% at 2:54.742: `early`, deadline
  kill 3:13.9 (8 under, 0 dead).
- uld4 1843 (team 5): hand-off 3:08.037 at 33.8%; Lightning Bolt 4.9% flying and the hunter's shots after its
  latch cleared, 7.5%: 19.7%, 0.4% under the release line; chewed into Big Bang 2's cast at 3:29.5 with a meteor
  live (11 hit, 4 dead, 1 more to the meteor).
- uld2 1925 (team 3): hand-off 4:22.115 at 47.5%; Arcane Missiles 7.6% still flying: `early` 4:26.4 at 33%.
- uld3 1918 (team 3): 5.0 ticks over its line, a hair over the hand-off, from 3:54.755 to 3:55.966 with three
  casts under way; Arcane Blast 6.3% and Chimera Shot 2.9% landed 30 ms apart, Lightning Bolt 4.3% 0.4 s later:
  73.5 → 60%. 1919: Arcane Blast 6.3% crossed its line before the hand-off, then Aimed Shot 2.6% and Mirror
  Image. Both `early` 60.4 s before the cast; deadline kills 4:13.9 (0 dead) and 4:30.3 (10 under, 4 dead with 3
  healers), the pair dead by 4:46.
- uld6 1887 (team 5): in its band at 3:03 after the finish; Living Bomb 2.0% from an off-team mage, Ignite,
  Wandering Plague: splash, a lead.

**Fix** (Algalon files only):

- `FinishHandOverHp` (`:2866`): the hand-off margin is 2.5 ticks per team member (`…_UNDER_FINISH_TICKS` × size /
  `…_STAR_TEAM_10`): 5 for two (10-man unchanged), 7.5 for three, 12.5 for five. Replay by hand: 1844 hands over
  at 53.9% (2:52.927), before the Arcane Blast, Mind Blast, Shadow Bolt and Lightning Bolt that took it under; 1918
  at 3:54.755, cutting Arcane Blast and Lightning Bolt; 1919 at 82.2%, before its Arcane Blast; 1925 2.5% higher,
  so its Arcane Missiles end near the line.
  Cost: the finisher alone does 2.5% (team 3) or 7.5% (team 5) more, ~1-4 s beside the team's next star. A
  cycle's last star has none, so its finish runs against the cast: w46's lone finishers did 0.7-4 %/s beyond the
  drain, and uld3's 1871 (team 5, last of Big Bang 2) reached the cast at 9.4%, its band's top, after a 4.4 s
  finish at 0.7 %/s; at 12.5 ticks it hands over ~4 s earlier and meets the cast ~6 ticks over its line (review).
- Reader: `--stars` prints under each `early` release who hit it from its last sample over its band to the
  release (`team`, `left`, `finisher`, `off`), the team's size and the hand-off; finish rows carry the team's size.
  Tests: `UnderOvershoot`, `UnderFinish` updated.
- `docs/raids/ulduar/algalon.md`: the Bulk bullet.

Bots only (the team never takes a human), so a player changes nothing; 10-man keeps 5 ticks.

Shared code: none.

**Not picked:** under-stars in the cast catching runners (~10 dead, leads); B's holders at P1 + 162-164 s (Q2).

**Next window should show.** `--stars`: `early` releases under w46's 6, none with `left` over 2.5% per team member;
finish rows at team 5 and 3 with the rest of the team under 5%; wave-3 under Big Bang 2 at least w46's 12 of 19;
under-stars `above` their band at the cast not over w46's 0 (the longer finish is the risk), no rise in `late`. One
`above` on a cycle's last star (Big Bang 2 at team 5 first) means the hand-off margin needs a cap by what the lone
finisher can do before the cast (a bug fix).

**Review.** Trace rows bear out 1843, 1844 and 1925: the `cast` row is stamped at the cast's start, and the
Lightning Bolts, Arcane Blasts and Shadow Bolt that crossed the line were still casting at the earlier hand-off
(1843, 1844), where the cut takes them; 1925's Arcane Missiles were all flying by 4:21.2. The new reader and
fixture docstrings went (comments rule); the last-star risk went into the cost line and the watch above.

## Round 17 (2026-11-25, window 48 build d9964f052: round 16)

**Data.** `window48-algalon.md`; `filler47-algalon.md` (six more pulls on r15's 37cc72a94); every w48 pull's
`--verdict`, `--deaths`, `--stars`; the new `--melee` on all 12 traces. Scratch `alg17/` (P1 damage by role from
`snap.u[11]`, melee distance to him with walk-guard vetoes), folded into `--melee`.

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths (reader causes) |
|---|---|---|---|
| uld1 A | `603_9_…_1795607892` | kill 6:42, P1 309 s | 8: on tank 3, Barrage 2, loose, Smash, Big Bang (3 after Berserk) |
| uld4 A | `603_10_…_1795607892` | wipe 7:03, P1 331 s | 33: loose 21, on tank 6, Barrage 2, star 2, Smash, Big Bang (28 in P2) |
| uld2 B | `603_11_…_1795607912` | wipe 6:23 in P1 | 30: star 12, loose 9, on tank 5, Barrage 4 |
| uld5 B | `603_7_…_1795607871` | wipe 7:12, P1 325 s | 32: loose 21, on tank 7, Dark Matter 2, star, Big Bang (31 in P2) |
| uld3 C | `603_12_…_1795607913` | wipe 6:03 in P1 | 32: Barrage 11, star 8, loose 7, on tank 4, Black Hole DoT 2 |
| uld6 C | `603_8_…_1795607872` | wipe 6:00 in P1 | 34: star 13, Barrage 7, loose 7, on tank 6, other |

**Stop rules.** Not polished: A's kill had 8 dead, B and C no kill. Not stuck: melee held off by holes is a first
pick; the finisher hand-off its second (r16, r17), each time a different margin.

**Verdict on round 16: held for its target.** `early` releases 5 in 4 pulls (w46 6 in 4): uld1 1604, uld4 1605 and
1932, uld2 1595 (team 3), uld5 1852 (team 5); `left` 0.8-6.0% each, inside the 7.5 / 12.5 margin, and the share
over it came from the finisher, a hunter in every pull: Explosive Shot ticks after its finish ended (2.4-6.0%,
read as `left`), Chimera 3.5%, Kill Shot 3.6%, Auto Shot 1.5-2.1%. A 3, B 2, C 0; 1 dead of them (uld4 1932's
deadline kill). The watched risk came true once: uld6 1865 (C, team 5, Big Bang 2's last star) went to the finisher
7.9 s before the cast at 28.5% after wave 2's deadline kill held the team 3:11-3:15; alone it did +1.2 %/s beyond
the drain where it needed ~1.5: 11.3% at the cast over its 9.6% top, off 1.1 s after the hit, 23 hit, 6 dead.
Wave 3 under Big Bang 2: 8 of 15 (w46 12 of 19); `late` 5 (uld1 1873, uld2 1847, uld3 1851 and 1852, uld5 1851),
each after wave 2's deadline kill (lead).

**Picked: melee held off him by a hole (the Berserk wipes).** Bug: the strategy keeps melee on him, but nothing
brings a held one in.

- P1 damage by role (`snap.u[11]`): melee 43.8 k/s (uld4), 48.8 (uld5) against 52.0-57.8 in the kills (w48 uld1,
  f47 uld4, uld5); ranged 63-68 in all. Same roster on uld4: Ulduan (ret) 4.2 k/s against 7.0, Ulduah (DK) 4.5
  against 5.9.
- uld4: the star at 4:11.1 died 8.4 yd from Ulduaf, a hole 11 yd from him on the melee side. After the 4:18 meteor
  dodge Ulduan, Ulduah and Ulduar stood 30 yd off him until Big Bang 3 (42 s), then 38-49 yd off from 5:07 to
  phase 2 (50 s): `algalon walk guard` vetoed `reach melee` and `set behind`, the stop point 11.83 yd along their
  bearing lying 7.0 yd from the hole (< 7.5). `AlgalonWalkGuardMultiplier` (`UldMultipliers_Algalon.cpp:348`)
  only holds, and `RawSlot` (`UldEncounter_Algalon.cpp:1983`) gives a released melee bot no spot.
- `--melee` P1 seconds blocked (outside Big Bang casts): w48 uld4 526, uld5 262, uld3 73, uld6 55, uld2 6.5, uld1 0;
  f47 uld1 375, uld6 157, uld4 136, uld2 110, uld3 29, uld5 0. P2: f47 uld3 351 (Worm Hole across their way, P2
  99.7 s into Berserk), w48 uld4 146. P1 324-331 s with over 220 s blocked; 301-309 s in the kills.

**Second, small and independent: the hand-off cap** r16 named for one `above` on a cycle's last star (bug).

**Fix** (Algalon files only):

- `MeleeHoleSpot` (`UldEncounter_Algalon.cpp`), a `RawSlot` branch `melee` after `nearhole` and the star team's:
  a melee bot (no tank, not phased) on him, out of his melee range, whose straight way in the walk guard holds,
  gets the nearest of 16 points 3 yd inside his melee range (`ULDUAR_ALGALON_MELEE_SPOT_INSET`) in the room and
  8 yd clear of holes, a straight walk first; the raid position action walks it (detour round holes as a slot).
  Back in reach, or once its straight way in clears, the branch ends and the generic melee takes over.
- `FinishHandOverHp`: the margin is at most the finisher alone's work by 3 s before the cast (the bulk's closing
  speed, `BulkClosingPctPerSec` split out of `BulkWorkMs`, over the team's size); none under 3 s. uld6 1865 by hand:
  at r16's hand-off, 3:18.8, it stood ~11.7% over its line with 7.9 s to the cast, where the finisher
  alone closes at most ~4.9% (5 %/s capped closing over 5) by cast − 3 s, so the team keeps it; at the team's
  +3.1 %/s on it (3:00-3:11) the hand-off comes ~3:22.3 with under 1% left. A team slower than that (+0.5 %/s
  3:15-3:18, back from the deadline kill) still leaves it above its band at the cast.
- Reader `--melee` (per melee bot and phase: in reach / blocked / out, melee-spot seconds) and a verdict at 10 s
  blocked in a phase; tests `MeleeWayIn`. `docs/raids/ulduar/algalon.md`: walk guard, Bulk bullet, the trace.

Bots only, so a human melee or tank changes nothing; 10-man runs the same geometry. Shared code: none.

**Not picked:** finisher overshoot by its own shots (5, 1 dead); wave 2's deadline kill making wave 3 `late` (lead);
Barrage; Q2.

**Next window should show.** `--melee` P1 blocked under 20 s a pull (w48 up to 526) with `spot` seconds where a
hole sat by him, P2 blocked near 0; P1 under ~310 s where P1 deaths stay ≤ 5, and A and B pulls reaching P2 killing
before Berserk. `--stars`: no under-star `above` its band at the cast (w48 1) and `early` not above w48's 5.
Regression watch: a stray phase from `algalon raid position action` in `--phasing` (the spot walk into a field).

## Round 18 (2026-11-25, window 50 build 0200b8827: round 17)

**Data.** `window50-algalon.md`, `window48-algalon.md`; every w50 pull's `--verdict`, `--deaths`; `--stars`,
`--smash`, `--melee`, `--phasing` on all 12 w48/w50 traces. Scratch `alg18/` (window flips with the channel cast
before them), folded into `--stars` as the bulk breaks.

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths (reader causes) |
|---|---|---|---|
| uld1 A | `603_18_…_1795613849` | wipe 6:18 in P1 | 34: loose 14, star 7, Barrage 6, on tank 6, Smash |
| uld4 A | `603_13_…_1795613694` | wipe 6:55, P1 312 s | 33: loose 17, on tank 6, star 4, Smash 2, other 2, Dark Matter, Big Bang |
| uld2 B | `603_15_…_1795613725` | wipe 6:16 in P1 | 30: loose 12, star 5, Barrage 5, on tank 5, Smash 3 |
| uld5 B | `603_14_…_1795613703` | wipe 4:36 in P1 | 31: loose 21, on tank 4, star 3, Barrage 2, Smash |
| uld3 C | `603_17_…_1795613788` | wipe 5:18 in P1 | 33: star 8, Barrage 7, Smash 5, on tank 4, loose 4, Black Hole DoT 2, Dark Matter 2, Big Bang |
| uld6 C | `603_16_…_1795613747` | wipe 6:54, P1 333 s | 32: star 9, loose 9, on tank 5, Black Hole DoT 3, Barrage 2, other 2, Smash, Big Bang |

**Stop rules.** Not polished: no kill. Not stuck: this round backs out a regression rather than picking a failure;
the finisher hand-off has now been touched in r16, r17 and r18, so a fourth round on it calls stuck.

**Verdict on round 17, per part.**

- Melee spot: **held.** `--melee` P1 seconds blocked by a hole (outside the casts): uld1 3.0, uld4 5.3, uld5 26.7,
  uld2, uld3, uld6 0 (w48: 6.5-526); P2 at most 1.7; spot seconds 0-10.8 a pull. No stray phase from the spot walk
  (`--phasing`: one stray, a tank face). A and B: no pull reached P2 with ≤ 5 P1 deaths (uld4 13, uld6 12), so its
  effect on P1 length is untested.
- Hand-off cap: **regressed, backed out.** Judged by mechanism, not by kill rate: the capped margin is 0 from 3 s
  before the cast and, for a 5-member team at +2.5 %/s, about half a tick per second left before that (6 at
  15 s, against r16's 12.5), so the team kept Big Bang 2's last star to the end; `--stars` shows each failure on
  that path, w48 none:
  - uld3 1840 (C): no hand-off; Uldzak's Kill Shot 7.7% from 11.6% 1.8 s before the cast, `early` at 3%, off in
    the cast at 3:26.7 on 23 outside a field (19 not yet hiding); 7 dead by 3:33, the pull fell from there.
  - uld4 1873 (A): no hand-off; Shadow Bolt 6.4%, Arcane Blast 4.1%, Mind Flay 2.4% from 28.8% to 16.5% 14.6 s
    before the cast, `early`.
  - uld5 1888 (B): no hand-off; 76 → 20% by 3:21.9 at +2.9 %/s, then idle: Uldval's Drain Soul on it under 25%
    zeroed `BulkLeftHp` through `pendingHp`, `UnderBulkStar` returned none, the window fell to `raidhp`,
    `StopCastsAtLine` cut the channel, and the bulk came back 0.3 s later, three times (3:21.9, 3:23.4, 3:24.5).
    14.4% at the cast over its 9.6% top, off 6.1 s after the hit on 22 (17 under the line, 2 dead); every tank dead
    by 3:54, loose 29 s, 19 dead. uld3's 1840 shows the same flips twice (3:20.0, 3:21.4).
  BB2 under-stars `early` 4 (w48 1), `above` 1 (w48 1); all cycles `early` 9 (w48 5).

**Picked: the backout** (bug: the cap broke the finisher hand-off r16 set up). `FinishHandOverHp` and
`HandOverFinish` (`UldEncounter_Algalon.cpp`) are r16's again: 2.5 ticks over the line per team member, no cap;
`BulkClosingPctPerSec` folds back into `BulkWorkMs`. The code now differs from d9964f052 only by `MeleeHoleSpot`.
r16's one last-star `above` (uld6 1865) stays a known risk.

**Reader.** `--stars` lists the bulk broken off for 2 s or less and back, with the last cast on its star in the
400 ms before (`bulk_breaks`), test `BulkBreaks`. `docs/raids/ulduar/algalon.md`: the Bulk bullet loses the cap and
records why; the `pendingHp` sentence records a channel's ticks.

Bots only, 10 and 25 alike; a human changes nothing. Shared code: none.

**Not picked:** the Drain Soul `pendingHp` flip (a lead: seen only under the cap); Cosmic Smash in Big Bang 2's
hide (8 dead at 3:30, most left low by Big Bang 2's stars); tank burst (Q2); Barrage.

**Next window should show.** `--stars`: Big Bang 2 under-stars with a hand-off before the cast (no `team, no
hand-off` `early`, w50 2), `early` back to w48's 5 or under across all cycles (w50 9), `above` at the cast at most
1, no bulk breaks to `raidhp`/`gap` (w50 5). `--melee` P1 blocked under 30 s a pull. Fewer Smash deaths at 3:30
(w50 8) once Big Bang 2's stars stop draining hiders. A and B pulls reaching P2 with ≤ 5 P1 deaths end P1 under
~310 s.

## Round 19 (2026-11-25, window 51 build c9b718c29: round 18)

**Data.** `window51-algalon.md`, `window50-algalon.md`; every w51 pull's `--verdict`, `--deaths`, `--stars`,
`--melee`, `--smash`; `--holes` on the 30 traces of windows 46-51; `--constellations` on uld1, uld5, uld6. Scratch
`alg19/` (the geometry of each eat, the shelter re-pick, the taunt line), folded into `--holes`.

| Pool | Trace `603_*_algalon-the-observer_*` | Out | Deaths (reader causes) |
|---|---|---|---|
| uld1 A | `603_21_…_1795618922` | wipe 5:51 in P1 | 32: star 9, Barrage 8, loose 7, on tank 6, Smash, BH DoT |
| uld4 A | `603_23_…_1795618973` | kill 6:09 | 4: star 3 (Big Bang 2's runners), Big Bang |
| uld2 B | `603_19_…_1795618880` | wipe 7:11, P1 320 s | 31: loose 15, star 5, on tank 4, Dark Matter 4, Barrage, BH DoT, Big Bang |
| uld5 B | `603_24_…_1795619014` | wipe 5:45 in P1 | 31: loose 20, star 4, Barrage 3, on tank 3, Big Bang |
| uld3 C | `603_20_…_1795618899` | kill 6:42 | 10: on tank 5, star 2, Barrage 2, Big Bang |
| uld6 C | `603_22_…_1795618942` | wipe 4:10 in P1 | 32: star 11, loose 11, on tank 6, Smash 2, Barrage 2 |

**Stop rules.** Not polished: B has no kill, C's has 10 dead. Not stuck: the hand-off (r16-r18) is left alone and
this pick is new. Constellations closing the raid's holes were picked by other routes in r4 (built r5, Q4 (a)) and
r11 (Q4 (b)); a fourth round on that symptom calls stuck.

**Verdict on round 18 (the hand-off backout): held.** Against its Next window list:

- Big Bang 2's under-stars in band with a hand-off in uld3, uld4, uld5; one `team 5, no hand-off` `early` (uld1
  1880, an Arcane Blast 5.6% 8.6 s before the cast; w50 2). uld2's three went `late` (31/68/20%, 11-14 s before the
  cast) after wave 2's deadline kill took the five off them (2:47-2:53): the fight model's lead, not the hand-off.
- `early` over all cycles 4 (w50 9, w48 5), `above` at the cast 1 (uld1 1881, 9.8% over 9.6), bulk breaks 3 and
  none from a channel (w50 5).
- `--melee` P1 blocked 0-24 s a pull. No Smash deaths at 3:30 (w50 8); uld4 lost 3 there to Big Bang 2's
  under-stars going off in the cast on 5 runners outside a field (lead).
- uld4 reached P2 with 4 P1 deaths at P1 288 s and killed 17 s inside Berserk.

**Picked: the raid's only hole closed before Big Bang 1, then `urgent`'s cascade** (the uld5 and uld6 wipes).

- `--holes`: the shelter hole closed at 1:38.5 (uld5), 1:39.5 (uld6), 1:41.4 (uld1), w50 uld1 1:40.0, uld5 1:49.5,
  w46 uld6 1:44.2; none in the other 17 pulls of windows 46-48. `urgent` then kills `LowestStar`: uld5 1594 died 1:42.9 and closed 1:43.7, uld6
  1602 1:43.6 and 1:44.5; the third (1593 4.6 s later, 1603 3.9 s later) hit 18-19 under the line with a meteor
  live: 4 and 8 dead, 2 healers each, then the tanks.
- 5 of the 8 crossed the hole to the handler: uld1 (the DK's Icy Touch at 1:39.7 from 11.2 yd off the hole, across
  at 3.6 yd up), w50 uld1 (taunted from 19-30 yd), w50 uld5 (handler 8.8-11.3 yd off, gather), uld5 1594 (taunted
  across the dying star at 1:40.0), uld6 1602 (handler held them 4.9-7.8 yd from it as it died). The others: a dive
  past the hole (uld6 1:39.5), the swap tank's Consecration (uld5 1:38.5).
- Code: `GetAlgalonHandlerConstellation` chose `taunt` for any loose one and `AlgalonConstellationTauntAction` cast
  the class taunt, else `Attack`, from wherever the handler stood, line unchecked (the off-tank's is,
  `ConstellationPathClear`); holding with no spare hole (`kept`) it stood anywhere.

**Bug**: the strategy keeps the raid's holes off the kite with Big Bang due; the handler's taunts and held ones
did not. **Fix** (`UldEncounter_Algalon.cpp/.h`, `UldActions_Algalon.cpp`, `UldDefinition_Algalon.cpp`): raid
points are `IsRaidShelterHole`'s holes and, while `urgent` runs, `LowestStar`. `TauntLine`: a loose one's line to
the handler must clear them by 7.5 yd, else the handler walks to the nearest spot 12 or 20 yd from it whose line
clears them by 8-9.5 yd, 12 yd off them, 8 off every hole, clear of meteors, out of his reach (`side`); with none
(`blocked`) it leaves it, `AlgalonMayDamage` vetoing its damage, and the kite movement rule holds the generic
movers. `KeepSpot`: holding any with no spare hole or gathering, within 12 yd of a point it walks away to the
widest spot 14 yd off (`clear`, the kite action). Nothing changes outside the 60 s reserve or `urgent`. Replayed
on the 8 eats: the line passed 0.2-4.7 yd from the hole; a side spot lay 18-35 yd from the handler for all but uld5
1:38.5 (`blocked`). Dropped before build: re-picking the shelter star away from constellations, which changed no
re-pick within the tanks' 35 yd reach in windows 46-51.

**Reader.** `--holes` lists each raid hole a constellation closed with Big Bang due (`raid_holes_lost`; test
`test_a_raid_hole_closed_with_big_bang_due_names_the_eater_and_the_handler`); `side` and `clear` are kite stages.
w50-51: 17 in 12 pulls, 8 before Big Bang 1. `docs/raids/ulduar/algalon.md` records the rule.

Bots only, 10 and 25 alike; the handler is always a bot. Shared code: none.

**Next window should show.** `--holes`: no raid hole closed before Big Bang 1 by one on the handler (w50-51: 5),
and the rest only dives or a swap tank's pull. No `urgent` kills 4 s apart before Big Bang 1 (w51 uld5, uld6).
`algalon.kite` shows `side`/`clear`, `blocked` rare; `--constellations` still 0 on a healer at each cast; hole
stock at Big Bang 2 and 3 not lower.

## Round 20 (2026-11-25, window 53b build ed8522b9b: round 19)

**Data.** `window53b-algalon.md` (30 pulls, uld1-uld30); every pull's `--verdict`, `--deaths`, `--phases`,
`--holes`, `--stars`, `--constellations`, `--bigbang`. Scratch `alg20/`: per-role damage on him by second around
each hit, melee reach around each cast, each hider's phase time against each in-cast star death, and each hider's
cast at the cast start against its first `algalon.hide` row (folded into `--bigbang` as `pinned_hiders`).

Deaths per pull: the compositions table in State (window report for the full list).

**Stop rules.** Not polished (A 5, B 1, C 3 of 10). Not stuck: stars going off in a cast on hiders were picked in
r6 (the meteor wait, released stars) and r10 (stars in the cast's first seconds); this is the third pick on that
symptom, by a new cause. A fourth calls stuck.

**Verdict on round 19 (the handler's taunt line and keep spot): held.** Raid holes a constellation closed with Big
Bang due, before Big Bang 1: 5 in 30 pulls (w50-51: 8 in 12), one with the eater on the handler (uld1 1:44.7,
`kept`; w50-51 5); the rest dives on healers 12-26 yd off (uld23 1:40.6, uld25 1:35.5, uld29 1:40.5) and one on
nobody (uld23 1:43.6). No `urgent` cascade before Big Bang 1 (w51 uld5, uld6 wipes): urgent kills killed 4 in 30
pulls. `algalon.kite` `side` 174.5 s in 29 pulls, `blocked` 58 s in 26, `clear` 22.4 s. Holes at Big Bang 1: one in
29 pulls (unchanged).

**Picked: under-stars going off in a Big Bang cast on hiders still outside a field** (47 dead in 17 pulls, the uld12
and uld13 wipes, and phase 1 deaths behind Berserk). Berserk ranks first but is no single bug (State).

- In-cast star deaths at hit − 5..−3: 49 stars, 119 hits on hiders; at hit − 2.5 or later: ~155 stars, 15 hits.
  35 hiders died to them (tanks and soakers aside).
- Hider phase times (P1 casts, 1718 hider-casts): 78% by hit − 4.5, 90% by − 4.0, 96% by − 3.0, 35 never.
- Hiders mid-cast (a spell with a cast time) at the cast start: 438 of 1718, ~1 s left (p90 1.6, max 2.25 s; Shadow
  Bolt, Steady Shot, Chain Heal, Arcane Blast, Incinerate, Lightning Bolt). Their first `algalon.hide` row came +0.9
  (healers) / +1.05 s (ranged) after the cast start, p90 +1.8, against +0.24 s (p90 +0.36) for the rest, right as
  the cast ended (uld10 Big Bang 3: Uldeaj's Steady Shot to 4:58.92, run 4:59.09; Uldeag's Frostbolt to 4:59.12,
  run 4:59.22; both phased at hit − 3.6). Phased after hit − 4: 22-25% of them against 8-13%. They took 68 of the
  157 in-cast star hits on hiders and 13 of 35 deaths.
- Cause: `PlayerbotAI::UpdateAI` runs no trigger while a spell prepares (docs/engine/pitfalls.md). The hide action
  breaks a cast pinning the feet (`BreakCastPinningTheFeet`, `UldActions_Algalon.cpp:25`), but only once it runs,
  after the cast; `AlgalonHideCastMultiplier` holds only casts started in the cast.

**Bug**: the hide means every hider to start its walk once its slack is gone; one mid-cast starts when the cast
ends. **Fix** (`UldEncounter_Algalon.cpp/.h`): `BreakHidersCasts`, on the encounter tick during the cast: each bot
able to stay out whose movement its cast prevents, outside 4.5 yd of its shelter hole and with
`AlgalonShouldRunForShelter`, gets `RequestSpellInterrupt` (the ToC pattern), noted once per cast
(`algalon.hidebreak`, the spell id; `hideCastBreaks`, cleared at each cast start). The soaker and backup stay out
(`AlgalonStaysOut`), a bot with slack left keeps casting. Bots only, 10 and 25 alike; a human is never touched and
changes nothing for the bots. Shared code: none.

**Reader.** `--bigbang` per cast: hiders mid-cast at the cast start with each spell's time left, `run` start, break
and phase time, and how many of them and of the rest, tanks aside, phased under 4 s before the impact or never
(`pinned_hiders`, `hide_runs`, `phase_lead`; test `PinnedHiders`). `docs/raids/ulduar/algalon.md` records the rule
and the key.

**Not picked.** Berserk's melee tax (lead 1, ~9 s of P1 a pull); the 22 yd `nearhole` pulse misses (lead 2); wave 3
`late`; star kills on a drained raid; Barrage; Q2.

**Next window should show.** `--bigbang`: `algalon.hidebreak` rows, each broken hider's `run` before its spell's
time left ran out; phase 1 mid-cast hiders phased under 4 s before the impact or never, tanks aside, down to the
rest's share (w53b 81 of 513, 16%, against 118 of 1209, 10%; with 1 s or more left 46 of 150, 31%). Hider phase
times by hit − 4 above 90% (w53b 90.2%). In-cast star hits on hiders below 157 and deaths below 35 per 30 pulls,
the mid-cast share well under 68 hits / 13 dead. Watch: healing on the pair in the cast (a broken Chain Heal or
Greater Heal), Big Bang hits on hiders.

## Round 21 (2026-11-26, window 55c build 2676bc65a: round 20 and the boss folder refactor)

**Data.** `window55c-algalon.md` (30 pulls, uld1-uld30; uld1's trace `603_68_…_1795693157` is missing from its pulls
table); every pull's `--summary`, `--verdict`, `--bigbang`, `--deaths`, `--melee`, and w53b's `--summary`,
`--verdict`, `--bigbang` for like counts. Scratch `alg21/`: melee out-of-reach seconds against the smash waves, his
move and the nearest meteor per wave, spots in his reach clear of every meteor (the first folded into `--melee`).

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 3, B 1, C 2 of 10). Under-stars going off in a cast were picked r6, r10 and r20 and
are still there: stuck by the rule, left alone, reported. Berserk is picked by a new cause (r17 took melee held off
by holes; this is Cosmic Smash), so the lane is not stuck.

**Verdict on round 20 (the tick breaks pinned hiders' casts): held** in every composition. P1 casts, tanks aside,
mid-cast hiders phased under 4 s before the impact or never: A 1 of 198, B 5 of 181, C 6 of 160 (12 of 539, 2.2%;
w53b 81 of 513, 16%); the rest 54 of 1243 (4.3%; w53b 106 of 1185, 9%); 280 casts broken. Phased by hit − 4: 96%
(w53b 90%). In-cast star hits on bots outside a field did not drop (347 against 290; Big Bang 1 169/120, 2 44/83,
3 134/87): the large ones are stars dying 0.7-3.2 s into the cast, before any runner could reach a hole, which no
hide timing reaches (failure 2). Median deaths 30.5 against 19.5, kills 13 against 15, P1 median among pulls
reaching P2 310 against 307 s: one build, no regression called, and no failure traced to the refactor.

**Picked: Berserk, through melee out of his reach in every Cosmic Smash wave.**

- `--melee` P1 out of reach with no hole across the way in: 14,949 s in 30 pulls against 49,909 s in reach;
  8,985 s of it (~300 s a pull, 14% of melee P1 seconds) from a wave's markers to 3 s past its impact; `nearhole`
  0-227 s a pull, `stage` ~60 s.
- uld10 Uldeah 3:51.5-4:00.1: dodge `clear` from 12.3 yd to 35.6 yd off him at (1646,-312) while the holder dragged
  him 15 yd west; still 3:53.5-3:56.5 under `algalon smash hold` (it vetoes `reach melee` within 19 yd of a marker),
  then the walk back after the impact: 8.6 s out. Four more such stretches for that bot in P1.
- Cause: `FindAlgalonSmashDodge` (`AlgalonDodge.cpp`) prefers ground near the bot's slot (`GetAlgalonDodgeAnchor`);
  a melee bot on him has none (`RawSlot` gives no kind), so the sweep takes the first passing bearing of the nearest
  clear ring, a fixed compass way, often away from him, and the hold keeps it there until the impact.
- 273 P1 waves outside the casts: meteors land a median 8.5 yd from him; a spot within 9 yd of him 15 yd clear of
  every meteor in 185 (68%), 10 yd clear in 86 more; he moved over 5 yd in 81.

**Bug**: the strategy keeps melee on him, but the dodge walks them out of his reach when a clear spot inside it
exists. **Fix** (`AlgalonDodge.cpp`): with no dodge anchor, a melee bot (not ranged, not a tank, unphased) whose
target is him first sweeps for the nearest spot 15 yd clear of every marker and 8 yd of every hole, its path clear
of holes, within his melee range less 3 yd (`ULDUAR_ALGALON_MELEE_SPOT_INSET`), ties going to the spot nearest him
(`algalon.dodge` `reach`); none, the old sweep. A hider's hole in a cast keeps priority. Bots only, 10 and 25 alike;
a human is never moved and changes nothing for the bots. Shared code: none (the sweep's accept hook existed).

**Reader.** `--melee` splits out-of-reach seconds by cause: `smash` from a wave's markers to 3 s past its impact
(spot none or smash), else the spot held (`melee_out_causes`; test
`test_out_of_reach_seconds_split_by_cosmic_smash_and_spot`). `docs/raids/ulduar/algalon.md` records the rule, the
key and the split.

**Not picked.** Under-stars in a cast (stuck); the `nearhole` wait (lead); star kills on a drained raid; Barrage; Q2.

**Next window should show.** `algalon.dodge` `reach` in every pull; `--melee` P1 `smash` seconds well under w55c's
~300 a pull (aim ≤ 150) and in-reach seconds up; Smash deaths not up (w55c 25 in 13 of 29 pulls); P1 median among
pulls reaching P2 down from ~310 s toward 300, fewer Berserk wipes. Watch: melee dying to Smash or a dying star
after a `reach` dodge, and melee stepping into a hole's field.

## Round 22 (2026-11-26, window 56 build 6d49b57ea: round 21)

**Data.** `window56-algalon.md` (30 pulls, uld1-uld30); every pull's `--summary`, `--phases`, `--verdict`,
`--melee`, `--deaths`; `--stars` on uld4, uld12, uld18, uld28; `--bigbang` on uld19, uld25, uld28, uld30; `--smash`
on uld20, uld27; w55c's `--melee` (`alg21/`) for like counts. Scratch `alg22/`: star deaths by planner window with
the dead each took, the raid under the explosion line over time, melee `nearhole` leave and settle times (the
first folded into `--melee`).

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 4, B 5, C 3 of 10). Stuck, left alone: under-stars in a cast (r6, r10, r20) and,
newly called, star kills on a drained raid (r2 `recovery`, r3 carried kill, r7 `smashrecovery`; still 39 P1 dead to
focus kills). Berserk is picked by a third cause (r17 holes, r21 Cosmic Smash): allowed, a fourth calls stuck.

**Verdict on round 21 (melee dodge Cosmic Smash inside his reach): held, partly**, in every composition.
`algalon.dodge` `reach` in all 30 pulls (30-140 changes a pull). P1 out of reach in a wave to 3 s past its impact:
A 267 → 203 s a pull, B 309 → 241, C 324 → 232 (all 8,733 → 6,765, −23%; aim ≤ 150 missed); in reach A 1544 → 1788,
B 1676 → 1754, C 1737 → 1754. Smash deaths 25 in 13 of 29 pulls → 13 (`--deaths`; 17 by killing blow, 9 pulls). P1
among pulls reaching P2: median 306 s (w55c ~310); Berserk wipes 8 (w55c 11); kills 16 (13).

**Picked: Berserk, through melee waiting on `nearhole` before each cast.**

- `--melee` P1 out of reach on `nearhole`: 0-227 s a pull, mean 98 (all 30: 2,933 s).
- uld20 Big Bang 2 and 3: all 8 melee took `nearhole` 14.0-14.8 s before the cast and stood still 1.5-4.0 s later;
  `--melee` `nearhole` 212 s, the pull's P1 351 s.
- All 30 pulls: per leave, median lead 11-14.5 s before the cast, walk done in a median 2-4 s (p90 up to 10 s);
  2,883 melee seconds standing on the spot before the cast, ~96 a pull.
- Cause: `FarHoleSpot` (`AlgalonPositions.cpp:85`) gates every bot on `BigBangDueWithin(…_FAR_HOLE_SECONDS = 15)`, a
  lead set for ranged 45-64 yd from the only hole (doc). Melee lose all damage there; ranged mostly keep casting.

**Bug**: the strategy keeps melee on him until the walk to their hole is due, but the far-hole approach takes
them off ~11 s early. **Fix** (`AlgalonPositions.cpp:76`, `AlgalonCommon.h:164`): outside the cast, a bot that is not
ranged takes the `nearhole` spot only once its straight walk there at its own run speed plus 3 s
(`ULDUAR_ALGALON_MELEE_FAR_HOLE_MARGIN_MS`) is all that is left before the cast (`MeleeLeavesForFarHole`); ranged keep
15 s; the spot, the hide and the cast are unchanged. The test reads the bot's own distance and speed, so once it
walks the lead shrinks with the clock and the spot holds (review: at a flat 7 yd/s the ret paladins, ~8 yd/s with
Pursuit of Justice, and the cat, ~9, outran the clock and dropped the spot mid-walk; speeds from uld w56 snapshots).
Bots only, 10 and 25 alike; a human is never moved and changes nothing for the bots. Shared code: none.

**Reader.** `--melee` prints per Big Bang how long before the cast melee first took `nearhole` (median, latest,
earliest; `melee_nearhole_leads`, test `test_melee_leaving_for_a_far_hole_are_timed_against_the_cast`).
`docs/raids/ulduar/algalon.md` records the rule and the line.

**Q7 (plan change, the swap pair outside a hole at Big Bang).** 17 tank hits in 10 pulls, 6 tank deaths; uld30
lost both pair tanks at Big Bang 3 (52-60 yd from any hole) and wiped. Half are holes beyond the ~43 yd a tank
covers in the cast (uld6 47, uld27 54, uld10 62, uld1 70 yd); half a hole a constellation ate in the cast before the
tanks, going last, got there (uld25 Big Bang 2 3:30.8, all three tanks; uld28, uld19). Choice: (a) from 15 s before
the cast the holder walks him along the edge toward the raid's nearest hole until both pair tanks are within 40 yd
of it; (b) the star team kills one star within 35 yd of the tank slot before each cast as the pair's own hole, kept
out of the kite; (c) leave it. Recommended: (b): (a) moves him off the hold spot the rings, star clearances and the
melee arc are keyed on, while (b) only chooses where a paced kill lands. Neither stops the holes eaten in the cast.

**Q8 (stuck rule waiver).** Wave 2's star dies on the raid at P1 + 167-175 s in nearly every pull: its `deadline`
kill lands ~9 s before its drain death, 8-10 s after a meteor, with 5-11 under the line (uld12 3:13.4: 11 under,
3 dead; C's two raid healers lifted 15 chipped bots only to 11 in 8 s). The planner holds a due kill on a low raid
only 16 s after a hit or 10 s after an impact. Waive the stop rule to try holding a due kill while anyone is under
the line when its drain death is clear of blackouts and other stars? Recommended: yes; the drain death then lands
at the latest moment, with up to 9 s more healing.

**Not picked.** Star kills on a drained raid and under-stars in a cast (stuck); the pair at Big Bang (Q7); the
`stage` wait at the pull (60 s a pull, by design); Barrage; Q2.

**Next window should show.** `--melee`: each Big Bang's melee `nearhole` median lead about 4-7 s (w56 11-14.5), P1
`nearhole` seconds well under w56's 98 a pull (aim ≤ 40) and in-reach seconds up; P1 among pulls reaching P2 below
306 s, fewer Berserk wipes. Watch: melee phased after hit − 4 or hit by an under-star in the cast (`--bigbang`
pinned and late hiders), melee arriving at `nearhole` after the cast start.

## Round 23 (2026-11-26, window 57 build 42db19dba: round 22)

**Data.** `window57-algalon.md` (30 pulls, uld1-uld30); every pull's `--summary`, `--melee`, `--verdict`,
`--deaths`, `--bigbang`, `--holes`, `--stars` and the new `--pairhole`; the same for w56 (`--bigbang`, `--verdict`,
`--stars`, `--pairhole`) and w55c (`--bigbang`) for like counts. Scratch `alg23/`: per cast the nearest hole to the
tank slot and the stars near it in the 60 s before (folded into `--pairhole`), star deaths before Big Bang 2.

Deaths per pull: the compositions table in State (window report for the list).

**Stop rules.** Not polished (A 3, B 5, C 1 of 10). Berserk not picked (a fourth pick calls stuck). Star kills on a
drained raid stuck, waived once by the user (Q8). This round builds the user's answers Q7 and Q8.

**Verdict on round 22 (melee leave for the far hole just in time): held on its mechanic, no P1 gain**, every
composition. `--melee` P1 `nearhole` seconds a pull A 32, B 33, C 36 (w56 mean 98; aim ≤ 40 met); melee's median
lead Big Bang 2 5.0 s (3.1-7.7), Big Bang 3 4.8 (3.6-6.8; w56 11-14.5). In-reach P1 seconds a pull A 1788 → 1754,
B 1754 → 1712, C 1754 → 1918; Smash out-of-reach rose 225 → 254. P1 median among pulls reaching P2 306.5 s (w56
306); Berserk wipes 8 (8), kills 14 (16). Melee late into holes not read beyond star explosion deaths (88, w56
81). Watch, not a regression call: tank Big Bang hits 12 → 17 → 42 over w55c-w57, which r22 can't reach (it moves no
tank and no star); the far half is where stars died, the near half holes eaten in the cast.

**Built: Q7, the pair star.**

- Evidence (`--pairhole`, 90 P1 casts): nearest hole to the tank slot within 35 yd in 59 (14 tank hits), 35-43 in
  15 (4), over 43 in 16 (24 hits, 10 dead). Each far cast had a star within 35 yd of the slot in the 60 s before,
  mostly gone under, its hole landing at hit − 4 .. hit + 0.6. uld16 Big Bang 2: holes 2, pair 49-63 yd off, both
  dead, wipe. Core: wave 2's lone star always spawns at slot 3 (`CollapsingStarPos[3]`, 54 yd from the tank slot).
- `PlanPairStar` (`AlgalonUnder.cpp:99`): with no hole outside the kite within 35 yd of the tank slot
  (`PairHoleUp`, `AlgalonCommon.cpp:206`), the star nearest the slot within 35 yd, 16 yd off the hold spot first,
  is latched while within 43 yd (`algalon.pairstar`) and kept out of the under plan (`:329`). With no hole at all it
  is the shelter star (`:141`), and `urgent` takes the shelter star before the lowest (`UrgentStar`,
  `AlgalonCommon.cpp:306`): w57's Big Bang 1 shelter kills landed 36-55 yd off the slot in 8 casts.
- `StarWindow` (`AlgalonStars.cpp:533`): from 45 s before the cast the pair star is due, label `pair`, behind every
  star dying sooner; aftermath and `smashrecovery` hold it, the raid's health doesn't; his ring filter only, never a
  fallback, and with no other star due the open kills still run (`:608`).
- Kite (`KiteableHole`, `AlgalonKiting.cpp:83`): the only hole within 35 yd of the tank slot is never kited (the
  hold spot rule stays).
- Review fix: a running pair kill fell to the `open` rule a tick later (label `open`, kept only with nobody within
  5 yd), so the reader counted a second window; it now keeps `pair` and its ring rule (`focusByPair`) like
  `deadline`. The reader's new docstring went (comments rule).

**Built: Q8, `drainwait`** (`AlgalonStars.cpp:571`): a due star whose own forecast death is clear of blackouts, the
last explosion and every other forecast death ± 8 s isn't opened while anyone is under the explosion's line; one due
because its own death collides still goes. Baseline: 21 `deadline` kills 0-22 s before Big Bang 2's cast, 11 dead
(w56 25, 32 dead).

Both bots only, 10 and 25 alike (the room, slots and spawn points are the same); a human tank changes only who the
pair is. Shared code: none. Reader `--pairhole` (`pair_hole_rows`, test `PairHole`); `pair` opens a kill window,
plan mark `p`. `docs/raids/ulduar/algalon.md` records both rules.

**Next window should show.** `--pairhole`: casts with the nearest hole over 43 yd from the tank slot well under 16
of 90 (aim ≤ 5) and tank hits there under 24; pair stars dying by `pair`, `open` or `urgent` before each cast within
35 yd of the slot. Big Bang 2 is the tight one (meteor at cast − 22, wave 2's death at cast − 4), so expect fewer
pair kills there. `--stars`: `drainwait` in the window timeline and wave 2's star drained at ~P1 + 176.5 rather than
killed at 167-175; dead to star deaths 0-22 s before Big Bang 2's cast under 11. Watch: an extra raid-wide explosion
per cast from the pair kill (star explosion deaths, w57 88), under-stars released `late` for Big Bang 2 (the pair
kill takes the team off the bulk), and a raid entering Big Bang 2's void just after wave 2's drain explosion.

## Round 24 (2026-11-27, window 59 build 9dcd80ed2: round 23)

**Data.** `window59-algalon.md` (30 pulls, uld1-uld30) and `window57-algalon.md` for like counts; every pull of both
windows' `--deaths`, `--phases`, `--stars`, `--pairhole`, `--collateral`, and w59's `--verdict`, `--bigbang`.
Scratch `alg24/`: P1 deaths per Big Bang cycle segment, star explosions under 2.5 s apart, wave 2's star's death,
early under-star releases with the finisher's share.

Deaths per pull: the compositions table in State (window report for the list). P1 deaths by segment, w57 → w59:
Big Bang 1's approach 7 → 7, after Big Bang 1 11 → 33, Big Bang 2's approach 18 → 60 (star 11 → 43, C 6 → 30),
its cast 33 → 61, after it 55 → 110, Big Bang 3's approach 37 → 69.

**Stop rules.** Not polished (A 3, B 5, C 0 of 10). Berserk not picked (a fourth pick calls stuck). The pick below
is a first: the finisher's own overshoot stood as a lead since r16.

**Verdict on round 23.**

- Q7, the pair star: held on its mechanic. `--pairhole` (86 P1 casts): nearest hole over 43 yd 16 → 9 (A 6 → 3,
  B 6 → 1, C 4 → 5), tank hits there 24 → 12, all tank Big Bang hits 42 → 20, tanks dead 20 → 7. Aim ≤ 5 not met:
  Big Bang 2 still 5 (uld7, 12, 24, 28 at 46-61 yd). Big Bang 1's pair star dies by `urgent`, `deadline` or `open`
  24-46 s before the cast; Big Bang 2's mostly after it (`under`/`gap`/`smashrecovery` 30-50 s after): latched at
  wave 3's spawn (cast − 44), its kill collides with the meteor (cast − 22), `smashrecovery` and wave 2's death
  (± 8 s of cast − 4). Before the cast only uld17 (`pair` 36.8 s before), uld1 (`open`, 14 under, 6 dead) and
  uld20 (`deadline`, 13 under, 2 dead).
- Q8, `drainwait`: shows in the timeline; wave 2's star drained at P1 + 173.5-177.6 in 7 pulls (uld3, 9, 12, 13, 18,
  27, 29), elsewhere killed `open` at 120-150 or `deadline` at 142-175. Its own explosion cost 8 dead outside
  collisions (w57's kills 13). Its target missed: star dead 0-22 s before Big Bang 2's cast 11 → 43. One build, so
  no regression call; the deaths came from what landed beside the drain death, below.

**Picked: under-stars the finisher shoots under their band (Big Bang 2's approach).** Bug: the finisher is meant to
take the last ticks to the line; the line cut (`StopCastsAtLine`, `AlgalonUnder.cpp:432`) interrupts casts,
channels and Auto Shot but an instant lands whole.

- uld3 (C): star 1876 handed to the hunter Uldzak at 3:13.1 at 36.3%; at 3:20.7 17.1%, then Kill Shot 8.5%, Auto
  Shot 2.0%, Steady Shot 1.9% → 4.5%, released `early` 3:21.5 (5.1 s before the cast). Wave 2's star drained at
  3:23.6; 1876 went off 0.7 s later on 18 under the line: 10 dead, wipe.
- uld15 (C): wave 2's star chewed at 3:15.6; 1851's finisher Kill Shot 8.2% took it 18.2 → 10.0% at 3:18.3
  (`early` at 7%); it drained at 3:24.6, 9 s after, on 16 under: 8 dead, wipe.
- Chimera Shot 2.9-3.8% in the finisher's share released uld24 1876 and 1877 and uld27 1878 21-33 s before the
  cast (their deaths at P1 + 166-168 as `deadline` kills, 1 dead each). A finisher instant in the share of
  `early` releases: w59 11 of 25 (Explosive Shot 5, Chimera 3, Kill Shot 2, Aimed 1), w57 15 of 32.
- New reader rows show the finisher's own damage per finish: uld3's 1876 finish 36.3 → 4.5% was Kill Shot 8.5%,
  Auto Shot 7.4%, Steady Shot 5.0%; finishes elsewhere carry Arcane, Chimera and Explosive Shot 2-4%.

**Fix.** `AlgalonTargetGuardMultiplier` (`AlgalonMultipliers.cpp:135`) holds any instant (no cast time, not a
channel, not Auto Shot or a wand) the finisher aims at its finish star (`IsAlgalonFinishing`,
`AlgalonStars.cpp:709`); its Steady Shot and Auto Shot go on, and the line cut stops those. Finishes mostly end
15-50 s before the cast at +1-2 %/s of the finisher's own (uld3's 5 s before); a hunter without Kill Shot needs
~5 s more for its 8%. Bots only (the finisher is always a bot), 10 and 25 alike. Shared code: none. Reader:
`--stars` bulk finishes list the finisher's own damage by spell (`bulk_finishes` `own`, test `UnderFinish`).
`docs/raids/ulduar/algalon.md` Bulk bullet records it.

**Not picked.** A pair kill on a drained raid (uld1, uld20: 8 dead; r23 lets health never hold it, and holding it
leaves Big Bang 2's tanks without a hole); the uld18 deadline kill landing 0.9 s before the pair star's drain (a
splash release); Big Bang 2's pair star dying after the cast; uld16's Ascend.

**Next window should show.** `--stars`: no Kill Shot, Chimera, Aimed, Arcane or Explosive Shot in any bulk finish's
`its own`; `early` releases with a finisher instant in their share near 0 (w59 11 of 25); Big Bang 2's approach
star dead well under 43 (aim ≤ 15), no C wipe there from an `early` under-star. Watch: under-stars `above` their
band at the cast (w59 4), finishes still running at the cast.

## Round 25 (2026-11-28, window 61 build 26ff1522a: round 24)

**Data.** `window61-algalon.md` (30 pulls, uld1-uld30); every pull's `--verdict`, `--phases`, `--deaths`, `--stars`,
`--pairhole`, `--bigbang`, `--collateral`, `--defensives`; uld5 and uld9 `--holes`, `--phasing`; the new `--stars`
finish fields on every w61 and w59 pull. Scratch `alg25/`: P1 deaths per Big Bang segment, star deaths by plan and
window, finisher pace and reach, positions round uld5's soaker.

Deaths per pull: the compositions table in State. P1 deaths by segment (approach = the 30 s before a cast, cast =
the cast + 11 s): Big Bang 1's approach 5, after it 5, Big Bang 2's approach 33 (star 23, w59 43; C 22), its cast
58 (star 31, Smash 9), after it 146 (loose 66, on tank 27, star 26), Big Bang 3's approach 56, its cast 9, after 46.

**Stop rules.** Not polished (A 7, B 5, C 3 of 10). Berserk not picked (a fourth pick calls stuck). The pick: under-
stars going off after Big Bang 2's hit, second time (r13 took it through the team's Ice Block and Deterrence).

**Verdict on round 24 (finisher instants): held on its mechanic.** No finisher instant cast after a hand-off; the
ones left in `its own` (Explosive 28 finishes, Chimera 10, Aimed 9) were cast just before it (uld24 Aimed Shot at
3:15.6, the finish 3:16.3). `early` releases with a finisher instant in their share 11 → 1 (Explosive Shot ticks).
Per composition, at the cast below band A 12 → 5, B 5 → 3, C 7 → 4; `early` A 13 → 8, B 1 → 2, C 11 → 5. Cost:
the finisher's own pace 1.16 → 0.82 %/s a finish second, above band A 2 → 2, B 1 → 2, C 1 → 5. Clean pulls 8 → 15.

**Picked: under-stars above their band at Big Bang 2's cast** (9 at a cast, 7 at Big Bang 2; ~25 dead, 5 of 9 P1
wipes). Each died 1-6 s after the hit on 12-23 unphased just out of the void: uld24 9 dead, uld18 5, uld30 5, uld3 4,
uld4 2. Causes, from the new finish fields:

- On `nearhole`, out of reach (bug): uld4 Ulduaj took `nearhole` at 3:11.7 (cast − 15) and stood 44 yd off its finish
  star 14.3 s (45.3 → 10.8%, its own 5.9%); uld30 Ulefak 40-51 yd off 9.4 s, own 0.0% (`steady shot` FAILED, `far
  hole killed reach spell`); uld1 5.1 s. `RawSlot` (`AlgalonPositions.cpp:276`) ran `FarHoleSpot` before
  `StarTeamSpot` and placed the spot 22 yd round the hole nearest the bot's slot, toward the slot; uld4 had a hole
  16 yd from the star, uld30 one 4.4 yd from it.
- Finisher dead in the approach: uld3 (3:20.0, replacement Uldzau 38-40 yd out, walked in, one Steady Shot), uld18
  (3:24.2). Lead.
- In reach, too slow: uld24 Uldsak 25-28 yd off, 31.9 → 11.3% in 10.4 s, own 7.8% (one Steady Shot every ~6.7 s
  between vetoed instants). Lead.
- uld2's Big Bang 1 star at 26.2%: a team stall, no finish. Lead.

**Second pick (independent, small): the soaker walked into a fresh hole** (uld5, 23 dead, the only Ascend). In Big
Bang 2's cast Uldvao's slot was buried; `DisplaceFromHoles` (`AlgalonPositions.cpp:332`) put it 3.3 yd from a star
at 0.03%, which died at 3:32.744; the walk went on into its field, phased 3:33.785, 0.84 s before the hit, nobody
unphased within 120 yd: Ascend. It checks holes and markers, not dying stars, though the raw slot's check does.

**Fix.**

- `RawSlot` takes the team spot first; for a ranged star team member whose focus or finish star is an under-star,
  `FarHoleSpot` measures from that spot and `UnderStarHoleSpot` picks the point 22 yd round any non-kite hole that
  keeps the star 12-28 yd off, nearest the bot, else the one nearest that band. Everyone else unchanged.
- `DisplaceFromHoles` skips points within 8 yd of a dying star.

Bots only, 10 and 25 alike (a human is never moved). Shared code: none. Reader: `--stars` bulk finishes print the
finisher's seconds over 35 yd from its star and on `nearhole` (`far_ms`, `nearhole_ms`, test `UnderFinish`). Doc:
`docs/raids/ulduar/algalon.md` "Holes are a resource".

**Not picked.** Berserk (stuck if picked); tank deaths with healers alive (Q2); `urgent` on a meteor (uld9); star
kills on a drained raid (Q8 spent).

**Next window should show.** `--stars` bulk finishes: finishes on `nearhole` with little or no time over 35 yd (w61
uld4 14.3 s, uld30 9.4, uld1 5.1); under-stars above their band at the cast 9 → ≤ 4, at Big Bang 2 7 → ≤ 3, their
after-hit dead ~25 → < 10; `--phasing`: no soaker phased before a hit. Watch: hiders late from the new spots (Big
Bang cast star deaths on runners, Smash deaths there), `early` releases (w61 15) and below band (12).

## Round 26 (2026-11-28, window 62 build 0241babb6: round 25)

**Data.** `window62-algalon.md` and `window61-algalon.md` (30 pulls each); every w62 pull's `--verdict`, `--deaths`,
`--stars`, every w61 pull's `--deaths`, `--stars`; uld21 `--bigbang`, `--phasing`, `--holes`; uld10 and uld22
finisher positions, casts and holes from the raw trace. Scratch `alg26/`: deaths per Big Bang segment, star
explosions by plan, bulk and finisher pace per window, `late` releases.

Deaths per pull: the compositions table in State. P1 by segment (approach = the 30 s before a cast, cast = the cast
+ 19 s), w61 → w62: Big Bang 1's approach 5 → 11, Big Bang 2's approach 33 → 25, its cast 101 → 98 (star 41 → 60),
after it 96 → 65, Big Bang 3's approach 63 → 65, its cast 22 → 53 (uld21 20), after it 44 → 80; Berserk on 122 →
151.

**Stop rules.** Not polished (A 4, B 5, C 3 of 10). Berserk not picked (a fourth pick calls stuck). The pick is the
third of Big Bang 2's under-stars going off after the hit (r13, r25): still present next window, it calls stuck.

**Verdict on round 25: held on its mechanisms, its target missed.**

- Finishers on `nearhole` over 35 yd from their star: w61 uld4 14.3 s, uld30 9.4, uld1 5.1 → w62 only uld10 (8.2 s:
  both holes 42-63 yd from the wandering star, no point 22 yd round one within 28 yd of it).
- No soaker phased before a hit (w61 uld5's Ascend).
- Under-stars above their band at the cast (reader tally) 9 → 10, at Big Bang 2 7 → 8 (A 2 → 4, B 2 → 3 with uld11's
  1851, a pair star the reader counts, C 5 → 3), further above it (w61 10.8-14.9%, w62 12.2-25.3%); Big Bang 2's
  after-hit dead ~25 → 46. Below band 12 → 9. One build: no regression call.
- The bulk's pace in Big Bang 2's approach held (+3.5 %/s beyond the drain from cast − 46 to − 15 in both); in its
  last 15 s the bulk ran 24 s summed over pulls (w61 3 s) and the finisher +0.7 %/s (w61 +0.9): more work left late.

**Picked: `late` releases of nearly finished under-stars** (bug: `late` is meant to free the bulk so pacing kills
the star). Big Bang 2 saw 14 `late` releases (w61 6), 6 at 19-29%: uld15 1884 22% at cast − 13.9, uld18 1844 19% at
− 10.9, uld20 1839 29%, uld21 1862 27%, uld29 1890 21%, uld3 1860 21%. In 5 of those pulls the big star (52-68%)
went `late` 1-3 s later anyway. Two drained into hit + 1.1 s: uld18 3:35.670 on 16 under, 10 dead; uld15 3:35.686 on
21 under, 10 dead; both wipes. `PlanUnderStars` (`AlgalonUnder.cpp:350`) sorted kept stars bulk- or finish-latched
first, then most left, and released whatever overflowed the cast after them: a latched big star nearly filling the
time pushed a small one with seconds of work over.

**Fix.** The late budget sorts the finish star first, then least left first, so an overflow releases the stars with
most left (dying furthest past the hit, pacing's after the aftermath) and keeps the near-done ones under. 10 and 25,
no hard mode; the bulk and finisher are bots, a human's damage only moves the health it reads. Shared code: none.
Reader: `--stars` under-star lines print each star's death against that Big Bang's hit and the raid dead to it
(`under_cycles` `died`, test in `StarsUnder`). Doc: `docs/raids/ulduar/algalon.md` `late`.

**Not picked.** The slow finisher on a late hand-off (uld9, 19, 22, 30; r17's cap by its own reach was rejected);
the far finish star (uld10); Big Bang 3 without a hole (uld21, one pull); soakers dead to Big Bang 2 (uld9, 18).

**Next window should show.** `--stars` Big Bang 2: no `late` release under 35% (w62 6 of 14); under-stars going off
after the hit on fewer dead (w62 46 → < 20); `late` stars at 50%+ going off 25 s or more after the hit with ≤ 4 dead
each. Watch: the bulk dropping a latched big star mid-work, near-done stars still reaching the cast above their band.

## Round 27 (2026-11-28, window 63 build e976e0bd8: round 26)

**Data.** `window63-algalon.md`, `window62-algalon.md`; every w63 pull's `--verdict`, `--deaths`, `--stars`,
`--segments`; uld8 `--bigbang`, `--holes`, `--phasing`, `--constellations` and positions; uld5, uld3, uld10, uld22
notes; the BB1 bulk spans and BB2 under counts of every w62 and w63 pull (scratch `alg27/`). The build also
carries `ba5d5a178`/`70379252c` (his gate, between-pulls rows, fight-end reset) and `e976e0bd8`, whose default-gate
change only touches `BossStateGateOpen`, which `AlgalonGate` does not use.

Deaths per pull: the compositions table. P1 by `--segments`, w62 → w63: Big Bang 1's approach 11 → 12, Big Bang
2's approach 25 → 37, its cast 98 → 90, after it 65 → 121, Big Bang 3's approach 65 → 62, its cast 53 → 27, after
it 80 → 16; Berserk on 151 → 40.

**Stop rules.** Not polished (A 8, B 4, C 3 of 10; A meets it). Big Bang 2's under-stars after the hit picked
r13, r25, r26 and still present: stuck, left alone, Q9. Berserk not picked (a fourth pick calls stuck). The pick
below is a new failure.

**Verdict on round 26: held.** Big Bang 2's `late` releases 14 → 6, none under 35% (w62 6): uld28 53%, uld17 58%
(killed before the cast, 0 dead), uld6 67%, uld1 68%, uld25 69%, uld30 70% (off 28-32 s after the hit, 0-1 dead).
After-hit under-star dead 46 → ~19 (uld24 7, uld12 5, uld2 4, uld6 1); kept stars above their band at the cast 8
(w62 8, 10.9-16.1%): A 1, B 3, C 4.

**Picked: wave 3 left out of Big Bang 2's under plan** (bug: "Wave 3 must go under"; the plan's speed is a
mis-measurement). Big Bang 2's planned under-stars: w63 uld3 0, uld8 0, uld10 0, uld20 1 (uld22's 0 had no
disperser); w62 only uld17 1. A wave-3 star joins at its spawn if the bulk's work by the measured speed ends 5 s
before the cast (`PlanUnderStars`, `AlgalonUnder.cpp:400`), and its work left never shrinks while untouched, so a
no at the spawn stands until a bulk re-measures, which never comes with none planned. The speed carried from Big
Bang 1 was its last bulk span of 4 s (from the switch) alone, emulated from the trace: uld3 +0.5 %/s beyond the
drain, uld8 +0.9, uld10 +0.4, uld20 +0.7, each with the finisher off it; the cycle's spans averaged +1.7, +0.5,
+2.0, +1.2. uld3's wave 3 then sat paced: 1876 killed at 4:06, 1877 and 1878 drained 4:20.7 and 4:23.7 on 11-14
under the line, 15 dead, a wipe. Also `CommitBulkSpeed` stamped a span cut by the cast with the new cycle
(`bigBangCount` rises first, `AlgalonTick.cpp:111`), so the next plan dropped the speed for the paced kills'.

**Fix.** The bulk's spans add up per cycle, each counted in the cycle it began in (`bulkFromCycle`); at the
cycle change the plan takes the ending cycle's mean (team size time-weighted), or the paced kills' after under
4 s of bulk; within a cycle the latest 4 s span still rules, so `late` release timing is unchanged. Emulated on
the BB1 spans, the carried speed for 5 members rises from a median 0.62 to 0.85 of Big Bang 2's own bulk
(w62 0.77 → 0.92), and uld3, uld10 admit 2. 10 and 25 alike; bots only run the bulk, a human's damage only moves
the health it reads. Probe `algalon.bulkspeed` on the tracker at each cycle change; reader `--stars` prints it per
Big Bang and a phase 1 Big Bang with none planned; new `--segments` (deaths per Big Bang approach, cast and after,
then P2 and Berserk), tests in `UnderBulk` and `DeathCauses`. Shared code: none. Doc: `docs/raids/ulduar/algalon.md`
Stars, Plan.

**Not picked.** uld8's hole eaten mid-cast, uld5's late pair star and fallback, uld22's `urgent` pair (one pull
each, leads); tank deaths (Q2).

**Leads moved out of State.** `urgent`'s shelter kill ignores meteors (w61 uld9); a dead finisher's replacement
is elected by class, not reach; a pair kill runs on once the raid drops under the line; the holder's own Smash
dodge drags him over 5 yd in 30% of waves, and the 19 yd hold then keeps melee off him; a team warlock's Drain
Soul under 25% zeroes its star's work left (`pendingHp`); phase 2 Unleashed Dark Matter loose 9-64 s each, the
kite blocked 15-30 s with a hole spare.

**Next window should show.** `--stars`: fewer phase 1 Big Bang 2s with a disperser planning under two under-stars
(w63 4: uld3, 8, 10 none, uld20 one); emulated, uld3 and uld10 reach two, but a cycle whose whole Big Bang 1 bulk ran
slow still plans none (uld8's mean +0.5 is under its latest span's +0.9); its `algalon.bulkspeed` line within
~0.6-1.0 of the bulk's own; `--segments` after Big
Bang 2 under w63's 121. Watch: `late` releases at Big Bang 2 (w63 6, all ≥ 53%) and kept stars above band (8).

## Round 28 (2026-11-28, window 64 build 75bd5a0f4 on core 36aa5ea3b: round 27)

**Data.** `window64-algalon.md`; every w64 pull's `--verdict`, `--deaths`, `--segments`, `--stars`, `--phases`;
w63's `--phases` and `--segments`; the under-stars kept to each cast and their last hand-off in w62-w64 (now
`--handoffs`); uld3, uld11, uld19, uld25 notes; the core's Algalon diff over the sync.

P1 by `--segments`, w63 → w64: Big Bang 2's approach 37 → 23, its cast 90 → 67, after it 121 → 55, Big Bang 3's
approach 62 → 42, its cast 27 → 35; P2 12 → 23; Berserk on 40 → 198. P1 wipes 10 → 6, Berserk wipes 1 → 8.

**Stop rules.** Not polished (kills A 5, B 6, C 5 of 10). Berserk ranks first but was picked r17, r21, r22:
stuck, left alone; its wipes follow P1 deaths (State). Big Bang 2's after-hit under-stars are stuck after r13, r25,
r26; the user's Q9 waives that once, so this round builds it.

**Verdict on round 27: held, overshooting.** Big Bang 2s with a disperser planning fewer than two under-stars
4 → 0: two in 15 pulls, three in 15. The carried speed, scaled to five, against Big Bang 2's own bulk spans: median
1.42 (quartiles 1.03-1.67), above the 0.6-1.0 predicted. `late` releases 5 (w63 6), 61-71%, off 31-39 s after the
hit, 3 dead. Kept stars above band at Big Bang 2's cast 6 (w63 8). After Big Bang 2 121 → 55.

**Picked: Big Bang 2's under-stars after the hit (Q9).** Under-stars kept to Big Bang 2's cast whose finish last
started (a hand-off, or a resume after a paced kill) inside its last 15 s reached it above their band in w62 6 of
9 (26 dead after the hit), w63 7 of 10 (17), w64 4 of 10 (14), against 1 of 121 started earlier; Big Bang 1 and 3 (three members, 7.5 ticks): 0 of 11 late ones
above in w64. Root cause: the hand-off is 2.5 ticks per member (`FinishHandOverHp`, `AlgalonUnder.cpp:239` on the
window's build), 12.5 with five, and one finisher (`ElectFinisher`, `:209`) takes it alone at 0.4-1.3 %/s beyond
the drain:

- uld11 1870: handed 8.6 s out at 32.8%, hunter Uldfaj at +1.3 %/s (5.2 s of it on `nearhole`), 13.1% at the
  cast, off +4.0 s, 3 dead; a Berserk wipe at P1 330 s.
- uld10 1890: handed 18.8 s out at 38.1%, a `deadline` kill took the finisher at 3:10.7, resumed 11.9 s out at
  27.4%, +0.4 %/s, 10.9%, +2.1 s, 5 dead; Berserk wipe.
- uld4 1849: handed 32.6 s out at 55.2% (+0.4 %/s for 23 s), a `deadline` kill 3:17.1-3:18.7, resumed 7.8 s out
  at 21.5%, 10.9%, +2.1 s, 3 dead; Berserk wipe.
- uld3 1888: 4.8 s at 26.0% (after a `deadline` kill held the bulk), 15.0%, +4.2 s, 3 dead; a P1 wipe.

**Fix.** A hand-off with Big Bang 2 next and its cast 15 s or less away, or a finish resuming then after a paced
kill (`UnderBulkStar`, latched with no `algalon.finishstar` the tick before; added in review, as 3 of w64's 10 late
ones and 2 of its 4 above band were resumes), also elects a second finisher, the next by
`FinisherRank` from the rest of the team, while two others are able (one stays on the bulk; on 10-man the team is
two, so none). Both take the finish star through `StarFocusOf` (target exclusions, hold spot, the line cut) and
`IsAlgalonFinishing` (no instants); the second drops alone once off the team or unable to stay out. Only bots are
elected, so a human changes nothing. Probe `algalon.cofinisher`; reader: `finishing()` counts it, `--stars`
names both finishers and the second's damage, new `--handoffs` (a resumed finish shows its hand-off); tests
`UnderFinish`, `UnderHandoffs`. Shared code: none. Doc: `docs/raids/ulduar/algalon.md` Stars (the finisher), The
trace.

**Next window should show.** `--handoffs` Big Bang 2: late finishes, resumed ones too, with two finishers
(`--stars` "X and Y"), at
most 1 of them above its band (w64 4 of 10), under 5 dead after the hit from them (14); `--segments` Big Bang 2's
cast and after under 67 and 55; fewer Berserk wipes (8) as P1 deaths fall. Watch: a late-handed star going under
its band (`early` in Big Bang 2's last 15 s, two finishers' volleys) and Big Bang 3's carried speed (a second
finisher off the bulk still counts in the team size of cycle 2's spans).

**Not picked.** Berserk (stuck); the loose cascades round Big Bang 3 (uld17, uld21; Q2); uld19's disperser and
uld25's soaker, uld3's pair star, r27's overshoot (leads).

**Leads moved out of State.** `urgent` with no hole before Big Bang 1 killed an under-star 0.6 s before the shelter
star died chewed (w63 uld22); a finish star wandering 42-63 yd from every hole has no `nearhole` point within 28 yd
of it (w62 uld10).

## Round 29 (2026-11-28, window 65 build 3309198bf: round 28)

**Data.** `window65-algalon.md`; every w65 pull's `--deaths`, `--segments`, `--phases`, `--handoffs`, `--bigbang`,
`--pairhole`, `--stars`; w64's `--bigbang`, `--pairhole`, `--segments`, `--deaths`; per cast in both windows the holes
lost inside it with the bots bound for them and the tanks on `noshelter` with their nearest and kite hole (now
`--caughtout`); uld2, uld22, uld25 tracks.

Deaths per pull: the compositions table in State.

**Stop rules.** Not polished (kills A 7, B 6, C 6 of 10). Berserk stuck (r17, r21, r22); Big Bang 2's after-hit
under-stars stuck (r13, r25, r26; Q9 spent on r28).

**Verdict on round 28: held on its mechanic, not on deaths.** Big Bang 2's late finishes 16 (w64 10), above band
3 (4): A 1 of 5 (uld28 16.4%, off at hit + 8.1, 3 dead), B 1 of 6 (uld11 14.3%, + 3.1, 4), C 1 of 5 (uld30 10.6%,
+ 2.0, 11); dead after the hit 18 (14). Under band from the pair's volleys: uld9 2.6% (`early` 0.2 s before the
cast, off at hit − 5.8, 3 dead), uld5 3.7% (0). The second finisher was the shadow-priest soaker in 6 of the 8 read.
`--segments` Big Bang 2 cast 67 → 74, after 55 → 36. Kept.

**Picked: holes closed in the cast on bots still bound for them** (not stuck): w65 5 by chased bots outside the
tanks (12 hit, 10 dead), 4 by chased tanks (2, 1); w64 7 (13, 5) and 7 (5, 3). Counts from `--caughtout` as the
review fixed it: a bound bot counts only if still unphased at the hit (one at the rim phased by the hole's last
pulse is not out), and holes with no constellation found beside them stand apart (w65 6, 1 hit; w64 3, 0).
uld2 Big Bang 2: healer Uldyae, chased, in at hit − 4.6; the raid's only hole gone at − 3.6 with 8 still running
5-17 yd off; 7 dead to the hit, a Berserk wipe. uld22 Big Bang 2: melee Uldqan in at − 4.9, swap tanks 14 and
28 yd off: Uldqaz dead, the start of the P2 wipe. Also uld7 (melee; Uldbaz dead), uld15 Big Bang 3 (healer;
handler dead), uld9 (healer; holder hit).

Root cause: `AlgalonHideSlackMs` (`AlgalonHide.cpp:303` on the window's build) lets a chased bot hide last (margin
2 s while `hidersOut` counts its hole) only with no star under or as a tank above the explosion's top roll. With a
star under, every disperser cast, a chased healer or melee leaves at the hiders' own margin (2.5 s + 3-4 s) from
beside its hole and is in 1-2 s before runners due at that moment arrive. Those casts' explosions landed hit −
2.4 .. + 0.5, so 1-2.6 s more waiting was free (uld2's runners would have made it). The rest is two chased bots on
one hole: a chased swap tank or handler goes last at walk + 2 s before the hit by design, so whoever goes first
closes it (uld22, uld7, uld15; w64 uld3, uld19: closed-out tanks 12-28 yd off at hit − 4.5). No timing fixes that:
Q10.

**Second (independent, small): the handler's kite hole out of reach.** `ShelterHole` (`AlgalonCommon.cpp:242`)
returns a handler's kite hole while it holds a constellation, however far: uld25 Big Bang 2 Uldtam, kite hole 60 yd
with one 10 yd off, `noshelter` from the cast start, hit by Big Bang and an under-star, dead (the pull's only death);
uld17 Big Bang 3 Uldlaa 58 yd (nearest 28), dead; w64 uld5 Big Bang 3 51 yd (26), hit.

**Fix.**

- `AlgalonHideSlackMs`: with a star under, a chased bot other than a tank above the explosion's top roll hides last
  too, margin 2 s plus the earliest under-star death's (`CastStarDeathMs`) lead on the hit, while that is under its
  normal margin and hiders are out for its hole; no known death keeps the old margin; its meteor wait still weighs
  that death.
- `ShelterHole`: in the cast the handler's kite hole counts only while its walk plus 1.5 s fits the cast left
  (`ShelterInReach`); else its latched hole if not that one, else the nearest, where it holds last as a tank.

Bots only (a human is a counted hider), 10 and 25 alike. Shared code: none. Reader: new `--caughtout`
(`caught_out_rows`, test `CaughtOut`). Doc: `docs/raids/ulduar/algalon.md` Constellations (hides last), The trace.

**Next window should show.** `--caughtout`: holes closed by chased bots outside the tanks with their bound bots hit
well under 12 (aim ≤ 6) and dead under 10; a one-hole cast with a chased healer (uld2) with nobody hit; no handler
on `noshelter` with a kite hole over 45 yd and a nearer one. Watch: chased healers and melee hit by an under-star in
the cast (`--bigbang` "star went off ... bots hit: X (hold)"), Big Bang 2's cast segment (74).

**Not picked.** Berserk (stuck); Big Bang 2's pair star dying after the cast (lead, plan change); P2 loose cascades
(52; Q2); the second finisher's idling and volleys (lead).

## Round 30 (2026-11-28, window 66 build 8b01793b7: round 29)

**Data.** `window66-algalon.md`; every w66 pull's `--caughtout`, `--deaths`, `--segments`, `--phases`; `--bigbang`
on uld2, 9, 12, 20, 21, 24, 29; `--caughtout` again with this round's own-hole and shared lines.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 9, B 6, C 7 of 10 (the 8-of-10-kills rule), so A alone meets it on this
build. Berserk stuck (r17, r21, r22); Big Bang 2's after-hit under-stars stuck (r13, r25, r26; Q9 spent on r28).

**Verdict on round 29: held, in every composition.** `--caughtout`, holes closed on bots still bound for them
(holes/hit/dead): by chased bots outside the tanks 2/1/0 (w65 5/12/10): B uld2 Big Bang 1 (healer Uldyae in at
− 3.9 s, tank Uldyaa 18 yd off, hit), B uld20 Big Bang 3 (melee closer, Uldoaq at the rim, not hit); A and C none.
By chased tanks 6/0/0 (w65 4/2/1): B uld20, uld29; C uld9, uld12, uld21, uld24. No handler on `noshelter` with a
far kite hole (w65 2, both dead). Big Bang 2's cast segment fell 74 → 23 and star explosions 90 → 43 in the same
window; r29 can't claim all of that.

**Picked: Q10**, the user's yes of 2026-11-28. The new `--caughtout` lines on w66: 19 holes were the last shelter
of two or more chased bots on `hold` (16 of 30 pulls), 2 bots left out: uld2 Big Bang 1 (Uldyaa, Uldyab and
Uldyae on one of 2 holes; the healer in at − 3.9 s, Uldyaa out and hit, then `noshelter` 45 yd from the other) and
uld21 Big Bang 3 (Uldpaz, Uldpad and Uldpab on the pair hole, one of 3; Uldpab out, `noshelter` 45 yd from the
next). The other 17 all got in, 11 within 0.1 s of each other (both last at walk + 2 s); nearly all hold a tank.
Root cause: `ShelterHole` (`AlgalonCommon.cpp:259` on the window's build) gives a chased bot its latched or nearest
hole like any hider and `CountHidersOut` leaves chased bots out of the count, so nothing keeps two of them off one
hole, and r29's hold-last only times a lone one.

**Fix.**

- `AssignOwnHoles` (`AlgalonHide.cpp`, in the tick after `CountHidersOut`): in the cast each chased bot without one
  gets a hole (`algalon.ownhole`), nearest bot-hole pair first, that no other unphased hider is bound for (bots by
  `ShelterHole`, the handler too, humans by the nearest hole; chased bots' current picks aside, a chased handler's
  reachable kite hole counted as its own), in reach (`ShelterInReach`: walk + 1.5 s) by a straight walk clearing
  every other hole like a dodge (`WalkClipsOtherHole`). Kept for the cast; dropped for a dead owner or a gone hole.
- `ShelterHole`: the kite hole in reach, then the own hole, then the latched hole unless it is another bot's own,
  then `NearestShelter`, which now weighs own holes like kite holes (+1000 yd).
- The owner's `hidersOut` is 0, so it goes in at the hiders' margin; a chased bot with none keeps r29's hold-last
  at its shelter, and so does an owner whose hole a human is nearest to.

Bots only (a human counts as a hider at its nearest hole), 10 and 25 alike. Shared code: none. Reader:
`--caughtout` lists own holes (`in by the hit`) and holes shared by chased bots (`left out`); test `CaughtOut`
extended. Doc: `docs/raids/ulduar/algalon.md` Constellations (a hole of its own), The trace.

**Next window should show.** `--caughtout`: own holes given in most pulls, nearly all in by the hit; holes shared
by chased bots well under 19 (aim ≤ 8) with at most 2 bots left out; holes closed on bound bots no worse than 2/1/0
outside the tanks and 6/0/0 by tanks. Watch: a swap tank sent to a far own hole slowing the pickup after the cast
(`--loose`, `--swaps`), Big Bang 2 and 3 cast segments (23, 31), tanks on `noshelter`.

**Not picked.** Tank deaths and the loose cascade (179 of 308; Q2 stands): uld20 lost a tank at 3:08 and four
more before Big Bang 3, uld25 and uld26 theirs after Big Bang 3, uld12 from 5:40. Berserk (stuck): uld17 and uld23
ran P1 318-324 s with 4-5 dead. Swap tanks on `noshelter` with no near hole (lead).

## Round 31 (2026-11-29, window 67 build e2c25d67a: round 30)

**Data.** `window67-algalon.md`; every w67 and w66 pull's `--caughtout`, `--deaths`, `--segments`, `--phases`,
`--pairhole`; `--bigbang` on uld14-17, 26-28; `--stars` and `--holes` on uld17; per-cast timelines of the tanks'
hide states, `algalon.shelter`, `algalon.ownhole` and hole positions on uld13 (Big Bang 2, 3), uld25 and uld9
(Big Bang 3); `--caughtout` again with this round's own-hole marker.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 7, B 6, C 4 of 10 (8-of-10-kills rule). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent on r28).

**Did r30 cause the drop? In part.** Only Algalon's r30 touched his files between w66 and w67 (`git diff
8b01793b7 e2c25d67a -- src`: the rest is ToC, Mimiron, Thorim, Yogg-Saron). Most of the 5 extra wipes involve no
own hole: uld17 (the only hole eaten at cast − 5.5 s by the handler's constellation, 0 holes in Big Bang 1),
uld16 (6 under-star explosions in Big Bang 2's cast, no own hole in it), uld27 (Big Bang 2, tanks 42-51 yd out, no
own hole), uld15 (soaker killed by an under-star at cast + 2.6 s in Big Bang 3, Ascend), uld26 and uld14 (tank
deaths before Big Bang 3's cast), and the Berserk wipes (uld11, 6, 24: P1 326-344 s). Those are the stuck failures
(Berserk, cast star explosions 5/7 → 17/9 for Big Bang 2/3) swinging back after w66's good build. r30's own share:
uld13 (a tank dead in Big Bang 3, then Berserk) and uld9 (a handler hit in Big Bang 3, tanks dead 18-30 s later).

**Verdict on round 30: held on sharing, not on deaths, and it stranded tanks.** `--caughtout`: own holes 84 given,
82 in by the hit; holes shared by chased bots 19 → 10, bots left out 2 → 2 (uld7 Big Bang 2: both tanks on one
hole with a melee, no free hole); closed on bound bots by chased bots outside the tanks 2/1/0 → 3/2/1, by tanks
6/0/0 → 6/0/0. Swap tanks or the handler on `noshelter` with a hole within 30 yd 6 → 17 (dead 1 → 4); 9 of them
started in the tick another chased bot was given that very hole (5 hit, 2 dead: uld13 Uldhaz, uld25 Uldtam).

**Picked: r30's bug** (failure 4, a tank-death source feeding failure 1). Evidence, uld13 Big Bang 3 (cast 4:57.073,
hit 5:05.099): the pair hole 1980 (22 yd from the tank slot) was the only hole in reach of swap tank Uldhaz (24 yd,
`hold`), Uldhaa (22 yd, `hold`) and the chased healer Uldhad (17 yd, latched 1980 at − 5.8 s). At − 5.1 s
`algalon.ownhole` gave 1980 to Uldhad; in that tick Uldhaz went `noshelter`, Uldhaa at − 4.9 s (the next hole,
1922, 37-39 yd); Uldhad's constellation closed 1980 at − 2.1 s; both tanks hit, Uldhaz dead. Same shape: uld25 Big
Bang 3 (handler Uldtaz given hole 1986 at − 4.3 s, tank Uldtam 21 yd `noshelter`, dead), uld9 Big Bang 3 (healer
Ulddac given 1602 at − 4.1 s, handler Ulddab 18 yd `noshelter`, hit). Root cause: `AssignOwnHoles`
(`AlgalonHide.cpp:270`) counts non-chased hiders' picks as taken but sets chased bots' picks aside, then hands out
the nearest bot-hole pair; a chased tank bound for the same hole loses it, and `ShelterHole` → `NearestShelter`
(`AlgalonCommon.cpp:230`) adds 1000 yd to another bot's own hole, so the tank's pick becomes an out-of-reach hole and
`AlgalonHideSlackMs` (`AlgalonHide.cpp:403`) returns `noshelter`. Q10's own wording ("no other hider is bound
for") counts them.

**Fix.** `AssignOwnHoles` keeps each chased candidate's pick (`ShelterHole` before any own hole) and refuses a hole
any other chased candidate still without one is bound for. Two chased bots on one hole both wait last there (r29's
path) unless one can take another free hole, after which the other may own the first. Bots only (a human counts as
a hider at its nearest hole), 10 and 25 alike. Shared code: none. Reader: `--caughtout` marks a `noshelter` tank
whose nearest hole was another bot's own hole by then (`(Uldhad's own)`) and totals them; test `CaughtOut`
extended. Doc: `docs/raids/ulduar/algalon.md` "A hole of its own", `--caughtout`.

**Next window should show.** `--caughtout`: "on noshelter beside another bot's own hole" 0 (w67 9, 5 hit, 2 dead);
swap tanks or handler on `noshelter` with a hole within 30 yd back near 6 (w67 17); own holes still given where
one is free (w67 84); holes shared by chased bots under 19 with at most 2 left out; holes closed on bound bots no
worse than 3/2/1 outside the tanks and 6/0/0 by tanks.

**Not picked.** Tank deaths and the loose cascade (342 of 536; Q2 stands). Berserk (stuck): 5 wipes. Cast star
explosions (stuck). The handler's constellation eating the raid's only hole before Big Bang 1 (uld17, lead).

## Round 32 (2026-11-29, window 68 build 1c6935688: round 31)

**Data.** `window68-algalon.md`; every w68 pull's `--deaths`, `--segments`, `--phases`, `--caughtout`,
`--pairhole`, `--holes`, `--verdict`, `--bigbang`, `--stars`, `--collateral`, `--constellations`; w67's `--holes`;
`--tankheal` on uld19, `--darkmatter` on uld9; per-tick timelines of each raid hole's eater, its line to the
handler and the handler's `algalon.kite` on uld26, uld7, uld8, uld13, uld28 and uld30; splash casts against star
positions on uld12.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills B 4, C 6 of 10 (A 8 meets the 8-of-10-kills rule). Berserk stuck (r17, r21,
r22); the under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent on r28). r32's pick is new.

**Verdict on round 31: held** in A, B and C. `--caughtout`: swap tanks or the handler on `noshelter` beside another
bot's own hole 0 (w67 9, 5 hit, 2 dead); on `noshelter` with a hole within 30 yd 12 (17; A 5, B 0, C 7); own holes
90 given, 83 in by the hit (84, 82); holes shared by chased bots 11 (10), 2 left out (uld7 Big Bang 2, uld13 Big
Bang 1); closed on bound bots by chased bots outside the tanks 3/1/1 (3/2/1), by tanks 3/1/0 (6/0/0). uld13's
left-out tank is a new shape: Uldhad (chased healer) was in hole X at hit − 3.5 s, Uldham was given X as its own
at − 3.4, and Uldhad's constellation closed it at − 2.5 with Uldham 6 yd off (dead): a chased bot already inside
no longer binds its hole (lead).

**Picked: raid holes eaten by the handler's own constellations** (failure 4), w68 uld26's wipe and w67 uld17's.
`--holes`: 28 raid holes lost with Big Bang due (w67 38), 7 (21) with the eater's last victim the handler, on
`taunt` 2 (8), `side` 0 (4), `kept` 1, `gather` 1 (2), `nohole` 1 (1), kite stages 2 (6). uld26 Big Bang 1 (cast
1:56.068): the raid's only hole (1638.5, −312.3) up since 1:08. At 1:39.757 the handler Ulebab taunted the second
constellation from a `side` spot whose line cleared the hole by 8.7 yd; at 1:40.257 it left for its slot (1652.8,
−329.1) on `kept` with both held: their lines to it passed 4.9 and 3.5 yd from the hole, unchanged for 3 s, and
they flew straight over it (eaten 1:43.757, the second, by then on swap tank Ulebaa, 1:48.071). `urgent` killed
the next star at 1:54.702 on 20 under the line (3 dead); Big Bang 1's only hole lay 47-73 yd from 15 bots, all
three tanks hit, 5 dead to the void's DoT, the tanks dead by 3:08, a wipe. Same line, 3.0-5.8 yd for 3-5 s
before each eat, in uld7 (`taunt`, `stage`), uld8 (`gather`), uld13 (`wait`), uld30 (`taunt`); uld28's (`kept`)
hole spawned on the lines 1 s before the eat, beyond any fix.
Root cause (window build): the handler's guards look only at the moment of a taunt (`TauntLine`,
`AlgalonKiting.cpp:240`, the loose one's line) and at its own distance from a raid hole (`KeepSpot`, :166, 12 yd);
`HandlerConstellation` (:316) otherwise returns no constellation on `kept`, so `IsAlgalonRaidPositionDue` walks it
to its slot, and a kite hole's stage and cross legs (`KiteHoleFits`, :90) ignore the raid's holes. The doc's own rule, "nothing it pulls
crosses the raid's holes", covers the held ones.

**Fix** (`AlgalonKiting.cpp`, `AlgalonActions.cpp`; Algalon only). `KeepSpot` also fires when a low held
constellation's straight line to the handler passes within 7.5 yd of a raid shelter point (the 60 s reserve's two
holes, `urgent`'s star), and every keep spot must clear every held line by 9.5 yd; that case (`line`) runs ahead
of taunting a loose one or kiting. `TauntLine`'s `side` spots must clear every held line, and `KiteHoleFits`
refuses a kite hole whose stage leg (from the held ones' centre) or cross leg, or for `behind` the loose one's
line, passes within 7.5 yd of one. A held line leading away from a point never counts (review): uld26's
eater sat 9.1 yd off the hole at 1:40.5, so no spot could clear it by 9.5 and `line` gave up for both. 10 and
25 alike (the 10-man handler is the swap tank not holding him); the handler is always a bot, so a human changes
nothing. Reader: `--holes` counts the eats on the handler's own;
`line` joins the kite stages; test extended. Doc: `docs/raids/ulduar/algalon.md` "Nothing it pulls crosses the
raid's holes", the probe list, `--holes`.

**Next window should show.** `--holes` "by the handler's own" near 0 (w68 7, w67 21) and no Big Bang 1 with its
only hole eaten on the handler; `line` spans in `--constellations`; total raid holes lost under 28. Watch the
cost: kite runs ending with one eaten (w68 0-7 a pull), Barrage deaths (30), `nohole` time, and the handler
oscillating between `line` and its slot.

**Not picked.** Tank deaths and the loose cascade (279 of 432; Q2 stands): uld19 lost six tanks from 3:53 with
both tank healers up (101 k taken in 6 s, 40 k healed). Berserk (stuck): 6 wipes. Cast star explosions (stuck);
its splash cause, Fire Nova never held, is State's first lead. uld5's pair star after the hit (lead).

## Round 33 (2026-11-29, window 70 build f3e80e652: round 32)

**Data.** `window70-algalon-25n-job1.md` (30 of 30 valid); every w70 pull's `--deaths`, `--segments`, `--phases`,
`--holes`, `--caughtout`, `--constellations`, `--pairhole`, `--stars`, `--collateral`, `--smash`; `--verdict` on
the 14 wipes and the two dirty kills; `--loose`, `--tankheal`, `--soak` and `--bigbang` on the P1 wipes and the
tank-hit pulls; the `algalon.tankhealslots` timeline of every w68 and w70 trace; per-tick walks, hide roles and
refused moves of 11 bots in Big Bang 2's meteor (uld5, uld8, uld18, uld27). A second Algalon job on this build may
still run; its pulls aren't read here.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills B 3, C 5 of 10 (A 8 meets the rule). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).
r33's two picks are new.

**Verdict on round 32: held**, on its mechanic in every composition. `--holes`: raid holes a constellation closed
with Big Bang due 18 (w68 28, w67 38; A 2, B 9, C 7), on the handler's own 2 (7, 21; both B: uld8, uld14); no Big
Bang 1 lost its only hole on the handler (w68 uld26). Cost: `line` 0-3.1 s a pull, kite runs ending in an eat 1-7 a
pull (w68 0-7). Barrage deaths 47 (30) all sit in P1 cascades (uld27 7, uld30 6, uld17 5, uld20 4). B 4 → 3 and C 6
→ 5 kills came from P1 wipes that start with a healer dying in Big Bang 2's cast, not from the handler; one build,
no regression call.

**Picked 1: one tank healer after a healer death** (failure 1, the worst). `algalon.tankhealslots` dropped to 1 in
the 8 P1 wipes: uld17 (3:19, Barrage on tank healer Uldlac), uld30 (3:29.9, a below-band under-star in Big Bang 2's
cast), uld24 (3:32, an `early` release in it), uld20 (3:36, Black Hole DoT), uld27 (3:44), uld11 (4:04), uld8, uld2;
the swap tanks died 40-110 s later (`--tankheal`: medians 42-95 k taken in 6 s against 7-40 k healed, healers 19-74 k
into others). `TankHealerSlots` (`AlgalonHealing.cpp:63`) returns `min(2, healers / 2)` in phase 1, so 3 alive
means one. w68 and w70 together: the 19 pulls that ran 20 s or more of phase 1 on one tank healer killed 0 (77 P1
tank deaths after the drop); the other 41 killed 34 (13 P1 tank deaths). Plan change (an assignment), not built:

- **Q11.** On 25-man, in phase 1, with 3 healers alive, keep 2 of them as tank healers (1 left on the raid) instead
  of dropping to 1? Why it matters: one healer down is already a wipe in every pull above. The cost: the raid tops up
  slower, so the `raidhp` window holds star kills longer, more stars drain, and phase 1 runs closer to Berserk. With
  2 alive it stays 1 (the raid is never left without a healer); 10-man (1 tank healer) is unchanged.
  Recommendation: yes.

**Picked 2: Big Bang 2's meteor on hiders whose hide walk outlived its role** (failure 5; bug, independent, small).
A hider starts its run, then its `algalon.hide` role turns `wait` (the meteor wait), `hold` or `noshelter`. Nothing
stops the run's forced walk, and its booking refuses the meteor dodge (`r=wait`, equal priority). uld5 Uldvax: run at
3:26.875 straight to (1621.3, −340.1) across a meteor at (1631.3, −335.6); `wait` at 3:27.801, 12.3 yd from it,
dodge refused, walked on to 1.0 yd and died at the impact (54 k). Same in uld8 Uldcac (Nitro Boosts, 7.1 yd, dead),
uld27 Ulecab (`noshelter` at 3:27.881, 7.3 yd, dead) and Ulecaz (5.0 yd, 30 k, then killed by Big Bang), uld5 Uldvar
and Uldvaa. Window 70: 6 carried inside 10 yd, 3 dead; uld18 Uldmaf's death is the straight-walk fallback (lead).
Replaying the drop test on the 22 refused dodges in four traces flags those six and 2 harmless ones; the 8 uld27 melee
whose outlived walk phased them before the impact stay unflagged.

**Fix** (`AlgalonActions.cpp` `AlgalonCosmicSmashAction`, `AlgalonHide.cpp` `AlgalonWalkMeetsSmash`; Algalon only).
For a hider in the cast whose role is no longer `run`, the dodge drops a forced booking it didn't make when that
walk, at the bot's run speed (to the hole's in-radius plus a field pulse when it ends on a hole), would put it
within 10 yd of an impact; its own walk is kept as before. 10 and 25 alike; humans run no bot movement, so a real
player changes nothing. Reader: `--smash` names each dodge refused behind a hide walk no longer run and totals them
with those inside 10 yd (`stale_hide_holds`, test `StaleHideWalk`). Doc: `docs/raids/ulduar/algalon.md` (the meteor
paragraph in "Big Bang", `--smash`).

**Next window should show.** `--smash` "dodges refused behind a hide walk no longer run" inside 10 yd near 0 (w70
98 refused, 10 inside, 9 of them in Big Bang 2's cast; 6 hit, 3 dead), and Big Bang 2 cast Cosmic Smash deaths
under 10 (w70 10). The refusals outside 10 yd stay: those walks phase the bot first. Watch: hiders on `wait` running
late after the impact (Big Bang 2 cast star explosion deaths, w70 20), and tanks on `noshelter` hit by Big Bang
(w70 11).

**Not picked.** Berserk (stuck): 6 wipes. Cast star explosions (stuck). uld8's `nosoak` release after the disperser
died and uld2's splashed stars (leads). Tank Big Bang hits (failure 6): beyond-43-yd casts are at r23's ≤ 5 aim, the
rest leads.

## Round 34 (2026-11-29, window 72 build 6b408e72a: round 33)

**Data.** `window72-algalon-25n-job1.md` (30 of 30 valid); every w72 pull's `--phases`, `--deaths`, `--segments`,
`--smash`, `--bigbang`, `--defensives`; `--verdict` on the 23 pulls with deaths; `--stars` on uld25; `--segments`,
`--phases`, `--defensives` on w70's 60 pulls (`window70-algalon-25n-job1.md` and `-job4.md`, round 32's build,
job 4 unread in r33); per-tick casts, health and acts of the 42 explosion deaths with a button ready, and the hide
roles, walks and holes of the Big Bang 2 victims in uld14, uld30. Another Algalon job on this build may still run.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 6, B 7, C 4 of 10. Berserk stuck (r17, r21, r22); the under-star cast and
after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent). r34's pick is new.

**Verdict on round 33: held**, on its mechanic in A, B and C. `--smash`: dodges refused behind a hide walk no
longer run 79 (w70 98), none inside 10 yd at the impact (w70 10, 6 hit, 3 dead); Big Bang 2 cast Cosmic Smash deaths
0 (w70 15 in 60 pulls). Its watch item rose: Big Bang 2 cast star explosion deaths 36 in 11 pulls (w70 31 in 14 of
60), but not through its mechanism: 3 of the ~68 bots those stars hit had a refused dodge; the rest ran `run` from
34-38 yd (uld30) or with every hole beyond 43 yd (uld16 12 bots, uld24 16), or caught an under-star after the hit
(uld1, uld25). One build: no regression call.

**Picked: explosion deaths with a personal button ready** (failure 5; bug, not stuck: never picked, r7 left it
untraced). The node presses when a star dies within 1.5 s and the bot is under the stacked hit, but a bot mid-cast
never asks. Two blocks:

- A cast in progress: `PlayerbotAI::UpdateAI` returns early while the generic spell is `SPELL_STATE_PREPARING`
  (`PlayerbotAI.cpp:343-418`), so no trigger runs until it ends. uld30 Ulefaq: Fireball 2:48.750 (2.0 s), Barrage
  to 62% at 2:49.729, no `act` row until it died at 2:50.696 to the explosion (16,823) with Ice Block ready. uld24
  Uldsaq the same on a Fireball.
- A channel: the engine runs, but `CanCastSpell` refuses while one is up (`PlayerbotAI.cpp:3510`), so
  `GetAlgalonExplosionPersonal` (`AlgalonExplosions.cpp`) finds no button and the trigger stays off. uld13 Uldhak:
  Drain Soul from 3:18.889, Barrage to 52% at 3:19.288, healed to 68%, killed by the explosion at 3:20.812 (12,861)
  with Shadow Ward ready; acts at 3:19.0-3:19.8 show the engine running, none for the node.

`--defensives` (now naming the cast): 42 explosion deaths with a button ready in 90 pulls (w72 12 of 78 explosion
deaths, w70 30 of 162), 16 casting through the last 1.5 s: Fireball 5, Drain Soul 4, Incinerate 4, Holy Light,
Arcane Blast, Maul. Most are ranged damage dealers, the deaths that push P2 into Berserk. 8 of the 16 had been hit 1 s
or more before the explosion; the rest dropped within 0.5 s (a Barrage or a first explosion), too late to press.
The ready-but-free deaths are mostly Barrage kills after an explosion (lead) or immunities held in a cast by design.

**Fix** (`AlgalonExplosions.cpp`, `AlgalonTick.cpp`, `AlgalonState.h`; Algalon only). Through a channel a button
counts as castable by its cooldown, the global cooldown and its excluded caster aura (Hypothermia, Forbearance)
instead of `CanCastSpell`; the action already breaks the channel before pressing. Each tick (250 ms) breaks a bot's
cast in progress (`RequestSpellInterrupt`) when its pick is due (`BreakPersonalCasts`), noting `algalon.personalbreak`
(the spell id, once per star). Review: breaking a cast in progress cancels the global cooldown it started
(`Spell::cancel`), so while that runs the pick skips it rather than waiting it out (`CastHoldsGlobalCooldown`).
10 and 25 alike; bots only, so a real player changes nothing. Reader: `--defensives` names
the cast an explosion death was in and lists the breaks with what followed; `--verdict` flags a break with nothing
pressed (tests `test_an_explosion_death_names_the_cast_it_was_locked_in`,
`test_a_cast_broken_for_a_personal_button_reads_what_followed`). Doc: `docs/raids/ulduar/algalon.md` (personal
buttons, the probe list, `--defensives`).

**Next window should show.** `--defensives` explosion deaths with a button ready and casting through the last
1.5 s near 0 (w72 6, w70 10 in 60), `algalon.personalbreak` rows mostly followed by a press, and fewer P1 deaths of
ranged damage dealers in the pulls reaching P2 (w72 96 P1 deaths, star explosions 46). Watch: breaks with nothing
pressed (wasted casts, also on the star team) and the star team's bulk speed.

**Not picked.** Berserk (stuck): 8 wipes. Big Bang 2 cast star explosions (stuck): far holes and unboosted runners.
Q11's cascade (with the user). Barrage after a paced explosion and second deaths after a battle rez (leads).

## Round 35 (2026-11-29, window 72 build 6b408e72a: round 33; builds Q11)

**Data.** No new window: r34 (`e611c0825`) is merged but unpulled, so `window72-algalon-25n-job1.md` (30 of 30
valid) is still the newest. `--tankheal` with its new slot lines on all 30 w72 traces; the Spirit of Redemption
rows of uld15's Uldjae.

Deaths per pull: as round 34 (State's compositions table).

**Stop rules.** Not polished: kills A 6, B 7, C 4 of 10. Berserk stuck (r17, r21, r22); the under-star cast and
after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent). Failure 2 was asked
as Q11 in r33, not fixed; the user's yes (2026-11-29) is built here.

**Verdict on round 34: none.** Not pulled yet; due on the next window with this round's.

**Picked: one tank healer after one healer death in phase 1** (failure 2, Q11). `TankHealerSlots`
(`AlgalonHealing.cpp:63`) returned `min(wanted, healers / 2)` in phase 1, so a 25-man raid down to 3 living healers
kept one tank healer. w72, from the new `--tankheal` lines: 14 pulls lost a healer in P1, and 30 swap tanks died to
his melee in P1 after it (uld2 6, uld24 6, uld1 5, uld16 4, uld9 4, uld13 2, uld26 2, uld25 1). 9 pulls ran 20 s or
more of P1 on one slot (uld25 126 s, uld17 106, uld13 102, uld24 83, uld2 78, uld15 75, uld16 71, uld9 62, uld26
39); 7 wiped, with 13 swap tank deaths inside those stretches (uld2 6, uld9 3, uld13 2, uld25 1, uld26 1). uld1,
uld16 and uld24 then fell to one healer (0 slots) and lost 14 more; Q11 doesn't reach that (lead). A holy priest's
death drops the slot 15 s late: Spirit of Redemption (27827, 15 s) keeps it alive for `InFight` (uld15 Uldjae
4:04.8 → slot 1 at 4:20.0, uld17 Uldlaf 3:33.7 → 3:48.8); a 0.25 s flicker to 1 is one dying into it (uld14,
uld19, uld30, uld9).

**Fix** (`AlgalonHealing.cpp` `TankHealerSlots`; Algalon only). Phase 1 takes all but one of the living healers,
capped at 2 (25) / 1 (10) as before: 25-man 4 → 2, 3 → 2 (was 1), 2 → 1, 1 → 0. 10-man and phase 2 (all but one,
a lone one too) give what they gave for every count. A human healer still counts as living and is never latched, so
with a human among 3 alive the two bots tank-heal and the human has the raid: the same code with or without one.
Reader: `--tankheal` lists each P1 `algalon.tankhealslots` stretch with the swap tanks his melee killed in it, and the
first P1 healer death with the swap tank deaths after it (`tank_slot_rows`, `first_healer_death`; tests
`TankSlots`); `tank_probes` lost its stale "half the healers" comment. Doc: `docs/raids/ulduar/algalon.md` (tank
healers, `--tankheal`).

**Next window should show.** On 25-man no P1 slot-1 stretch until two healers are down (w72: 9 pulls with 20 s or
more on one slot, 7 wiped); P1 swap tank deaths after the first healer death well under w72's 30 in 14 pulls, and
fewer P1 wipes opened by a healer death (w72 uld2, uld9, uld13, uld16, uld24, uld25). Watch the cost of one raid
healer: P1 explosion and Barrage deaths after a healer death, the `raidhp` hold on star kills (`drainwait`,
`deadline`), and P1 length against Berserk. r34's `--defensives` verdict is due on the same window.

**Not picked.** Berserk (stuck): 8 wipes. Big Bang 2 cast star explosions (stuck). Barrage after a paced explosion,
second deaths after a battle rez and phase 1 on one healer (leads).

## Round 36 (2026-11-29, windows 74 and 75: builds e611c0825 (r34) and c05038f7a (r35 on r34))

**Data.** `window75-algalon-25n-job1.md` (30 of 30 valid, r35), `window74-algalon-25n-job1.md` and `-job2.md` (63
pulls on r34's build; the trend's 14:33 row). On all 93 traces: `--deaths`, `--segments`, `--defensives`,
`--tankheal`; healers alive per 0.5 s of P1 from the snapshots, with deaths, swap tank deaths and the
`algalon.starwindow` value by that count; every `algalon.personalbreak` with its bot's next star death and notes;
every `algalon explosion personal action` row against the bot's potion casts. `--stars` and `--collateral` on uld27.

Deaths per pull: State's compositions table; totals in State's open failures.

**Stop rules.** Not polished: kills A 3, B 6, C 6 of 10. Berserk stuck (r17, r21, r22); the under-star cast and
after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent). Failure 5 picked
the second time (r34, r36).

**Did r35 cause A's drop?** Mostly not. r35 changes the tank healer count only with exactly 3 healers alive on
25-man P1 (4 → 2 and 2 → 1 as before). A's drop came before it acts: A lost a healer in P1 in 8 of 10 pulls (r34
build 7 of 21), 6 of the 8 to star explosions (4 at 3:18-3:40, around Big Bang 2's cast), at 4 alive; B went the other
way (10/21 → 4/10), all pools 31/63 → 18/30. Two of A's seven wipes barely ran r35: uld22 lost two healers inside a
second, uld10 had 3 alive under 12 s.

**Verdict on round 35: no gain on its mechanic on one build**, in A, B and C. Swap tank deaths after the first P1
healer death 71 in 31 pulls (2.3) → 50 in 18 (2.8); per minute at 3 alive 1.05 → 0.83 (27 in 1537 s → 11 in
792 s). Cost: explosion and Barrage deaths per minute at 3 alive 1.41 → 2.35, all deaths 4.8 → 5.5; the `raidhp`
hold at 3 alive 35% → 30% of the time and P1 length (318 → 311 s for those reaching P2) show none. Pulls with
10 s or more at 3 alive killed 5 of 19 → 1 of 10. Only 10 such pulls: no regression call. Kept; re-judged on w76,
and if the swap tank deaths after the first healer death stay at 2.3 a pull or more, ask the user to drop Q11.

**Verdict on round 34: partly held.** `--defensives`: explosion deaths with a button ready and casting through
the last 1.5 s 9 in 93 pulls (w70+w72 16 in 90); with a button ready 54 (0.58 a pull, was 0.47). 237 breaks, 123
followed by a press (Ice Block 42, Shadow Ward 37, healthstones 35, Barkskin 11), 114 by none: 49 of those had a
FAILED personal action within 3 s; the two others traced had a pick that dropped (health back over the line, the
star's forecast moving past 1.5 s: w74 uld26 Ulebal healed 65 → 79% 0.5 s after its Haunt broke).

**Picked: personal presses that fail** (failure 5). `algalon explosion personal action` ran FAILED in 264 stretches
(r34 build 141 in 63 pulls, r35 123 in 30), 251 after the bot's own potion that pull; 35 of those bots died within
5 s, 33 to the explosion. Root cause: `ReadyConsumable` (`AlgalonExplosions.cpp:220`) offers "healing potion" whenever
the action is possible, useful and its item has no spell cooldown, but a drunk potion sets only
`Player::GetLastPotionId()` and `Spell::CheckCast` (core `Spell.cpp:5944`) refuses every other one until combat
ends. DPS bots drink Potion of Speed at the pull. w74 uld26 Ulebaj (hunter): Speed 0:32.783, Master Healthstone
2:07.392 (cooling), personal action FAILED 3:20.761, Steady Shot broken 3:22.032 and recast twice, "healing potion"
FAILED 3:23.929. A picked potion also blocks `strongest`, the button that only softens the hit.

**Fix** (`AlgalonExplosions.cpp` `ReadyConsumable`; Algalon only). The potion is skipped while
`GetLastPotionId()` is set (Vezax's burst does the same), so the pick falls back to the strongest button, or to
nothing, leaving the cast unbroken. 10 and 25 alike; bots only, so a real player changes nothing. Reader:
`failed_personals` and `--defensives`' "personal node runs that FAILED" line, `--verdict` per stretch after a
potion (`test_failed_personal_runs_name_the_potion_that_bars_the_next`). Docs: `docs/raids/ulduar/algalon.md`
(personal buttons, `--defensives`), `docs/engine/pitfalls.md` (the lockout). Shared `UsePotionAction::isPossible`
has the same gap: named, not changed.

**Next window should show.** "personal node runs that FAILED" near 0 after a potion (w75 118 in 30 pulls),
breaks with nothing pressed well under w75's 48, and presses of Shadow Ward, Barkskin and Divine Protection
where a potion was picked before. Deaths: of the 35 deaths within 5 s of a failed press only 1 had a class button
ready, so explosion deaths drop little; the gain is in casts kept. r35's re-judgment as above.

**Not picked.** Berserk (stuck): 7 wipes. Big Bang 2 cast star explosions (stuck). The `deadline` switch leaving
a star to the team's Ignite (stuck family, uld27). Black Hole DoT in Big Bang 2's cast (lead).

## Round 37 (2026-11-29, window 77: build ee7053a3a (r36 on r35))

**Data.** `window77-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 40 pulls on disk at writing
(`raidtest.py report --pulls 3`: 70 valid); `window75-algalon-25n-job1.md` and `-job4.md` (60 on r35's build) for
like counts. On all 130 traces `--tankheal` and `--phasing`; on the 70 `--deaths`, `--segments`, `--phases`; on
job 1 `--defensives`, `--stars`, `--handoffs`, `--collateral`; trace rows of uld24, uld12, uld10.

**Deaths.** Job 1: 389 in 30 (median 4.5); 70 pulls: 992 (State). Job 1's P1 starters: Big Bang 2 cast under-star
explosions (uld20 7 + 2, uld10 7 + 7, uld14 3), after-hit drain star (uld1 7), the `urgent` shelter kill at 1:47
(uld21 5), wave 2's drain at cast − 4 on a low raid (uld27 4), a tank dead at 3:24 with both tank healers 42-44 yd
off on `nearhole` (uld12).

**Stop rules.** Not polished: kills A 15/23, B 15/22, C 13/25. Berserk stuck (r17, r21, r22); the under-star cast
and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).

**Verdict on round 36: held** (job 1 against w75 job 1, 30 pulls each). Personal node runs FAILED after a potion
118 → 27, each a single run (the one traced: Barkskin USELESS mid hide, uld13); casts broken for a pick 63, 46
followed by a press, 17 by none (w75 48). Explosion deaths 123 → 75; with a button ready 18 (0.6 a pull, flat),
casting through the last 1.5 s with one ready 3.

**Re-judging round 35 (Q11): held at 3 alive, not after the first healer death.** `--tankheal`'s new split, r34 →
r35 build (60) → r36 build (70): swap tank deaths a minute at 3 alive 1.05 → 0.73 → 0.56; deaths a minute there
4.8 → 5.6 → 4.8; swap tank deaths after the first P1 healer death 2.3 → 2.64 → 2.44 a pull (48 of the 78 at 2 or
fewer alive). The 2.3 trigger r36 set is met: Q12.

**Picked: hiders Big Bang's strip misses** (failure 7, never picked). Bug: the strategy hides the raid for the hit
only, counting on 64445 to unphase every hider a second later. 64445 is physical (Spell.dbc SchoolMask 1) and its
1 s periodic tick strips the phase and 62169 (`spell_algalon_remove_phase_aura`, core
`boss_algalon_the_observer.cpp:1382`). Hand of Protection up at the hit keeps it off; one landing before the tick
removes it. w77 uld24: Uldsau phased 3:29.712, Hand of Protection from Uldsao 3:31.690, no 64445 at the hit
3:34.538, 62169 ticking to its death 3:39.710; Uldsan got 64445 at 3:34.539, Uldsaa's Hand of Protection landed
3:34.711 and 64445 came off the same ms with 819 ms left, dead 3:39.713. `--phasing`: r36 build 46 hiders missed in
70 pulls (45 under Hand of Protection; Big Bang 1 13, 2 29), 7 dead, 238 k DoT after the strip; r35 build 31 in 60
(all Hand of Protection), 7 dead. The caster is the class `protect party member` node's `hand of protection on
party` (`GenericPaladinStrategy.cpp:33`) on hiders the explosion left low: job 1 had 40 Hand of Protection auras, 18
within 10 s before to 1.5 s after a hit, 17 of them a missed strip.

**Fix** (`AlgalonDefinition.cpp`, `AlgalonCommon.cpp/.h`; Algalon only). `e.Block("algalon phase strip hold")` holds
`hand of protection on party` while the immunity hold runs (the cast within 20 s, casting, or the caster phased) and
while the cast is latched or ended under 3 s ago (`AlgalonPhaseStripPending`). Hand of Protection does nothing for a
non-tank here otherwise but against his melee when loose and Dark Matter. 10 and 25 alike (64445 is not
difficulty-mapped); bots only, so a real player changes nothing. Reader: `missed_strips` in `--phasing` and
`--verdict` (test `MissedStrips`), `healer_count_rows` in `--tankheal` (test `HealerCounts`). Docs:
`docs/raids/ulduar/algalon.md` (Big Bang, reader). No shared code.

**Next window should show.** `--phasing` missed strips near 0 (46 in 70), `algalon phase strip hold` vetoes on
`hand of protection on party`; Black Hole DoT deaths after the strip 0 (7 in 70), Black Hole DoT overall under 48 in
70. The rest of that DoT is hiders entering low, not touched.

**Not picked.** Berserk (stuck): 15 wipes. Big Bang 2 cast star explosions (stuck). Hiders entering the void low
after wave 2's drain, pair and `deadline` kills (Q8 family). Tank healers out of range on `nearhole` (2 of 88 casts).

## Round 38 (2026-11-29, window 79: build 3276e215c (r37 on r36))

**Data.** `window79-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 36 on disk at writing (`raidtest.py
report --pulls 3`: 66 valid); w77's 70 pulls (r36's build) for like counts. On the 66 `--phasing`, `--segments`,
`--deaths`, `--summary`, `--healerblast`; on job 1 `--stars`, `--holes`, `--bigbang`, `--tankheal`,
`--constellations`; on w77's 70 `--stars`, `--deaths`, `--segments`, `--summary`; trace rows of uld9, uld19, uld20,
uld22.

**Deaths.** Job 1: 389 in 30 (median 6); 66 pulls: 1179 (State). Job 1's wipes: A uld10 (two explosions at Big Bang
1's approach, 3 + 5, a tank soak at Big Bang 2), uld16 (an after-hit under-star in Big Bang 2, 11 incl. three
healers), uld19 (wave 2's drain and a chewed star 1.7 s apart at cast − 3, 5 + 5; no disperser after), uld22 (the
holy paladin to an explosion and Barrage at 3:19); B uld20 (Big Bang 1's only hole eaten, 24 hit), uld11 and
uld5 (P1 cascades from healers dead in Big Bang 2's cast), uld14 (Berserk); C uld21 (the pair star and an under-star
together in Big Bang 2's cast, 6), uld9 (wave 4's pair drained 17 s after Big Bang 3's hit, 11 + 11).

**Stop rules.** Not polished: kills A 14/21, B 9/22, C 11/23 (job 1: 6, 6, 8). Berserk stuck (r17, r21, r22); the
under-star cast and after-hit failures stuck (r13, r20, r25, r26; Q9 spent); drained-raid kills stuck (Q8 spent).

**Verdict on round 37: held** (66 pulls against w77's 70). `--phasing` missed strips 46 → 0; `algalon phase strip
hold` vetoed `hand of protection on party` 147 times in 44 pulls; Black Hole DoT deaths after the strip 7 → 0, DoT
overall 46 → 35 (Big Bang 2 cast 37 → 24). Kills fell on the extra job only (14/36 against job 1's 20/30, r36's
like); the change holds one spell in the ~31 s around each Big Bang, and one build calls no regression.

**Q12.** `--tankheal`, job 1: swap tank deaths a minute at 3 alive 0.61 (r36 0.56); after the first P1 healer death
2.53 a pull. Keep Q11.

**Picked: phase 1 healer deaths** (failure 2; Q11 in r35 addressed only the tank side). The pull's outcome follows
them: no P1 healer death 32/38 kills (r36 build), 25/26 (r37); any 11/32, 9/40. The first healer death's cause in
those 72: star explosion 49 (Big Bang 2 approach 12, cast 14), Barrage 7, Cosmic Smash 5, his melee 4, Black Hole
DoT 3. Healer health just before the explosion that killed them (first such death per pull, 136 pulls, 57 cases):
under 50% 26, 50-70% 17, 70-85% 1, 85%+ 13, the last all with 6-16 k of Barrage on them in the 8 s around it.
Examples: w79 uld11 Uldfae (resto shaman) at 17% 8 s and 21% 3 s before the 3:38.68 explosion (16.3 k landed);
uld22 Uldqab (holy paladin) full, 16.5 k at 3:18.61 and two 7.8 k Barrages at 3:19.10 with six constellations within
12 yd. r37's `--healerblast` baseline: 299 phase 1 explosions hit a healer, 111 with one under the line; 74 healer
explosion deaths, 59 under the line at the hit.

**Root cause: a plan gap, not a bug.** Nothing heals healers first: raid healers run the generic heal strategy, and
the encounter's own pick serves only tank healers (`GetAlgalonTankHealPick`, `AlgalonHealing.cpp:162-252`: holder
under 50%, then itself under 50%, then the partner). The planner holds paced kills while anyone is under the line
(`RaidAffordsExplosion`, `AlgalonStars.cpp:314`), but `deadline` and drain deaths can't wait
(`AlgalonStars.cpp:569-578`), so they land on whoever is low, healers included. Q13 asks for the priority.
Review, `--healerblast` by star on the 66: drained 17, chewed 16, Big Bang 2 cast 14, `deadline` 13, after-hit
under-stars 7, `urgent` 4, pair 2, paced 1. The paced hold works; Q13 reaches the 37 drains and focus kills, the
rest are failure 3 and splashed stars (failure 4).

Checked and dropped: an explosion in Big Bang 2's last 16 s split w79 job 1 (56% kills against 91% without) but
not w77's 70 (60% against 69%).

**Change.** No strategy change. Reader: `--healerblast` (`healer_blast_rows`, `healer_blast_deaths`, `blast_kind`;
tests `HealerBlasts`). Docs: `docs/raids/ulduar/algalon.md` reader list. No shared code.

**Next window should show.** On this build, nothing new to judge; once Q13 is built, `--healerblast`'s healers under
the line at phase 1 explosions well under 111 in 66 pulls and healer deaths to drains and focus kills well under 37
(74 overall), P1 healer deaths in well under 40 of 66 pulls, and kills up with them.

**Not picked.** Berserk (stuck). Big Bang 2 cast and after-hit star explosions (stuck). The dead-disperser drains
and uld20's eaten Big Bang 1 hole (leads, State). The extra job's low kills (no cause found). Leads moved out of
State: splash the hold misses (Fire Nova, 61657 read as positive; Magma Totem, live Consecrations, Ignite); a chased
swap tank leaving its hold at walk + 2 s past a meteor or hole goes `noshelter` 0.1-1 s short.

## Round 39 (2026-11-29, window 79: build 3276e215c (r37 on r36); builds Q13)

**Data.** No new pulls: `window79-algalon-25n-job1.md` (30 of 30 valid) and the extra job's 36 stay the newest, r38
changed only the reader. r38's counts on the 66; `--healerblast` on w79 uld22 (`603_23_…1795968568`) for the
line (21,526) against healer health at the hit (21,510 and 14,955 under it).

**Deaths.** Job 1: 389 in 30. By mechanic: his melee 151 (17 pulls), Black Hole Explosion 100 (22), Arcane
Barrage 67 (20), Big Bang 31 (9), Quantum Strike 25 (13), Cosmic Smash 23 (9). The 66 by `--segments`: loose
392, star explosions 271, on tank 198, Barrage 154.

**Stop rules.** Not polished: kills A 6, B 6, C 8 of 10 (job 1). Berserk, the under-star cast and after-hit
explosions and drained-raid kills stuck (State). Failure 2 is on its third pick (r35 cascade, r38 question, r39
Q13 on the user's answer): judged next window, stuck if its target deaths hold.

**Verdict on round 38:** reader only, nothing to judge; r37's verdict (held) stands.

**Picked: phase 1 healer deaths (failure 2), building Q13.** Root cause (r38): nothing heals healers first.
Raid healers run the generic heal strategy, the tank healers' pick (`GetAlgalonTankHealPick`,
`AlgalonHealing.cpp:184`) serves only the pair and itself, and the paced hold (`RaidAffordsExplosion`,
`AlgalonStars.cpp:314`) can't hold `deadline` kills and drains (`AlgalonStars.cpp:574`). r37 build, 66 pulls: 111
phase 1 explosions on a healer under the line, 74 healer explosion deaths (59 under the line at the hit), 37
of them to drains and focus kills; a P1 healer death in 40 pulls (9 kills) against 26 without (25 kills).

**Change.**

- Tick: `HealerFirstStar` (`AlgalonExplosions.cpp:244`) names the soonest star forecast to die within 6 s and
  before the next cast starts, none in a cast: an under-star by its drain (`DrainDeathMs`), others by
  `ExplosionDueMs`, the focus star also by its finish band's fast end (`FinishFromMs`, `AlgalonStars.cpp:422`).
  Kept as `algalon.healerfirst`, cleared outside phase 1.
- `HealerUnderLine` (`AlgalonHealing.cpp:92`): while it names one, the lowest-health healer (humans included)
  unphased, in heal reach and sight, under min(top roll, its maximum).
- Tank healers: holder under 50%, self under 50% only with no such healer, partner under 50%, then that healer
  (`algalon.tankheal` `healer`, critical spells), then the old order.
- Other bot healers: node `algalon healer first` at `ACTION_RAID + 9` (`GetAlgalonHealerFirstPick`,
  `AlgalonHealing.cpp:283`): the lowest swap tank under 50% in reach, else that healer, with the same critical
  lists (`GetAlgalonHealSpell`, renamed from `GetAlgalonTankHealSpell`; struct `AlgalonHealPick`); probe
  `algalon.healerheal`.
- Off swap tank: `OffTankTauntSafe` (`AlgalonKiting.cpp:263`) also opens while `algalon.healerfirst` names a star;
  Q4 (b)'s other guards kept (holder at 70%+ and 2 stacks or fewer, no swap within 23 s without a disperser).
- Reader: `--healerblast` gives each explosion's window lead (`healer_first_lead`, 0.5 s shut slack), the windows
  and their time, and healing on healers inside and outside them (`healer_first_split`); tests `HealerBlasts`.
  Docs: `docs/raids/ulduar/algalon.md` (Healers, Constellations, The trace). No shared code.
- Review: `HealerUnderLine` skips a healer in Spirit of Redemption (1 HP for 15 s, else always the pick; B and
  C carry a holy priest, 27827 in 16 of the 30 newest traces).

**Next window should show** (against r37's 66): `algalon.healerfirst` windows in every phase 1, about 6 s each;
healers' healing on healers far higher inside them than outside; healers under the line at P1 explosions well
under 111, healer explosion deaths to drains and focus kills well under 37 (74 overall), a P1 healer death in
well under 40 of 66 pulls, kills up with them; `algalon.offtaunt` notes outside the 30 s before each Big Bang.
Watch swap tank deaths a minute at 4 healers alive (`--tankheal`, r37 job 1 0.08): tank healers now put a
healer ahead of a holder at 50-70%.

**Not picked.** Berserk, under-star cast and after-hit explosions (stuck); the dead-disperser drains and uld20's
eaten Big Bang 1 hole (leads, State).

## Round 40 (2026-11-29, window 83: build 4504795d5 (r39 on r37); judges Q13, asks Q14)

**Data.** `window83-algalon-25n-job1.md` (30 of 30) and the extra job's 37 (`raidtest.py report --pulls 3`: 67
valid); r37 build's 66 (w79) for like counts. On both: `--healerblast`, `--tankheal`, `--holes`, `--pairhole`,
`--caughtout`; on the 67 also `--segments`, `--deaths`, `--stars`; `--collateral`, `--bigbang`, `--constellations`,
`--loose`, `--swaps` on w83 uld1 (`603_2_…1795979638`), uld30 (`603_52_…1795980169`), uld2 (`603_35_…1795980140`).

**Deaths.** 67 pulls, 964 (State). Wipes 27: 15 reached Berserk (uld23 with 10 damage dealers by P1 + 240 s, its
P1 402 s); the rest broke in P1: under-stars in Big Bang 2's cast or just after (uld16 10, uld18 9 + 9), two
`early` releases 23.8 and 28.1 s before Big Bang 2's cast chewed into cast − 6 on a raid hit 5 s before (uld1,
uld3, 5 dead each), uld30's disperser killed at Big Bang 1 by two `early` releases (Ascend, 23), uld2's `urgent`
kill 3.8 s after another explosion with both raid holes eaten by healers' chasers (12), `late` and `nosoak`
releases after the hit (uld23 5, uld5 7).

**Stop rules.** Not polished: clean A 13/22, B 14/20, C 10/25 (job 1 kills 6, 8, 6; B 8 of 10). Berserk, under-star
cast and after-hit explosions and drained-raid kills stuck (State). Failure 5 (healer deaths) held its target.

**Verdict on round 39 (Q13): held** in every composition (67 against r37's 66):

| | explosions with a healer under the line | healer explosion deaths | pulls with a P1 healer death | kills |
|---|---|---|---|---|
| A | 33 → 17 | 23 → 9 | 11/21 → 10/22 | 14/21 → 14/22 |
| B | 47 → 22 | 16 → 7 | 14/22 → 7/20 | 9/22 → 14/20 |
| C | 31 → 12 | 35 → 8 | 15/23 → 12/25 | 11/23 → 12/25 |

Explosions hitting a healer 299 → 315, so the exposure held; drained, chewed and `urgent` healer deaths 37 → 11,
`deadline` 13 → 2. Windows open at 46 of 51 explosions with a healer under the line; healers' healing on healers
24% inside them, 11% outside. Swap tank deaths in P1 before Berserk 113 → 73; a minute at 4 healers alive 0.08 →
0.13, but by P1 stretch 90-180 s 0.05 → 0.09, 180-270 s 0.24 → 0.28, 270-360 s 1 → 6 deaths over 19.5 → 28.8 min:
more pulls now spend late P1 with four healers. Not the windows: 20 of 73 within a window or 6 s after (19% of P1),
and deaths at 4 alive more than 6 s from any explosion rose (11 → 27), not those near one (12 → 14).

**Picked: Big Bang 2's pair hole** (failure 4, last picked r23; the worst failure not stuck). With no hole within
43 yd the swap tanks take Big Bang 2: 11 of 66 casts (r37 6 of 65), 17 tank hits, 3 dead; those pulls lost 2.4 a
pull in its cast and 3.3 in `--segments`' stretch after it against 1.4 and 1.2, 7 of 11 wiped (19 of 55 otherwise). 25 of 39 pair stars latched for
Big Bang 2 missed the cast (r37 23 of 37). `--pairhole`'s new waits: a missed one waited under 14.8 s, `drainwait`
6.8, gap 4.6, `smashrecovery` 2.9 (killed ones: under 14.0, raidhp 5.3, deadline 4.5, pair 3.9, `drainwait` 0.8).

**Root cause: a plan gap.** The pair star rises with wave 3 at cast − 44 at full; its kill band at 9-5.5 %/s
(`FinishBand`, `AlgalonStars.cpp:282`; paced kills ran 4-6 %/s with five members as with three) reaches the
meteor's blackout at cast − 25.4, so the bulk takes the team. Once wave 2's star is due with anyone under the line
it holds in `drainwait` (`AlgalonStars.cpp:574-577`) to drain at cast − 3; the pair sorts behind it (`:555`) and
its kill collides with that drain ± 8 s (`:579`), and `smashrecovery` holds cast − 16.4 .. − 11.4. Example w83 uld8
(`603_38_…1795980141`): 2:42.63 `under`, pair 1895 100%, smash blackout +17..26; 3:01.24 `drainwait` (1793 22%),
3:04.09 `smashrecovery`, 3:09.34 `drainwait`; 1793 drained 3:23.60; cast 3:26.52 with 1895 at 57%, nearest hole
65 yd, Uldcaz hit and dead. uld6 (`603_34_…1795980122`) and uld15 (`603_42_…1795980622`) run the same.

**Q14 (plan change).** Big Bang 2's swap tank hole. When no hole lies within 35 yd of the tank slot after Big Bang
1, the pair star comes from wave 3 and in 2 of 3 casts never dies in time, because the approach leaves it no slot:
a kill from full lands on the meteor (cast − 22), and after the meteor wave 2's star, held to drain at cast − 3,
blocks the rest. Options: (a) the pair star first at wave 3's rise, before the under-stars: a 17-20 s kill only
sometimes beats the meteor's blackout; (b) wave 2's star (about 40% then) killed as soon as wave 3 rises, like a
pair kill, held only by the aftermath, `smashrecovery` and the 8 s gap, so it no longer drains at cast − 3 and the
pair kill fits in cast − 11 .. − 3, where 23 of the 28 made ones in both builds died; (c) leave it. Recommended (b): the raid is ~38 s past
Big Bang 1's hit then, and Q8's `drainwait` deaths came of that star going 8-10 s after the meteor, not before it.

**Change.** No strategy change. Reader: `--pairhole` gives a pair star alive at its cast the `algalon.starwindow`
time from its latch, and a closing line counts pair stars dead before their cast (`window_time`, `waits` in
`pair_hole_rows`; test `PairHole`). Docs: `docs/raids/ulduar/algalon.md` (Pair star, reader). No shared code.

**Next window should show.** Nothing new to judge on this build; once Q14 is answered and built, `--pairhole`'s Big
Bang 2 pair stars dead before the cast well over 14 of 39, `drainwait` time on missed ones near 0, casts with no
hole within 43 yd well under 11 of 66.

**Not picked.** Barrage (118): a random target per constellation every 5 s, no bug found. Swap tank melee bursts at
four healers (every tank healer within 40 yd in 39 of 41). Berserk and the stuck star families (State).

## Round 41 (2026-11-29, window 83: build 4504795d5 (r39 on r37); builds Q14 (b))

**Data.** No new build since r40 (reader only): `window83-algalon-25n-job1.md` (30) and job 2's first 37, the
same 67 as r40. A scratch pass over all 67 (now `--pairhole`'s Big Bang 2 line): wave 3's rise against Big Bang 2's
cast and each star seen before Big Bang 1's end still up then, its health, death and windows.

**Deaths.** As r40 (State: 964 in 67 pulls, 27 wipes, 15 at Berserk).

**Stop rules.** Not polished: job 1 kills A 6, B 8, C 6 of 10. Berserk, under-star cast and after-hit explosions
and drained-raid kills stuck (State).

**Verdict on round 40:** no strategy change; nothing to judge.

**Picked: Q14 (b), answered yes** (failure 4, Big Bang 2's pair hole). Wave 3 rose 43.7-44.1 s before Big Bang 2's
cast in all 66 pulls reaching it, 3.6 s after a meteor (cast − 47.6). 62 had stars left from before Big Bang 1
(54 one, 8 two; 70 stars, all 33-40% but one at 9%); 4 had none. Of the 70, 27 died 29-39 s before the cast
(`open` 14 on a full raid, `deadline` 7, `under` 3 chewed, `pair` 2, `urgent` 1): 8 dead, 0.3 a star. 43 died
inside the last 14 s (`drainwait` 19 at cast − 2.9 .. − 11, `deadline` 13, `prebang` 5, `gap` 2, `spacing` 2,
`near` 1, `under` 1): 31 dead, 0.7 a star, all within 8 s of the pair kill's cast − 11 .. − 3 (r40's root
cause). uld8 (w83 `603_38_…1795980141`): 1793 at 40% at the rise, `under` 18.5 s, `drainwait` 17.1,
`smashrecovery` 5.3, drained 2.9 s before the cast; pair 1895 never died, Uldcaz hit and dead.

**Change** (`AlgalonStars.cpp`, `AlgalonTick.cpp`, `AlgalonState.h`, `AlgalonCommon.h`). `WaveLeftover`
(`AlgalonStars.cpp:58`): Big Bang 2 next (`ULDUAR_ALGALON_STAR_LEFTOVER_BIG_BANG`), not casting, a star first seen
after the last Big Bang's end up (`NextWaveUp`, also behind `StarTeamReinforced` now), and the star not under and
first seen before that end. Such a star joins the due list (`:568`) like the pair star: tried behind sooner deaths,
only clear of his ring, never a fallback, held by the aftermath, `smashrecovery`, blackouts, the gap and spacing,
never `drainwait` even when due serially (`:589-596`); opened alone it reports `leftover` (`:602`; `pair` if it is
the pair star), and `focusByLeftover` keeps the pair star's position test while it runs (`:522`,
`AlgalonTick.cpp:265`). 10 and 25 alike, no player branch. Reader: `--pairhole` prints, at Big Bang 2, wave 3's
rise and each leftover (`leftover_rows`, `leftover_label`; test `PairHole`), `window_opens` counts `leftover`.
Docs: `docs/raids/ulduar/algalon.md` (wave table, Pair star, `drainwait`, starwindow labels, `--pairhole`). No
shared code. Review: the reader's new docstring went (comments rule).

**Next window should show** (`--pairhole` over every pull): leftovers dying 29-40 s before Big Bang 2's cast in
most pulls (27 of 70), those inside its last 14 s (43, 31 dead) near none bar a second leftover; pair stars dead
before the cast well over 14 of 39; casts with no hole within 43 yd well under 11 of 66. Watch the leftover's own
explosion (raid 8-15 s past the cast − 47.6 meteor; the early ones killed 8 in 27) and Big Bang 2's `late`
releases (the team's leftover time comes off the bulk).

**Not picked.** A second leftover (8 of 66) still lands after the meteor beside the pair kill; Barrage, swap tank
melee bursts, Berserk and the stuck star families (State).

## Round 42 (2026-11-30, window 88: build d4ef8aa94 (r41); judges Q14 (b))

**Data.** `window88-algalon.md` (30 of 30 valid, one pull per pool). On all 30: `--pairhole`, `--segments`,
`--phases`, `--deaths`, `--stars`, `--constellations`, `postmortem.py`; a scratch pass counting the raid under the
explosion line each second from wave 3's rise to the leftover's death.

**Deaths.** 353; 225 after Berserk in 13 pulls (7 wipes). Before Berserk: star explosions 54, Barrage 28, on tank
16, loose 12, Smash 5, DoT 4, Dark Matter 4. uld18 broke in Big Bang 2's cast (18) and after it (14). Among
explosions by star label: under in a cast 19, `chewed` after a hit 13 (uld18 10), `deadline` 10, `leftover` 9,
`open` 4 kills with nobody under the line, 0 dead.

**Stop rules.** Not polished: kills A 8, B 7, C 7 of 10. Berserk, under-star cast and after-hit explosions and
drained-raid kills stuck (State). The pick below is r41's own new kill, first picked now.

**Verdict on round 41 (Q14 (b)): held** (w83's 67 pulls before):

| | leftovers dead in BB2's last 14 s | their dead | BB2 pair stars made | no hole in 43 yd | BB2 cast + after dead | kills |
|---|---|---|---|---|---|---|
| A | 0 of 9 | 0 | 2 of 5 | 1 of 10 | 14 | 8/10 |
| B | 1 of 10 | 1 | 2 of 6 | 1 of 10 | 9 | 7/10 |
| C | 0 of 10 | 0 | 2 of 2 | 0 of 10 | 43 (uld18 32) | 7/10 |
| w83 | 43 of 70 | 31 | 14 of 39 | 11 of 66 | 207 | 40/67 |

The early leftovers (27 of 29, at cast − 32.6 .. − 38.1) killed 9 by their explosion and 3 more by Barrage within
5 s (w83's 27 early ones 8): the target moved, the explosion stayed.

**Picked: the leftover's own explosion** (12 dead in 9 pulls, 5 of the 7 Berserk wipes; each a damage dealer
~8-10 s of the margin). **Root cause: a bug.** `WaveLeftover` stars join the due list (`AlgalonStars.cpp:568` on
d4ef8aa94) and are held only by `recovery` and `smashrecovery`, never by raid health (`:592-597`): the window
opens at wave 3's rise, 3.6 s after the cast − 47.6 meteor put 12-19 under the line. The count falls ~1 a second
as healers work, and the star went off with 1-9 still under (uld22 9, 1 dead; uld27 4, 2 dead: Ulecah at 80%
(18.4 k) unhealed 16.5 s and Ulecaw at 54% after two Barrages 2.2 s before). Yet the kill has slack: its slow
finish clears the cast − 26 meteor blackout until ~cast − 40.

**Change** (`AlgalonStars.cpp`, `AlgalonCommon.h`). `LeftoverCanWait`: a leftover with anyone under the line is
held `raidhp` while its finish band shifted by `ULDUAR_ALGALON_STAR_LEFTOVER_HOLD_MS` (2 s) still collides with
nothing (`StarCollision`), so it goes when the raid is above the line or at the last slot before the cast − 22
meteor's blackout (~cast − 30 instead of − 35). Once the team is on it nothing changes. 10 and 25 alike, no player
branch. Reader: `--pairhole`'s leftover line counts deaths of other causes in the 5 s after (`after` in
`leftover_rows`, `LEFTOVER_AFTER_MS`; test `PairHole`). Docs: `docs/raids/ulduar/algalon.md` (Pair star, due
rule). No shared code.

**Next window should show** (`--pairhole`): leftovers waiting `raidhp` a few seconds and dying nearer cast − 30,
with fewer under the line (now 1-9, median 2) and well under 12 dead (9 + 3) across 30 pulls; leftovers still
dead before cast − 14 and pair stars and the 43 yd count no worse. Watch the cast − 22 meteor landing 8 s after
the explosion on bots it left low, and Big Bang 2's `late` releases.

**Q15 (plan change): top the raid up before a paced explosion.** Paced explosions outside a cast with anyone under
the line killed 27 in this window (`deadline` 10, `leftover` 9, chewed 6, `urgent` and `pair` 2) plus Barrage on
those they left low; the 4 kills with nobody under killed none. The raid sits under the line much of P1 (uld13's star
window read `raidhp` 47% of the time): a clothie at 80-93% is under a 21.5 k hit, and healers leave such bots
alone. Q13 made healers heal healers under the line first from 6 s before a forecast star death outside a Big
Bang hide (healer explosion deaths 74 → 24). Options: (a) extend Q13 to everyone: in those 6 s the healers not on
the tanks heal whoever is under the line, healers first, then lowest health, 10 and 25; (b) leave it. Recommended
(a): it targets exactly the bots each explosion kills, costs no star time, and r42's hold gives it a few more
seconds on the leftover.

**Not picked.** Barrage (no bug; kite hole supply), swap tank melee bursts, Berserk and the stuck star families.

## Round 43 (2026-11-30, window 88: build d4ef8aa94 (r41); builds Q15 (a))

**Data.** `window88-algalon.md` (30 of 30 valid, one pull per pool) and its 30 traces; `--healerblast` on uld13,
`--topoff` (new) and scratch passes on all 30: raid healers' casts, heals and cut casts in the healer-first windows,
the raid under the line each snapshot there with its deficits and crowding, healer mana every 30 s. No build newer
than r41 has a pull on file (window 90 runs r42).

**Deaths.** As r42: 353, 225 after Berserk in 13 pulls; before it star explosions 54, Barrage 28, on tank 16, loose
12, Smash 5, DoT 4, Dark Matter 4.

**Stop rules.** Not polished: kills A 8, B 7, C 7 of 10. Berserk, under-star cast and after-hit explosions and
drained-raid kills stuck (State); Q15 (a) is the user's plan change on the last.

**Verdict on round 42:** none, not yet run here.

**Picked: Q15 (a)** (failure 2). `--topoff`, w88, phase 1 explosions outside a cast (bots outside the pair under the
line at the window's open -> at the hit):

| star | count | under, open -> hit | dead | window, median |
|---|---|---|---|---|
| `deadline` | 33 | 4.2 -> 2.4 | 10 | 4.2 s |
| chewed | 27 | 6.0 -> 4.6 | 9 | 4.9 s |
| `leftover` | 26 | 5.0 -> 2.6 | 9 | 3.1 s |
| `urgent` | 24 | 4.2 -> 2.0 | 1 | 1.7 s |
| `pair` | 4 | 8.8 -> 3.5 | 1 | 5.4 s |
| `open` | 4 | 2.8 -> 0 | 0 | 4.4 s |
| under-star `late` / under | 21 / 19 | 0.9 -> 2.3 / 0.9 -> 0.8 | 12 / 0 | 0.4 s |

Paced ones without the leftover (`deadline`, chewed, `urgent`, `pair`, `open`): 92, 4.9 -> 2.9 under, 21 dead, 73
with someone under. The windows are 247, 591 s, 6.5% of phase 1. What the raid healers (shaman, druid or holy
priest) did in them: 10.3 k/s effective, 43% on someone under the line (4.4 k/s; 57% outside them), 35% on the pair,
22% on someone over it; Q13's node picked a healer in 233 of 1179 healer-seconds, since a healer is under the line
half the time but someone is 90% of it. Deficits are small (median 2.7 k, 75% 5.9 k, 90% 10.6 k) and 96% of those
under are within 38 yd of a raid healer, so one heal each is mostly enough. And 77 of 228 single heals cast off the
pair in the windows (Lesser Healing Wave, Flash Heal, Nourish; tank healers' included, the raid healers' own are 138
with 51 cut) were cut because another heal filled the target (`PlayerbotAI.cpp:401`), 4 for any other cause: every
healer picks the same lowest one. Tank healers still don't count heals in flight.

**Change** (`AlgalonHealing.cpp`, `AlgalonHealing.h`, `AlgalonCommon.h`). `RaidUnderLine` (`AlgalonHealing.cpp:143`)
replaces `HealerUnderLine` for the healers not on the tanks: while `algalon.healerfirst` names a star, the lowest
healer under the line in reach, else the lowest raid member under it (humans too, never one in Spirit of
Redemption); a swap tank under 50% still goes first. A heal another member is casting counts 6 k on its target
(`HealsInFlight`, `ULDUAR_ALGALON_HEAL_IN_FLIGHT`), so two healers split. With 2 or more under within 12 yd of a
non-healer pick Circle of Healing, Wild Growth or (after Riptide) Chain Heal comes first, the class's own best heal in
the windows (Chain Heal 3.1 of the 10.3 k/s); the lowest bot has company within 12 yd 48% of that time. A non-healer
gets no Power Word: Shield, which leaves it under the line. Same node (`ACTION_RAID + 9`), same window, tank healers
and the off swap tank's taunts unchanged; 10 and 25 alike, no player branch. `algalon.healerheal` gains
`raid <guid>`. Reader: `--topoff` (`topoff_rows`, `topoff_healing`, `topoff_picks`; test `TopOffs`). Docs:
`docs/raids/ulduar/algalon.md` (Healers, The trace, reader list). No shared code.

**Next window should show** (`--topoff`; r42 moves only the `leftover` row and w90 has it without r43): `deadline`,
chewed, `urgent`, `pair` and `open` together well under 2.9 under at the hit from a like 4.9 at the open, and well
under 21 dead in 92; raid healers' healing under the line inside the windows well over 4.4 k/s (43%) with the total
no lower than 10.3 k/s; picks `raid` about 40% of their window time. The `leftover` row and time in `raidhp` are
r42's. Watch swap tank deaths in P1 (16 on tank before Berserk) and healer explosion deaths (Q13's pick now skips
a healer another heal already lifts).

**Not picked.** `raidhp` itself: the hold waits for the same bots, but Q15 covers only the 6 s before a death. Raid
healer mana (a lead now). Barrage, melee bursts, Berserk and the stuck star families (State).

## Round 44 (2026-11-30, window 90: build fea718ac9 (r42); asks Q16)

**Data.** `window90-algalon-25n-job3.md` and `-job9.md` (59 of 60 valid, two pulls a pool but uld11) against window 88
(30, r41) and window 83 (67): per pull the reader's deaths, segments, star rows, `--pairhole`, `--stars`,
`--handoffs`, `--topoff`; raw focus and window rows for opened and dropped kills, snapshots for star team time and
his health; `--berserk` (new) on all 156.

**Stop rules.** Not polished: kills A 13 of 20, B 11 of 19, C 10 of 20. Big Bang 2's under-stars, Berserk and
drained-raid kills stuck (State).

**Is the drop round 42's?** Mostly noise. 22 of 30 (w88) against 34 of 59 is p 0.17 (A 0.68, B 0.69, C 0.44), the two
jobs 18 of 30 and 16 of 29, and w83, before r41, had 40 of 67 (p 0.86): w90 sits on w83, w88 was the high draw. Wipes
before Berserk 1 of 30, 9 of 59, w83 12 of 67 (w88 against w83 p 0.06). No other cause: by commit time the builds
share DC, core and rosters, only r42 changed Algalon's code, load p95 324 ms. Big Bang 2's plan is the same (2.4
under-stars a pull, `late` 0.43 and 0.45, in band 1.8 and 1.5, the five's bulk +3.5 and +3.25 %/s). r42's own cost is
the 3 slipped pulls below, 3 of the ~9 kills between w88's rate and w90's; they can't explain the rest.

**Verdict on round 42, by its mechanic (leftovers):**

| | w88 | w90 | w90 A | B | C |
|---|---|---|---|---|---|
| leftovers | 29 | 59 | 19 | 19 | 21 |
| dead to it + within 5 s | 10 + 3 | 13 + 4 | 5 + 1 | 3 + 1 | 5 + 2 |
| lead on the cast, median | 36.0 s | 31.0 s | 31.0 | 32.0 | 30.5 |
| dead inside the last 14 s | 1 | 6 | 2 | 0 | 4 |
| opened and dropped | 1 | 7 | 0 | 1 | 6 |

Held in A and B, flat in C (0.30 to 0.33 each). Without the late and second ones, 52 leftovers killed ~5. Under the line at the
hit 2.6 to 2.4: the wait bought 5 s, not a raid above it.

**Picked: the leftover lost at its last slot** (r42's bug). uld15 (`603_243`, `603_126`) and uld21 (`603_268`), all
C, all wipes. With the handler 7-10 yd from the star (the 9 yd rule shuts the kill) the wait ran to the last slot,
opened at 2:52.6-2:52.9 at 26-30%, 7.6 s before the cast − 22 meteor's blackout, and was dropped 0.5 s later: the
forecast finish (`FinishBand`, a fixed 2 s start, then 5.5 %/s) slides a second a second until the team's hits are
measured, so it reached the blackout, and the drain death at cast − 3 read clear (`StarWindow`, the keep test).
Real kills took a median 5.6 s from opening, 2-3 s under that forecast. Left, the stars went off at cast − 12.8, − 8.9
and − 3.7, in the approach r41 had cleared: `603_243` lost 4 to an `early` star beside it and 9 after the hit.

**Change** (`AlgalonStars.cpp:542`). The kill under way is kept when its star is a `WaveLeftover` and its finish
collides with nothing but a meteor. Not backed out: with the slip gone r42 is the cheaper half (~0.1 dead a
leftover against 0.45). 10 and 25 alike, no player branch, r43's code untouched. Reader: `--pairhole` counts how
often the team went on a leftover (`opened`); `--berserk` (`berserk_row`; tests `PairHole`, `Berserk`). Docs:
`docs/raids/ulduar/algalon.md` (Pair star, due rule, Berserk, reader list). No shared code.

**Next window should show** (`--pairhole`): no leftover opened more than once with its death inside cast − 14 (w90 3
of 59; a second leftover of the same wave still can), dead within 5 s well under 0.29 a leftover, C like A. Watch one
kept landing 0-4 s before or up to 5 s after the meteor (it was dropped before). r43's `--topoff` aims stand, w91
is their first.

**Q16 (plan change; waives the stuck rule on Berserk).** 7 of this window's 25 wipes stopped 0.1-1.8% short of the
yield (w88 3 of 8, w83 3 of 27): 0.4-6.5 s of the raid's damage, while after Big Bang 4 he kills one raid member every
0.5-1.2 s. A player holds him with Divine Shield plus a taunt: a taunting player is never suppressed
(`ThreatManager.cpp:123`), shield or not, so he swings at an immune paladin. Four taunts last 3 + 1.95 + 1.27 +
0.82 = 7 s (his template obeys taunt diminishing returns). Each of those 13 wipes had 1-3 paladins up with Divine
Shield ready and no Forbearance. May the bots do it?
- (a) Yes: from Big Bang 4's end (Berserk itself with no cast running) the ready paladins take turns, shield then
  Hand of Reckoning or Righteous Defense; the tanks' taunts are held 15 s before; Divine Shield is kept for it all
  fight (the explosion node pressed it in 22 of 296 paladin-pulls). 10 and 25, a player paladin is left alone.
- (b) The same, but the explosion node keeps Divine Shield and whoever used it doesn't hold.
- (c) No: phase 1 deaths only.

Recommended (a): it would likely have turned 7 of w90's wipes (A 2, B 3, C 2; 34 to 41 of 59), 3 of w88's (22 to 25 of 30).

**Not picked.** Big Bang 2's cascade (failure 1, stuck), the star team's output and the flaps (leads), Barrage.

## Round 45 (2026-11-30, windows 91 (59007f607, r43) and 92 (4680e14ab, r43 + r44); asks Q17)

**Data.** The four reports' 126 pulls (60 and 66) against window 90 (59): per pull the reader's deaths, stars,
`--topoff`, `--pairhole`, `--handoffs`, `--berserk`, explosions and covers, hide leads, star team and finishers by
member, healing by spell, judgements, Rebirths, dropped kills; timelines of six late finishes and the Ascend wipe.

**Stop rules.** Not polished: kills A 30, B 28, C 22 of 42 (w92 13, 15, 11 of 22). The stuck families stand; this
round changes what an after-hit star does to the raid, never when it dies.

**Verdict on round 43 (`--topoff`, w90 → w91-92): partly held.** Kills the bots chose (`deadline`, `urgent`, `pair`,
`open`): under the line 5.0 → 2.7 at the hit became 4.6 → 2.1, dead each 0.43 → 0.27 (A 0.47 → 0.31, B 0.26 → 0.21,
C 0.58 → 0.29). Healing under the line in the windows 4.1 → 4.3 k/s (aim well over 4.4), picks `raid` 30% (aim 40%).
Chewed (0.96 → 1.17 each) and drained (1.7 → 3.9) untouched. Not separable: how much of the fall is the lower open.

**Verdict on round 44 (leftovers, w91 → w92): held.** Opened more than once 6 of 57 → 1 of 65 (handler 8.7 yd off),
none dropped for a meteor; inside the last 14 s 5 → 6, mostly second leftovers. Dead each 0.54 → 0.46 (w90
0.29; A 0.60, B 0.18, C 0.61): noise between builds, its part can't be told.

**What separates them.** P1 is as fast in all three (299-304 s), star team and finisher speeds match (five +3.4 to
+3.5 %/s), explosions on 10+ are covered more in C (65%) than A (48%) or B (42%): no Aura Mastery isn't it.
- **C has no holy paladin, so no Judgement of Light.** Its three paladins all judge Wisdom (`--raidheal`); with one,
  Light heals 1.34-1.41 k/s on the raid (11%) and 0.4 k/s on the pair. C's raid reaches Big Bang 2's cast at 20.6 k a
  bot (A 21.7, B 22.4) with 9.4 under the line (7.8, 6.4), 18.6 k 25 s before it (20.2, 20.0).
- So the same event kills more: 3+ dead from Big Bang 2's cast to 12 s past it in 12 of 42 pulls (10 wipes; A 5 and 4,
  B 6 and 6). An above-band star is about as common (w90-92 A 8, B 5, C 11 pulls), but the raid stood at 12.5 k at the
  strip (A 16.8, B 18.9) and it killed 9.6 a time (3.6, 4.5).
- **B has one druid to battle rez** (balance), parked on a slot 38 yd from the corpse: it cast Rebirth in 21 of 43
  pulls with a death (A 1.76 a pull from three, C 1.56), else the corpse lay 95 s, 27 s in reach. One or two deaths cost
  B 113 dealer-seconds (A 23, C 3): at 3-4 deaths P1 takes 311 s against 300 and 297, kills 4 of 9 against 12 of 12 and
  13 of 16. 10 of its 14 wipes are Berserk's.

**Picked: an explosion in the seconds after a hit on a drained raid** (6 of C's 12 wipes broken before Berserk, 2 of
A's 5, 3 of B's 4). Bugs, each on its own:
1. C's missing Light (above).
2. `CastStarDeathMs` counted an under-star above its band, which can't die in the cast, so every margin grew 3 s: hiders
   in 5.0 s before the hit (2.0 with no star), 20 of 546 casts, w90-92.
3. Cover and personals read only the unphased: all 8 stars at hit + 1.1..1.6 s landed uncovered (65 dead, 7 with a
   cover ready, 13 of the dead a button), the 6 later ones covered.
4. Fire Nova's own spell reads positive, so `AlgalonSplashHoldMultiplier` never held it: 2.3 hits a pull on stars.
5. C uld27 (`603_294`): an under-star killed the soaker 2.6 s into Big Bang 3's cast with both swap tanks in:
   `KeepBigBangSoaker` had nobody else, Ascend on 21 alive at 24%.
Independent: B's Rebirth.

**Change.** `AlgalonBuffs.cpp` `ElectLightJudge` (`algalon.lightjudge`, node, `Block` on Wisdom; none with a bot holy
paladin or another's Light); `AlgalonUnder.cpp` `CastStarDeathMs`, `UnderHideExtraMs`; `AlgalonExplosions.cpp`
`DiesAfterStrip`, `StarCatches`, `CatchingStar`; `AlgalonMultipliers.cpp` (named splash before the positive test);
`AlgalonBigBang.cpp` `LastOneOut`; `AlgalonPositions.cpp` `RebirthSpot` (`algalon.spot=rebirth`). 10 and 25 alike; a
human's Light or soak counts, nothing else reads players. Reader: `--raidheal`, `--afterhit`, `--rebirth` (test
`RaidHealing`), `thin_covers` counts the void. No shared code.

**Next window should show.** `--raidheal`, C: a judge all P1, Light ~1.3 k/s, at Big Bang 2's cast 21.5 k and about 7
under. `--afterhit`: stars at + 1.0-1.6 s covered, presses before them, dead under 4 each (8.1); hiders in 2-3 s where
no star died in the cast. `--rebirth`, B: cast in 80% of pulls with a death, waits under 30 s; B's P1 at 3-4 deaths near
300 s. Fire Nova hits on stars 0; no Ascend before Berserk. Watch: rebirth walks dying to meteors, C's healer mana,
strays at casts with no star dying in them.

**Q17 (waives the stuck rule on Big Bang 2's under-stars once more).** At Big Bang 2 the star team leaves one or two
stars to die inside the cast, while the raid hides. In 17 of 185 pulls (w90-92) the last one was 0.1-9.5% of its health
too high as the cast began and blew up 1-4 s after everyone was back: 13 of those pulls wiped (A 3, B 4, C 6), 96 dead.
One or two ranged finish it, picked by the size of their hits; in 9 of the 17 one of them stood out of range, in 15
another star team member in range stood idle. May more of them help?
- (a) In the cast's last 15 s the finish takes as many star team members as its rest needs (about 1% a second each),
  those in range first. Bigger hits come in, so a star may now and then go a second early.
- (b) (a), and the soaking priest keeps shooting it for the cast's first 3 s (in range and little enough over in 5 of
  the 17).
- (c) No.

Recommended (a).

**Not picked.** The window flaps (lead), Barrage, melee bursts.

## Round 46 (2026-11-30, baseline window 92 (4680e14ab, r43 + r44); builds Q16 (a))

**Data.** `window92-algalon-25n-job2.md` and `-job6.md` (66 pulls): `--berserk` on all; raw taunts, swings, Phase
Punches, phases, Divine Shields, Forbearance and Avenging Wrath on the 37 pulls of windows 91 and 92 that saw him move
after Big Bang 4. Round 45 isn't pulled: not judged, not changed. Q17 waits.

**Stop rules.** Not polished (kills A 13, B 15, C 11 of 22). Berserk's stuck rule is waived by Q16's answer.

**Baseline.** 27 wipes in window 92: 12 over before he moved after Berserk, 15 after. 4 of the 15 ended within 2.0% of
the yield: uld3 C 1.35 and uld25 A 2.00 with one paladin able to shield each (a ret), uld21 C 0.52 (its last paladin, a
tank, had Lay on Hands on itself 1.5 s after Berserk: Forbearance) and uld13 A 0.42 (all three dead). Round 44's count
of ready paladins was too high: `--berserk` missed Avenging Wrath's marker (61987), which bars Divine Shield 30 s. In
the 37 pulls 12 paladins had pressed it too late, 8 a Divine Protection or self Lay on Hands after Berserk, 8 had spent
the shield in the fight. So the hold is worth 2-3 of window 92's wipes, not 13: 7 s at the 0.26-0.30 %/s these raids
still do is 2.0%, one paladin's Hand of Reckoning and Righteous Defense (5 s) 1.4%.

**What the traces and the core say.**
- His first swing as he moves again goes at the victim he had at the cast (no `UpdateVictim` in `PHASE_BIG_BANG`), so a
  shielded paladin who is that victim goes first and saves it.
- Everyone is unphased 1.0-1.2 s after the hit; a shield fits in the 1.8 s left, the global included.
- **Phase Punch pierces Divine Shield** (64412 `NO_IMMUNITIES`): 52-96 k under Berserk, due 15.5 s after the last, which
  was 2.9-3.5 s after he moved in the 20 of 37 pulls it landed; with its victim out of his reach it is spent. A taunt
  0.25 s early ends before it; the second paladin is one he is still running to, else it waits the punch out.
- Diminishing returns reset 15 s after the last taunt *ends* (3 s long), so "15 s before" is 18 s here. Windows 91-92:
  6 tank taunts in those seconds before Berserk, 56 from Berserk to the cast, 78 from 2.5 s before he moved to 5 s after.

**Change.** New `Jobs/AlgalonBerserk.{h,cpp}`: `BerserkTurn` (whose turn, each paladin asks; `algalon.berserkhold`),
node `algalon berserk hold` (`ACTION_EMERGENCY + 10`: shield 2.25 s before he is free, stand by, taunt 0.25 s before),
`TrackBerserk` in the tick (Berserk, the last Phase Punch, taunts held, the holder's casts broken, the human call).
`AlgalonTakeBossAction` and the human tank call hold taunts; `Block`s on Divine Shield all fight, Avenging Wrath from 30
s before, Divine Protection and self Lay on Hands from Berserk (the tank cutter too; earlier they still save a paladin
at critical health: 3 in the 37 pulls pressed one under 2 min before); `AlgalonExplosions.cpp` and the cooldown reserve
lose Divine Shield. 10 and 25, any phase; a human paladin is called once when no bot's turn is left, nothing else reads
players. Reader: `--berserk` gets each hold (who, when, the ms granted, how long on it, when in its reach, Quantum
Strikes, Phase Punch, deaths in it and to the next) and what locks each other paladin; two verdicts; a Divine Shield
reads `held` at an explosion death (tests `Berserk`). Docs: `algalon.md` (Berserk, cooldowns, node order, trace). No
shared code.

**Next window should show** (`--berserk`). In every pull where he moves again with a paladin able: a hold within 0.3 s
of it, the first on it 2.7-3.0 s with nobody else dead in it, 5 s held with one paladin, 6.5-7 s with two or more (w92
0), at most one killed by Phase Punch and none at the second hold; no tank taunt in the 18 s before. Avenging Wrath, or
Divine Protection or Lay on Hands pressed after Berserk, as a lock on none (12 and 8 in the 37 pulls); Divine Shield
spent before on none (8). Wipes within 2.0% with a paladin ready: 0 (w92 2). Watch: a hold missed (`granted` 0), a
paladin dying in P1 with its shield kept (explosion deaths of paladins), a loose Algalon in P1 + 354.5..360 nobody
taunts, the raid's pace in the hold.

**Not picked.** Big Bang 2's after-hit stars (Q17), Barrage, melee bursts.
