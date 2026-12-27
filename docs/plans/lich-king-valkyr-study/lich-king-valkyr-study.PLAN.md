# The Lich King 25 heroic: the Val'kyr phase

A second look at phase two alone, after the [whole fight](../lich-king-video-study/lich-king-video-study.PLAN.md) (2026-12-25). Research only, no code
changed. For a lane of the raid progression loop: read the picks below, then the fact sheets [ours](facts/ours.md) and [videos](facts/videos.md). Words as in
the [boss doc](../../raids/icecrown-citadel/the-lich-king.md); a siphoner is a Val'kyr done with her player; "r" is yards from the platform's middle.

## Status

2026-12-27: study finished. **Picked by the user the same day: all four, built in the [order](#order) below** ("Pass all four to the loop in that order"). Sent
to the raid progression loop.

## Answer

**Real raids do not fight for every grabbed player. They ignore the ones who can come back alone, and we fight for all of them.**

- Warlocks, hunters and mages come back with Demonic Circle: Teleport, Disengage and Blink. In six kill videos 16 of their Val'kyrs were ignored, and all 16
  players lived.
- They are 7 of our 23 players who can be grabbed. They make 31% of our deadly drops, 3.8 a pull (62 pulls), because our bots never use these spells to get
  back from a drop.
- A wave of three needs 5.84M damage, our full raid does 5.1M before the edge. With one self-saver ignored it needs 3.89M. Two of three waves have one.
- Per head our raid hits the Val'kyrs as hard as real raids do. The gap is their 1.3 times health, which stays (443). Ignoring a third of them closes it.
- Until 15 are left alive, 8.0 of 10.2 deaths a pull are drops.
- Survival alone is not enough: he must also fall faster. From wave three (wave five since `cd3671c36`) our ranged shoot siphoners, which nearly halves the
  damage on him. No raid on video does that.

**Replay:** today 7% of the runs reach 40%. With proposal 1 it is 27%, with 1 and 2 60%, with all of them 68%.

**What it does not do:** 40% would come about 9:35 into the pull. After the second winter the last 40M still need more than 150k a second until the Berserk at
15:00, with 16 to 19 alive. So this opens the way to phase three; it does not promise a kill.

## Proposals

### 1. Self-savers come back alone, and nobody shoots their Val'kyrs

**Now:** `PickFocus` calls every carrier. A dropped warlock, hunter or mage falls to the death with the spell ready. `EdgeDuty` uses circle and Disengage only
to get back from walking after a carrier, and `KeepFalling` holds every dropped bot in the fall.

**Instead, phase two, heroic and normal, all sizes:**

- A carrier with a warlock, hunter or mage whose spell is ready (or will be at the drop) is not called, not stunned and not slowed. With others carried, those
  are called as today. With only self-savers carried, everybody hits him and he is not dragged.
- **Warlock:** one Demonic Circle at bearing 281, r 30 (509.35, -2154.11, 840.86), laid on the way in from the first winter. It is 36 yd from the drops at 267
  and 295, 86% of all. With the third camp (150, r 12) the drop is at 125: a new circle at bearing 125, r 30. Out of reach of the drop → he is called like
  anyone else. Teleport on the first tick after the drop.
- **Hunter:** Disengage within 0.5 s of the drop. He already faces outward. Lay the jump with its real height (about 24 yd, landing near r 42): the general
  jump code reckons with level ground and 15.6 yd, which ends on the rim. Disengage stays unused from the grab on.
- **Mage:** turn to the middle, Blink within 0.7 s, landing at r 44. The falling flag must still be set, `KeepFalling` clears it.
- The drop is known ahead: `lk.drop` watches the carried, so the cast can go out on the tick she lets go, before `MoveFall`.
- A spell that turns out not ready (used on a Defile, Disengage in phase one) → called.

**Worth (Replay, 85% come back):** 8.8 to 4.9 lost to drops in six waves, 19.3 instead of 16.0 alive in wave six, 27% instead of 7% reach 40%. Warlocks alone
give about half of the lives. At 70% still 17%.

**Walking:** none more. They walk 25 to 35 yd back to the pile as anybody set free does.

**Works if** 70% or more of the three classes' drops end on the floor, and drop deaths in waves one to six fall from about 9 to under 6 a pull. **Back out per
class** if under 50% come back. **Start:** `src/Ai/Raid/ICC/LichKing/Jobs/LichKingValkyrs.cpp` (`PickFocus`, `EdgeDuty`, stun and slow elections),
`Jobs/LichKingFall.cpp` (`NoteDrops`, `KeepFalling`), `Classes/LichKingMultipliers.cpp:47` (stops every action of a falling bot).

### 2. Nobody shoots siphoners at all

**Now:** ranged leave them alone until more than 12 are up (461), which happens from wave five on.
**Instead:** never, on heroic. In all 21 raids on video of both studies nobody turned to them; 6 to 12 hang there at 40%.

**Worth (Replay):** with proposal 1, 27% to 60% reach 40%; his health in wave six 49.8 to 48.5. Measured: a dealer gives him 9.9k a second with up to 6
siphoners and 5.5k with 7 to 12. Alone it buys little (7% to 18%), as the raid dies first.

**Risk:** each costs the raid 0.6 to 0.9k a second. By wave seven 21 could be up against 6 to 12 in the videos, which need fewer waves. So window 254 first
shows what 12 do.

**Works if** he loses 130k a second or more between waves with 13 or more up. **Back out** to 18, then 12, if Life Siphon kills over 25 in 30 pulls.
**Start:** `Jobs/LichKingTargets.cpp`, `SIPHONERS_BEFORE_HIM`.

### 3. Warlocks, hunters and mages stand apart from the pile

**Now:** all ranged stand in the pile, a median 8.5 yd from him. **Instead:** the seven stand together near bearing 238, r 30 (487.73, -2150.10, 840.86), all
of phase two, the warlocks' circles beside them at bearing 241, r 32. All six new videos show this.

- Their Val'kyrs fly to the marker at 241, not along the pile's line. Nothing slows them, so the player is back after about 8 s instead of 23.
- The circle always fits (86% in proposal 1).
- Hunters can shoot. Today they are too near to him in 52% of the calm and box him: 8.3k a second instead of 11.5k.
- 22 to 32 yd to all three camps, 25 to him in the calm, 16 to 30 at the ends of the drag to 267 and 295. In a drag to 125 (12%) he is out of reach.
- A Defile on one of them no longer falls on the pile, and the other way round.

**Worth (Replay):** with 1 and 2, 60% to 68%, and 40% a little sooner. **Walking:** less for these seven, one place for the whole phase. **Risk:** group heals
for Infest do not reach them from the pile; single ones do. Seven people in one spot need a Defile rule of their own. A Shambling left over must not run to
them.

**Works if** Infest deaths among the seven stay level. **Back out** if they rise by more than 5 in 30 pulls. **Start:** `Jobs/LichKingStack.cpp`; the place is
a job for `raid-positions`.

### 4. Until 3 is built: hunters step out of his melee reach

**Now:** as above. **Instead:** the hunters' seats in the pile lie 10 yd or more from him, on the far side. **Worth:** about 3k a second a hunter in the calm;
60% to 64% with 1 and 2. **Walking:** 2 to 3 yd, once a place. **Works if** Steady Shot is back at 12 a minute or more. **Start:** `Jobs/LichKingStack.cpp`,
the seat order.

## Order

1. **Round one:** 1 with all three classes, and 4. 4 is small and measured on its own figure.
2. **Round two:** 2, once window 254 has shown what 12 siphoners do.
3. **Round three:** 3, which replaces 4 and moves the circle.

## Looked at and left out

| Idea | Why not |
|---|---|
| Carried players attack their Val'kyr | the seat forbids it here and in the video |
| Stop shooting a Val'kyr that cannot be freed in time | replayed: costs lives, gives nothing |
| Camp nearer to the middle, for a longer flight | 3 yd, about 1 s, and the pile then splits over two lines |
| More or stronger slows, roots, knockbacks | slows stop at half speed, the rest she is immune to |
| Parachute cloak, sprint and slow fall for other classes | a profession's item; the jump would have to be made up |
| Divine Shield before the grab | the script then loses its target; a bug, not a tactic |
| Warrior Charge or Intervene from the air | needs somebody within 25 yd of the drop; not proven to work in a fall |
| More warlocks | roster change |

## Sources

- **Videos** in `D:/OBSRecordings/lich-king-study/<id>/`. Kills at 25 heroic: `1U-pdYH3r8U`, `ceyPRPPCZas`, `Lml6s70tOEE`, `flSWLYkLWzE` (warlocks),
  `F6ElatGKnDs`, `pNm-MDOTEqc` (hunters). Clips: `B0QCMCeEfi0` (mage), `HJWKyd8KO0o` (hunter), `WnAW6pO3NzM`. The first study's 15 raids are in its own
  sheets.
- **Guides on disk:** `../../build-icc-wt/_guides/text/the-lich-king.{techno-video,wowhead}.md`: ignore the Val'kyr of a warlock, hunters Disengage back, both
  stand near the edge.
- **Pulls:** 62 at 25 heroic, windows 247 and 251.
