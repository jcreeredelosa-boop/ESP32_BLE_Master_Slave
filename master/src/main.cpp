  #include <Arduino.h>
  #include <NimBLEDevice.h>

  // Shared UUIDs: these MUST match the Slave sketches.
  #define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
  #define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

  #define BUTTON_PIN 18
  #define USE_SLAVE_3 false

  // Replace these placeholders with the actual BLE MAC addresses.
const char* SLAVE_ADDRESSES[] = {
    "cc:db:a7:3d:aa:22",  // Slave 1
    "30:76:f5:f7:bf:aa"   // Slave 2
};

const char* SLAVE_LABELS[] = {
    "Slave 1",
    "Slave 2"
};

const int SLAVE_COUNT = 2;

  struct SlaveConnection {
      NimBLEClient* client = nullptr;
      NimBLERemoteCharacteristic* characteristic = nullptr;
      bool connected = false;
  };

  SlaveConnection slaves[3];

  bool ledState = false;

  bool lastButtonReading = HIGH;
  bool stableButtonState = HIGH;

  unsigned long lastDebounceTime = 0;
  const unsigned long debounceInterval = 50;


  // CONNECT TO A SLAVE USING ITS BLE ADDRESS
  bool connectToSlave(int index) {

      Serial.println();
      Serial.print("Connecting to ");
      Serial.println(SLAVE_LABELS[index]);

      NimBLEAddress address(SLAVE_ADDRESSES[index]);

      slaves[index].client = NimBLEDevice::createClient();

      if (slaves[index].client == nullptr) {
          Serial.println("Failed to create BLE client.");
          return false;
      }

      if (!slaves[index].client->connect(address)) {
          Serial.println("Connection failed. Check address and power.");
          return false;
      }

      NimBLERemoteService* service =
          slaves[index].client->getService(
              NimBLEUUID(SERVICE_UUID)
          );

      if (service == nullptr) {
          Serial.println("Required BLE service was not found.");
          slaves[index].client->disconnect();
          return false;
      }

      slaves[index].characteristic =
          service->getCharacteristic(
              NimBLEUUID(CHARACTERISTIC_UUID)
          );

      if (slaves[index].characteristic == nullptr ||
          !slaves[index].characteristic->canWrite()) {

          Serial.println("Writable characteristic was not found.");
          slaves[index].client->disconnect();
          return false;
      }

      slaves[index].connected = true;

      Serial.print("Successfully connected to ");
      Serial.println(SLAVE_LABELS[index]);

      return true;
  }


  // SEND ON/OFF COMMAND TO ALL CONNECTED SLAVES
  void sendCommandToAll(const String& command) {

      Serial.println();
      Serial.print("MASTER COMMAND: ");
      Serial.println(command);

      for (int i = 0; i < SLAVE_COUNT; i++) {

          if (slaves[i].connected &&
              slaves[i].client != nullptr &&
              slaves[i].client->isConnected()) {

              bool success = slaves[i].characteristic->writeValue(
                  (uint8_t*)command.c_str(),
                  command.length(),
                  true
              );

              if (success) {
                  Serial.print("Sent ");
                  Serial.print(command);
                  Serial.print(" to ");
                  Serial.println(SLAVE_LABELS[i]);
              } else {
                  Serial.print("Failed to send command to ");
                  Serial.println(SLAVE_LABELS[i]);
              }

          } else {

              Serial.print(SLAVE_LABELS[i]);
              Serial.println(" is not connected.");

              slaves[i].connected = false;
          }
      }
  }


  // SETUP
  void setup() {

      Serial.begin(115200);

      pinMode(BUTTON_PIN, INPUT_PULLUP);

      Serial.println();
      Serial.println("================================");
      Serial.println("       ESP32 BLE MASTER");
      Serial.println("================================");

      // Initialize BLE.
      NimBLEDevice::init("ESP32_MASTER");

      // Scan for nearby BLE devices.
      Serial.println();
      Serial.println("Scanning for nearby BLE devices...");

      NimBLEScan* scanner = NimBLEDevice::getScan();

      scanner->setActiveScan(true);

      scanner->start(5, false);

      scanner->clearResults();

      Serial.println("Scan completed.");

      // Connect to configured Slaves by their BLE addresses.
      Serial.println();
      Serial.println("Connecting to configured Slaves...");

      for (int i = 0; i < SLAVE_COUNT; i++) {
          connectToSlave(i);
      }

      Serial.println();
      Serial.println("================================");
      Serial.println("MASTER READY");
      Serial.println("Press the button to toggle LEDs.");
      Serial.println("================================");
  }


  // MAIN LOOP
  void loop() {

      bool reading = digitalRead(BUTTON_PIN);

      // Detect button state changes.
      if (reading != lastButtonReading) {
          lastDebounceTime = millis();
      }

      // Debounce the pushbutton.
      if ((millis() - lastDebounceTime) > debounceInterval) {

          if (reading != stableButtonState) {

              stableButtonState = reading;

              // Trigger once when the button is pressed.
              if (stableButtonState == LOW) {

                  ledState = !ledState;

                  sendCommandToAll(
                      ledState ? "ON" : "OFF"
                  );
              }
          }
      }

      lastButtonReading = reading;
  }
