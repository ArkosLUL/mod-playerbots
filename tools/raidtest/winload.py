from __future__ import annotations

import ctypes
from collections.abc import Callable

MB = 1 / 2**20
COUNTERS = (
    ("free_mb", r"\Memory\Available MBytes", 1),
    ("vm_ram_mb", r"\Process(vmmemWSL)\Working Set", MB),
    ("paged_in_mb_s", r"\Memory\Pages Input/sec", 4096 * MB),
    ("paged_out_mb_s", r"\Memory\Pages Output/sec", 4096 * MB),
    ("disk_c_read_ms", r"\LogicalDisk(C:)\Avg. Disk sec/Read", 1000),
    ("core_wait_ns", r"\Hyper-V Hypervisor Virtual Processor(_Total)\CPU Wait Time Per Dispatch", 1),
    ("dpc_pct", r"\Processor Information(_Total)\% DPC Time", 1),
)
PROGRAMS = ["powershell", "-NoProfile", "-Command",
            "Get-CimInstance Win32_Process | Sort-Object PrivatePageCount -Descending | Select-Object -First 12 | "
            "ForEach-Object { '{0,6:N1} GB  since {1:HH:mm:ss}  {2} {3}  {4}' -f ($_.PrivatePageCount / 1GB), "
            "$_.CreationDate, $_.Name, $_.ProcessId, $_.CommandLine }"]
PDH_FMT_DOUBLE = 0x200
PDH_FMT_NOCAP100 = 0x8000


class CounterValue(ctypes.Structure):
    _fields_ = [("status", ctypes.c_ulong), ("value", ctypes.c_double)]


class Pdh:
    def __init__(self, paths: list[str]):
        self.pdh = ctypes.WinDLL("pdh")
        self.pdh.PdhCollectQueryData.argtypes = [ctypes.c_void_p]
        self.pdh.PdhAddEnglishCounterW.argtypes = [ctypes.c_void_p, ctypes.c_wchar_p, ctypes.c_size_t,
                                                   ctypes.POINTER(ctypes.c_void_p)]
        self.pdh.PdhGetFormattedCounterValue.argtypes = [ctypes.c_void_p, ctypes.c_ulong, ctypes.c_void_p,
                                                         ctypes.POINTER(CounterValue)]
        self.query = ctypes.c_void_p()
        self.pdh.PdhOpenQueryW(None, ctypes.c_size_t(0), ctypes.byref(self.query))
        self.counters: list[ctypes.c_void_p | None] = []
        for path in paths:
            counter = ctypes.c_void_p()
            failed = self.pdh.PdhAddEnglishCounterW(self.query, path, 0, ctypes.byref(counter))
            self.counters.append(None if failed else counter)
        self.pdh.PdhCollectQueryData(self.query)

    def __call__(self) -> list[float | None]:
        self.pdh.PdhCollectQueryData(self.query)
        return [self.value(counter) for counter in self.counters]

    def value(self, counter: ctypes.c_void_p | None) -> float | None:
        shown = CounterValue()
        # without NOCAP100 Windows cuts an average off at 100
        kind = PDH_FMT_DOUBLE | PDH_FMT_NOCAP100
        if counter is None or self.pdh.PdhGetFormattedCounterValue(counter, kind, None, ctypes.byref(shown)):
            return None
        return shown.value


class WinLoad:
    def __init__(self, read: Callable[[], list[float | None]] | None = None):
        self.read = read or Pdh([path for _, path, _ in COUNTERS])

    def line(self) -> str:
        return " ".join(f"{name}={'-' if value is None else format(value * scale, '.1f').removesuffix('.0')}"
                        for (name, _, scale), value in zip(COUNTERS, self.read(), strict=True))
