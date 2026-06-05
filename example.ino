#include "SoftwareSerialMesh.h"

// Initialize the Mesh class instance using specific IO mapping:
// Hardware Wiring Layout: (RX_ToMaster=10, TX_ToMaster=11, RX_FromSlave=12, TX_FromSlave=13)
SoftwareSerialMesh mesh(10, 11, 12, 13);

unsigned long lastTransmissionTime = 0;
const unsigned long sendInterval = 5000; // Generate local sensor broadcasts every 5 seconds

void setup() {
    // Open communication to your PC Serial Monitor
    Serial.begin(115200);
    delay(2000); // Guard window for terminal initialization

    Serial.println(F("\n=== SoftwareSerialMesh System Initialization ==="));
    Serial.println(F("Specify Hardware Runtime Protocol: Send 'M' for Master, 'S' for Slave/Repeater"));

    // Poll the hardware buffer until user responds via terminal input
    while (!Serial.available()) {}
    char configurationChoice = Serial.read();

    if (configurationChoice == 'M' || configurationChoice == 'm') {
        mesh.begin(true, 0); // Initialize as base station collector node
        Serial.println(F("Runtime Mode Asserted: [ MESH MASTER BASE STATION ]"));
    } else {
        Serial.println(F("Enter a unique Node Identifier for this Slave unit (Select '1' through '9'):"));
        while (!Serial.available()) {}
        char parsedIdDigit = Serial.read();
        uint8_t assignedId = 1; // Fallback safe ID index

        if (parsedIdDigit >= '1' && parsedIdDigit <= '9') {
            assignedId = parsedIdDigit - '0';
        }

        mesh.begin(false, assignedId); // Initialize as a routing worker element
        Serial.print(F("Runtime Mode Asserted: [ SLAVE ROUTER ] - Assigned Node ID: "));
        Serial.println(mesh.getNodeId());
    }

    // Flush any leftover carriage returns from the hardware buffer
    while(Serial.available()) { Serial.read(); }
    Serial.println(F("Network Core Online. Routing operations running...\n"));
}

void loop() {
    MeshPacket interceptedPacket;

    // Part 1: Network Surveillance & Active Line Monitoring Loop
    if (mesh.checkNetwork(interceptedPacket)) {
        if (mesh.isMasterNode()) {
            // Master Terminal Output Representation
            Serial.print(F("[DATA INBOUND - Node #"));
            Serial.print(interceptedPacket.sourceId);
            Serial.print(F("] -> Routed via Node #"));
            Serial.print(interceptedPacket.relayId);
            Serial.print(F(" (Total Hops: "));
            Serial.print(interceptedPacket.hopCount);
            Serial.print(F(") -> Payload: "));
            Serial.println(interceptedPacket.payload);
        } else {
            // Slave Routing Pipeline Node Action
            Serial.print(F("[MESH ROUTING] Intercepted payload from Node #"));
            Serial.print(interceptedPacket.sourceId);
            Serial.println(F(". Forwarding packet towards base station master..."));

            mesh.relay(interceptedPacket); // Proxy execution block passing data forward
        }
    }

    // Part 2: Local Telemetry Generation Loop (Restricted to non-master nodes)
    if (!mesh.isMasterNode()) {
        unsigned long currentTimestamp = millis();
        if (currentTimestamp - lastTransmissionTime >= sendInterval) {
            lastTransmissionTime = currentTimestamp;

            // Collect mock data profile (Reading state of Analog input pin A0)
            String compiledTelemetry = "Node_" + String(mesh.getNodeId()) + "_A0=" + String(analogRead(A0));

            mesh.send(compiledTelemetry); // Transmit package upstream to neighbor node
            Serial.print(F("Local broadcast dispatched: \""));
            Serial.print(compiledTelemetry);
            Serial.println(F("\""));
        }
    }
}