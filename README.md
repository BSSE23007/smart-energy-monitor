# Dual-Channel Smart Energy Monitor (`smart-energy-monitor`)

**Course:** SE461T (Fall 2026) — Information Technology University (ITU), Lahore  
**Coordinator:** Dr. Bilal Ashfaq Ahmed  
**Submission & Lab Hardware Return Deadline:** December 31, 2026  

---

## Team & Attribution (3-Student Group)

| Student Name | Roll No. | Roles | CLOs | Sign-Off |
| :--- | :--- | :--- | :--- | :--- |
| **Ali Sher Afzal** | `BSSE 23007` | Embedded/Firmware + Repo Lead | CLO-1, CLO-2 | `[SIGNATURE PLACEHOLDER]` |
| **Hafiz Muhammad Saad Irfan** | `BSSE 23082` | Networking/Gateway + Containers/Analytics | CLO-1, CLO-2, CLO-3 | `[SIGNATURE PLACEHOLDER]` |
| **Suhaib Kashif** | `BSSE 23108` | TinyML/UI + mTLS, CI/CD, OTA, QA, Report | CLO-2, CLO-3, CLO-4 | `[SIGNATURE PLACEHOLDER]` |

> **Contribution Split:** `[PENDING VERIFICATION]`

---

## Quick Start (One-Command Simulation)

```bash
chmod +x scripts/start-simulation.sh
./scripts/start-simulation.sh start
```

Other lifecycle commands:
- `./scripts/start-simulation.sh status` — Check container health
- `./scripts/start-simulation.sh logs` — Tail Mosquitto, Node-RED, InfluxDB, Grafana logs
- `./scripts/start-simulation.sh stop` — Stop stack
- `./scripts/start-simulation.sh reset` — Stop stack, wipe volumes (GDPR Art. 17 erasure), and remove local `certificates/`

### Exposed Services & Endpoints
- **Grafana Dashboard:** `http://localhost:3000` (auto-provisioned `InfluxDB-SEM` + `Smart Energy Monitor` dashboard)
- **Node-RED Flows:** `http://localhost:1880`
- **InfluxDB v2:** `http://localhost:8086` (org: `itu-se461t`, bucket: `energy_telemetry`, 30-day retention)
- **Mosquitto MQTT (mTLS):** `mqtts://localhost:8883`

---

## Verification Commands

1. **Firmware Native Unit Tests (HAL, Relay Hysteresis FSM, CBOR/JSON, Ring Buffer):**
   ```bash
   cd firmware && /home/sher/.platformio/penv/bin/pio test -e native
   ```
2. **Python System Tests (SP-02 Shadow, Simulator, TinyML, Signed OTA Rollback):**
   ```bash
   PYTHONPATH=. python3 -m unittest discover -s tests -v
   ```
3. **mTLS PKI & Certificate Generation (local only, gitignored):**
   ```bash
   ./security/gen_certs.sh
   ```
4. **TinyML Training & Int8 Inference:**
   ```bash
   PYTHONPATH=. python3 tinyml/train_and_quantize.py
   PYTHONPATH=. python3 tinyml/infer.py
   ```

---

## Lab Hardware Return Status (Due December 31, 2026)
- **Hardware Kit:** ESP-WROOM-32, 2× INA219 (`0x40`, `0x41`), SSD1306 OLED (`0x3C`), 2-ch relay module, 2× 12V BLDC cooling fans, pushbutton.
- **Physical Benchtop Status:** `Not Yet Verified` (kit scheduled for return/check-in by **December 31, 2026**).
- **Honesty Policy:** No benchtop hardware runs, DOIs, or signatures are fabricated. See `docs/rtm_and_policy.md` and `docs/rubric_compliance_matrix.md`.
