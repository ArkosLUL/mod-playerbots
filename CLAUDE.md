# CLAUDE.md

- **This fork's plans and durable knowledge live in `docs/`**, not upstream `AGENTS.md`'s `.agents/plans/` or `.agents/docs/`. See [docs/README.md](docs/README.md).

- **Never trust a `*.conf` value:** gitignored `configurationOverrides/*.env` at the server root override it via `AC_*` env vars. Read the effective value with `docker exec ac-worldserver env | grep ^AC_`.

- **Never invent or reject a raid coordinate from a model of the room:** `navprobe` decides the floor, and the trace decides what a derived figure like worst-case clearance is worth. Client data lives in the `azerothcore-wotlk-pb_ac-client-data` Docker volume (a bare `ac-client-data` is empty) — `env/dist/data` is empty on the host and that is not a reason to skip the check. See [docs/engine/pitfalls.md](docs/engine/pitfalls.md).

- **Never read a call site as proof of its effect:** a core call can be a no-op for the unit it names, behind a guard several frames down — `SetInCombatWithZone` leaves a friendly creature out of combat. Follow it to those guards before keying a bot on the state it is meant to set. See [docs/engine/pitfalls.md](docs/engine/pitfalls.md).

- **Never call a mechanic impossible from a partial check:** a stat comparison misses the unit's own spells (a siege engine "too slow" to escape carries Steam Rush), and a clean negative usually means the wrong table, since spell behaviour is spread across the DBC, `spell_linked_spell` and `EffectTriggerSpell` chains well below the spellbook entry. Check the unit's spellbook and all three first. See [docs/engine/pitfalls.md](docs/engine/pitfalls.md).

- **Raid strategies are tested with unattended pulls** through `tools/raidtest/` on mod-dungeon-clear: see [docs/systems/raid-test-runs.md](docs/systems/raid-test-runs.md).

- **Run `python apps/codestyle/codestyle-cpp.py` from the module root before committing C++ changes:** it is the CI codestyle check. It scans all of `src`, so a failure in a file you didn't touch isn't yours to fix.

- **Close a finished implementation cycle with `git add` + `git commit`**, no prompt needed. Stage only the files you changed: other sessions edit this tree at the same time.
