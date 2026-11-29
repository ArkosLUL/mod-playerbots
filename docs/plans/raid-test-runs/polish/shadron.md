# Polish log: Shadron alone (25N)

Trace slug `shadron`, raid `os`, DC scenario `os-shadron`: dropped on the outer walkway at
(3363.1, 570.3, 96.4), 45 yd north of his perch, above the steep stretch the bot path filter cannot climb
from the entrance; DC engages him on the main tank and he walks to it; every trash entry despawned.
His portal is at his perch, a 55 yd bot path from the drop. A wipe sends him back to his perch. Comps:
25 2 tanks, 4 healers; 10 2 tanks, 2 healers. Reader `tools/botobs/bosses/shadron.py` (`--summary`;
`--realm`, `--portal`, `--burst`, `--targets`, `--opener`, `--defensives`, `--deaths`), tests in
`tools/botobs/tests/test_obsidian_sanctum.py`. Mechanics and decisions:
`docs/raids/obsidian-sanctum/drakes.md#shadron`.

## State

**Fight model (25n, window 80).** He walks to the main tank and is held at about (3364, 540-549),
25-34 yd north-east of his portal (3351.78, 517.14, 99.16). The raid burns him to 19-22% before the
portal (0:15) and Gift of Twilight 57835 with the disciple (0:17); from then every hit is lost until
the squad (21: every DPS, 2 healers) walks the 33 yd to the portal, shifts (B, C: 0:19.6-0:25.5) and
kills the disciple (0:29-0:30). That strips the Gift and the shift and cancels breath and fissure
for the rest of the pull: kill at 0:36. What ends a pull: a squad that never shifts is a stall with no
kill possible (DC lane AR owns ending it); a lone shifted bot dies to the disciple's melee plus
Twilight Shift's 1106 a second. Shadow Fissure (first at 0:20, random target, 10 s life, blast at
5.1 s) shows only in A, where it landed on the squad's walk; B's and C's traces hold no cast.

**Status on 314ce38e2 (window 80, one pull per comp).**

| comp | pulls | clean | note |
|---|---|---|---|
| A | 0 valid | - | os7 stalled 23:45 at 22%, stopped by `.dc test stop`: 20 of 21 never shifted |
| B | 1 | 1 | kill 0:36, 0 deaths |
| C | 1 | 1 | kill 0:37, 0 deaths |

10n not pulled yet. Done: 8 of 10 clean kills per roster design at 25n, then the 10n check.

**Open failures, ranked.**

1. Squad never shifts (A, 1 stall, 1 death): portal walks ended 6.6 yd east of the portal, outside
   its use box. Fixed r1, unjudged.

**Fixes in place.**

- r1: `DrakePortalAction` walks onto the portal (`MoveTo(portal, 0)`), so the walk ends inside the
  use box from any bearing. Shared drakes code: Vesperon's walks too. Verdict pending.

**Ideas tried and rejected.** None.

**User answers in force.** None.

**Open questions.** None.

**Not this lane's.** `os.opener` A-B-A flips: Sartharion lane (`src/Ai/Raid/OS/Shared`). Ending a
stalled pull: DC lane AR.

**Watch next.** A fissure within 8 yd of the portal walk makes squad bots alternate dodge and walk
every tick for its 10 s life, and they keep clear of it after its one blast at 5.1 s. It cost A's
walk about 10 s but stopped nothing; act only if entry times spread past 0:30.
A's Obshak stood still at the drop from 0:17.3 to 0:47.6, casting nothing: its first `shadron enter
twilight portal` move went out `ok`, every resend after it read `dup`, well past
`MaxWaitForMove`'s 5 s. r1 leaves that first 28 yd leg as it was, so a `--portal` walk over 10 s
whose bot never left the drop is this, not the use box.

## Round 1 (window 80, build 314ce38e2)

**Read.** `window80/window80-shadron.md`; traces `615_7_shadron_1795973128` (os8, B),
`615_11_shadron_1795973129` (os9, C), `615_10_shadron_1795973129` (os7, A), each with
`postmortem.py --notes/--bot/--track` and scratch box and snapshot scans now in `shadron.py`.

**Deaths by mechanic.** B 0, C 0. A 1: Obshak (ranged) at 1:07.7 to the Disciple's melee, alone in
the realm from 0:54.4 under Twilight Shift's 1106 a second.

**Picked: A's squad never lifted the immunity.** Root cause, from the trace and code:

- Every squad bot called `enter` at 0:17.1-0:18.1 and walked, as in B and C. Shadow Fissure 59127
  hit Obshay at 0:19.959; the fissure at (3358.0, 533.1) sat on the walk, 17 yd from the portal. The
  squad dodged east (x 3368-3371) and alternated `shadron avoid fissure` and `shadron enter twilight
  portal` every 0.22 s until it expired near 0:30.5.
- From the east, every walk then parked at +6.5..+6.6 east, +0.0..+0.8 north of the portal (6.6 yd),
  the same move re-sent as `[dup]`/`[there]`. 20 of 21 never shifted in 23 min; Obshak got
  in at 0:54.378 from +1.6 east, +7.4 north. In B and C all 21 shifted from +1.5..+4.8 east,
  +6.6..+10.1 north (`--portal`).
- The use box: GO 193988 is a goober of size 2 on display 1327 (client
  `GameObjectDisplayInfo.dbc`: x 0..0, y ±2.2327, z -1.1618..5.0114), grown by
  `INTERACTION_DISTANCE` 5.5 and unrotated (summoned at orientation 0, `boss_sartharion.cpp:1203`):
  5.5 yd east and west, 10 yd north and south (`GameObject::IsAtInteractDistance`,
  `GameObject.cpp:3087-3103`).
- `DrakePortalAction` (`DrakesActions.cpp:68`, old) walked `MoveTo(portal, 4.5)`, which stops 4.5 yd
  past both objects' sizes (`GetDistance`, `MovementActions.cpp:868-902`): 6.6 yd, inside the box
  from the north, outside from the east, where the action re-sends the same move forever. The server's
  use handler tests a sphere instead (`SpellHandler.cpp:342`), so only the bot's own test failed.
- Not the roster: C held Shadron where A did ((3364.5, 548.4) against (3364.7, 548.5)). The
  difference is the fissure: no A bot had shifted by 0:19.959 (B's first shifted at 0:19.638), and
  it landed on the walk.

**Fix.** `DrakePortalAction` walks onto the portal (`MoveTo(portal, 0)`): the bot enters the box on
any bearing before the walk ends. Same change as the Sartharion lane's r1 portal walks (its
pitfalls entry under "Movement that silently no-ops" records the trap). It is shared drakes code, so
Vesperon's entry and both drakes' exit walks get it too. Reader: `--realm` adds the Gift's span and
`squad shifted: n of N`; new `--portal` lists walks over 10 s or never in with the closest stand and
whether it was inside the box; the `--defensives` help no longer garbles on its `%`.

**Next window should show**, per comp: `squad shifted: 21 of 21` by about 0:26, `walks to the portal
over 10 s or never in: 0`, the Gift down by about 0:30 and a kill under 0:45 with 0 deaths. A
fissure on the walk may delay entry up to its 10 s life; it must not stall it.

**Previous fix.** None: first round.
