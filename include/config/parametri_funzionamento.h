#pragma once
// intervallo di tempo tra le letture della temperatura, pressione e umidità
constexpr unsigned long DT_SAMPLINGS = 5000UL;	
// tempo di accensione temporanea dell'OLED 8 sec
constexpr unsigned long DT_OLED = 8000UL;
// tempo di scrittura dati su file csv 10 minuti
constexpr unsigned long MINUTITRAWRITESD = 10UL;
// in millis
constexpr unsigned long DT_FILEW = MINUTITRAWRITESD * 60UL * 1000UL;
// numero dati nelle ultime 24h in memoria
constexpr unsigned long N_DAILYDATA = 24UL * 60 / MINUTITRAWRITESD; 
//
// Soglie di scatto della partenza della ventola
//
// TEST su 130 valori letti ogni 10 min ho rilevato una differenza massima
// tra l'umidità assoluta rilevata dal sensore interno rispetto all'esterno 
// pari a +0.0007kg/kg->0.7g/kg 
// e minima 0.0004kg/kg con una banda di 0.0003kg/kg->0.3g/kg 
// 1) Faccio partire la ventola solo se l'umidità interna ha superato il livello 
// di guardia (es. oltre 10,5 - 11{ g/kg}, la stanza è considerata umida e a rischio).
// 2) Verifica che fuori l'aria sia più asciutta di almeno 1,0 - 1,4{g/kg}
// rispetto a dentro.
constexpr float BAND_MAX_INT_EXT = 0.0007f;
constexpr unsigned int BAND_MAX_INT_EXT_MULT = 2U; 
// accendo solo se all'esterno l'aria è di 1.4g/kg più asciutta che all'interno 
constexpr float INTEXT_Ua_AHT20 = BAND_MAX_INT_EXT_MULT * BAND_MAX_INT_EXT; // 1.4g/kg
// e se ua interna è superiore ad un valore dannoso di trigger al di sotto del quale
// l'ambiente interno è comunque salubre
constexpr float Ua_INT_TRIGGER = 0.0100f;
// Definiasco un'isteresi per l'umidità interna (es. 0.5 g/kg)
// ovvero la ventola si accende se ua_int > ua_int_trigger e si spegne
// se ua_int < ua_int_trigger - ua_int_hysteresis 
constexpr float Ua_INT_HYSTERESIS = 0.0005f;
//
// Parametri Access Point: Garage Management Ventilation
constexpr const char* AP_SSID = "GMV-esp32";
constexpr const char* AP_PASSWORD = "orologio";


