"""Private data members in AzerothCore's `_lowerCamelCase`.

Read as text, so a class whose braces an `#if` splits, or a member hidden behind a macro, is missed. Methods, types,
constants and members that are not private are left alone.
"""
from __future__ import annotations

import re
from typing import Iterator, NamedTuple

from cpptext import RE_STRING, Finding, line_of

RE_CHAR = re.compile(r"'(?:\\.|[^'\\\n])*'")
RE_DIRECTIVE = re.compile(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", re.M)
RE_BRACKET = re.compile(r"[(){}]")
RE_HEAD = re.compile(r"\b(class|struct|union)\b(?=([^;{}()=]*)\{)")
RE_NOT_A_HEAD = re.compile(r"(?:[<,]|\benum)\s*\Z")
RE_STOP = re.compile(r"[({;]|(?<!:):(?!:)")
RE_ANGLES = re.compile(r"<[^<>]*>")
RE_EXTRA = re.compile(r"\[\[.*?\]\]|\[[^\]]*\]|\balignas\s*\(\s*\)", re.S)
RE_POINTED = re.compile(r"\(\s*\*\s*(?:const\s+)?(\w+)[^()]*\)\s*(?=\()")
RE_TYPE_BODY = re.compile(r"\s*(?:(?:static|inline|mutable|const|template)\s+)*(?:class|struct|union|enum)\b[^=(*&]*\Z")
RE_VALUE = re.compile(r"=|(?<!:):(?!:)")
RE_WORD = re.compile(r"[A-Za-z_]\w*")
RE_INIT_LIST_GOES_ON = re.compile(r"\s*[,{]")

ACCESS = {"public", "protected", "private"}
NO_MEMBER = {"using", "typedef", "friend", "template", "enum", "extern", "static_assert", "constexpr", "operator"}
GOOD_NAME = re.compile(r"_[a-z][A-Za-z0-9]*")


class Member(NamedTuple):
    owner: str
    name: str
    pos: int


def blank(match: re.Match) -> str:
    return re.sub(r"[^\n]", " ", match.group())


def drop_angles(text: str) -> str:
    while True:
        shorter = RE_ANGLES.sub(blank, text)
        if shorter == text:
            return text
        text = shorter


def bracket_pairs(text: str) -> dict[int, int]:
    pairs: dict[int, int] = {}
    parens: list[int] = []
    braces: list[int] = []
    for bracket in RE_BRACKET.finditer(text):
        waiting = parens if bracket.group() in "()" else braces
        if bracket.group() in "({":
            waiting.append(bracket.start())
        elif waiting:
            pairs[waiting.pop()] = bracket.start()
    return pairs


def declared(decl: str) -> Iterator[re.Match]:
    """The variables a declaration names. Its brackets are blanked, so a `(` left in it means a function."""
    decl = RE_EXTRA.sub(blank, drop_angles(decl))
    kind: list[str] = []
    for part in re.finditer(r"[^,]+", decl):
        value = RE_VALUE.search(decl, part.start(), part.end())
        end = value.start() if value else part.end()
        words = list(RE_WORD.finditer(decl, part.start(), end))
        if "(" in decl[part.start():end] or not words:
            return
        if not kind:
            kind = [word.group() for word in words[:-1]]
            if not kind or NO_MEMBER & {*kind, words[-1].group()} or kind[-1] in ("class", "struct", "union"):
                return
            if "static" in kind and "const" in re.split(r"[*&]", decl[part.start():words[-1].start()])[-1].split():
                return
        yield words[-1]


def private_members(text: str) -> Iterator[Member]:
    text = RE_CHAR.sub(blank, RE_STRING.sub(blank, RE_DIRECTIVE.sub(blank, text)))
    pairs = bracket_pairs(text)
    for head in RE_HEAD.finditer(text):
        opened = head.end(2)
        if RE_NOT_A_HEAD.search(text, max(0, head.start() - 40), head.start()) or opened not in pairs:
            continue
        names = RE_WORD.findall(re.split(r"(?<!:):(?!:)", drop_angles(head.group(2)))[0])
        owner = next((name for name in reversed(names) if name != "final"), f"an unnamed {head.group(1)}")
        private = head.group(1) == "class"
        begin = at = opened + 1
        end = pairs[opened]
        decl = ""
        while stop := RE_STOP.search(text, at, end):
            decl += text[at:stop.start()]
            char, at = stop.group(), stop.end()
            if char == ";":
                if private:
                    for name in declared(decl):
                        yield Member(owner, name.group(), begin + name.start())
                decl, begin = "", at
            elif char == ":":
                if decl.strip() in ACCESS:
                    private = decl.strip() == "private"
                    decl, begin = "", at
                else:
                    decl += char
            elif char == "(":
                pointer = RE_POINTED.match(text, stop.start(), end)
                if pointer:
                    at = pairs.get(pointer.end(), end) + 1
                    decl += " " * (pointer.start(1) - stop.start()) + pointer.group(1)
                    decl = decl.ljust(at - begin)
                else:
                    at = pairs.get(stop.start(), end) + 1
                    decl = (decl + "(").ljust(at - begin - 1) + ")"
            else:
                at = pairs.get(stop.start(), end) + 1
                head_text = drop_angles(decl)
                if RE_TYPE_BODY.match(head_text):
                    decl = "T"
                elif "(" in head_text.split("=")[0] or "operator" in head_text:
                    if not RE_INIT_LIST_GOES_ON.match(text, at, end):
                        decl, begin = "", at
                        continue
                decl = decl.ljust(at - begin)


def wanted(name: str) -> str:
    words = [word for word in re.sub(r"^m_", "", name).split("_") if word]
    words = [word.lower() if word.isupper() else word for word in words] or [name]
    return "_" + words[0][0].lower() + words[0][1:] + "".join(word[0].upper() + word[1:] for word in words[1:])


def check_private_member(sources, world) -> list[Finding]:
    return [Finding("private-member", src.rel, line_of(src.text, member.pos),
                    f"private member {member.name} of {member.owner}: call it {wanted(member.name)}. AzerothCore "
                    f"reviewers want private members in _lowerCamelCase",
                    key=f"{member.owner}.{member.name}")
            for src in sources for member in private_members(src.text) if not GOOD_NAME.fullmatch(member.name)]
