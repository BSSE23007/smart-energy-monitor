# CI/CD & Security Pipeline Documentation
- Workflow: `.github/workflows/ci.yml`
- Stages:
  1. `pio test -e native` (C++17 Relay FSM, CBOR/JSON, RingBuffer)
  2. `unittest` (SP-02 Shadow, Simulator, TinyML int8, Signed OTA Rollback)
  3. SAST (`bandit -r backend ota simulator tinyml -ll`)
  4. Secret Scanning (`gitleaks/gitleaks-action@v2`)
  5. Container Config Scan (`trivy config docker/`)
