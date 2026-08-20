
# Security Policy

The **ByteBites** project takes the security of its IoT firmware, embedded dashboard, REST APIs, and network protocols seriously.

> [!NOTE]
> **Maintainer Notice**: This project is developed and maintained by [**Gabriel Martin G. Guillergan** (@gmguillergan)](https://github.com/gmguillergan). As a solo-maintained open-source IoT project, please allow reasonable time for issue review, hardware reproduction, and patch releases.

We sincerely appreciate the efforts of security researchers and the community in helping keep ByteBites safe and reliable.

---

## Supported Versions

Only the latest release and the active `main` branch receive security patches.

| Version / Branch | Supported          | Notes |
| :---             | :---:              | :---  |
| `main`           | :white_check_mark: | Actively maintained with the latest fixes |
| `>= 1.0.0`       | :white_check_mark: | Supported for critical security updates |
| `< 1.0.0`        | :x:                | Deprecated development builds; no longer supported |

---

## Scope & Threat Model

ByteBites is an IoT Smart Canteen and Waste Management System powered by the ESP32 microcontroller using `ESPAsyncWebServer`, `ArduinoJson`, embedded UI assets stored in `PROGMEM`, and Wi-Fi networking.

### In-Scope
- **Firmware Security**: Memory corruption, buffer/integer overflows, stack or heap exhaustion in ESP32 C++ firmware.
- **Embedded Web Server & REST APIs**: Flaws in endpoints (`/api/status`, `/api/reserve`, `/api/clear_table`, `/api/open_bin`, `/api/config`, `/api/trigger_reservation`), including improper input validation, race conditions, or unhandled exceptions triggering panics/reboots.
- **Embedded Dashboard**: Cross-Site Scripting (XSS), injection flaws, or improper client-side state handling served from `PROGMEM`.
- **Networking & Access Point**: Vulnerabilities in Wi-Fi Station (STA) mode and SoftAP fallback routines.
- **Denial of Service (DoS)**: Remote crashes, infinite loops, or server starvation triggered via malformed network traffic.

### Out-of-Scope
- Physical attacks requiring direct board access, JTAG debugging, or flash memory extraction.
- Social engineering, phishing, or physical compromise of project maintainers or contributors.
- Flaws purely within upstream frameworks (ESP-IDF, Arduino Core) unless a direct, exploitable vector exists in ByteBites.
- Radio frequency (RF) jamming or localized wireless interference.

---

## Reporting a Vulnerability

If you discover a security issue or potential vulnerability in ByteBites, please disclose it responsibly.

> [!WARNING]
> **Please do NOT open public GitHub issues, discussions, or pull requests for undisclosed vulnerabilities.**

### Contact Channels

- **Primary Email**: [riel@gmguillergan.com](mailto:riel@gmguillergan.com)
- **Keybase**: [gmguillergan](https://keybase.io/gmguillergan) *(Encrypted Chat & Messages)*
- **PGP Key ID**: `CC6EFF965CC439DD`
- **PGP Key URL**: [https://github.com/gmguillergan.gpg](https://github.com/gmguillergan.gpg)

### Encrypting Your Report (Recommended)

To protect sensitive vulnerability data in transit, you are encouraged to encrypt your email using the maintainer's PGP key:

```bash
# Import key via GitHub
curl -s https://github.com/gmguillergan.gpg | gpg --import

# Or import via Keybase
curl -s https://keybase.io/gmguillergan/pgp_keys.asc | gpg --import
```

Verify the imported key ID:

```bash
gpg --list-keys CC6EFF965CC439DD

```

---

## What to Include in Your Report

To help triage and address the issue quickly, please provide:

1. **Vulnerability Summary**: A concise description and potential impact (e.g., Buffer Overflow, Remote DoS, Stored XSS).
2. **Affected Component(s)**: Specific source files (e.g., `src/main.cpp`, `include/config.h`, `include/dashboard_html.h`), API routes, or hardware setups.
3. **Reproduction Steps**: Clear step-by-step instructions or a minimal Proof of Concept (PoC).
4. **Environment**: ESP32 board variant, PlatformIO build flags, framework version, and client/browser used.
5. **Suggested Fix**: A proposed patch or mitigation (if available).

---

## Response & Disclosure Process


1. You will receive an initial response within **48 to 72 hours**.
2. The issue will be verified against ESP32 hardware environments.
3. A patch will be developed, tested, and staged for release.
4. Once merged into `main`, a security advisory and release notes will be published.
5. You will be credited in the release notes and advisories (unless you prefer to remain anonymous).

---

## Deployment Best Practices for Users

If you are running ByteBites in your own environment:

* Update default Wi-Fi and SoftAP passwords in `include/config.h` before flashing.
* Never commit private network passwords or API tokens to public Git repositories.
* Run IoT microcontrollers on an isolated VLAN or guest network.
* Regularly pull and build from the `main` branch for the latest security and stability updates.

---

## Responsible Research & Safe Harbor

We consider security research conducted in accordance with this policy to be authorized and lawful. 

We will not initiate or pursue legal action under applicable cybersecurity and data protection laws, including the **Philippine Cybercrime Prevention Act of 2012 (Republic Act No. 10175)** and the **Data Privacy Act of 2012 (Republic Act No. 10173)**, against security researchers who:

- Act in good faith to avoid privacy violations, data destruction, and service degradation.
- Provide the maintainer reasonable time for investigation and remediation before disclosing findings publicly.
- Limit testing strictly to demonstrating proof-of-concept without exploiting the vulnerability.
- Comply with ethical disclosure principles and applicable laws within the jurisdiction of the Republic of the Philippines.