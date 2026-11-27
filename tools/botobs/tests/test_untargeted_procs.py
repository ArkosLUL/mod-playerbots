from __future__ import annotations

import ast
import contextlib
import io
import json
import pathlib
import re
import sys
import tempfile
import textwrap
import unittest

BOTOBS = pathlib.Path(__file__).resolve().parents[1]
TOOLS = BOTOBS.parent
RECORDER = TOOLS.parent / "src" / "Bot" / "Obs" / "RaidObsCombat.cpp"
CATALOGUE = BOTOBS / "fixtures" / "untargeted-procs.json"
sys.path.insert(0, str(BOTOBS))

import batch  # noqa: E402
from raidobs.trace import Trace, untargeted_proc  # noqa: E402

COLLECTIONS = ("frozenset", "set", "tuple", "list", "dict", "sorted")
FUNCS = (ast.FunctionDef, ast.AsyncFunctionDef)
COMPREHENSIONS = (ast.ListComp, ast.SetComp, ast.GeneratorExp, ast.DictComp)
LOOPS = (ast.For, ast.AsyncFor)


def reader_paths() -> list[pathlib.Path]:
    return (sorted((BOTOBS / "raidobs").glob("*.py")) + sorted((BOTOBS / "bosses").glob("*.py"))
            + [BOTOBS / "batch.py", BOTOBS / "postmortem.py"] + sorted((TOOLS / "raidtest").glob("*.py")))


def dropped_procs() -> set[int]:
    body = re.search(r"DROPPED_UNTARGETED_PROCS = \{([^}]*)\}", RECORDER.read_text(encoding="utf-8"))
    return {int(spell) for spell in re.findall(r"\d+", body.group(1))}


def catalogue() -> dict[int, str]:
    return {int(spell): name for spell, name in json.loads(CATALOGUE.read_text(encoding="utf-8")).items()}


def field(node, key: str) -> bool:
    if isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute) and node.func.attr == "get":
        return bool(node.args) and isinstance(node.args[0], ast.Constant) and node.args[0].value == key
    return isinstance(node, ast.Subscript) and isinstance(node.slice, ast.Constant) and node.slice.value == key


def negation(node):
    return node.operand if isinstance(node, ast.UnaryOp) and isinstance(node.op, ast.Not) else None


def fold(name: str) -> str:
    return name.casefold().replace("-", " ")


def no_dropped_row_passes(test) -> bool:
    if field(negation(test), "tr") or field(test, "tgt"):
        return True
    return (isinstance(test, ast.Compare) and field(test.left, "tgt")
            and all(isinstance(op, (ast.Eq, ast.In)) for op in test.ops))


def every_dropped_row_meets(test) -> bool:
    return field(test, "tr") or field(negation(test), "tgt")


def skip_tests(stmt) -> list:
    if not (isinstance(stmt, ast.If) and stmt.body and isinstance(stmt.body[0], ast.Continue)):
        return []
    test = stmt.test
    return test.values if isinstance(test, ast.BoolOp) and isinstance(test.op, ast.Or) else [test]


def spell_name_expr(node) -> bool:
    if isinstance(node, ast.BoolOp):
        return any(spell_name_expr(value) for value in node.values)
    if isinstance(node, ast.Subscript):
        return isinstance(node.value, ast.Attribute) and node.value.attr == "spells"
    if not isinstance(node, ast.Call):
        return False
    func = node.func
    if isinstance(func, ast.Name):
        return func.id == "spell_name"
    return isinstance(func, ast.Attribute) and (
        func.attr == "spell" or (func.attr == "get" and isinstance(func.value, ast.Attribute)
                                 and func.value.attr == "spells"))


def params_of(func) -> list[str]:
    return [arg.arg for arg in func.args.posonlyargs + func.args.args + func.args.kwonlyargs]


