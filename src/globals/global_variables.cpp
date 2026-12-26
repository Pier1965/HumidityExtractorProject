#include "project.h"
//#include "globals/global_variables.h"
//
// Stati del sistema
//
AppState STATO = AppState::NULLO;
AppState oldSTATO = AppState::NULLO;
//
// Variabili temporali gestione pressione bottone
//
ButtonState button = {LOW, LOW, 0, 0}; // last, current, pressedTime, releasedTime
//
// gestione orario
//
//bool gotTime = false;
//
// timer
//
unsigned long startMillisAcquisizioneDati = 0;
unsigned long startMillisWriteDataFile = 0;
unsigned long startMillis = 0;
unsigned long currentMillis = 0;
unsigned long startMillisOLED = 0;
//
// refresh OLED fatto?
//
bool OLEDRefreshed = false;
//
// Presenza scheda SD
//
bool SDpresent = false;
//
// nome del file di salvataggio
//
char NomeFileDatiOggi[16] = "/AAAA-MM-GG.csv";
char NomeFileDatiIeri[16] = "/AAAA-MM-GG.csv";
//
// struttura globale in cui mettere i dati rilevati
DatiMeteo datiCorrenti;
DatiMeteo datiCorrenti_EXT; 	// esterno garage
//DatiMeteo* datimeteoPtr = &datiCorrenti;
// Stato ventola attuale
FanState StatoVentola = FanState::OFF;
//
// Struttura per tenere in memoria i dati delle ultime 24 h da plottare 
// sulla pagina web
LongRecord dailyHistory[N_DAILYDATA] = {};
// Indice che punta al valore attuale nell'array dei dati giornalieri
unsigned int dailyHistoryIndex = 0;
// Flag che è true sul primo giorno di acquisizione dati
//bool isfirst24h = true;
unsigned long int DWSO = 0;
