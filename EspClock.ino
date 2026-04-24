#include <TFT_eSPI.h>
#include <WiFi.h>
#include "time.h"

TFT_eSPI tft = TFT_eSPI();

const char* ssid     = "Uyour wifi";
const char* password = "your wifi";

float x = 20, y = 20;
float stepX = 1.6, stepY = 1.2;
const int eraseW = 195; 
const int eraseH = 60;

void setup() {
  pinMode(21, OUTPUT);
  digitalWrite(21, HIGH);
  tft.init();
  tft.setRotation(1);
  tft.invertDisplay(true); 
  tft.fillScreen(TFT_BLACK);

  WiFi.begin(ssid, password);
  configTime(4 * 3600, 0, "pool.ntp.org", "time.google.com");
  
  tft.setTextSize(6); 
}

void loop() {
  struct tm timeinfo;
  char timeStr[6]; 

  if (getLocalTime(&timeinfo)) {
    strftime(timeStr, sizeof(timeStr), "%H:%M", &timeinfo);
  } else {
    long s = millis() / 1000;
    sprintf(timeStr, "%02d:%02d", (int)((s/3600)%24), (int)((s/60)%60));
  }

  tft.fillRect((int)x - 4, (int)y - 4, eraseW + 8, eraseH + 8, TFT_BLACK);

  x += stepX;
  y += stepY;

  if (x <= 0 || x + eraseW >= 320) { 
    stepX = -stepX; 
  }
  if (y <= 0 || y + eraseH >= 240) { 
    stepY = -stepY; 
  }

  tft.setCursor((int)x, (int)y);
  tft.setTextColor(TFT_GREEN); 
  tft.print(timeStr);

  delay(35); 
}