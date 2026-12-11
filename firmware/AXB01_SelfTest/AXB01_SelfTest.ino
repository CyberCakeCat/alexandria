// Alexandria AXB-01 breadboard self-test, v0.1
// Solder & Sugar · GPL-3.0
//
// Checks every part of the breadboard before the real AX-01 board:
// screen, touch, microSD, 5 buttons, torch, compass, GPS, beacon LED,
// the optional LoRa board and a small Wi-Fi page for phones.
// Each part shows OK or a hint on the screen and in Serial Monitor (115200).
//
// Libraries (Library Manager): LovyanGFX, TinyGPSPlus.
// Board: ESP32S3 Dev Module, esp32 by Espressif 3.1.x.
// Pins: pins.h. Wi-Fi name and password: copy secrets.h.example to secrets.h.

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LovyanGFX.hpp>
#include <TinyGPSPlus.h>
#include "pins.h"

#if __has_include("secrets.h")
  #include "secrets.h"
  #define HAVE_SECRETS 1
#else
  #define HAVE_SECRETS 0
#endif

#define FW_VERSION "AXB-01 self-test v0.1"

// ---------- Screen + touch (LovyanGFX, set up in code) ----------
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9488 panel;
  lgfx::Bus_SPI bus;
  lgfx::Light_PWM light;
  lgfx::Touch_XPT2046 touch;
public:
  LGFX() {
    { auto c = bus.config();
      c.spi_host = SPI2_HOST;
      c.spi_mode = 0;
      c.freq_write = 20000000;   // 20 MHz: safe on 20 cm wires. Try 40 MHz later
      c.freq_read  = 10000000;
      c.pin_sclk = PIN_TFT_SCK;
      c.pin_mosi = PIN_TFT_MOSI;
      c.pin_miso = PIN_TOUCH_MISO;
      c.pin_dc   = PIN_TFT_DC;
      bus.config(c); panel.setBus(&bus); }
    { auto c = panel.config();
      c.pin_cs = PIN_TFT_CS;
      c.pin_rst = PIN_TFT_RST;
      c.pin_busy = -1;
      c.panel_width = 320;
      c.panel_height = 480;
      c.readable = false;        // the screen's SDO pin is not wired
      c.bus_shared = true;       // touch sits on the same bus
      panel.config(c); }
    { auto c = light.config();
      c.pin_bl = PIN_TFT_LED;
      c.freq = 12000;
      c.pwm_channel = 7;
      light.config(c); panel.setLight(&light); }
    { auto c = touch.config();
      c.x_min = 300; c.x_max = 3900;   // rough numbers; hold UP at start to calibrate
      c.y_min = 300; c.y_max = 3900;
      c.pin_int = PIN_TOUCH_IRQ;
      c.bus_shared = true;
      c.offset_rotation = 0;
      c.spi_host = SPI2_HOST;
      c.freq = 1000000;
      c.pin_sclk = PIN_TFT_SCK;
      c.pin_mosi = PIN_TFT_MOSI;
      c.pin_miso = PIN_TOUCH_MISO;
      c.pin_cs = PIN_TOUCH_CS;
      touch.config(c); panel.setTouch(&touch); }
    setPanel(&panel);
  }
};

LGFX tft;
TinyGPSPlus gps;
SPIClass sdSPI(HSPI);
WebServer web(80);

// Solder & Sugar colours
const uint32_t C_BG    = 0x101014;
const uint32_t C_GOLD  = 0xD8B25A;
const uint32_t C_TEXT  = 0xF3EEDD;
const uint32_t C_DIM   = 0x77736A;
const uint32_t C_OK    = 0x5FBF7A;
const uint32_t C_BAD   = 0xE0645C;

struct Test { const char* name; bool ok; String info; };
enum { T_SD, T_COMPASS, T_GPS, T_LORA, T_WIFI, T_COUNT };
Test tests[T_COUNT] = {
  {"microSD", false, "checking"},
  {"Compass", false, "checking"},
  {"GPS",     false, "waiting for data"},
  {"LoRa",    false, "optional, no data yet"},
  {"Wi-Fi",   false, "off"},
};

const int btnPins[5] = {PIN_BTN_LEFT, PIN_BTN_UP, PIN_BTN_OK, PIN_BTN_DOWN, PIN_BTN_RIGHT};
const char* btnNames[5] = {"LEFT", "UP", "OK", "DOWN", "RIGHT"};
bool btnSeen[5] = {false};
bool btnPrev[5] = {false};
bool torchOn = false;
uint8_t compassAddr = 0;
float heading = -1;
uint32_t loraBytes = 0;
String loraLast;

