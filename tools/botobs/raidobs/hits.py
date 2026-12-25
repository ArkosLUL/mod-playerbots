"""What a hit leaves its target, for the readers that ask whether a heal before it was needed."""
from __future__ import annotations

from .trace import Trace


def health_left(trace: Trace, rec: dict) -> float | None:
    """The health a `dmg` record left its target, in percent of its pool; 0 when it killed, None when not known."""
    if rec.get("ok", 0) > 0:
        return 0.0
    pool = trace.maxhp_at(rec.get("d"), rec["t"])
    if not pool or rec.get("hp") is None:
        return None
    return max(rec["hp"] - 100 * rec.get("a", 0) / pool, 0.0)


def left_text(left: list[float]) -> str:
    """The lowest tenth and the lowest of `health_left` values, and how many were under a quarter."""
    if not left:
        return "-"
    ranked = sorted(left)
    return (f"lowest tenth {ranked[len(ranked) // 10]:.0f}%, lowest {ranked[0]:.0f}%, "
            f"under 25% {sum(value < 25 for value in ranked)} (n {len(ranked)})")
