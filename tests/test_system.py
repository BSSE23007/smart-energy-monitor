"""End-to-End Python Unit Tests: SP-02 Shadow, Simulator, TinyML, and Signed OTA Rollback."""

import hashlib
import unittest

from backend.shadow_service import DeviceShadow
from ota.ota_manager import OtaState, sign_manifest, verify_and_apply_ota
from simulator.fault_injector import generate_scenario_frames
from tinyml.infer import score_window


class TestSmartEnergyMonitor(unittest.TestCase):
    def test_shadow_latch_safety_invariant(self) -> None:
        shadow = DeviceShadow()
        # Simulate latched fault on channel 1
        shadow.update_reported({"relay1": False, "latched1": True, "fault1": 1})
        # Desired ON without reset_fault must NOT emit relay1=True delta
        delta = shadow.update_desired({"relay1": True, "reset_fault": False})
        self.assertNotIn("relay1", delta)

        # With reset_fault=True, delta emits reset_fault
        delta_reset = shadow.update_desired({"reset_fault": True})
        self.assertTrue(delta_reset.get("reset_fault"))

    def test_simulator_fault_scenarios(self) -> None:
        frames = generate_scenario_frames("all")
        notes = {f["note"] for f in frames}
        self.assertIn("normal", notes)
        self.assertIn("high_load_trip", notes)
        self.assertIn("low_stall_trip", notes)
        self.assertIn("shadow_reset_recovered", notes)
        self.assertIn("wan_restored_replayed", notes)

    def test_tinyml_inference_ordering(self) -> None:
        s_norm = score_window([210.0] * 16, [12.0] * 16)
        s_high = score_window([720.0] * 16, [11.6] * 16)
        self.assertLess(s_norm, 0.5)
        self.assertGreater(s_high, 0.65)

    def test_ota_valid_tamper_and_rollback(self) -> None:
        secret = b"se461t-ota-test-key"
        fw = b"ESP32_FIRMWARE_V1_1_0_BINARY"
        manifest = {"version": "1.1.0", "sha256": hashlib.sha256(fw).hexdigest(), "target": "esp32dev"}
        sig = sign_manifest(manifest, secret)

        # 1. Tampered firmware bytes -> rejected
        ok, reason, _ = verify_and_apply_ota(OtaState(), manifest, sig, b"TAMPERED", secret)
        self.assertFalse(ok)
        self.assertEqual(reason, "sha256_mismatch")

        # 2. Failed boot health -> automatic rollback to 1.0.0
        ok2, reason2, st2 = verify_and_apply_ota(OtaState(), manifest, sig, fw, secret, post_boot_healthy=False)
        self.assertFalse(ok2)
        self.assertEqual(reason2, "post_boot_health_failed_rolled_back")
        self.assertEqual(st2.active_version, (1, 0, 0))

        # 3. Healthy boot -> committed to 1.1.0
        ok3, reason3, st3 = verify_and_apply_ota(OtaState(), manifest, sig, fw, secret, post_boot_healthy=True)
        self.assertTrue(ok3)
        self.assertEqual(reason3, "ota_applied_and_committed")
        self.assertEqual(st3.active_version, (1, 1, 0))


if __name__ == "__main__":
    unittest.main()
