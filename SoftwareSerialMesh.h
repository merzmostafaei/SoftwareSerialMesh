/*******************************************************************************
* @file       SoftwareSerialMesh.h
 * @author     Merz Mostafaei
 * @date       June 2026
 * @project    SoftwareSerialMesh
 * * @brief      Header file for a lightweight, decentralized multi-hop mesh
 * network stack built on top of Arduino's SoftwareSerial.
 * * @details    This library enables point-to-point data relaying across multiple
 * Arduino nodes using basic digital pins. It automatically handles
 * packet framing, hop-counting, dynamic node detection, and active
 * channel listening management between upstream and downstream links.
 * * @copyright  Copyright (c) 2026 Merz Mostafaei. All rights reserved.
 ******************************************************************************/

#ifndef SOFTWARESERIALMESH_SOFTWARESERIALMESH_H
#define SOFTWARESERIALMESH_SOFTWARESERIALMESH_H
#include <Arduino.h>
#include <SoftwareSerial.h>

// Packet structure for multi-hop mesh data framing
struct __attribute__((packed)) MeshPacket {
    char     marker;       // Sync character, always '$'
    uint8_t  sourceId;     // Node ID of the original data creator
    uint8_t  relayId;      // Node ID of the last device that repeated this packet
    uint8_t  hopCount;     // Total number of hops traversed in the network
    uint8_t  dataLength;   // Length of the active payload text
    char     payload[32];  // Text content buffer (max 32 characters)
};

class SoftwareSerialMesh {
private:
    bool            _isMaster;
    uint8_t         _nodeId;
    SoftwareSerial* _toMasterSerial;
    SoftwareSerial* _fromSlaveSerial;
    bool            _discoveredSlaves[256];

public:
    // Constructor to configure routing port pins
    SoftwareSerialMesh(uint8_t rxToMaster, uint8_t txToMaster, uint8_t rxFromSlave, uint8_t txFromSlave);

    // Core Network Stack Methods
    void begin(bool isMaster, uint8_t nodeId);
    bool checkNetwork(MeshPacket& outputPacket);
    void send(String message);
    void relay(MeshPacket& packet);

    // Auxiliary Node Inquiries
    bool isMasterNode() const { return _isMaster; }
    uint8_t getNodeId() const { return _nodeId; }
};


#endif //SOFTWARESERIALMESH_SOFTWARESERIALMESH_H
