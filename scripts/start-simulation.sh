#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
COMPOSE_FILE="${ROOT_DIR}/docker/docker-compose.yml"
ENV_FILE="${ROOT_DIR}/.env"
CMD="${1:-start}"

check_prereqs() {
  for bin in docker openssl python3; do
    if ! command -v "${bin}" >/dev/null 2>&1; then
      echo "[ERROR] Missing prerequisite: ${bin}" >&2
      exit 1
    fi
  done
  if ! docker info >/dev/null 2>&1; then
    echo "[ERROR] Docker daemon is not running." >&2
    exit 1
  fi
}

ensure_env_and_certs() {
  if [[ ! -f "${ENV_FILE}" ]]; then
    echo "[INIT] Creating .env from .env.example..."
    cp "${ROOT_DIR}/.env.example" "${ENV_FILE}"
  fi
  "${ROOT_DIR}/security/gen_certs.sh"
}

run_simulation_pipeline() {
  echo "[ML] Running TinyML training & int8 inference..."
  PYTHONPATH="${ROOT_DIR}" python3 "${ROOT_DIR}/tinyml/train_and_quantize.py"
  PYTHONPATH="${ROOT_DIR}" python3 "${ROOT_DIR}/tinyml/infer.py"

  echo "[SIM] Running fault-injector scenarios (normal, high_load, low_stall, reset, wan_drop)..."
  if python3 -c "import paho.mqtt" >/dev/null 2>&1; then
    PYTHONPATH="${ROOT_DIR}" python3 "${ROOT_DIR}/simulator/fault_injector.py" --scenario all --live
  else
    echo "[SIM] paho-mqtt not installed on host; running deterministic dry-run..."
    PYTHONPATH="${ROOT_DIR}" python3 "${ROOT_DIR}/simulator/fault_injector.py" --scenario all
  fi
}

case "${CMD}" in
  start)
    check_prereqs
    ensure_env_and_certs
    echo "[DOCKER] Starting Mosquitto, InfluxDB, Node-RED, and Grafana..."
    docker compose --env-file "${ENV_FILE}" -f "${COMPOSE_FILE}" up -d --wait
    run_simulation_pipeline
    echo ""
    echo "================================================================"
    echo " Smart Energy Monitor Simulation Running"
    echo "  - Grafana   : http://localhost:3000"
    echo "  - Node-RED  : http://localhost:1880"
    echo "  - InfluxDB  : http://localhost:8086"
    echo "  - Mosquitto : mqtts://localhost:8883 (mTLS)"
    echo "================================================================"
    ;;
  stop)
    docker compose --env-file "${ENV_FILE}" -f "${COMPOSE_FILE}" down
    ;;
  reset)
    docker compose --env-file "${ENV_FILE}" -f "${COMPOSE_FILE}" down -v
    rm -rf "${ROOT_DIR}/certificates"
    echo "[RESET] Containers, volumes, and local certificates purged."
    ;;
  status)
    docker compose --env-file "${ENV_FILE}" -f "${COMPOSE_FILE}" ps
    ;;
  logs)
    docker compose --env-file "${ENV_FILE}" -f "${COMPOSE_FILE}" logs -f --tail=100
    ;;
  *)
    echo "Usage: $0 {start|stop|reset|status|logs}" >&2
    exit 1
    ;;
esac
