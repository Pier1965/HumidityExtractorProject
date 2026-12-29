#include "project.h"
//
// OLED
//
Adafruit_SSD1306 display_INT(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SSD1306 display_EXT(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SSD1306* displayPtr = nullptr;
//
// Orologio hardware DS3231
//
RTC_DS3231 rtc;
//
// Sensore di temperatura, pressione e umidità
//
// Definizione effettiva degli oggetti
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;
Adafruit_AHTX0 aht_ext;
Adafruit_BMP280 bmp_ext;
//
// Access Point webserver
//
WebServer server(80);
//
