# Technical & Operational Risk Register

| Risk ID | Risk Description | Likelihood | Impact | Mitigation |
| :--- | :--- | :---: | :---: | :--- |
| R-01 | I2C address collision between dual INA219 modules | Medium | High | Bridge A0 solder pad on Ch2 to `0x41`; Ch1 remains `0x40`; SSD1306 at `0x3C`. |
| R-02 | Inductive flyback / relay chatter on 12V BLDC inrush | High | Medium | 1500 ms `INRUSH_GRACE` window + hysteresis + flyback diode on relay coil. |
| R-03 | mTLS certificate or `.env` secret committed to Git | Medium | Critical | `certificates/` and `.env` in `.gitignore` + Gitleaks CI secret scan. |
| R-04 | Corrupted or downgraded OTA firmware bricks device | Low | Critical | HMAC-SHA256 manifest verification, semver anti-rollback, and `last_good` auto-rollback. |
| R-05 | Lab hardware bench access unavailable before Dec 31 | Medium | Medium | Native HAL tests + physics simulator + strict `Not Yet Verified` honesty tagging. |
