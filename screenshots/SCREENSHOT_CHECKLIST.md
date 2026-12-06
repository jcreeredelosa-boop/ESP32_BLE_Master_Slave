# Screenshot and Evidence Checklist

Save genuine screenshots/photos in a folder named `evidence/` in your GitHub repository. Use clear filenames such as `01_master_mac.png`.

## Required screenshots

- [ ] **01_master_mac.png** — Address-check sketch output showing the Master BLE MAC address.
- [ ] **02_slave1_mac.png** — Address-check output for Slave 1.
- [ ] **03_slave2_mac.png** — Address-check output for Slave 2.
- [ ] **04_slave3_mac.png** — Only if your group uses a third Slave.
- [ ] **05_slave1_ready.png** — Slave 1 Serial Monitor showing its device name, BLE address, and advertising/ready message.
- [ ] **06_slave2_ready.png** — Slave 2 Serial Monitor showing its device name, BLE address, and advertising/ready message.
- [ ] **07_master_connected.png** — Master Serial Monitor showing successful connections to both required Slaves (and Slave 3 if used).
- [ ] **08_master_on.png** — Master Serial Monitor showing the `ON` command sent to each connected Slave.
- [ ] **09_slave1_on.png** — Slave 1 Serial Monitor showing `Received command: ON` and `LED is ON`.
- [ ] **10_slave2_on.png** — Slave 2 Serial Monitor showing `Received command: ON` and `LED is ON`.
- [ ] **11_master_off.png** — Master Serial Monitor showing the `OFF` command sent to each connected Slave.
- [ ] **12_slave1_off.png** — Slave 1 Serial Monitor showing `Received command: OFF` and `LED is OFF`.
- [ ] **13_slave2_off.png** — Slave 2 Serial Monitor showing `Received command: OFF` and `LED is OFF`.
- [ ] **14_master_wiring.jpg** — Clear photo of the Master ESP32 and push-button wiring.
- [ ] **15_slave1_wiring.jpg** — Clear photo of Slave 1 ESP32, LED, and resistor wiring.
- [ ] **16_slave2_wiring.jpg** — Clear photo of Slave 2 ESP32, LED, and resistor wiring.
- [ ] **17_all_boards.jpg** — One photo showing the Master and all Slave boards together.
- [ ] **18_demo_video_link.txt** or a README link — Link to a short video showing button press, all LEDs responding, and the Serial Monitor output.

## How to capture the Serial Monitor

1. Set the Serial Monitor baud rate to **115200**.
2. Resize the window so the relevant output is readable.
3. Keep the device role visible in the output.
4. Use Windows Snipping Tool (`Win + Shift + S`) to capture the Serial Monitor.
5. Save the image using the matching filename above.
6. Do not edit the text or fabricate output. Capture it from your actual ESP32 boards.

## Recommended demo video sequence (30–60 seconds)

1. Show all boards and identify the Master, Slave 1, and Slave 2.
2. Show the Master Serial Monitor reporting both connections.
3. Press the Master button once; show both LEDs turn on.
4. Show both Slave Serial Monitors reporting `ON`.
5. Press the button again; show both LEDs turn off.
6. Show the Master and Slave Serial Monitor outputs.
7. Keep the video continuous enough that the relationship between button press and LED response is clear.