def of_kinds(node) -> set | None:
    for sub in ast.walk(node):
        if isinstance(sub, ast.Call) and isinstance(sub.func, ast.Attribute) and sub.func.attr == "of":
            return {arg.value for arg in sub.args if isinstance(arg, ast.Constant)}
    return None


class Reader:
    def __init__(self, path: pathlib.Path):
        self.tree = ast.parse(path.read_text(encoding="utf-8"))
        self.constants: dict[str, ast.AST] = {}
        for node in self.tree.body:
            targets = node.targets if isinstance(node, ast.Assign) else (
                [node.target] if isinstance(node, ast.AnnAssign) and node.value else [])
            for target in targets:
                if isinstance(target, ast.Name):
                    self.constants[target.id] = node.value
        self.parents: dict = {}
        self.owner: dict = {}
        self.locals: dict = {}
        self.reads_casts: dict = {}
        self.index(self.tree, None)

    def index(self, node, func):
        for child in ast.iter_child_nodes(node):
            self.parents[child] = node
            self.owner[child] = func
            if isinstance(child, FUNCS):
                self.locals[child] = {}
                self.reads_casts[child] = any(isinstance(n, ast.Constant) and n.value == "cast"
                                              for n in ast.walk(child))
                self.index(child, child)
                continue
            if isinstance(child, ast.Assign) and func is not None:
                for target in child.targets:
                    if isinstance(target, ast.Name):
                        self.locals[func].setdefault(target.id, []).append(child.value)
            self.index(child, func)

    def ancestors(self, node):
        child, parent = node, self.parents.get(node)
        while parent is not None and not isinstance(parent, FUNCS):
            yield child, parent
            child, parent = parent, self.parents.get(parent)

    def sees_casts(self, node) -> bool:
        for child, parent in self.ancestors(node):
            iters = []
            if isinstance(parent, COMPREHENSIONS):
                iters = [gen.iter for gen in parent.generators]
            elif isinstance(parent, LOOPS) and child is not parent.iter:
                iters = [parent.iter]
            for it in iters:
                kinds = of_kinds(it)
                if kinds is not None:
                    return "cast" in kinds
        return self.reads_casts[self.owner[node]]

    def guarded(self, node) -> bool:
        for child, parent in self.ancestors(node):
            if isinstance(parent, ast.BoolOp):
                test = no_dropped_row_passes if isinstance(parent.op, ast.And) else every_dropped_row_meets
                if any(test(value) for value in parent.values if value is not child):
                    return True
            if isinstance(parent, ast.comprehension) and child in parent.ifs:
                if any(no_dropped_row_passes(test) for test in parent.ifs if test is not child):
                    return True
            if isinstance(parent, LOOPS) and child in parent.body:
                if any(every_dropped_row_meets(test) for stmt in parent.body for test in skip_tests(stmt)):
                    return True
        return False

    def matters(self, node) -> bool:
        return self.sees_casts(node) and not self.guarded(node)


