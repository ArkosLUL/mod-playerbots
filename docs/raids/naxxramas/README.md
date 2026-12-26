# Naxxramas (map 533)

Strategy key `naxx`, one strategy for all 15 bosses, code in `src/Ai/Raid/Naxx/`. Cross-raid conventions are in
[../README.md](../README.md). Each boss has a folder ([shape](../README.md#boss-folder-shape)) and a doc, which names its
trace slug and prefix:

- **Spider Wing:** [Anub'Rekhan](anub-rekhan.md), [Grand Widow Faerlina](grand-widow-faerlina.md), [Maexxna](maexxna.md)
- **Plague Quarter:** [Noth the Plaguebringer](noth-the-plaguebringer.md), [Heigan the Unclean](heigan-the-unclean.md),
  [Loatheb](loatheb.md)
- **Military Quarter:** [Instructor Razuvious](instructor-razuvious.md), [Gothik the Harvester](gothik-the-harvester.md),
  [Four Horsemen](four-horsemen.md)
- **Construct Quarter:** [Patchwerk](patchwerk.md), [Grobbulus](grobbulus.md), [Gluth](gluth.md), [Thaddius](thaddius.md)
- **Frostwyrm Lair:** [Sapphiron](sapphiron.md), [Kel'Thuzad](kel-thuzad.md)

A new node prefix needs a row in `NAXX_PREFIXES`, a new key prefix one in `NOTE_PREFIXES`
(`tools/botobs/raidobs/encounter.py`).

Nothing is raid-wide: every boss has a boss state, so `BossStateGate` fits each, and his threat redirects and burst
holds are rules in his own definition. `Shared/` holds what several bosses use: `NaxxFight` (tank order, ranges),
`NaxxTanks` (taunts, a stand-in tank), `NaxxHold` (damage stops, the threat brake), `NaxxInterrupts`, `NaxxSupport` (cures,
totems, saves). Vault of Archavon uses `NaxxRoleGroups` too.

## Scripts

Read mechanics in `src/server/scripts/Northrend/Naxxramas/`, except what
`modules/mod-individual-progression/src/naxx40Scripts/` registers under the same name: the module loads last and the core
deletes its own copy.

- **Spell scripts**, among them `spell_sapphiron_frost_explosion` and `spell_four_horsemen_mark_aura`, run the module's
  version in the 10 and 25-player raid as well.
- **`instance_naxxramas`** is the module's. Boss ids 0 to 14 (`NaxxDefinitions.h`) are the same in both, but the `DATA_*` ids
  from 106 on are not, so no bot code may read those.
- `vanilla_creatures.sql` there gives six creatures of the 10-player raid level 60 health (Naxxramas Follower and
  Worshipper, Corpse Scarab, Deathchill Servant, Stalagg, Feugen) and `wotlk_naxxramas_adds.sql` repairs it. A changed
  `vanilla_creatures.sql` is imported again and undoes the repair.

## The 40-player raid

It shares the map, the boss names and the boss ids, as difficulty 2 (`RAID_DIFFICULTY_10MAN_HEROIC`), at level 60, with its own
creature entries from 351000 up. The strategy runs there too, so a lookup by entry needs both entries: with one, it finds
nothing there and reports no error. Naxxramas has no heroic mode.
