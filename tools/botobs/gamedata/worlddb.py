from __future__ import annotations

import datetime
import pathlib
import subprocess
import tempfile

CACHE = pathlib.Path(tempfile.gettempdir()) / "botobs" / "gamedata"
DB_CONTAINER = "ac-database"
WORLD_CONTAINER = "ac-worldserver"
SERVER_DBC_DIR = "/azerothcore/env/dist/data/dbc"

TABLES = (
    "creature_template",
    "creature_classlevelstats",
    "creature_template_movement",
    "creature_immunities",
    "spell_dbc",
    "spelldifficulty_dbc",
    "spell_linked_spell",
    "spell_proc",
    "spell_script_names",
    "smart_scripts",
    "creature_template_spell",
    "creature_template_addon",
    "spell_cone",
    "spell_custom_attr",
    "conditions",
)
TABLE_FILTERS = {"conditions": "WHERE SourceTypeOrReferenceId IN (13, 17)"}
DBC_FILES = ("Spell", "SpellRadius", "SpellRange", "SpellCastTimes", "SpellDuration", "SpellDifficulty")

_UNESCAPE = {"t": "\t", "n": "\n", "\\": "\\", "0": "\0", "r": "\r"}


class MissingCache(RuntimeError):
    pass


def db_dir(cache: pathlib.Path = CACHE) -> pathlib.Path:
    return cache / "worlddb"


def dbc_dir(cache: pathlib.Path = CACHE) -> pathlib.Path:
    return cache / "dbc"


def refresh(cache: pathlib.Path = CACHE, run=subprocess.run) -> list[str]:
    tables, dbcs = db_dir(cache), dbc_dir(cache)
    tables.mkdir(parents=True, exist_ok=True)
    dbcs.mkdir(parents=True, exist_ok=True)
    done = []
    for table in TABLES:
        query = f"SELECT * FROM acore_world.{table} {TABLE_FILTERS.get(table, '')}".rstrip()
        result = run(["docker", "exec", DB_CONTAINER, "sh", "-c",
                      f'mysql -uroot -p"$MYSQL_ROOT_PASSWORD" -B -e "{query}" 2>/dev/null'],
                     capture_output=True, check=True)
        if not result.stdout:
            raise RuntimeError(f"{table}: the query returned nothing")
        (tables / f"{table}.tsv").write_bytes(result.stdout)
        done.append(table)
    for name in DBC_FILES:
        run(["docker", "cp", f"{WORLD_CONTAINER}:{SERVER_DBC_DIR}/{name}.dbc", str(dbcs / f"{name}.dbc")],
            capture_output=True, check=True)
        done.append(f"{name}.dbc")
    (cache / "refreshed").write_text(datetime.datetime.now().isoformat(timespec="seconds"), encoding="utf-8")
    return done


def refreshed(cache: pathlib.Path = CACHE) -> str | None:
    stamp = cache / "refreshed"
    return stamp.read_text(encoding="utf-8").strip() if stamp.is_file() else None


def _unescape(field: str) -> str | None:
    if field == "NULL":
        return None
    if "\\" not in field:
        return field
    out, i = [], 0
    while i < len(field):
        char = field[i]
        if char == "\\" and i + 1 < len(field):
            out.append(_UNESCAPE.get(field[i + 1], field[i + 1]))
            i += 2
            continue
        out.append(char)
        i += 1
    return "".join(out)


def read_table(table: str, cache: pathlib.Path = CACHE) -> tuple[list[str], list[list]]:
    path = db_dir(cache) / f"{table}.tsv"
    if not path.is_file():
        raise MissingCache(f"no cached {table} under {db_dir(cache)}: run `fightmodel.py refresh` "
                           f"once in a session that may use Docker")
    lines = path.read_text(encoding="utf-8", errors="replace").split("\n")
    header = lines[0].split("\t")
    rows = [[_unescape(field) for field in line.split("\t")] for line in lines[1:] if line]
    return header, rows


def records(table: str, cache: pathlib.Path = CACHE) -> list[dict]:
    header, rows = read_table(table, cache)
    return [dict(zip(header, row)) for row in rows]


def number(value, default=0):
    if value in (None, ""):
        return default
    try:
        return int(value)
    except ValueError:
        return float(value)
