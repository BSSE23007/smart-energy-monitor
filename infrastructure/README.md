# Infrastructure & Deployment Notes
- Local/Edge Target: Docker Compose (`docker/docker-compose.yml`) on Ubuntu 24.04 / WSL2.
- Services: `sem-mosquitto` (8883/mTLS), `sem-influxdb` (8086), `sem-nodered` (1880), `sem-grafana` (3000).
- Persistence: Named Docker volumes (`mosquitto_data`, `influxdb_data`, `grafana_data`).
- Secrets: `.env` and `certificates/` are strictly local and gitignored.
