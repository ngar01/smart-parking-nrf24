<div align="center">

# 🚗 Smart Parking Management System

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-ESP32%20%7C%20Arduino-blue)]()
[![RTOS](https://img.shields.io/badge/RTOS-FreeRTOS-green)]()
[![Protocol](https://img.shields.io/badge/wireless-NRF24L01-orange)]()
[![Status](https://img.shields.io/badge/status-prototype--validated-brightgreen)]()

**Automated parking slot detection and access control system  
using wireless sensor networks and real-time embedded software.**

*Academic Project — ESPRIT Engineering School | Sept. 2022 – Nov. 2022*

</div>

---

## 🎯 Problem Statement

Urban parking inefficiency forces drivers to spend **20+ minutes** searching for available spots, causing:
- 🚦 Increased traffic congestion
- 💨 Unnecessary CO₂ emissions
- 😤 Degraded urban mobility

**This system automates parking slot detection and barrier control in real time.**

---

## 🏗️ System Architecture
```
┌─────────────────────────────────────────────┐
│               PARKING ZONE                  │
│                                             │
│  [Slot A]   [Slot B]   [Slot C]             │
│     │           │          │                │
│  [NRF Node] [NRF Node] [NRF Node]           │
│       └─────────┴──────────┘                │
│               │ NRF24L01 (2.4GHz)           │
│               ▼                             │
│        [ESP32 Gateway]  ←── Remotes         │
│               │                             │
│        [Barrier Gate]                       │
└─────────────────────────────────────────────┘
```

---

## ⚙️ Technical Highlights

| Feature | Implementation |
|---------|---------------|
| Wireless | NRF24L01 @ 2.4GHz, 100m+ range |
| Real-Time | FreeRTOS tasks + priority scheduling |
| Collision handling | Custom arbitration protocol |
| Interrupts | Hardware ISR + FreeRTOS queue |
| Modularity | Plugin-ready for camera, payment, ANPR |

---

## 🛠️ Tech Stack

- **MCU :** ESP32 (gateway) · Arduino Nano (nodes)
- **Wireless :** NRF24L01+
- **RTOS :** FreeRTOS
- **Language :** C / C++
- **Build :** PlatformIO
- **Sensors :** HC-SR04 Ultrasonic
- **Actuator :** Servo motor (barrier)

---

## 📁 Repository Structure
```
smart-parking-system/
├── firmware/
│   ├── gateway/     ← ESP32 master (FreeRTOS)
│   └── node/        ← Arduino sensor nodes
├── hardware/        ← Schematics, BOM
├── tests/           ← Unit, integration, simulation
├── docs/            ← Architecture, protocol, test reports
└── scripts/         ← Automation
```

---

## 📊 Validated Metrics

| Test | Result |
|------|--------|
| Wireless range | ✅ 100m+ |
| Barrier cycles | ✅ 500+ without failure |
| Collision handling | ✅ 0 conflicts / 200 simulated events |
| Slot detection latency | ✅ < 50ms end-to-end |

---

## 📖 Documentation

- [System Architecture](docs/architecture/system_overview.md)
- [WSN Protocol](docs/architecture/wsn_protocol.md)
- [FreeRTOS Tasks](docs/architecture/freertos_task_diagram.md)
- [Range Test Results](docs/testing/range_test_results.md)
- [Stress Test Report](docs/testing/stress_test_report.md)

---

## 📄 License

MIT — see [LICENSE](LICENSE)