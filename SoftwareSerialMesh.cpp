/*******************************************************************************
* @file       SoftwareSerialMesh.cpp
 * @author     Merz Mostafaei
 * @date       June 2026
 * @project    SoftwareSerialMesh
 * * @brief      Implementation of the SoftwareSerialMesh networking stack.
 * * @details    Handles background switching between virtual UART instances using
 * SoftwareSerial's listen() mechanic. Manages packet stream
 * validation, byte-shifting for line noise rejection, and the proxy
 * forwarding of foreign payloads toward the Master Base Station.
 * * @copyright  Copyright (c) 2026 Merz Mostafaei. All rights reserved.
 ******************************************************************************/

#include "SoftwareSerialMesh.h"
// Instantiate the upstream and downstream virtual UART ports
SoftwareSerialMesh::SoftwareSerialMesh(uint8_t rxToMaster, uint8_t txToMaster, uint8_t rxFromSlave, uint8_t txFromSlave) {
    _toMasterSerial = new SoftwareSerial(rxToMaster, txToMaster);
    _fromSlaveSerial = new SoftwareSerial(rxFromSlave, txFromSlave);
    memset(_discoveredSlaves, 0, sizeof(_discoveredSlaves));
}

// Open serial links based on designated node status
void SoftwareSerialMesh::begin(bool isMaster, uint8_t nodeId) {
    _isMaster = isMaster;
    _nodeId = isMaster ? 0 : nodeId;

    if (_isMaster) {
        _fromSlaveSerial->begin(9600);
    } else {
        _toMasterSerial->begin(9600);
        _fromSlaveSerial->begin(9600);
    }
}

// Scans the downstream serial port for packets arriving from lower-tier nodes
bool SoftwareSerialMesh::checkNetwork(MeshPacket& outputPacket) {
    _fromSlaveSerial->listen(); // Switch MCU focus to read from downstream channel

    if (_fromSlaveSerial->available() >= 5) { // Minimum baseline header size
        if (_fromSlaveSerial->peek() == '$') {
            _fromSlaveSerial->readBytes((char*)&outputPacket, 5);

            if (outputPacket.dataLength > 0 && outputPacket.dataLength <= 32) {
                _fromSlaveSerial->readBytes(outputPacket.payload, outputPacket.dataLength);
                outputPacket.payload[outputPacket.dataLength] = '\0'; // Force string terminator

                // If this is the Master station, track dynamic node discovery
                if (_isMaster && !_discoveredSlaves[outputPacket.sourceId]) {
                    _discoveredSlaves[outputPacket.sourceId] = true;
                }
                return true; // Valid multi-hop packet processed successfully
            }
        } else {
            _fromSlaveSerial->read(); // Drop byte to clear framing misalignment or line noise
        }
    }
    return false;
}

// Bundles a local string and injects it into the upstream mesh path towards Master
void SoftwareSerialMesh::send(String message) {
    if (_isMaster) return; // Master node does not generate downstream telemetry packets

    MeshPacket txPacket;
    txPacket.marker = '$';
    txPacket.sourceId = _nodeId;
    txPacket.relayId = _nodeId;
    txPacket.hopCount = 1; // Initial hop tier
    txPacket.dataLength = message.length();
    if (txPacket.dataLength > 32) txPacket.dataLength = 32; // Hard memory cap safety boundary

    message.getBytes((unsigned char*)txPacket.payload, txPacket.dataLength + 1);

    _toMasterSerial->listen(); // Switch focus to transmission channel
    _toMasterSerial->write((uint8_t*)&txPacket, 5 + txPacket.dataLength);
}

// Increments hop count, overrides relay data, and passes foreign packet forward
void SoftwareSerialMesh::relay(MeshPacket& packet) {
    if (_isMaster) return;

    packet.relayId = _nodeId; // Timestamp our ID as the newest proxy carrier
    packet.hopCount++;         // Advance transmission generation metric

    _toMasterSerial->listen(); // Force focus upstream
    _toMasterSerial->write((uint8_t*)&packet, 5 + packet.dataLength);
}