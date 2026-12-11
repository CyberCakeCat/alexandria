# Alexandria: a pocket offline library

by Solder & Sugar ([@iot.ai.me](https://www.instagram.com/iot.ai.me/)) · November–December 2026

![Alexandria AX-01, 3D render: black board with a gold title, a 3.5" touch screen and a compass rose of buttons](images/ax01_01_front.jpg)

My 3D model of Alexandria AX-01. You can turn it around, take it apart and read about every part: **[open the interactive 3D model](https://cybercakecat.github.io/alexandria/3d/)** (English, Russian and Turkish).

## What it is

Alexandria is a small black board, 140 × 76 mm, that keeps a library on a microSD card. All of English Wikipedia, a medical library, survival books and an offline map of the UK. No internet needed.

The idea is simple: if the lights and the network go down, Alexandria still shows articles on its own screen, finds you on the map with GPS and a compass, works as a torch, and shares the library over its own Wi-Fi. Phones join the network "Alexandria", open 192.168.4.1 and read in the browser. No app.

The brain is an ESP32-S3 from Espressif, not a Raspberry Pi. A Pi 4 on a 10,000 mAh power bank lasts 10–12 hours and takes a while to boot. The ESP32-S3 on one 18650 cell should read for about 20 hours (my estimate, not measured), wakes in a couple of seconds and you can switch it off any time. A Pi is a better server. Alexandria is something you carry.

I used to be a pastry chef and chocolatier. I started learning electronics in September 2026 and I don't write code: Claude designed the board with me and wrote the firmware, I check it and build it. So everything here is written for beginners like me.

![The back of the board: ESP32-S3, GPS, the 18650 holder and the torch LEDs](images/ax01_02_back.jpg)

## What's in this repo

| Folder | What's inside |
| --- | --- |
| [`3d`](3d/) | Three interactive 3D pages: the [AX-01 board](https://cybercakecat.github.io/alexandria/3d/), the [breadboard](https://cybercakecat.github.io/alexandria/3d/breadboard/) and the [perfboard](https://cybercakecat.github.io/alexandria/3d/perfboard/). Each one works offline too: download the `index.html` and double-click it |
| [`hardware/ax-01`](hardware/ax-01/) | The real board: 3D model, 7-sheet schematic (PDF), parts list (CSV), laser-cut case plates (SVG) |
| [`hardware/breadboard-axb-01`](hardware/breadboard-axb-01/) | Step 1, the breadboard: schematic, parts list, every wire in a table |
| [`hardware/perfboard-axp-01`](hardware/perfboard-axp-01/) | Step 2, the perfboard: schematic, parts list, wires and where each part goes |
| [`firmware/AXB01_SelfTest`](firmware/) | An Arduino sketch that tests every part of the breadboard |
| [`images`](images/) | The renders in this guide |

## Before you start

This is a plan you can follow, not a finished gadget. Here is exactly where it is today.

| Part | Status (Dec 2026) |
| --- | --- |
| AX-01 board: 3D model, 7-sheet schematic, pin map, parts list with prices, step-by-step build | Done, as a concept |
| AX-01 board in KiCad, routing, Gerber files | Not started. This is the next big step |
| Breadboard AXB-01 and perfboard AXP-01: 3D, schematics, wire tables | Done. A script checked that no pin and no hole is used twice |
| Self-test firmware for the breadboard | Compiles (esp32 core 3.1.1). Not run on hardware yet |
| Full English Wikipedia on an ESP32 | Nobody has shown it yet, as far as I can find. It might not fit on 256 GB with pictures (see below) |
| Battery life, currents, torch brightness | Calculated, not measured |

I haven't bought the parts yet. When I build it, I'll update this table.

## How it works

![Alexandria sharing the library: three phones read articles over its Wi-Fi](images/ax01_07_hotspot.jpg)

The ESP32-S3 doesn't hold the library in its memory. It opens one article at a time from the card, like an e-reader. That's why a chip this small can do it.

- **Library.** Wikipedia and other sites come as ZIM files from [Kiwix](https://library.kiwix.org). A converter from [Offline-Wikipedia-ESP32](https://github.com/alunmorris/Offline-Wikipedia-ESP32) by Alun Morris turns them into small LZ4-compressed pieces the ESP32 can read. It was made for a 320 × 240 screen and tested on Simple English (about 285,000 articles). Title search on millions of articles should still be quick: a binary search is about 23 reads from the card (my calculation).
- **Map.** [IceNav-v3](https://github.com/jgauchia/IceNav-v3) (GPL-3.0) is an offline OpenStreetMap navigator for the ESP32-S3. It already supports this exact set: ESP32-S3 N16R8, a 320 × 480 ILI9488 screen and a QMC5883 compass.
- **Share.** The board makes its own Wi-Fi network and serves articles to phones. A similar ESP32-S3 project took about 44 seconds to open a page with pictures on a phone, so for now I promise text, for one or two phones.
- **Torch.** Three warm white LEDs on the top edge.
- **Radio (optional, later).** A LoRa chip for Meshtastic, so a friend's device can ask the library a question by radio.

![The map screen: GPS satellites, the compass and the nearest water point](images/ax01_06_map.jpg)

## Three steps to build it

I don't want to order five boards and find a mistake on them. So it goes in three steps, and each one uses the same pins as the board.

| Step | What | New parts | 3D |
| --- | --- | --- | --- |
| 1. Breadboard AXB-01 | ESP32-S3 DevKitC, 3.5" screen, compass, GPS, 5 buttons, torch on one breadboard | ≈ £40 | [open](https://cybercakecat.github.io/alexandria/3d/breadboard/) |
| 2. Perfboard AXP-01 | The same modules in sockets on a 9 × 15 cm perfboard, laid out like the real board | ≈ £11 more | [open](https://cybercakecat.github.io/alexandria/3d/perfboard/) |
| 3. Board AX-01 | The real 4-layer board with a case | ≈ £87 a device in a batch of 5 | [open](https://cybercakecat.github.io/alexandria/3d/) |

### Step 1: the breadboard

![Breadboard AXB-01: the ESP32-S3, the screen, the compass, the GPS and the button cross](images/axb01_overview.jpg)

Parts (UK prices with VAT, checked 1 Dec 2026, ≈ means my estimate). Full list with links: [`BOM.csv`](hardware/breadboard-axb-01/BOM.csv).

| Part | Price |
| --- | --- |
| ESP32-S3-DevKitC-1 N16R8, 44 pins | £8.90 |
| 3.5" SPI screen 480 × 320, ILI9488, with XPT2046 touch and a microSD slot | ≈ £17 |
| Female–male jumper wires, 40 | ≈ £2.50 |
| GY-271 compass (QMC5883L) | £3.90 |
| GY-NEO6MV2 GPS with antenna | £7.45 |
| 830-hole breadboard, if you don't have one | £4.90 |
| microSD card, 32 GB is plenty for a test | ≈ £6 |
| 5 tactile buttons, 3 white LEDs, 3 × 100 Ω, 1 × 1 kΩ, one NPN transistor (S8050 or 2N2222) | from a starter kit |

Wire it with the [wiring table](hardware/breadboard-axb-01/Alexandria_AXB-01_wiring.csv) and the [schematic](hardware/breadboard-axb-01/Alexandria_AXB-01_schematic.pdf). The 3D page has the same thing step by step, with a "what if something is wrong" table.

![Every ESP32-S3 pin used on the breadboard](images/axb01_pins.jpg)

| ESP32-S3 pin | Goes to |
| --- | --- |
| IO12, IO11 | Screen and touch SCK, MOSI (shared) |
| IO10, IO9, IO14 | Screen CS, DC, RESET |
| IO42 | Screen backlight (LED) |
| IO21, IO13, IO41 | Touch CS, T_DO, T_IRQ |
| IO7, IO6, IO15, IO5 | microSD SCK, MOSI, MISO, CS |
| IO39, IO4, IO47, IO16, IO40 | Buttons left, up, OK, down, right (each to GND) |
| IO8 | Torch: 1 kΩ to the transistor base |
| IO1, IO2 | Compass SDA, SCL |
| IO17, IO18 | GPS RX, GPS TX |
| IO38, IO3 | Optional LoRa board (Heltec V3 pins 48 and 47) |

### Flash the self-test

1. Install Arduino IDE 2. In Boards Manager install **esp32 by Espressif Systems**. I compiled with 3.1.1.
2. In Library Manager install **LovyanGFX** and **TinyGPSPlus**.
3. Open [`firmware/AXB01_SelfTest/AXB01_SelfTest.ino`](firmware/AXB01_SelfTest/).
4. Copy `secrets.h.example` to `secrets.h` and pick a Wi-Fi password, 8 characters or more. You can skip this, then the Wi-Fi test is skipped.
5. In the Tools menu set:
    - Board: **ESP32S3 Dev Module**
    - Flash Size: **16MB**. Set this first
    - Partition Scheme: **16M Flash (3MB APP/9.9MB FATFS)**
    - PSRAM: **OPI PSRAM**
    - USB CDC On Boot: **Enabled**
6. Plug the USB-C port marked **USB** into the computer, press Upload, then open Serial Monitor at 115200.

On the screen you get one line per part with a green or red dot, five button boxes and the torch. Press every button once: its box turns green. OK switches the torch. Tap the screen and a gold dot appears where you touched. If the dots land in the wrong place, hold UP while you press RESET and touch the four corners. The RGB LED on the DevKit glows amber and turns green when the card, the compass and the GPS all answer.

Phones can join the test network and open 192.168.4.1 to see the same results. That's the first little piece of "Share".

The screen never shows your GPS coordinates, only whether there's a fix and how many satellites. I film my desk a lot, and I didn't want my location in a video by accident.

### Step 2: the perfboard

![Perfboard AXP-01, the wires underneath](images/axp01_wires.jpg)

The same modules move into sockets on a 9 × 15 cm perfboard. Only the buttons, LEDs, 4 resistors and the transistor are soldered for good. Underneath there are 47 point-to-point wires and 4 jumpers. The pins are the same, so the self-test runs as it is. Solder it only after the breadboard passes. Files: [`hardware/perfboard-axp-01`](hardware/perfboard-axp-01/).

### Step 3: the AX-01 board

![AX-01 taken apart: acrylic front, screen, board, standoffs](images/ax01_04_exploded.jpg)

4 layers, 1.6 mm, black solder mask, ENIG gold. Everything gold on the front (the title, the compass rose, the lighthouse, the hummingbird, the rings around the holes) is bare copper on the ground plane, so the drawings don't add anything to the price. Every ESP32 pin is labelled in white next to its pad, and so is every connector and its polarity. Under the screen there's a drawing of a library front, and under the battery it says "The library that doesn't burn".

The factory places only the tiny parts on the back, in one pass. The modules, buttons, connectors, battery holder and GPS antenna you solder yourself. The case needs no 3D printer: two clear acrylic plates, laser-cut ([`case`](hardware/ax-01/case/)), on M2 brass standoffs.

| | Price |
| --- | --- |
| Parts for one device, with a 256 GB card and an 18650 cell | ≈ £68.26 |
| Board, factory assembly of the tiny parts and shipping, per device (batch of 5) | ≈ £18.60 |
| One finished device | ≈ £86.86 |
| Optional LoRa radio | + £7.84 |

Checked 18 Nov 2026, $1 = £0.75. The most expensive part is the memory card. Full list: [`BOM.csv`](hardware/ax-01/BOM.csv).

## Fill the card (on a Mac)

1. Download ZIM files from [library.kiwix.org](https://library.kiwix.org). The big English one is faster by torrent.
2. Run each one through the converter from Offline-Wikipedia-ESP32: `build_wiki_db.py --all-jpeg --thumb-size 480x320`.
3. For the map, download the UK extract from Geofabrik and run it through IceNav's `nav_generator`.
4. Format the card as FAT32. In Terminal: `diskutil list`, find the card, then `diskutil eraseDisk FAT32 ALEX MBRFormat /dev/diskN`. **This erases the whole disk and can't be undone.** Check the number N twice.
5. Copy the folders over.

FAT32 keeps files under 4 GB, so the converter cuts the data into 32 MB pieces. Use `diskutil`: Windows' own format only makes FAT32 up to 32 GB.

**Will it fit?** English Wikipedia with pictures is about 111 GB as a ZIM file (Aug 2025). After the converter it grows: Simple English went from 3.3 GB to about 10 GB in one test, "top 1 million" from 46 to 60 GB in another. For the full English that could be anywhere from 145 to 330 GB (my extrapolation). So 256 GB might not be enough with pictures. Plan B: English as text, with pictures only for the medical library and popular articles.

## What I still have to check

- How long the converter takes on the full English Wikipedia, and how big the result is.
- How fast title search is on millions of articles, and how fast a page opens on a phone over Wi-Fi.
- The license of Offline-Wikipedia-ESP32. I couldn't find one, so I'll ask the author before I share a firmware built on it.
- The AX-01 3D page and the schematic disagree on two things: the keypad chip interrupt (GPIO17 on the page, IO40 on the schematic) and the LoRa SPI pins (14/18/21/48 on the page, 39/38/18/17 on the schematic). One of them is wrong. I'll fix it before KiCad.
- The touch connector pitch and the backlight driver from the screen's datasheet.
- On the breadboard: the pin order on my DevKit clone, and the screen on 20 cm wires (the sketch starts at 20 MHz for that reason).

## Safety

- **18650 cell.** Check polarity with a multimeter before you put it in. The AX-01 board has its own protection chip (DW01A). Don't leave a charging cell under a pillow or in the sun.
- **LoRa.** Screw the antenna on before you power the radio. Without it the radio can damage itself.
- **Two boards, two USB cables.** The Heltec LoRa board has its own USB-C. Don't connect the 5V pins of the two boards together, only GND and the two data wires.
- **Wi-Fi is 2.4 GHz only.** The ESP32-S3 can't see 5 GHz networks.
- **Formatting the card** with `diskutil eraseDisk` wipes the whole disk you point it at. Check the disk number twice.
- Keep `secrets.h` out of screenshots, videos and GitHub.

## Thanks

- [Kiwix](https://kiwix.org) for the ZIM files and years of offline Wikipedia
- Alun Morris for [Offline-Wikipedia-ESP32](https://github.com/alunmorris/Offline-Wikipedia-ESP32), the heart of the library
- [IceNav-v3](https://github.com/jgauchia/IceNav-v3) by Jordi Gauchía, for offline maps on the ESP32-S3
- meshwiki, Project N.O.M.A.D., Internet-in-a-Box and Kiwix Hotspot, for the ideas and the content lists
- Espressif for the ESP32-S3 and the Arduino core
- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) and [TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus)
- Claude, who designed the board and wrote the code with me

If you build one, or you know how to make Wikipedia smaller, tell me on Instagram: [@iot.ai.me](https://www.instagram.com/iot.ai.me/).

## License

- Code (`firmware/`): [GNU GPL-3.0](LICENSE).
- Renders, 3D pages and models, schematics, case drawings and parts lists (`images/`, `3d/`, `hardware/`): [CC BY-NC-SA 4.0](LICENSE-ART.md). Use them for your own builds, credit Solder & Sugar, don't sell them.
- Wikipedia text is CC BY-SA. Maps are © OpenStreetMap contributors (ODbL). They're not in this repo, you download them yourself.
