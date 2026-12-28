# 3-Minute Video Demo Script & Shot List (SE461T)

| Time | Speaker | Visual / Screen Capture | Narration & Key Proof Points |
| :--- | :--- | :--- | :--- |
| **0:00–0:30** | Ali Sher (`BSSE 23007`) | Architecture diagram (`diagrams/01_system_architecture.mmd`) + terminal `pio test -e native` | Introduce Dual-Channel Smart Energy Monitor, ESP-WROOM-32 + dual INA219 (`0x40`/`0x41`), and show 4/4 native FSM unit tests passing. |
| **0:30–1:10** | Hafiz Saad (`BSSE 23082`) | Terminal running `./scripts/start-simulation.sh start` -> Grafana `http://localhost:3000` | Show mTLS cert generation, Docker Compose boot (Mosquitto, Node-RED, InfluxDB, Grafana), and live telemetry curves. |
| **1:10–1:55** | Hafiz Saad (`BSSE 23082`) | Simulator `high_load` & `low_stall` output + Shadow delta/reported logs | Demonstrate overcurrent (>650 mA) and stall (<45 mA) trips latching relay OFF, followed by SP-02 Shadow `reset_fault` recovery. |
| **1:55–2:30** | Suhaib Kashif (`BSSE 23108`) | `tinyml/infer.py` output + `wan_drop` ring buffer replay | Show int8 TinyML anomaly scores (`normal=0.2228`, `high=0.8481`) and offline ring buffer replay after WAN outage. |
| **2:30–3:00** | Suhaib Kashif (`BSSE 23108`) | `python3 -m unittest discover -s tests -v` + `.github/workflows/ci.yml` + `README.md` | Show signed SHA-256 OTA rollback test passing, CI/CD security scans, honesty tags, and Dec 31 lab-hardware return note. |
