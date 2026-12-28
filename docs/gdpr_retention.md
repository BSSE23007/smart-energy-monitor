# GDPR Data-Retention & Privacy Policy (SE461T)

1. **Data Minimization (GDPR Art. 5(1)(c)):** Telemetry frames use pseudonymous device identifiers (`esp32-sem-01`). No personal names, emails, or household addresses are ingested into InfluxDB.
2. **Storage Limitation (GDPR Art. 5(1)(e)):** The InfluxDB bucket `energy_telemetry` enforces an automated `720h` (30-day) retention policy (`DOCKER_INFLUXDB_INIT_RETENTION=720h`), purging historical load curves automatically.
3. **Security of Processing (GDPR Art. 32):** All MQTT transport is encrypted and mutually authenticated via OpenSSL mTLS (`require_certificate true`), and private keys/tokens are excluded from version control via `.gitignore`.
4. **Right to Erasure (GDPR Art. 17):** Operators can purge all stored telemetry immediately via `./scripts/start-simulation.sh reset`.