// ---------- Parts ----------
void testSD() {
  sdSPI.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
  if (!SD.begin(PIN_SD_CS, sdSPI, 10000000)) {
    tests[T_SD] = {"microSD", false, "no card? FAT32, pushed in fully"};
    return;
  }
  uint64_t total = SD.totalBytes() / (1024ULL * 1024ULL);
  uint64_t used  = SD.usedBytes()  / (1024ULL * 1024ULL);
  int files = 0;
  File root = SD.open("/");
  for (File f = root.openNextFile(); f && files < 999; f = root.openNextFile()) files++;
  // write and read back a small file
  bool rw = false;
  File w = SD.open("/axb01_test.txt", FILE_WRITE);
  if (w) { w.println("Alexandria"); w.close();
    File r = SD.open("/axb01_test.txt");
    if (r) { rw = r.readStringUntil('\n').startsWith("Alexandria"); r.close(); }
    SD.remove("/axb01_test.txt"); }
  tests[T_SD] = {"microSD", rw,
    String((uint32_t)(total / 1024)) + " GB card, " + String((uint32_t)used) + " MB used, " +
    String(files) + " items" + (rw ? "" : ", write failed")};
}

bool i2cPing(uint8_t a) { Wire.beginTransmission(a); return Wire.endTransmission() == 0; }

void writeReg(uint8_t a, uint8_t r, uint8_t v) {
  Wire.beginTransmission(a); Wire.write(r); Wire.write(v); Wire.endTransmission();
}

void testCompass() {
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 100000);
  if (i2cPing(0x0D)) {
    compassAddr = 0x0D;
    writeReg(0x0D, 0x0B, 0x01);   // set/reset period
    writeReg(0x0D, 0x09, 0x1D);   // continuous, 200 Hz, 8 gauss, OSR 512
    tests[T_COMPASS] = {"Compass", true, "QMC5883L found"};
  } else if (i2cPing(0x1E)) {
    tests[T_COMPASS] = {"Compass", false, "HMC5883L chip (0x1E): this test reads QMC only"};
  } else {
    tests[T_COMPASS] = {"Compass", false, "not found: check SDA IO1, SCL IO2, 3V3"};
  }
}

void readCompass() {
  if (!compassAddr) return;
  Wire.beginTransmission(compassAddr); Wire.write(0x00);
  if (Wire.endTransmission(false) != 0) return;
  if (Wire.requestFrom(compassAddr, (uint8_t)6) != 6) return;
  int16_t x = Wire.read() | (Wire.read() << 8);
  int16_t y = Wire.read() | (Wire.read() << 8);
  Wire.read(); Wire.read();   // z, not used
  heading = atan2f((float)y, (float)x) * 180.0f / PI;
  if (heading < 0) heading += 360.0f;
  // Not calibrated: good enough to see it turn, not to navigate
  tests[T_COMPASS].info = "heading " + String((int)heading) + " deg (not calibrated)";
}

void readGPS() {
  while (Serial1.available()) gps.encode(Serial1.read());
  if (gps.charsProcessed() < 10) {
    if (millis() > 5000) tests[T_GPS] = {"GPS", false, "no data: GPS TX -> IO18? 9600 baud?"};
    return;
  }
  int sats = gps.satellites.isValid() ? gps.satellites.value() : 0;
  // We never show coordinates on screen: this test is often filmed.
  if (gps.location.isValid())
    tests[T_GPS] = {"GPS", true, "fix OK, " + String(sats) + " satellites"};
  else
    tests[T_GPS] = {"GPS", true, "talking, no fix yet (" + String(sats) + " sats). Go near a window"};
}

void readLoRa() {
  while (Serial2.available()) {
    char ch = Serial2.read(); loraBytes++;
    if (ch == '\n') { if (loraLast.length()) tests[T_LORA] = {"LoRa", true, "got: " + loraLast.substring(0, 34)}; loraLast = ""; }
    else if (ch >= 32 && loraLast.length() < 60) loraLast += ch;
  }
  if (loraBytes && !tests[T_LORA].ok) tests[T_LORA] = {"LoRa", true, String(loraBytes) + " bytes in"};
}

String pageHTML() {
  String h = F("<!doctype html><meta name=viewport content='width=device-width'><title>Alexandria</title>"
               "<body style='font-family:sans-serif;background:#101014;color:#F3EEDD;padding:16px'>"
               "<h2 style='color:#D8B25A'>Alexandria AXB-01</h2><p>Self-test, live from the breadboard.</p><ul>");
  for (auto& t : tests) h += "<li>" + String(t.name) + ": " + (t.ok ? "OK" : "check") + " &middot; " + t.info + "</li>";
  h += F("</ul><p>Later this page becomes the library: phones read Wikipedia from the card.</p>");
  return h;
}

void startWiFi() {
#if HAVE_SECRETS
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(AP_SSID, AP_PASS)) {
    web.on("/", [] { web.send(200, "text/html", pageHTML()); });
    web.begin();
    tests[T_WIFI] = {"Wi-Fi", true, String(AP_SSID) + " -> 192.168.4.1"};
  } else {
    tests[T_WIFI] = {"Wi-Fi", false, "could not start. Password 8+ characters?"};
  }
#else
  tests[T_WIFI] = {"Wi-Fi", false, "skipped: copy secrets.h.example to secrets.h"};
#endif
}

void setTorch(bool on) { torchOn = on; digitalWrite(PIN_TORCH, on ? HIGH : LOW); }

