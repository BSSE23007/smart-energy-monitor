# Final Rubric Compliance Matrix (SE461T Fall 2026)

Status legend: `Fully implemented and verified` | `Implemented but not yet verified` | `Simulated and verified` | `Partially implemented` | `Not implemented`

| # | Deliverable / Criterion | Owner | Status | Evidence / Notes |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Policy Reconciliation & RTM | All | `Fully implemented and verified` | `docs/rtm_and_policy.md` |
| 2 | 25-Section IEEEtran Report (18–22 pp. target) | `BSSE 23108` | `Implemented but not yet verified` | `report/main.tex` + `references.bib` (LaTeX source complete; PDF compilation on Overleaf/TeXLive pending) |
| 3 | Dual INA219 (`0x40`/`0x41`) & SSD1306 HAL | `BSSE 23007` | `Implemented but not yet verified` | `firmware/src/hal/hal_interfaces.hpp`, `main.cpp` (physical bench `Not Yet Verified`) |
| 4 | 2-Ch Relay Hysteresis FSM (grace, latch, reset) | `BSSE 23007` | `Fully implemented and verified` | `firmware/src/control/relay_fsm.hpp`; 4/4 `pio test -e native` passed |
| 5 | CBOR & JSON Telemetry Encoder + Ring Buffer | `BSSE 23007` | `Fully implemented and verified` | `firmware/src/telemetry/cbor_json_encoder.hpp`, `net/ring_buffer.hpp` |
| 6 | SP-02 Digital Twin / Device Shadow Sync | `BSSE 23082` | `Simulated and verified` | `backend/shadow_service.py`; `test_shadow_latch_safety_invariant` passed |
| 7 | Python Physics & Fault-Injector Simulator | `BSSE 23082` | `Simulated and verified` | `simulator/fault_injector.py` (`normal`, `high_load`, `low_stall`, `reset`, `wan_drop`) |
| 8 | Docker Compose (Mosquitto, Node-RED, InfluxDB, Grafana) | `BSSE 23082` | `Implemented but not yet verified` | `docker/docker-compose.yml` + provisioning validated; live container pull/run via `./scripts/start-simulation.sh start` |
| 9 | TinyML Load/Stall Anomaly Scoring (int8) | `BSSE 23108` | `Simulated and verified` | `tinyml/train_and_quantize.py` (81.25% synthetic holdout), `tinyml/infer.py` |
| 10 | OpenSSL mTLS PKI + Mosquitto Topic ACLs | `BSSE 23108` | `Fully implemented and verified` | `security/gen_certs.sh` generated CA/server/client certs; `docker/mosquitto/aclfile` |
| 11 | GitHub Actions CI/CD + SAST/Secret/Container Scans | `BSSE 23108` | `Implemented but not yet verified` | `.github/workflows/ci.yml` (runs on GitHub push) |
| 12 | Signed OTA Manifest & SHA-256 Rollback | `BSSE 23108` | `Fully implemented and verified` | `ota/ota_manager.py`; `test_ota_valid_tamper_and_rollback` passed |
| 13 | GDPR Data-Retention Policy & 12 Diagrams | `BSSE 23108` | `Fully implemented and verified` | `docs/gdpr_retention.md`, `diagrams/01..12_*.mmd` |
| 14 | One-Command Simulation & 3-Min Video Script | All | `Fully implemented and verified` | `scripts/start-simulation.sh`, `docs/demo_script_3min.md`, `README.md` |
