# SE461T Policy Reconciliation & Requirements Traceability Matrix (RTM)

## 1. Catalog vs. Google Classroom Policy Differences
To eliminate ambiguity, this project documents all known discrepancies between the SE461T course catalog and Google Classroom announcements and **explicitly satisfies the stricter requirement in every case**:

| Policy Item | SE461T Course Catalog | Google Classroom Announcement | Adopted Standard (Stricter) | Status |
| :--- | :--- | :--- | :--- | :--- |
| Final Project Weight | 15% | 20% | Prepared for 20% grading rigor | `Implemented` |
| Report Length | 8–10 pages | 15–20 pages | **18–22 pages** (`IEEEtran`, 25 sections) | `Implemented` |
| Assessment Format | Live Viva | 3-minute Video Demo | **Both**: 3-min video script/shot list + live Q&A readiness | `Implemented` |
| Submission Deadline | End of semester | **December 31, 2026** | All deliverables & lab-hardware return by Dec 31, 2026 | `Implemented` |

## 2. Requirements Traceability Matrix (RTM)

| Req ID | Requirement | Owner (Roll No.) | CLO | Implementation Artifact | Verification Method | Honesty Tag |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| REQ-01 | Dual INA219 (`0x40`, `0x41`) non-blocking sampling | Ali Sher Afzal (`BSSE 23007`) | CLO-1, CLO-2 | `firmware/src/sensors/ina219_hal.*` | Native unit tests + Wokwi/Mock HAL | `Simulated` |
| REQ-02 | SSD1306 OLED status & fault display | Ali Sher Afzal (`BSSE 23007`) | CLO-1 | `firmware/src/display/oled_hal.*` | Native mock HAL tests | `Simulated` |
| REQ-03 | 2-ch relay cutoff FSM (low/high load, hysteresis, grace, latch/reset) | Ali Sher Afzal (`BSSE 23007`) | CLO-1, CLO-2 | `firmware/src/control/relay_fsm.*` | `pio test -e native` FSM suite | `Implemented` |
| REQ-04 | CBOR & JSON telemetry encoder | Ali Sher Afzal (`BSSE 23007`) | CLO-2 | `firmware/src/telemetry/cbor_json_encoder.*` | Native unit tests + Python decoder | `Implemented` |
| REQ-05 | MQTT QoS 1, LWT, offline ring buffer | Hafiz M. Saad Irfan (`BSSE 23082`) | CLO-1, CLO-2 | `firmware/src/net/ring_buffer.*`, `simulator/fault_injector.py` | Simulator WAN-drop test + Mosquitto | `Simulated` |
| REQ-06 | SP-02 Device Shadow desired/reported sync | Hafiz M. Saad Irfan (`BSSE 23082`) | CLO-2, CLO-3 | `simulator/shadow_sync.py`, `backend/shadow_service.py` | Automated shadow delta/reported test | `Simulated` |
| REQ-07 | Docker Compose (Mosquitto, Node-RED, InfluxDB, Grafana) | Hafiz M. Saad Irfan (`BSSE 23082`) | CLO-2, CLO-3 | `docker/docker-compose.yml` | `./scripts/start-simulation.sh` | `Simulated` |
| REQ-08 | TinyML load/stall anomaly scoring (TFLite/quantized) | Suhaib Kashif (`BSSE 23108`) | CLO-3 | `tinyml/train_and_quantize.py`, `tinyml/infer.py` | Holdout evaluation + live simulator | `Simulated` |
| REQ-09 | OpenSSL mTLS PKI (CA, server, client certs) + Mosquitto ACLs | Suhaib Kashif (`BSSE 23108`) | CLO-3, CLO-4 | `security/gen_certs.sh`, `docker/mosquitto/aclfile` | TLS handshake + ACL deny/allow test | `Implemented` |
| REQ-10 | GitHub Actions CI/CD + SAST, container, secret scans | Suhaib Kashif (`BSSE 23108`) | CLO-4 | `.github/workflows/ci.yml` | Local lint/test + workflow YAML | `Implemented` |
| REQ-11 | Signed OTA manifest + SHA-256 rollback | Suhaib Kashif (`BSSE 23108`) | CLO-3, CLO-4 | `ota/ota_manager.py` | Unit tests (valid, tamper, rollback) | `Implemented` |
| REQ-12 | GDPR data-retention policy & IEEE 18–22p report | Suhaib Kashif (`BSSE 23108`) | CLO-4 | `docs/gdpr_retention.md`, `report/main.tex` | Document audit & page/section check | `Implemented` |