class Matches:
    def __init__(self, paths):
        self.readers = [Reader(path) for path in paths]
        self.constants: dict[str, list] = {}
        self.functions: dict[str, list] = {}
        for reader in self.readers:
            for name, value in reader.constants.items():
                self.constants.setdefault(name, []).append((reader, value))
            for func in reader.locals:
                self.functions.setdefault(func.name, []).append(func)
        self.ids: set[int] = set()
        self.names: set[str] = set()
        self.parts: set[str] = set()
        self.params: dict[tuple[str, int], set[str]] = {}
        for reader in self.readers:
            for func in reader.locals:
                self.scan(reader, func)
        self.follow_calls()

    def used(self, procs: dict[int, str]) -> set[int]:
        names = {fold(name) for name in self.names}
        parts = {fold(part) for part in self.parts}
        return {spell for spell, name in procs.items()
                if spell in self.ids or fold(name) in names or any(part in fold(name) for part in parts)}

    def literals(self, node, reader, func, seen) -> set:
        out: set = set()
        if isinstance(node, ast.Constant):
            if isinstance(node.value, (int, str)) and not isinstance(node.value, bool):
                out.add(node.value)
        elif isinstance(node, (ast.Tuple, ast.List, ast.Set)):
            for elt in node.elts:
                out |= self.literals(elt, reader, func, seen)
        elif isinstance(node, ast.Dict):
            for key, value in zip(node.keys, node.values):
                out |= self.literals(value if key is None else key, reader, func, seen)
        elif isinstance(node, ast.Call):
            if isinstance(node.func, ast.Attribute) and node.func.attr == "fromkeys" and node.args:
                out |= self.literals(node.args[0], reader, func, seen)
            elif isinstance(node.func, ast.Name) and node.func.id in COLLECTIONS:
                for arg in node.args:
                    out |= self.literals(arg, reader, func, seen)
        elif isinstance(node, (ast.Name, ast.Attribute)):
            name = node.id if isinstance(node, ast.Name) else node.attr
            local = reader.locals.get(func, {}).get(name) if isinstance(node, ast.Name) else None
            key = (id(func) if local else None, name)
            if key in seen:
                return out
            seen.add(key)
            if local:
                for value in local:
                    out |= self.literals(value, reader, func, seen)
                return out
            found = self.constants.get(name, [])
            for owner, value in [(r, v) for r, v in found if r is reader] or found:
                out |= self.literals(value, owner, None, seen)
        elif isinstance(node, ast.BinOp):
            out |= self.literals(node.left, reader, func, seen) | self.literals(node.right, reader, func, seen)
        elif isinstance(node, COMPREHENSIONS):
            for gen in node.generators:
                out |= self.literals(gen.iter, reader, func, seen)
        return out

    def take(self, values, kind: str):
        for value in values:
            if isinstance(value, int):
                self.ids.add(value)
            elif kind == "part":
                self.parts.add(value)
            else:
                self.names.add(value)

    def param(self, operand, reader, func):
        if isinstance(operand, ast.Name) and operand.id in params_of(func) \
                and operand.id not in reader.locals[func]:
            return func.name, params_of(func).index(operand.id)
        return None

    def add(self, operand, kind, reader, func):
        key = self.param(operand, reader, func)
        if key:
            self.params.setdefault(key, set()).add(kind)
        elif not isinstance(operand, ast.Call) or (isinstance(operand.func, ast.Name)
                                                   and operand.func.id in COLLECTIONS):
            self.take(self.literals(operand, reader, func, set()), kind)

    def scan(self, reader, func):
        named = {target.id for node in ast.walk(func) if isinstance(node, ast.Assign) and spell_name_expr(node.value)
                 for target in node.targets if isinstance(target, ast.Name)}

        def spell_name(node) -> bool:
            return spell_name_expr(node) or (isinstance(node, ast.Name) and node.id in named)

        for node in ast.walk(func):
            if reader.owner.get(node) is not func:
                continue
            if isinstance(node, ast.Compare) and reader.matters(node):
                operands = [node.left] + node.comparators
                for index, op in enumerate(node.ops):
                    if not isinstance(op, (ast.Eq, ast.NotEq, ast.In, ast.NotIn)):
                        continue
                    left, right = operands[index], operands[index + 1]
                    if isinstance(op, (ast.In, ast.NotIn)) and isinstance(left, ast.Constant) \
                            and isinstance(left.value, str) and not isinstance(right, (ast.Tuple, ast.List, ast.Set)):
                        if spell_name(right):
                            self.add(left, "part", reader, func)
                        continue
                    self.add(left, "name", reader, func)
                    self.add(right, "name", reader, func)
            elif isinstance(node, ast.Call) and isinstance(node.func, ast.Attribute):
                if node.func.attr in ("startswith", "endswith") and spell_name(node.func.value):
                    if reader.matters(node):
                        for arg in node.args:
                            self.add(arg, "part", reader, func)
                elif node.func.attr == "get" and isinstance(node.func.value, (ast.Name, ast.Attribute)):
                    if reader.matters(node):
                        self.add(node.func.value, "name", reader, func)
            elif isinstance(node, ast.Subscript) and isinstance(node.value, (ast.Name, ast.Attribute)) \
                    and isinstance(node.ctx, ast.Load) and reader.matters(node):
                self.add(node.value, "name", reader, func)

    def follow_calls(self):
        calls = []
        for reader in self.readers:
            for node in ast.walk(reader.tree):
                if isinstance(node, ast.Call):
                    callee = node.func.id if isinstance(node.func, ast.Name) else (
                        node.func.attr if isinstance(node.func, ast.Attribute) else None)
                    if callee in self.functions:
                        calls.append((reader, reader.owner.get(node), node, self.functions[callee]))
        changed = True
        while changed:
            changed = False
            for reader, func, node, targets in calls:
                for target in targets:
                    names = params_of(target)
                    passed = list(enumerate(node.args)) + [(names.index(kw.arg), kw.value)
                                                           for kw in node.keywords if kw.arg in names]
                    for index, arg in passed:
                        kinds = self.params.get((target.name, index))
                        if not kinds:
                            continue
                        key = self.param(arg, reader, func) if func is not None else None
                        if key:
                            if not kinds <= self.params.get(key, set()):
                                self.params.setdefault(key, set()).update(kinds)
                                changed = True
                            continue
                        for kind in kinds:
                            self.take(self.literals(arg, reader, func, set()), kind)


