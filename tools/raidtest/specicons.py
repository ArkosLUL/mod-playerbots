from __future__ import annotations

import functools
import io
import os
import pathlib
import struct
import sys
import zlib

BOTOBS = pathlib.Path(__file__).resolve().parents[1] / "botobs"
if str(BOTOBS) not in sys.path:
    sys.path.insert(0, str(BOTOBS))

from raidobs.overhead import MARK_PX, Mark  # noqa: E402

ARCHIVE = pathlib.Path("data/enUS/locale-enus.mpq")
CACHE = pathlib.Path(os.environ.get("LOCALAPPDATA", ".")) / "raid-pov" / "icons"
BORDER_PX = 2
BEZEL_PX = 4
DEAD_COLOUR = "808080"

MASK = 0xFFFFFFFF
HASH_OFFSET, HASH_NAME_A, HASH_NAME_B, HASH_KEY = range(4)
COMPRESSED, SECTOR_CRC, EXISTS = 0x200, 0x04000000, 0x80000000
ZLIB = 2


class IconError(Exception):
    pass


@functools.cache
def crypt_table() -> dict[int, int]:
    table, seed = {}, 0x00100001
    for low in range(256):
        for bank in range(5):
            seed = (seed * 125 + 3) % 0x2AAAAB
            high = (seed & 0xFFFF) << 16
            seed = (seed * 125 + 3) % 0x2AAAAB
            table[low + 256 * bank] = high | (seed & 0xFFFF)
    return table


def name_hash(name: str, kind: int) -> int:
    table = crypt_table()
    one, two = 0x7FED7FED, 0xEEEEEEEE
    for char in name.upper().encode("ascii"):
        one = table[(kind << 8) + char] ^ ((one + two) & MASK)
        two = (char + one + two + (two << 5) + 3) & MASK
    return one


def decrypt(data: bytes, key: int) -> list[int]:
    table = crypt_table()
    out, salt = [], 0xEEEEEEEE
    for (value,) in struct.iter_unpack("<I", data):
        salt = (salt + table[0x400 + (key & 0xFF)]) & MASK
        plain = value ^ ((key + salt) & MASK)
        key = ((((~key & MASK) << 21) + 0x11111111) & MASK) | (key >> 11)
        salt = (plain + salt + (salt << 5) + 3) & MASK
        out.append(plain)
    return out


class Archive:
    def __init__(self, path: pathlib.Path):
        self.path = path
        try:
            with path.open("rb") as fh:
                magic, _, _, _, shift, hashes, blocks, hash_count, block_count = struct.unpack("<4s2I2H4I", fh.read(32))
                if magic != b"MPQ\x1a":
                    raise IconError(f"{path} is no MPQ archive")
                fh.seek(hashes)
                rows = decrypt(fh.read(16 * hash_count), name_hash("(hash table)", HASH_KEY))
                fh.seek(blocks)
                self.blocks = decrypt(fh.read(16 * block_count), name_hash("(block table)", HASH_KEY))
        except (OSError, struct.error) as exc:
            raise IconError(f"cannot read {path}: {exc}") from None
        self.sector = 512 << shift
        self.index = {(rows[i], rows[i + 1]): rows[i + 3] for i in range(0, len(rows), 4)}

    def read(self, name: str) -> bytes:
        block = self.index.get((name_hash(name, HASH_NAME_A), name_hash(name, HASH_NAME_B)))
        if block is None or 4 * block + 4 > len(self.blocks):
            raise IconError(f"{name} is not in {self.path.name}")
        offset, packed, size, flags = self.blocks[4 * block:4 * block + 4]
        if flags & ~SECTOR_CRC != EXISTS | COMPRESSED:
            raise IconError(f"{name} is packed in a way this reader lacks ({flags:#x})")
        with self.path.open("rb") as fh:
            fh.seek(offset)
            raw = fh.read(packed)

        count = -(-size // self.sector)
        ends = struct.unpack(f"<{count + 1}I", raw[:4 * count + 4])
        out = b""
        for number in range(count):
            part = raw[ends[number]:ends[number + 1]]
            if len(part) == min(self.sector, size - number * self.sector):
                out += part
            elif part[0] == ZLIB:
                out += zlib.decompress(part[1:])
            else:
                raise IconError(f"{name} is packed in a way this reader lacks ({part[0]:#x})")
        return out


def draw(blp: bytes | None, colour: str, dead: bool):
    from PIL import Image

    mark = Image.new("RGB", (MARK_PX, MARK_PX), f"#{DEAD_COLOUR if dead else colour}")
    if blp is not None:
        art = Image.open(io.BytesIO(blp)).convert("RGB")
        art = art.crop((BEZEL_PX, BEZEL_PX, art.width - BEZEL_PX, art.height - BEZEL_PX))
        inner = MARK_PX - 2 * BORDER_PX
        art = art.resize((inner, inner), Image.Resampling.LANCZOS)
        mark.paste(art.convert("L") if dead else art, (BORDER_PX, BORDER_PX))
    return mark


def files(marks: list[Mark], client: pathlib.Path, cache: pathlib.Path = CACHE) -> dict[Mark, pathlib.Path]:
    archive = None
    out = {}
    cache.mkdir(parents=True, exist_ok=True)
    for mark in marks:
        look = "dead" if mark.dead else mark.colour
        path = cache / f"{mark.icon or 'unknown'}-{look}-{MARK_PX}.png"
        out[mark] = path
        if path.is_file():
            continue
        if mark.icon and archive is None:
            archive = Archive(client / ARCHIVE)
        blp = archive.read(f"Interface\\Icons\\{mark.icon}.blp") if mark.icon else None
        fresh = path.with_name(f"{path.stem}.{os.getpid()}.tmp")
        draw(blp, mark.colour, mark.dead).save(fresh, "PNG")
        fresh.replace(path)
    return out
