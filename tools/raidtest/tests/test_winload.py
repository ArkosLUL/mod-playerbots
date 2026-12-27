from __future__ import annotations

import pathlib
import sys
import time
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parents[1]))
import winload  # noqa: E402


class WinLoadTest(unittest.TestCase):
    def test_line_names_each_value_in_its_unit(self):
        load = winload.WinLoad(lambda: [9732.0, 34257457152.0, 1024.0, 0.0, 0.0053, 1886.4, 0.42])
        self.assertEqual(load.line(), "free_mb=9732 vm_ram_mb=32670.5 paged_in_mb_s=4 paged_out_mb_s=0 "
                                      "disk_c_read_ms=5.3 core_wait_ns=1886.4 dpc_pct=0.4")

    def test_a_counter_windows_does_not_give_shows_a_dash(self):
        load = winload.WinLoad(lambda: [9732.0, None, 0.0, 0.0, 0.0, None, 0.0])
        self.assertIn("vm_ram_mb=- ", load.line())
        self.assertIn("core_wait_ns=- ", load.line())

    @unittest.skipUnless(sys.platform == "win32", "reads Windows' own counters")
    def test_windows_gives_the_free_memory_and_skips_an_unknown_counter(self):
        read = winload.Pdh([r"\Memory\Available MBytes", r"\No Such Object\At All"])
        time.sleep(0.05)
        free, unknown = read()
        self.assertGreater(free, 0)
        self.assertIsNone(unknown)


if __name__ == "__main__":
    unittest.main()
