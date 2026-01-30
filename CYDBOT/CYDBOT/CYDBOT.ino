#include "arduino_secrets.h"
#include <SPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <LovyanGFX.hpp>
#include <XPT2046_Touchscreen.h>

// --- WiFi & Server ---
const char* ssid = SECRET_SSID;
const char* password = SECRET_PASS;
String serverBase = "http://192.168.1.127:5000/ask?prompt=";

// --- Pins (4.0" ST7796 Configuration) ---

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST   4
#define TFT_SCLK 14
#define TFT_MOSI 13
#define TFT_MISO 12
#define TFT_BL   27
#define TOUCH_CS 33
#define TOUCH_IRQ 36

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7796 panel;
  lgfx::Bus_SPI bus;
public:
  LGFX() {
    auto bcfg = bus.config();
    bcfg.spi_host = VSPI_HOST;
    bcfg.pin_sclk = TFT_SCLK;
    bcfg.pin_mosi = TFT_MOSI;
    bcfg.pin_miso = TFT_MISO;
    bcfg.pin_dc   = TFT_DC;
    bus.config(bcfg);
    panel.setBus(&bus);
    auto pcfg = panel.config();
    pcfg.pin_cs = TFT_CS;
    pcfg.pin_rst = TFT_RST;
    pcfg.panel_width = 320;   
    pcfg.panel_height = 480;  
    panel.config(pcfg);
    setPanel(&panel);
  }
};

LGFX tft;
XPT2046_Touchscreen ts(TOUCH_CS, TOUCH_IRQ);

String currentInput = "";
String lastResponse = "System Ready. Type above.";

// UI Layout Constants
const int KEY_W = 48; 
const int KEY_H = 40;
const int INPUT_BAR_Y = 165;
const int CHAT_Y_START = 210;

void setup() {
  Serial.begin(115200);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  
  tft.init();
  tft.setRotation(1); // Landscape 480x320
  ts.begin();
  ts.setRotation(1);
  
  tft.fillScreen(TFT_BLACK);
  tft.drawCenterString("Connecting WiFi...", 240, 150, 2);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  
  tft.fillScreen(TFT_BLACK);
  drawKeyboard();
  updateDisplay();
}

void drawKeyboard() {
  tft.fillRect(0, 0, 480, 160, TFT_BLACK);
  const char* keys[] = {
    "1","2","3","4","5","6","7","8","9","0",
    "Q","W","E","R","T","Y","U","I","O","P",
    "A","S","D","F","G","H","J","K","L","CLR",
    "Z","X","C","V","B","N","M",",",".","<"
  };

  for (int i = 0; i < 40; i++) {
    int col = i % 10;
    int row = i / 10;
    int x = col * KEY_W;
    int y = row * KEY_H;
    tft.drawRect(x, y, KEY_W, KEY_H, TFT_DARKGREY);
    if(String(keys[i]) == "CLR") tft.setTextColor(TFT_RED);
    else tft.setTextColor(TFT_WHITE);
    tft.drawCenterString(keys[i], x + (KEY_W/2), y + 12, 2);
  }
}

void updateDisplay() {
  // Input bar
  tft.fillRect(0, INPUT_BAR_Y, 380, 40, TFT_NAVY);
  tft.drawRect(0, INPUT_BAR_Y, 380, 40, TFT_WHITE);
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(10, INPUT_BAR_Y + 12);
  tft.setTextSize(2);
  tft.print("> " + currentInput);

  // SEND Button
  tft.fillRect(385, INPUT_BAR_Y, 95, 40, TFT_BLUE);
  tft.drawCenterString("SEND", 432, INPUT_BAR_Y + 12, 2);

  // Response area
  tft.fillRect(0, CHAT_Y_START, 480, 110, TFT_BLACK);
  tft.drawFastHLine(0, CHAT_Y_START - 2, 480, TFT_DARKGREY);
  tft.setTextColor(TFT_CYAN);
  tft.setCursor(10, CHAT_Y_START);
  tft.setTextSize(1);
  tft.println("OLLAMA:");
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(10, CHAT_Y_START + 15);
  tft.setTextSize(2);
  tft.println(lastResponse);
}

void handleKeyboard(int x, int y) {
  int col = x / KEY_W;
  int row = y / KEY_H;
  int keyIdx = row * 10 + col;
  const char* keys[] = {"1","2","3","4","5","6","7","8","9","0","Q","W","E","R","T","Y","U","I","O","P","A","S","D","F","G","H","J","K","L","CLR","Z","X","C","V","B","N","M",",",".","<"};
  
  if (keyIdx < 40) {
    String key = keys[keyIdx];
    if (key == "<") {
      if (currentInput.length() > 0) currentInput.remove(currentInput.length() - 1);
    } else if (key == "CLR") {
      currentInput = "";
    } else {
      currentInput += key;
    }
    updateDisplay();
  }
}

void sendToOllama() {
  if (currentInput == "") return;
  lastResponse = "Thinking (Wait 30s)...";
  updateDisplay();
  
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String fullUrl = serverBase + currentInput;
    fullUrl.replace(" ", "%20");
    http.begin(fullUrl);
    http.setTimeout(30000); // 30 second timeout fix

    int httpCode = http.GET();
    if (httpCode > 0) {
      lastResponse = http.getString();
      currentInput = ""; 
    } else {
      lastResponse = "Err: " + String(httpCode) + " (Timeout?)";
    }
    http.end();
  } else {
    lastResponse = "WiFi Lost!";
  }
  updateDisplay();
}

void loop() {
  if (ts.touched()) {
    TS_Point p = ts.getPoint();
    
    // SENSITIVITY: React to any touch pressure > 5
    if (p.z > 5) {
      // COORDINATE MAPPING (Calibrated for your 4.0" display)
      int x = map(p.x, 208, 3935, 0, 480);
      int y = map(p.y, 188, 3874, 0, 320);

      if (y < 160) {
        handleKeyboard(x, y);
        delay(120); // Quick debounce
      } 
      else if (x > 380 && y > INPUT_BAR_Y && y < CHAT_Y_START) {
        sendToOllama();
        delay(500);
      }
    }
  }
}