def matches_in(source: str) -> Matches:
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "reader.py"
        path.write_text(textwrap.dedent(source), encoding="utf-8")
        return Matches([path])


class UntargetedProcs(unittest.TestCase):
    def test_no_reader_matches_a_dropped_proc_on_a_cast(self):
        names = catalogue()
        dropped = {spell: names[spell] for spell in dropped_procs() if spell in names}
        self.assertEqual(sorted(Matches(reader_paths()).used(dropped)), [],
                         "readers match these procs on cast rows: take them off DROPPED_UNTARGETED_PROCS")

    def test_every_dropped_proc_is_catalogued(self):
        self.assertEqual(sorted(dropped_procs() - catalogue().keys()), [])

    def test_a_match_on_any_cast_counts(self):
        found = matches_in("""
            LUST = (2825, 32182)
            def lusts(trace):
                return [rec for rec in trace.of("cast") if rec.get("sp") in LUST]
            def named(trace):
                return [rec for rec in trace.of("cast") if trace.spells.get(rec.get("sp"), "").startswith("Divine")]
        """)
        self.assertEqual(found.used({2825: "Bloodlust", 64844: "Divine Hymn", 100: "Charge"}), {2825, 64844})

    def test_a_name_matches_in_any_case_and_hyphenation(self):
        found = matches_in("""
            AREA = {"blood boil", "anti magic shell"}
            def area(trace):
                return [rec for rec in trace.of("cast") if trace.spells.get(rec.get("sp"), "").lower() in AREA]
        """)
        self.assertEqual(found.used({65658: "Blood Boil", 49088: "Anti-Magic Shell", 100: "Charge"}), {65658, 49088})

    def test_a_constant_handed_to_a_cast_helper_counts(self):
        found = matches_in("""
            BUTTONS = frozenset({"Last Stand"})
            def casts_named(trace, names):
                rows = ((rec["t"], trace.spells.get(rec.get("sp"), "")) for rec in trace.of("cast"))
                return [row for row in rows if row[1] in names]
            def show(trace):
                return casts_named(trace, BUTTONS)
        """)
        self.assertEqual(found.used({12976: "Last Stand"}), {12976})

    def test_a_match_no_dropped_row_reaches_does_not_count(self):
        found = matches_in("""
            LUST = (2825,)
            HYMN = 64844
            SHOUT = 47436
            def lusts(trace):
                return [rec for rec in trace.of("cast") if rec.get("sp") in LUST and not rec.get("tr")]
            def hymns(trace):
                out = []
                for rec in trace.of("cast"):
                    if rec.get("tr") or rec.get("sp") != HYMN:
                        continue
                    out.append(rec)
                return out
            def shouts(trace, boss):
                return [rec for rec in trace.of("cast") if rec.get("tgt") == boss and rec.get("sp") == SHOUT]
        """)
        self.assertEqual(found.used({2825: "Bloodlust", 64844: "Divine Hymn", 47436: "Battle Shout"}), set())

    def test_a_match_on_another_record_kind_does_not_count(self):
        found = matches_in("""
            LIGHT = 20267
            def lights(trace):
                casts = trace.of("cast")
                return [rec for rec in trace.of("heal") if rec.get("sp") == LIGHT or "Light" in trace.spell(rec["sp"])]
        """)
        self.assertEqual(found.used({20267: "Judgement of Light"}), set())


