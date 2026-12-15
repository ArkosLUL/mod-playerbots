"""A boss fight's facts before the first pull, and measured from pulls.

    python tools/botobs/fightmodel.py refresh
    python tools/botobs/fightmodel.py static <core boss script .cpp> [--spell ID ...] [--entry ID ...] [--out FILE]
    python tools/botobs/fightmodel.py measure <trace or dir ...> [--boss SLUG] [--diff N] [--limit N] [--out FILE]

`refresh` copies the server's world DB tables and spell DBCs into `%TEMP%/botobs/gamedata`; it runs
`docker exec` and `docker cp`, so only a session that may use Docker runs it. `static` and `measure`
read files only.

`static` reads a core boss script, the spell DBCs with the `spell_dbc` overrides laid over them,
and the world DB, and writes timers, health checks, every spell the script names with the spells
they trigger or link to (per difficulty), and the creatures with their health and speeds.

`measure` reads RaidObs traces: hostile spell timing, hit radius, adds, speeds and health pools,
per difficulty. Difficulty `N` is the trace header's `diff`: 0 10N, 1 25N, 2 10H, 3 25H.
"""
from __future__ import annotations

import argparse
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

from gamedata import corescript, gamedata, sheet, worlddb  # noqa: E402


def _write(text: str, out: pathlib.Path | None) -> None:
    if out:
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(text, encoding="utf-8", newline="\n")
        print(f"wrote {out} ({len(text.encode('utf-8')) // 1024} KB)")
    else:
        sys.stdout.write(text)


def run_refresh(args) -> int:
    done = worlddb.refresh()
    print(f"cached {len(done)} files under {worlddb.CACHE}")
    return 0


def run_static(args) -> int:
    if not args.script.is_file():
        print(f"no such script: {args.script}", file=sys.stderr)
        return 1
    try:
        data = gamedata.load(dbc_directory=args.dbc_dir)
    except worlddb.MissingCache as error:
        print(error, file=sys.stderr)
        return 1
    script = corescript.parse(args.script)
    _write(sheet.build(script, data, args.spell, args.entry), args.out)
    return 0


def run_measure(args) -> int:
    from raidobs import fightmodel
    return fightmodel.main(args, _write)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    commands = parser.add_subparsers(dest="command", required=True)

    commands.add_parser("refresh", help="cache the server's world DB tables and spell DBCs (uses Docker)")

    static = commands.add_parser("static", help="facts from the core script, DBCs and world DB")
    static.add_argument("script", type=pathlib.Path)
    static.add_argument("--spell", type=int, action="append", default=[], help="another spell id to resolve")
    static.add_argument("--entry", type=int, action="append", default=[], help="another creature entry")
    static.add_argument("--dbc-dir", type=pathlib.Path, help="read the DBCs here instead of the cache")
    static.add_argument("--out", type=pathlib.Path)

    measure = commands.add_parser("measure", help="facts measured from RaidObs traces")
    measure.add_argument("roots", nargs="*", type=pathlib.Path)
    measure.add_argument("--boss", help="only traces whose slug matches")
    measure.add_argument("--diff", type=int, action="append", help="only this trace difficulty (repeatable)")
    measure.add_argument("--limit", type=int, default=10, help="newest N traces per difficulty (default 10)")
    measure.add_argument("--out", type=pathlib.Path)

    args = parser.parse_args(argv)
    return {"refresh": run_refresh, "static": run_static, "measure": run_measure}[args.command](args)


if __name__ == "__main__":
    sys.exit(main())
