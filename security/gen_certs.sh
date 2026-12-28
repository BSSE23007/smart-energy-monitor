#!/usr/bin/env bash
set -euo pipefail

# Generates local OpenSSL mTLS PKI into ./certificates (gitignored).
# Usage: ./security/gen_certs.sh [--force]

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CERT_DIR="${ROOT_DIR}/certificates"
FORCE="${1:-}"

if [[ -f "${CERT_DIR}/ca.crt" && -f "${CERT_DIR}/mosquitto.crt" && "${FORCE}" != "--force" ]]; then
  echo "[mTLS] Certificates already exist in ${CERT_DIR}. Pass --force to regenerate."
  exit 0
fi

mkdir -p "${CERT_DIR}"
chmod 700 "${CERT_DIR}"

echo "[mTLS] Generating Root CA (RSA-4096)..."
openssl req -x509 -new -nodes -newkey rsa:4096 -sha256 -days 365 \
  -keyout "${CERT_DIR}/ca.key" \
  -out "${CERT_DIR}/ca.crt" \
  -subj "/C=PK/ST=Punjab/L=Lahore/O=ITU-SE461T/OU=SmartEnergyMonitor/CN=SEM-Root-CA" \
  2>/dev/null

cat > "${CERT_DIR}/mosquitto-ext.cnf" << 'EOF'
basicConstraints=CA:FALSE
keyUsage=digitalSignature,keyEncipherment
extendedKeyUsage=serverAuth
subjectAltName=DNS:mosquitto,DNS:localhost,IP:127.0.0.1
EOF

echo "[mTLS] Generating Mosquitto server certificate..."
openssl req -new -nodes -newkey rsa:2048 \
  -keyout "${CERT_DIR}/mosquitto.key" \
  -out "${CERT_DIR}/mosquitto.csr" \
  -subj "/C=PK/ST=Punjab/L=Lahore/O=ITU-SE461T/OU=Broker/CN=mosquitto" \
  2>/dev/null

openssl x509 -req -in "${CERT_DIR}/mosquitto.csr" \
  -CA "${CERT_DIR}/ca.crt" -CAkey "${CERT_DIR}/ca.key" -CAcreateserial \
  -out "${CERT_DIR}/mosquitto.crt" -days 365 -sha256 \
  -extfile "${CERT_DIR}/mosquitto-ext.cnf" \
  2>/dev/null

gen_client_cert() {
  local cn="$1"
  echo "[mTLS] Generating client certificate for CN=${cn}..."
  openssl req -new -nodes -newkey rsa:2048 \
    -keyout "${CERT_DIR}/${cn}.key" \
    -out "${CERT_DIR}/${cn}.csr" \
    -subj "/C=PK/ST=Punjab/L=Lahore/O=ITU-SE461T/OU=Device/CN=${cn}" \
    2>/dev/null

  openssl x509 -req -in "${CERT_DIR}/${cn}.csr" \
    -CA "${CERT_DIR}/ca.crt" -CAkey "${CERT_DIR}/ca.key" -CAcreateserial \
    -out "${CERT_DIR}/${cn}.crt" -days 365 -sha256 \
    2>/dev/null
}

gen_client_cert "esp32-sem-01"
gen_client_cert "nodered-gw"
gen_client_cert "sim-client"

rm -f "${CERT_DIR}"/*.csr "${CERT_DIR}"/*.cnf "${CERT_DIR}"/*.srl
chmod 600 "${CERT_DIR}"/*.key
chmod 644 "${CERT_DIR}"/*.crt
echo "[mTLS] PKI generation complete in ${CERT_DIR}."
