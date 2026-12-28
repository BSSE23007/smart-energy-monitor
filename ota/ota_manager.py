"""Signed OTA Manifest Verification & SHA-256 Rollback Manager.

Author: Suhaib Kashif (BSSE 23108)
"""

from __future__ import annotations

import hashlib
import hmac
import json
from dataclasses import dataclass
from typing import Dict, Tuple


@dataclass
class OtaState:
    active_version: Tuple[int, int, int] = (1, 0, 0)
    last_good_version: Tuple[int, int, int] = (1, 0, 0)
    active_sha256: str = "0" * 64
    last_good_sha256: str = "0" * 64


def parse_semver(v: str) -> Tuple[int, int, int]:
    parts = v.lstrip("v").split(".")
    if len(parts) != 3:
        raise ValueError(f"Invalid semver: {v}")
    return (int(parts[0]), int(parts[1]), int(parts[2]))


def sign_manifest(manifest: Dict, secret_key: bytes) -> str:
    canonical = json.dumps(manifest, sort_keys=True, separators=(",", ":")).encode("utf-8")
    return hmac.new(secret_key, canonical, hashlib.sha256).hexdigest()


def verify_and_apply_ota(
    state: OtaState,
    manifest: Dict,
    signature_hex: str,
    firmware_bytes: bytes,
    secret_key: bytes,
    post_boot_healthy: bool = True,
) -> Tuple[bool, str, OtaState]:
    expected_sig = sign_manifest(manifest, secret_key)
    if not hmac.compare_digest(expected_sig, signature_hex):
        return False, "manifest_signature_invalid", state

    new_ver = parse_semver(manifest["version"])
    if new_ver <= state.active_version:
        return False, "anti_rollback_version_rejected", state

    actual_sha = hashlib.sha256(firmware_bytes).hexdigest()
    if actual_sha != manifest["sha256"]:
        return False, "sha256_mismatch", state

    # Stage new firmware, keeping last_good for rollback
    prev_ver = state.active_version
    prev_sha = state.active_sha256

    if not post_boot_healthy:
        # Automatic rollback to last_good
        rolled_back = OtaState(
            active_version=prev_ver,
            last_good_version=prev_ver,
            active_sha256=prev_sha,
            last_good_sha256=prev_sha,
        )
        return False, "post_boot_health_failed_rolled_back", rolled_back

    updated = OtaState(
        active_version=new_ver,
        last_good_version=new_ver,
        active_sha256=actual_sha,
        last_good_sha256=actual_sha,
    )
    return True, "ota_applied_and_committed", updated
