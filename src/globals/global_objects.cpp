#include "globals/global_objects.h"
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
/*
//
// strutture per tempo e orario
//
String time_string;
struct tm timeinfo;
time_t now;
  // int tm_sec;
  // int tm_min;
  // int tm_hour;
  // int tm_mday;
  // int tm_mon;
  // int tm_year;
  // int tm_wday;
  // int tm_yday;
  // int tm_isdst;
const String dow[7] = {"Dom", "Lun", "Mar", "Mer", "Gio", "Ven", "Sab"};
const String months[12] = {"Gen", "Feb", "Mar", "Apr", "Mag", "Giu", "Lug", "Ago", "Set", "Ott", "Nov", "Dic"};
String Anno;
String Giorno;
String Data;
String Ora;
String minuti;
//
// Led RGB lampeggiante
//
LedRGBLampeggiante ledRGB(redPin, greenPin, bluePin);
*/
