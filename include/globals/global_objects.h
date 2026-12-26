#pragma once
#include <Arduino.h>   // necessario per String, HIGH, LOW ecc.
#include <Adafruit_SSD1306.h> // OLED
#include <RTClib.h> // Orologio HW
#include <SPI.h> // Micro SD
#include <FS.h> // Micro SD
#include <SD.h> // Micro SD
#include <Wire.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <WebServer.h> //  Webserver
#include <ArduinoJson.h> // Oggetti json da inviare a web server
#include "config/hw_settings.h"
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
/*
// Sensore di temperatura su oneWire
//
// Setup a oneWire instance to communicate with any OneWire devices
extern OneWire oneWire;
// Pass our oneWire reference to Dallas Temperature sensor 
extern DallasTemperature sensors; 
extern DeviceAddress tempDeviceAddress; // We'll use this variable to store a found device address
//
// gestione orario
//
extern String time_string;
extern struct tm timeinfo;
extern time_t now;
  // int tm_sec;
  // int tm_min;
  // int tm_hour;
  // int tm_mday;
  // int tm_mon;
  // int tm_year;
  // int tm_wday;
  // int tm_yday;
  // int tm_isdst;
extern   const String dow[7];
extern   const String months[12];
extern   String Anno;
extern   String Giorno;
extern   String Data;
extern   String Ora;
extern   String minuti;
//
// Led RGB lampeggiante
//
extern LedRGBLampeggiante ledRGB;
*/
