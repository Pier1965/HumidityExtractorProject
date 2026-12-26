#pragma once
#include <Arduino.h>
//
//
// STATO di funzionamento 
//
//#include "config/app_states.h"
enum class AppState : uint8_t {
    OLEDOFF  = 0, 
    OLEDONDT = 1, 
    OLEDON  = 2,  
    APMODE = 3, 
    NULLO = 4 
};
extern AppState STATO;
extern AppState oldSTATO;
//
// Variabili temporali gestione pressione bottone
//
struct ButtonState {
int lastState;  // the previous state from the input pin
int currentState;     // the current reading from the input pin
unsigned long pressedTime;
unsigned long releasedTime;
};
extern ButtonState button;
//
// Presenza scheda SD
//
extern bool SDpresent;
//
// gestione orario
//
//extern bool gotTime;
// timer acquisizione dati
extern unsigned long startMillisAcquisizioneDati;
// timer scrittura dati su file
extern unsigned long startMillisWriteDataFile;
// timer generico pulsante
extern unsigned long startMillis;
extern unsigned long currentMillis;
// timer tempo ON OLED
extern unsigned long startMillisOLED;
//
// refresh dell'OLED effettuato? per evitare il refresh a frequenza elevata
extern bool OLEDRefreshed;
//
// Nome del file di salvataggio /AAAA-MM-GG.csv+\n
extern char NomeFileDatiOggi[16];
extern char NomeFileDatiIeri[16];
//
// Dati meteo letti
// Struttura glogale che contiene i dati letti
//

//
// Struttura con i soli dati che servono
struct DatiMeteo {
	  float temperatura;
	  float umiditaRel;
	  float umiditaAss;
	  float pressione;
	  char timestamp[20]; // Contiene ad esempio "YYYY-MM-DD HH:MM:SS" (19 caratteri + '\0')
	  bool ventolaONOFF; 
	  bool valida = false;
};
//
// Dichiarazione "extern" per renderla visibile in altri file
extern DatiMeteo datiCorrenti;			// interno garage
extern DatiMeteo datiCorrenti_EXT; 	// esterno garage
// 
// Stato della ventola
enum class FanState{
	OFF = 0,
	ON = 1
};
extern FanState StatoVentola;
//
// Struttura per tenere in memori i dati delle ultime 24 h da plottare 
// sulla pagina web
struct LongRecord {
    float   uaInt;    // 4 byte
    float   uaExt;    // 4 byte
    bool    fanState; // 1 byte
    uint8_t ora;      // 1 byte
    uint8_t minuto;   // 1 byte
    // 1 byte padding residuo -> totale sempre 12 byte!
};
extern LongRecord dailyHistory[N_DAILYDATA];
// Indice che punta al valore attuale nell'array dei dati giornalieri
extern unsigned int dailyHistoryIndex;
//
// Flag che è true sul primo giorno di acquisizione dati
//extern bool isfirst24h;
// DataWrittenSinceOn è il numero di dati scritti dal Power on dell'ESP
// Mi serve per vedere se sono nelle prime 24 di registrazione dati
// in modo da passare all'AP (per fare il grafico parziale) 
// un numero di dati registrati < N_DAILYDATA
extern unsigned long int DWSO;
//
// stringona di dati json inviati da esp al browser per tracciare il grafico delle ultime 24h

