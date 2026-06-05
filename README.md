# SoftwareSerialMesh

Developed by **Merz Mostafaei** · June 2026

[![Arduino Compile](https://img.shields.io/badge/Arduino-Library-00979D.svg?style=flat-square&logo=arduino)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg?style=flat-square)](LICENSE)

`SoftwareSerialMesh` is a lightweight, decentralized, multi-hop mesh networking library for Arduino. It sits directly on top of the standard `SoftwareSerial` driver, transforming simple point-to-point software UART connections into a resilient data-relaying network.

With this library, distant **Slave** nodes can dynamically pass telemetry data hand-to-hand through closer neighbors until it safely reaches a centralized **Master Base Station**.

---

## 🛰️ How It Works (Multi-Hop Routing)

Traditional serial communication only works between two devices. `SoftwareSerialMesh` solves this limitation by creating a linear/tree mesh topology. Each node maintains two virtual serial links: one facing upstream (toward the Master) and one facing downstream (collecting data from further Slaves).

```text
 [ Slave 2 ] ---------> [ Slave 1 ] ---------> [ Master Base Station ]
 (Hop Count: 2)         (Hop Count: 1)         (Central Data Collector)