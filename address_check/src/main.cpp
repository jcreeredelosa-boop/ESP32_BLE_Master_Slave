#include <BLEDevice.h>

void setup() {
  Serial.begin(115200);
  delay(1000);

  BLEDevice::init("ESP32_ADDRESS_CHECK");

  Serial.println();
  Serial.println("=== ESP32 BLE ADDRESS CHECK ===");
  Serial.print("BLE MAC Address: ");
  Serial.println(BLEDevice::getAddress().toString().c_str());
  Serial.println("Record this address and label the board's role.");
}

void loop() {
  // No repeated action is required.
}
