"""SP-02 Digital Twin / Device Shadow Synchronization Service.

Author: Hafiz Muhammad Saad Irfan (BSSE 23082)
"""

from __future__ import annotations

from dataclasses import dataclass, field
from typing import Any, Dict


@dataclass
class DeviceShadow:
    device_id: str = "esp32-sem-01"
    desired: Dict[str, Any] = field(
        default_factory=lambda: {"relay1": True, "relay2": True, "reset_fault": False}
    )
    reported: Dict[str, Any] = field(
        default_factory=lambda: {
            "relay1": False,
            "relay2": False,
            "latched1": False,
            "latched2": False,
            "fault1": 0,
            "fault2": 0,
        }
    )
    version: int = 1

    def update_desired(self, patch: Dict[str, Any]) -> Dict[str, Any]:
        for k, v in patch.items():
            self.desired[k] = v
        self.version += 1
        return self.compute_delta()

    def update_reported(self, state: Dict[str, Any]) -> Dict[str, Any]:
        for k, v in state.items():
            self.reported[k] = v
        if not self.reported.get("latched1") and not self.reported.get("latched2"):
            self.desired["reset_fault"] = False
        self.version += 1
        return self.compute_delta()

    def compute_delta(self) -> Dict[str, Any]:
        delta: Dict[str, Any] = {}
        if self.desired.get("reset_fault"):
            delta["reset_fault"] = True

        for ch in ("1", "2"):
            r_key = f"relay{ch}"
            l_key = f"latched{ch}"
            # Safety invariant: never emit ON delta while channel is fault-latched
            if self.reported.get(l_key, False) and not self.desired.get("reset_fault", False):
                continue
            if self.desired.get(r_key) != self.reported.get(r_key):
                delta[r_key] = self.desired.get(r_key)
        return delta