// ---------- Drawing ----------
void drawFrame() {
  tft.fillScreen(C_BG);
  tft.setTextColor(C_GOLD, C_BG);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.drawString("ALEXANDRIA", 14, 10);
  tft.setFont(&fonts::Font2);
  tft.setTextColor(C_DIM, C_BG);
  tft.drawString(FW_VERSION, 14, 40);
  tft.drawString("OK = torch   tap = dot   hold UP at start = touch calibration", 14, 296);
  tft.drawFastHLine(14, 60, 452, C_GOLD);
}

void drawStatus() {
  tft.setFont(&fonts::Font2);
  int y = 72;
  for (auto& t : tests) {
    tft.fillRect(14, y, 452, 20, C_BG);
    tft.fillCircle(22, y + 8, 6, t.ok ? C_OK : C_BAD);
    tft.setTextColor(C_TEXT, C_BG); tft.drawString(t.name, 36, y);
    tft.setTextColor(C_DIM, C_BG);  tft.drawString(t.info.substring(0, 48), 120, y);
    y += 26;
  }
  // buttons + torch
  y = 214;
  for (int i = 0; i < 5; i++) {
    bool down = btnPrev[i];
    uint32_t col = down ? C_GOLD : (btnSeen[i] ? C_OK : C_DIM);
    tft.fillRoundRect(14 + i * 72, y, 64, 30, 6, down ? col : C_BG);
    tft.drawRoundRect(14 + i * 72, y, 64, 30, 6, col);
    tft.setTextColor(down ? C_BG : col);
    tft.drawCenterString(btnNames[i], 14 + i * 72 + 32, y + 7);
  }
  tft.fillRoundRect(384, y, 82, 30, 6, torchOn ? C_TEXT : C_BG);
  tft.drawRoundRect(384, y, 82, 30, 6, C_TEXT);
  tft.setTextColor(torchOn ? C_BG : C_TEXT);
  tft.drawCenterString(torchOn ? "TORCH ON" : "TORCH", 425, y + 7);
}

void printSerial() {
  Serial.println("---- " FW_VERSION " ----");
  for (auto& t : tests) Serial.printf("%-8s %s  %s\n", t.name, t.ok ? "OK   " : "CHECK", t.info.c_str());
  Serial.print("Buttons pressed so far:");
  for (int i = 0; i < 5; i++) if (btnSeen[i]) Serial.printf(" %s", btnNames[i]);
  Serial.println();
}

// ---------- Main ----------
void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println(FW_VERSION);

  pinMode(PIN_TORCH, OUTPUT); setTorch(false);
  for (int p : btnPins) pinMode(p, INPUT_PULLUP);
  rgbLedWrite(PIN_BEACON, 40, 20, 0);   // beacon: amber while testing

  tft.init();
  tft.setRotation(1);                   // landscape, 480 x 320
  tft.setBrightness(200);

  if (digitalRead(PIN_BTN_UP) == LOW) { // touch calibration
    tft.fillScreen(C_BG);
    tft.setTextColor(C_TEXT); tft.setFont(&fonts::Font2);
    tft.drawCenterString("Touch the corners where the arrows point", 240, 150);
    uint16_t cal[8];
    tft.calibrateTouch(cal, C_GOLD, C_BG, 20);
    tft.setTouchCalibrate(cal);
    Serial.print("Touch calibration: ");
    for (auto v : cal) Serial.printf("%u ", v);
    Serial.println();
  }

  drawFrame();
  testSD();
  testCompass();
  Serial1.begin(GPS_BAUD, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
  Serial2.begin(LORA_BAUD, SERIAL_8N1, PIN_LORA_RX, PIN_LORA_TX);
  startWiFi();
  drawStatus();
  printSerial();
}

void loop() {
  static uint32_t tDraw = 0, tPrint = 0, tCompass = 0;
  bool changed = false;

  for (int i = 0; i < 5; i++) {
    bool down = digitalRead(btnPins[i]) == LOW;
    if (down != btnPrev[i]) {
      btnPrev[i] = down; changed = true;
      if (down) { btnSeen[i] = true; if (i == 2) setTorch(!torchOn); }
      delay(15);   // simple debounce
    }
  }

  int32_t tx, ty;
  if (tft.getTouch(&tx, &ty)) { tft.fillCircle(tx, ty, 3, C_GOLD); }

  if (millis() - tCompass > 250) { tCompass = millis(); readCompass(); }
  readGPS();
  readLoRa();
#if HAVE_SECRETS
  web.handleClient();
#endif

  if (changed || millis() - tDraw > 1000) {
    tDraw = millis(); drawStatus();
    bool allOk = tests[T_SD].ok && tests[T_COMPASS].ok && tests[T_GPS].ok;
    rgbLedWrite(PIN_BEACON, allOk ? 0 : 40, allOk ? 40 : 20, 0);   // green when the core parts pass
  }
  if (millis() - tPrint > 5000) { tPrint = millis(); printSerial(); }
}
