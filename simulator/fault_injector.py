#!/usr/bin/env python3
"""Dual-Channel 12V BLDC Fan Physics & Fault-Injector Simulator.

Scenarios: normal, high_load, low_stall, reset, wan_drop, all
Author: Hafiz Muhammad Saad Irfan (BSSE 23082)
"""

from __future__ import annotations

import argparse
import collections
import json
import math
import os
import ssl
import sys
import time
from pathlib import Path
from typing import Deque, Dict, List

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from backend.shadow_service import DeviceShadow  # noqa: E402


class SimChannelFsm:
    def __init__(self) -> None:
        self.relay = True
        self.latched = False
        self.fault = 0  # 0=none, 1=high, 2=low_stall
        self.high_ticks = 0
        self.low_ticks = 0

    def step(self, current_ma: float) -> None:
        if self.latched or not self.relay:
            self.relay = False
            return
        if current_ma > 650.0:
            self.high_ticks += 1
            if self.high_ticks >= 3:
                self.relay = False
                self.latched = True
                self.fault = 1
        elif current_ma < 550.0:
            self.high_ticks = 0

        if current_ma < 45.0:
            self.low_ticks += 1
            if self.low_ticks >= 5:
                self.relay = False
                self.latched = True
                self.fault = 2
        elif current_ma > 70.0:
            self.low_ticks = 0

    def reset(self) -> None:
        self.latched = False
        self.fault = 0
        self.high_ticks = 0
        self.low_ticks = 0
        self.relay = True


def generate_scenario_frames(scenario: str) -> List[Dict]:
    fsm1, fsm2 = SimChannelFsm(), SimChannelFsm()
    shadow = DeviceShadow()
    frames: List[Dict] = []

    def emit(t: int, v1: float, i1: float, v2: float, i2: float, note: str, wan_up: bool = True) -> None:
        fsm1.step(i1)
        fsm2.step(i2)
        shadow.update_reported({
            "relay1": fsm1.relay, "relay2": fsm2.relay,
            "latched1": fsm1.latched, "latched2": fsm2.latched,
            "fault1": fsm1.fault, "fault2": fsm2.fault,
        })
        frames.append({
            "device_id": "esp32-sem-01",
            "ts_ms": t * 200,
            "scenario": scenario,
            "note": note,
            "wan_up": wan_up,
            "ch1": {"v": round(v1, 2), "ma": round(i1 if fsm1.relay else 0.0, 1), "relay": fsm1.relay, "fault": fsm1.fault},
            "ch2": {"v": round(v2, 2), "ma": round(i2 if fsm2.relay else 0.0, 1), "relay": fsm2.relay, "fault": fsm2.fault},
        })

    if scenario in ("normal", "all"):
        for t in range(10):
            emit(t, 12.02, 210.0 + 6.0 * math.sin(t), 11.98, 198.0 + 5.0 * math.cos(t), "normal")

    if scenario in ("high_load", "all"):
        for t in range(10, 18):
            i1 = 740.0 if t >= 12 else 215.0
            emit(t, 11.65 if i1 > 650 else 12.0, i1, 11.99, 200.0, "high_load_trip")

    if scenario in ("low_stall", "all"):
        for t in range(18, 28):
            i2 = 14.0 if t >= 20 else 195.0
            emit(t, 12.01, 212.0, 12.10, i2, "low_stall_trip")

    if scenario in ("reset", "all"):
        delta = shadow.update_desired({"reset_fault": True, "relay1": True, "relay2": True})
        if delta.get("reset_fault"):
            fsm1.reset()
            fsm2.reset()
        emit(28, 12.01, 210.0, 12.00, 196.0, "shadow_reset_recovered")

    if scenario in ("wan_drop", "all"):
        ring: Deque[Dict] = collections.deque(maxlen=128)
        for t in range(29, 34):
            emit(t, 12.00, 214.0, 11.99, 199.0, "wan_drop_buffered", wan_up=False)
            ring.append(frames[-1])
        while ring:
            replayed = dict(ring.popleft())
            replayed["note"] = "wan_restored_replayed"
            replayed["wan_up"] = True
            frames.append(replayed)

    return frames


def publish_live_mqtt(frames: List[Dict], host: str, port: int, cert_dir: Path) -> int:
    import paho.mqtt.client as mqtt  # type: ignore

    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="sim-client")
    client.tls_set(
        ca_certs=str(cert_dir / "ca.crt"),
        certfile=str(cert_dir / "sim-client.crt"),
        keyfile=str(cert_dir / "sim-client.key"),
        tls_version=ssl.PROTOCOL_TLS_CLIENT,
    )
    client.will_set("devices/esp32-sem-01/status", json.dumps({"online": False}), qos=1, retain=True)
    client.connect(host, port, keepalive=30)
    client.loop_start()
    client.publish("devices/esp32-sem-01/status", json.dumps({"online": True}), qos=1, retain=True)

    sent = 0
    for f in frames:
        if not f.get("wan_up", True):
            continue
        info = client.publish("devices/esp32-sem-01/telemetry", json.dumps(f), qos=1)
        info.wait_for_publish(timeout=5)
        sent += 1
        time.sleep(0.05)

    client.loop_stop()
    client.disconnect()
    return sent


def main() -> int:
    parser = argparse.ArgumentParser(description="Smart Energy Monitor Fault-Injector Simulator")
    parser.add_argument("--scenario", default="all", choices=["normal", "high_load", "low_stall", "reset", "wan_drop", "all"])
    parser.add_argument("--live", action="store_true", help="Publish frames to mTLS Mosquitto broker")
    parser.add_argument("--host", default=os.getenv("MQTT_HOST", "localhost"))
    parser.add_argument("--port", type=int, default=int(os.getenv("MQTT_PORT_TLS", "8883")))
    args = parser.parse_args()

    frames = generate_scenario_frames(args.scenario)
    if args.live:
        sent = publish_live_mqtt(frames, args.host, args.port, ROOT / "certificates")
        print(f"[SIM] Published {sent} QoS-1 frames over mTLS to {args.host}:{args.port}")
    else:
        print(f"[SIM] Dry-run generated {len(frames)} frames for scenario='{args.scenario}'")
        for f in frames[:3] + frames[-2:]:
            print(" ", json.dumps(f))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
