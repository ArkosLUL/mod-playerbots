from __future__ import annotations

import io
import pathlib
import struct
import sys
import tempfile
import unittest
import zlib

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))

import specicons  # noqa: E402
from raidobs.overhead import MARK_PX, Mark  # noqa: E402

try:
    from PIL import Image
except ImportError:
    Image = None

SECTOR = 512


def encrypt(values: list[int], key: int) -> bytes:
    table, out, salt = specicons.crypt_table(), [], 0xEEEEEEEE
    for value in values:
        salt = (salt + table[0x400 + (key & 0xFF)]) & specicons.MASK
        out.append(value ^ ((key + salt) & specicons.MASK))
        key = ((((~key & specicons.MASK) << 21) + 0x11111111) & specicons.MASK) | (key >> 11)
        salt = (value + salt + (salt << 5) + 3) & specicons.MASK
    return struct.pack(f"<{len(out)}I", *out)


def archive(folder: pathlib.Path, files: dict[str, bytes], flags: int = specicons.EXISTS | specicons.COMPRESSED):
    body, hashes, blocks = b"", [], []
    for number, (name, data) in enumerate(files.items()):
        parts = []
        for start in range(0, len(data), SECTOR):
            plain = data[start:start + SECTOR]
            packed = bytes([specicons.ZLIB]) + zlib.compress(plain)
            parts.append(packed if len(packed) < len(plain) else plain)
        ends = [4 * len(parts) + 4]
        for part in parts:
            ends.append(ends[-1] + len(part))
        packed = struct.pack(f"<{len(ends)}I", *ends) + b"".join(parts)
        hashes += [specicons.name_hash(name, 1), specicons.name_hash(name, 2), 0, number]
        blocks += [32 + len(body), len(packed), len(data), flags]
        body += packed
    path = folder / specicons.ARCHIVE
    path.parent.mkdir(parents=True)
    header = struct.pack("<4s2I2H4I", b"MPQ\x1a", 32, 0, 0, 0, 32 + len(body), 32 + len(body) + 4 * len(hashes),
                         len(files), len(files))
    path.write_bytes(header + body + encrypt(hashes, specicons.name_hash("(hash table)", 3))
                     + encrypt(blocks, specicons.name_hash("(block table)", 3)))
    return path


class ReadArchive(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)

    def test_a_file_comes_back_whole_whether_its_parts_shrank_or_not(self):
        data = bytes(700) + bytes((n * 197 + n // 7) % 256 for n in range(900))
        found = specicons.Archive(archive(self.root, {"Interface\\Icons\\One.blp": b"x", "a\\Two.blp": data}))
        self.assertEqual(found.read("A\\two.BLP"), data)
        self.assertEqual(found.read("Interface\\Icons\\One.blp"), b"x")

    def test_a_missing_file_is_named(self):
        found = specicons.Archive(archive(self.root, {"One.blp": b"x"}))
        with self.assertRaisesRegex(specicons.IconError, "Two.blp"):
            found.read("Two.blp")

    def test_an_unknown_packing_is_refused(self):
        found = specicons.Archive(archive(self.root, {"One.blp": b"x"}, specicons.EXISTS | 0x100))
        with self.assertRaisesRegex(specicons.IconError, "One.blp"):
            found.read("One.blp")

    def test_a_client_without_the_archive_is_refused(self):
        with self.assertRaises(specicons.IconError):
            specicons.Archive(self.root / "none.mpq")


@unittest.skipIf(Image is None, "needs Pillow")
class Files(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)
        art = io.BytesIO()
        Image.new("RGB", (64, 64), "#0000FF").save(art, "PNG")
        archive(self.root, {"Interface\\Icons\\Spec.blp": art.getvalue()})

    def pixels(self, mark: Mark):
        path = specicons.files([mark], self.root, self.root / "cache")[mark]
        with Image.open(path) as picture:
            self.assertEqual(picture.size, (MARK_PX, MARK_PX))
            return picture.getpixel((0, 0)), picture.getpixel((MARK_PX // 2, MARK_PX // 2))

    def test_a_living_bot_wears_its_icon_in_its_class_colour(self):
        self.assertEqual(self.pixels(Mark(1, False, "Spec", "FF7D0A")), ((0xFF, 0x7D, 0x0A), (0, 0, 255)))

    def test_a_dead_one_is_grey(self):
        for pixel in self.pixels(Mark(1, True, "Spec", "FF7D0A")):
            self.assertEqual(len(set(pixel)), 1)

    def test_a_bot_without_a_spec_is_a_square_in_its_class_colour(self):
        self.assertEqual(self.pixels(Mark(1, False, None, "FF7D0A")), ((0xFF, 0x7D, 0x0A),) * 2)

    def test_a_drawn_icon_is_not_read_again(self):
        mark = Mark(1, False, "Spec", "FF7D0A")
        specicons.files([mark], self.root, self.root / "cache")
        self.assertTrue(specicons.files([mark], self.root / "gone", self.root / "cache")[mark].is_file())


if __name__ == "__main__":
    unittest.main()
