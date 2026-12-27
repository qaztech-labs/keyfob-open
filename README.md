# QAZTECH Keyfob: open hardware notes and examples

Public companion repository for the QAZTECH Keyfob, a pocket device that flags hidden Wi-Fi cameras, Bluetooth trackers separated from their owner, and evil-twin Wi-Fi networks on 2.4 GHz.

This repository holds what builders need to understand the device: the system block diagram, a module-level bill of materials, the on-air behaviour, and small ESP-IDF examples. The full keyfob firmware will be published here under GPL-3.0 after the Kickstarter campaign, before shipping.

- Demo (unedited single take, 8 min 38 s): https://youtu.be/Diu_YUT-eBQ
- Kickstarter (launch January 12, 2027): https://www.kickstarter.com/projects/hybttechnologies/qaztech-keyfob-finds-hidden-cameras-trackers-fake-wi-fi

## What is open, and when

| Open now | Before shipping (after the Kickstarter campaign) |
|---|---|
| Block diagram, module-level BOM | Full keyfob firmware under GPL-3.0 |
| On-air behaviour and security design (below) | |
| ESP-IDF examples under Apache-2.0 | |

Signing keys, other key material and production design data are never published.

## Hardware (prototype)

See `docs/block-diagram.svg` and `hardware/BOM.csv`.

- ESP32-S3, dual-core Xtensa LX7 at 240 MHz, 8 MB PSRAM, 32 MB flash
- Wi-Fi 2.4 GHz, Bluetooth LE 5
- 2.06" AMOLED touch display, 410 x 502
- Real-time clock, speaker, microphone
- Rechargeable battery, USB-C

## On-air behaviour

- Never joins a Wi-Fi network, never runs an access point, has no IP address and no open ports.
- Bluetooth scanning is passive (listen-only).
- Transmits only Wi-Fi probe requests during scans, and Link traffic to a paired keyfob.
- Never jams, deauthenticates or attacks any device.
- No cloud, no account, no phone app. All decisions are made on the device.

## Link security

- Per-device X25519 key pairs; pairing confirmed by comparing a 6-digit code.
- AES-256-GCM on every message and voice chunk; replayed messages are rejected.

## What it cannot see

Wired cameras, switched-off cameras, cameras that only record to an SD card, cameras on 4G, and anything on 5 GHz Wi-Fi.

## Firmware stack

C / C++, ESP-IDF, FreeRTOS, LVGL. Prototype firmware v21 runs without Secure Boot, flash encryption or debug lock; these are planned for production units.

## Examples

- `examples/ble_passive_listen`: a minimal ESP-IDF (NimBLE) passive scanner that prints nearby Bluetooth LE advertisers with their RSSI. It shows the listen-only scanning mode the keyfob uses. It is not the keyfob's tracker detection.

## Licence

Examples and documentation in this repository: Apache-2.0. Keyfob firmware, when published: GPL-3.0. QAZTECH® is a UK registered trade mark owned by AISC Technologies Ltd and used by HYBT Technologies, Inc. under licence. ESP32 and ESP-IDF are trademarks of Espressif Systems.

## Security

See SECURITY.md in this organization, or write to rd@qaz.tech.
