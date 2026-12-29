#pragma once
//
// Orologio hardware DS3231
//
extern RTC_DS3231 rtc;
//
// OLED
//
extern Adafruit_SSD1306 display_INT;
extern Adafruit_SSD1306 display_EXT;
extern Adafruit_SSD1306* displayPtr;
//
// Sensore di temperatura, pressione e umidità
//
// Definizione effettiva degli oggetti
extern Adafruit_AHTX0 aht;
extern Adafruit_BMP280 bmp;
extern Adafruit_AHTX0 aht_ext;
extern Adafruit_BMP280 bmp_ext;
//
// MicroSD
//

//
// Webserver
//
extern WebServer server;
//
