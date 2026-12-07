# Polish history: Valithria Dreamwalker

## Round 1 (traces on `71cd04ca2`)

**Read:** w124 reports `w124-valithria-dreamwalker-25n-job5.md`, `-25h-job6.md`; traces
`631_30_…1796592472` (iccn1 A), `631_17_…1796591108` (iccn2 B), `631_13_…1796590970` (iccn3 C),
`631_5_…1796636680` (icch1 A), `631_28_…1796592332` (icch2 B), `631_16_…1796591068` (icch3 C).

**Deaths by killer per pull** (cascade = first five deaths inside 30 s):

- iccn1 32: skeleton 16, abomination 7, archmage 5, zombie 2, worm 2; cascade 8:51.
- iccn2 31: skeleton 19, abomination 7, archmage 3, zombie 2; cascade 8:58.
- iccn3 31: skeleton 12, abomination 10, zombie 4, worm 4, archmage 1; cascade 8:28.
- icch1 32: abomination 17, zombie 12, worm 2, archmage 1; cascade 5:00, 6 zombie deaths before.
- icch2 30: abomination 17, zombie 12, worm 1; cascade 4:41, 9 zombie deaths before (4 healers).
- icch3 31: zombie 20, abomination 9, Twisted Nightmares 1, skeleton 1; cascade 4:44.

**Picked: zombie melee** (51, the first deaths in five of six pulls). Of 44 on 25H, 29 were ring
kiters and 5 `blocked` kiters, killed 7.26-7.65 yd centre to centre by a zombie at 7.7-8.0 yd/s.

Root causes (lines as of `71cd04ca2`):

- Heroic zombies run 8 yd/s: `Creature::InitEntry` takes the difficulty row's `speed_run` 1.14286
  (rows 38723, 38733; 25N's 38170 has 0.714286). Snapshots agree: 25H zombies moved at 7 yd/s or
  more 33/38/33% of their moving time, 25N 0%. The doc's "5 yd/s against a player's 7" held for
  normal only.
- Their swing lands within 7.66 yd while both run (`GetMeleeRange` 5 yd floor, `Object.cpp:1763`
  leeway 2.66), but kite legs kept only 6 yd (`ValithriaKite.cpp:28`). Replaying the leg choice on
  the snapshots, 4-35 samples a pull picked a leg passing inside 7.66 yd. iccn3 Icndal 1:33-1:41:
  ccw legs from 39 yd closed to 7.6 yd on a zombie cutting the ring at 4-5 yd/s.
- Snare gaps on heroic: a slow counted while any `MOD_DECREASE_SPEED` aura sat on the zombie
  (`ValithriaControl.cpp:121`), so a decayed Chains of Ice blocked the next snare and a flat one
  lapsed before anyone was elected; icch1 Ichbak: Frost Shock ran out at 1:30.9, the zombie went
  4.0 → 8.0 yd/s, the next Concussive Shot came at 1:32.511, the kill at 1:33.007 from 7.61 yd.
  `CanCastSpell` ignores mana and runes (`PlayerbotAI.cpp:3588`, `TRIGGERED_IGNORE_POWER_AND_REAGENT_COST`),
  so rune-less death knights were elected and failed (DK snare acts FAILED 14/40, 10/31, 5/18, 9/28),
  re-elected each scan: icch1 1:15-1:23 the zombie ran unslowed while Ichbal and Ichbah failed.
  A snare in flight left the zombie unslowed for the next scan, so a second bot cast too (icch1
  1:22.534 Concussive Shot, 1:22.775 Frost Shock; 1-8 such pairs a pull). Kiters were electable,
  though the kite hold lets them only kite.

**Fix** (`ValithriaControl.cpp`, `ValithriaKite.cpp`, `ValithriaState.*`, `ValithriaTick.cpp`,
`ValithriaActions.cpp`):

- A zombie needs a snare unless a slow on it lasts over 1 s more and it runs under 90% of its
  victim's speed; the snarer must pay for the spell (mana, runes) and not be kiting; a failed snarer
  sits out 1.5 s; a cast holds that zombie's next election 1 s.
- Kite legs keep the zombie's running reach plus 2.5 yd (about 10), or, already inside it, never
  close in; endpoints stay 12 yd off. Replay: no leg inside 7.66 yd, `blocked` 0.2-0.8% of kite
  samples (was 1.0-3.9%).
- Probe `vd.health` (her health floored to 5%) and reader sections `--health`, `--chase`.

**Next window should show:** 25H zombie deaths well under 12 a pull and none of the kiter-at-7.6-yd
shape; `--chase` share at 7 yd/s or more falling from about 35% toward the run-in from the door;
DK snare FAILED acts near zero (`postmortem.py --bot`); 25N zombie deaths 0-2. `--health` gives
25N's peak and when it stalls: size question 1 on it.

**Previous fix:** none (first round). Shared code: none touched.
