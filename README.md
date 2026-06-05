# SoftwareSerialMesh

Developed by **Merz Mostafaei** · June 2026

[![Arduino Compile](https://img.shields.io/badge/Arduino-Library-00979D.svg?style=flat-square&logo=arduino)](https://www.arduino.cc/)
[![License](https://img.shields.io/badge/License-MIT-blue.svg?style=flat-square)](LICENSE)

`SoftwareSerialMesh` is a lightweight, decentralized, multi-hop mesh networking library for Arduino. It sits directly on top of the standard `SoftwareSerial` driver, transforming simple point-to-point software UART connections into a resilient data-relaying network.

With this library, distant **Slave** nodes can dynamically pass telemetry data hand-to-hand through closer neighbors until it safely reaches a centralized **Master Base Station**.

---

## 🔌 Hardware Wiring Diagram

Each relay node requires a crossing configuration between its local Upstream/Downstream pin-pairs and its neighbor's hardware ports.

```text
       [ Slave Node 2 ]                     [ Slave Node 1 ]
   +-----------------------+            +-----------------------+
   | (10) RX_ToMaster      | <--------  |                       |
   | (11) TX_ToMaster      | ---------> | (12) RX_FromSlave     |
   |                       |            | (13) TX_FromSlave     |
   +-----------------------+            +-----------------------+
   |  GND                  | <========> |  GND                  |
   +-----------------------+            +-----------------------+

⚠️ CRITICAL: A shared common ground connection (GND) is strictly required across all node hardware modules to eliminate line-noise and floating reference voltages.
````
## 🛠️ API Reference

### `SoftwareSerialMesh(uint8_t rxToMaster, uint8_t txToMaster, uint8_t rxFromSlave, uint8_t txFromSlave)`
Instantiates the mesh object and defines the digital pins allocated for the virtual upstream and downstream UART instances.

### `void begin(bool isMaster, uint8_t nodeId)`
Opens the serial lines at a baseline speed of **9600 Baud**. Initializes system role status flags. Master nodes automatically register as ID `0`.

### `bool checkNetwork(MeshPacket& outputPacket)`
Shifts `SoftwareSerial` focus downstream to listen for child packets. Returns `true` if an incoming packet matches the synchronization framing marker (`$`) and successfully populates the reference struct variable.

### `void send(String message)`
Generates a fresh local telemetry data packet. Automatically caps string length boundaries to 32 characters as a hard memory safety limit, sets the initial hop tier metric to `1`, forces internal focus upstream, and pushes the data down the line.

### `void relay(MeshPacket& packet)`
Increments the packet's `hopCount` tracking metric, overrides the `relayId` block with the current node's structural ID, forces the serial focus upstream, and proxies the foreign telemetry array forward toward the master base station.

---

## 📚 Dependencies & Attribution

This library is built on top of the official Arduino `SoftwareSerial` library.
* **SoftwareSerial Core:** Licensed under the [GNU Lesser General Public License (LGPL v2.1)](https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html).
* **SoftwareSerialMesh:** This derivative/wrapper library is independently licensed under the **MIT License** as permitted by LGPL terms for separate modules.