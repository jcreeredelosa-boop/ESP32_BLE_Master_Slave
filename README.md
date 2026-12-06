# ESP32 BLE Master–Slave System — PlatformIO / VS Code

This version is prepared for **Visual Studio Code + PlatformIO**, not Arduino IDE.

It contains separate PlatformIO projects for:
- `address_check/` — print each board's BLE MAC address
- `master/` — one BLE Master / Client
- `slave1/` — Slave 1 BLE Server
- `slave2/` — Slave 2 BLE Server
- `slave3_optional/` — optional third Slave

Video: https://drive.google.com/file/d/1JlGzJBBCtUTI_DeFXJitSxaWO9uWcDZJ/view

The required group configuration is **1 Master + 2 Slaves**.

## 1. Install VS Code and PlatformIO

1. Install Visual Studio Code.
2. Open VS Code → Extensions (`Ctrl+Shift+X`).
3. Search for **PlatformIO IDE** by PlatformIO.
4. Install it and wait for PlatformIO Core and toolchains to finish installing.
5. Restart VS Code if requested.
6. Extract this ZIP file.
7. In VS Code choose **File → Open Folder** and open the extracted `ESP32_BLE_Master_Slave_PlatformIO` folder.

Each device folder is its own PlatformIO project. Open one device folder at a time when building/uploading it.

## 2. Select the correct board

The supplied `platformio.ini` uses:
```ini
[env:esp32dev]
platform = espressif32@6.6.0
board = esp32dev
framework = arduino
monitor_speed = 115200
```
This is a common setting for the classic ESP32 Dev Module. If your board is a different ESP32 variant (S2, S3, C3, etc.), tell your instructor / check the exact board ID and change `board =` accordingly. The BLE library and multi-connection behavior can vary by chip and framework version.

The project pins Espressif32 platform 6.6.0 (Arduino-ESP32 2.x generation) for compatibility with the classic `ESP32 BLE Arduino` API used in the sketches.

## 3. Get each board's BLE MAC address

Do this separately for Master, Slave 1, Slave 2, and optional Slave 3.

1. In VS Code choose **File → Open Folder**.
2. Open the `address_check` folder from this extracted project.
3. Connect one ESP32 by USB.
4. In PlatformIO, select the correct environment / board if prompted.
5. Click **PlatformIO: Upload** (checkmark/right-arrow icon in the bottom toolbar, or open the PlatformIO sidebar → Project Tasks → `env:esp32dev` → General → Upload).
6. Open PlatformIO Serial Monitor (plug icon in the bottom toolbar, or Project Tasks → Monitor).
7. Confirm the monitor baud rate is 115200.
8. Record the printed BLE MAC address and label the board's role.
9. Repeat for every physical board.

The address-check sketch uses the BLE address returned by the ESP32 BLE library. The Slave sketch also prints its BLE address when advertising starts; use the exact address reported by the Slave if it differs from the address-check output.

Record addresses:

| Role | BLE MAC address |
|---|---|
| Master | __________________________ |
| Slave 1 | __________________________ |
| Slave 2 | __________________________ |
| Slave 3 (optional) | __________________________ |

## 4. Configure Slave 1 and Slave 2

Each Slave project has its own `src/main.cpp`.

- `slave1/src/main.cpp`: `#define DEVICE_NAME "ESP32_SLAVE_1"`
- `slave2/src/main.cpp`: `#define DEVICE_NAME "ESP32_SLAVE_2"`
- Optional third: `slave3_optional/src/main.cpp`: `#define DEVICE_NAME "ESP32_SLAVE_3"`

Open the `slave1` folder as the VS Code workspace, connect the Slave 1 board, then PlatformIO Upload. Open its Serial Monitor at 115200. Repeat for Slave 2 using the `slave2` folder and the second board.

Keep the Service UUID and Characteristic UUID identical in all projects.

## 5. Configure and upload the Master

1. Open the `master` folder as the VS Code workspace.
2. Open `src/main.cpp`.
3. Replace the first two placeholder entries in `SLAVE_ADDRESSES` with the actual Slave 1 and Slave 2 BLE addresses.
4. Leave `USE_SLAVE_3` as `false` unless your group has a third Slave.
5. Upload the Master project to the Master ESP32.
6. Wire the button between GPIO 18 and GND.
7. Open Serial Monitor at 115200.
8. Power the Slaves first, then the Master. Wait for both connection-success messages before pressing the button.

For a third Slave, set `USE_SLAVE_3 true`, enter its real address, and upload the Master again.

## 6. Wiring

### Master push button
- One button terminal → GPIO 18
- Other button terminal → GND
- Code uses `INPUT_PULLUP`; no external button resistor is needed.

### Each Slave LED
- GPIO 2 → 220Ω–330Ω resistor → LED long leg (anode)
- LED short leg (cathode) → GND

If GPIO 2 is not suitable for your specific board, choose another safe GPIO and change `LED_PIN` in that Slave's `src/main.cpp`. Do not omit the current-limiting resistor.

## 7. Test

1. Start Slave 1 and Slave 2 first; each should print that it is advertising.
2. Start the Master.
3. The Master performs a short BLE scan and then attempts connections using the configured BLE addresses.
4. Confirm `Successfully connected to Slave 1` and `Successfully connected to Slave 2`.
5. Press the button once: Master sends `ON`; both Slave LEDs should turn on.
6. Press again: Master sends `OFF`; both Slave LEDs should turn off.
7. Repeat and capture the Serial Monitor evidence.

## 8. PlatformIO quick controls

| Action | PlatformIO control |
|---|---|
| Build | Checkmark icon / Project Tasks → Build |
| Upload | Right-arrow icon / Project Tasks → Upload |
| Serial Monitor | Plug icon / Project Tasks → Monitor |
| Clean build | Project Tasks → Clean |

If icons are not visible, open the PlatformIO alien-head icon in the left Activity Bar, then expand Project Tasks.

## 9. Screenshot checklist

See `screenshots/SCREENSHOT_CHECKLIST.md`. Capture genuine output from the physical ESP32 devices, not example text.

## 10. GitHub

Create a repository and upload all project folders, README, screenshots, circuit photos, and a demo video or its viewable link. Each student submits the same repository URL individually.

Add group information:
- Group name
- Master student name
- Slave 1 student name
- Slave 2 student name
- Slave 3 name if applicable
- Each member's role and contribution

## Troubleshooting

- **PlatformIO first build takes time:** Initial package and library downloads are normal. Wait for completion.
- **No serial port:** Try a USB data cable and check Windows Device Manager.
- **Upload fails:** Check `board =`, COM port, cable, and BOOT-button timing.
- **`BLEDevice.h` not found:** Check that the `lib_deps` entry is present and PlatformIO finished installing dependencies. Run Build again.
- **Slave not found / connection failed:** Verify Slave is powered and advertising; copy its printed BLE address exactly into the Master.
- **Two Slaves do not remain connected:** Multiple BLE client links depend on ESP32 model and BLE controller limits. This project is pinned to a classic ESP32 BLE Arduino stack; test the exact boards supplied by your lab. Do not claim success unless both Slaves connect and respond.
- **Different ESP32 variant:** `esp32dev` is for common classic ESP32 Dev Module boards. ESP32-S3/C3/S2 may require a different PlatformIO `board` identifier and potentially BLE-stack adjustments.

## Note
The source is a starting implementation. Verify it on your actual hardware and include only real test evidence in your submission.
