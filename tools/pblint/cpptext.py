"""Reading C++ as text: the pieces pblint and its check modules share."""
from __future__ import annotations

import re

RE_STRING = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
RE_COMMENT = re.compile(r"""//[^\n]*|/\*.*?(?:\*/|\Z)|"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*'""", re.S)


class Finding:
    def __init__(self, check: str, rel: str, line: int, message: str, error: bool = True, key: str | None = None):
        self.check, self.rel, self.line, self.message, self.error = check, rel, line, message, error
        self.key = key or message

    def __str__(self) -> str:
        return f"{self.rel}:{self.line}: [{self.check}] {self.message}"


def strip_comments(text: str) -> list[str]:
    """Blank out comments while keeping line numbers, so a finding still points at the right line."""
    def blank(match: re.Match) -> str:
        found = match.group()
        return "\n" * found.count("\n") if found.startswith("/") else found

    return RE_COMMENT.sub(blank, "\n".join(text.splitlines())).split("\n") if text else []


def call_arguments(text: str, open_paren: int) -> list[str]:
    """The top-level arguments of the call whose `(` sits at open_paren, so a lambda's own commas and
    strings stay inside the argument that holds them."""
    args: list[str] = []
    depth, start, i = 0, open_paren + 1, open_paren
    while i < len(text):
        string = RE_STRING.match(text, i)
        if string:
            i = string.end()
            continue
        char = text[i]
        if char in "([{":
            depth += 1
        elif char in ")]}":
            depth -= 1
            if depth == 0:
                args.append(text[start:i].strip())
                return args
        elif char == "," and depth == 1:
            args.append(text[start:i].strip())
            start = i + 1
        i += 1
    return args


def literal(arg: str) -> str | None:
    match = RE_STRING.fullmatch(arg)
    return match.group(1) if match else None


def line_of(text: str, pos: int) -> int:
    return text.count("\n", 0, pos) + 1
