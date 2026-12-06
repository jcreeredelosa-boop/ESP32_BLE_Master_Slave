#include <Arduino.h>
#include <NimBLEDevice.h>

// Slave 1 configuration
#define DEVICE_NAME "ESP32_SLAVE_1"
#define LED_PIN 2

// These UUIDs MUST match the Master.
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"


// CALLBACK: RECEIVE COMMANDS FROM MASTER
class CommandCallbacks : public NimBLECharacteristicCallbacks {

    void onWrite(NimBLECharacteristic* characteristic) override {

        std::string receivedValue = characteristic->getValue();

        String command = String(receivedValue.c_str());

        command.trim();
        command.toUpperCase();

        Serial.println();
        Serial.print("Received command: ");
        Serial.println(command);

        if (command == "ON") {

            digitalWrite(LED_PIN, HIGH);

            Serial.println("LED STATUS: ON");

        } else if (command == "OFF") {

            digitalWrite(LED_PIN, LOW);

            Serial.println("LED STATUS: OFF");

        } else {

            Serial.println("Unknown command. Use ON or OFF.");
        }
    }
};

class ServerCallbacks : public NimBLEServerCallbacks {

    void onConnect(NimBLEServer* server) override {
        Serial.println("MASTER CONNECTED TO SLAVE 1");
    }

    void onDisconnect(NimBLEServer* server) override {
        Serial.println("MASTER DISCONNECTED FROM SLAVE 1");

        NimBLEDevice::startAdvertising();
    }
};
// SETUP
void setup() {

    Serial.begin(115200);

    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, LOW);

    Serial.println();
    Serial.println("================================");
    Serial.println("       ESP32 BLE SLAVE 1");
    Serial.println("================================");

    // Initialize BLE.
    NimBLEDevice::init(DEVICE_NAME);

    // Create BLE server.
    NimBLEServer* server = NimBLEDevice::createServer();

    server->setCallbacks(new ServerCallbacks());

    // Create BLE service.
    NimBLEService* service =
        server->createService(SERVICE_UUID);

    // Create writable characteristic.
    NimBLECharacteristic* characteristic =
        service->createCharacteristic(
            CHARACTERISTIC_UUID,
            NIMBLE_PROPERTY::READ |
            NIMBLE_PROPERTY::WRITE
        );

    // Initial characteristic value.
    characteristic->setValue("READY");

    // Register callback.
    characteristic->setCallbacks(new CommandCallbacks());

    // Start service.
    service->start();

    // Configure BLE advertising.
    NimBLEAdvertising* advertising =
        NimBLEDevice::getAdvertising();

    advertising->addServiceUUID(SERVICE_UUID);

    advertising->start();

    // Display device information.
    Serial.println();
    Serial.println("=== SLAVE 1 READY ===");

    Serial.print("Device name: ");
    Serial.println(DEVICE_NAME);

    Serial.print("BLE address: ");
    Serial.println(
        NimBLEDevice::getAddress().toString().c_str()
    );

    Serial.println("Advertising...");
    Serial.println("Waiting for Master commands...");
}


// MAIN LOOP
void loop() {

    // BLE callbacks handle incoming commands.
}