PLAYER = 5001
PET = (2 << 32) | 77
CREATURE = (1 << 32) | 900
UNSEEN = 99999
CLEARCASTING = 12536


def proc(when: int, source: int, spell: int, target: int = 0) -> dict:
    return {"t": when, "e": "cast", "s": source, "sp": spell, "tgt": target, "tr": 1}


def trace_of(*records) -> Trace:
    rows = [{"v": 17, "e": "hdr", "roster": [{"g": PLAYER, "n": "Bulwark", "r": "tank"}]},
            {"t": 0, "e": "unit", "g": PET, "n": "Wolf", "own": PLAYER},
            {"t": 0, "e": "unit", "g": CREATURE, "n": "Boss"},
            {"t": 0, "e": "spell", "sp": UNSEEN, "n": "Unseen Proc"},
            {"t": 0, "e": "spell", "sp": CLEARCASTING, "n": "Clearcasting"}, *records]
    with tempfile.TemporaryDirectory() as folder:
        path = pathlib.Path(folder) / "603_1_test_1795700000.ndjson"
        path.write_text("\n".join(json.dumps(row) for row in rows) + "\n", encoding="utf-8")
        return Trace(path)


class Uncatalogued(unittest.TestCase):
    def test_an_untargeted_proc_comes_from_a_player_or_something_a_player_owns(self):
        trace = trace_of()
        self.assertTrue(untargeted_proc(trace, proc(1, PLAYER, UNSEEN)))
        self.assertTrue(untargeted_proc(trace, proc(1, PET, UNSEEN)))
        self.assertFalse(untargeted_proc(trace, proc(1, CREATURE, UNSEEN)))
        self.assertFalse(untargeted_proc(trace, proc(1, PLAYER, UNSEEN, CREATURE)))
        self.assertFalse(untargeted_proc(trace, {**proc(1, PLAYER, UNSEEN), "tr": 0}))

    def test_the_lister_counts_only_raid_procs_the_catalogue_lacks(self):
        trace = trace_of(proc(1, PLAYER, UNSEEN), proc(2, PET, UNSEEN), proc(3, PLAYER, CLEARCASTING),
                         proc(4, CREATURE, UNSEEN), proc(5, PLAYER, UNSEEN, CREATURE))
        self.assertEqual(batch.uncatalogued_procs(trace), {UNSEEN: ("Unseen Proc 99999", 2)})

    def test_the_listing_sums_rows_and_pulls_and_names_the_blind_traces(self):
        rows = [{"v": 17, "procs": {UNSEEN: ("Unseen Proc 99999", 3)}},
                {"v": 17, "procs": {UNSEEN: ("Unseen Proc 99999", 1)}},
                {"v": 16, "procs": {}}]
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            batch.show_procs(rows)
        self.assertIn("      4     2  Unseen Proc 99999", out.getvalue())
        self.assertIn("1 v16 trace(s)", out.getvalue())


if __name__ == "__main__":
    unittest.main()
