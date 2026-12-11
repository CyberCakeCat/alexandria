# Firmware

`AXB01_SelfTest/` is an Arduino sketch for the **AXB-01 breadboard** (and the AXP-01 perfboard, the pins are the same).
It checks every part one by one and shows OK or a hint on the screen and in Serial Monitor.

- **Version: v0.1.** It compiles with esp32 by Espressif 3.1.1, LovyanGFX 1.3.1 and TinyGPSPlus 1.1.0 (about 1.1 MB, 34% of the app space). It has not run on real hardware yet: I haven't built the breadboard.
- All pins are in `pins.h`, with the same numbers as `hardware/breadboard-axb-01/Alexandria_AXB-01_wiring.csv`.
- For the Wi-Fi test, copy `secrets.h.example` to `secrets.h` and pick a password. Without it the sketch still builds, it just skips Wi-Fi. `secrets.h` is ignored by git.

Arduino IDE settings are in the main guide.

The real library firmware comes later. The plan is one launcher with six tiles (Wikipedia, Map, First aid, Survival, Share, Torch) built on Offline-Wikipedia-ESP32 and IceNav-v3. It will be GPL-3.0 because of IceNav.
