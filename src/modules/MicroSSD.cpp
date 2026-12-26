#include "project.h"
#include "modules/MicroSSD.h"

bool initMicroSD(){
	// 1. Inizializza il bus SPI con i pin specificati
  SPI.begin(SSD_SCK, SSD_MISO, SSD_MOSI, SSD_CS);
  // 2. Tenta di montare la scheda SD
  // Il terzo parametro (es. 4000000) è la frequenza SPI. 
  // Se hai problemi di stabilità, abbassala (es. 1000000).
	if (!SD.begin(SSD_CS, SPI, 4000000)) {
    DEBUG_PRINTLN("Errore: Inizializzazione SD fallita!");
    DEBUG_PRINTLN("Attenzione: continuo senza registrazione dati");
    delay(2000);
    return(false);
  }
  // 3. Verifica tipo e dimensione (Controllo di prontezza)
  uint8_t cardType = SD.cardType();
  if (cardType == CARD_NONE) {
    DEBUG_PRINTLN("ERRORE: Nessuna scheda SD rilevata.");
    DEBUG_PRINTLN("Attenzione: continuo senza registrazione dati");
    SDpresent = false;
    return(false);
  }
  DEBUG_PRINTLN("SD inizializzata correttamente.");
	#ifdef DEBUG
		Serial.print("Tipo scheda: ");
		if (cardType == CARD_MMC) Serial.println("MMC");
		else if (cardType == CARD_SD) Serial.println("SDSC");
		else if (cardType == CARD_SDHC) Serial.println("SDHC");
		else Serial.println("Sconosciuto");

		uint64_t cardSize = SD.cardSize() / (1024 * 1024);
		Serial.printf("Dimensione: %llu MB\n", cardSize);
	#endif
	return(true);
}
void getFileDatiNameOggi(){
	DateTime now = rtc.now();
	int y = now.year();
  int m = now.month();
  int d = now.day();
  // Controllo della coerenza della data ritornata da rtc
	if (y < 2020 || y > 2100 || m < 1 || m > 12 || d < 1 || d > 31) {
        strncpy(NomeFileDatiOggi, "/dati.csv", sizeof(NomeFileDatiOggi));
        NomeFileDatiOggi[sizeof(NomeFileDatiOggi) - 1] = '\0';
        return;
  }
  snprintf(NomeFileDatiOggi, sizeof(NomeFileDatiOggi),
             "/%04d.csv", y);        
}
bool writeDataToFile(){
	// ricavo il nome del file odierno
	getFileDatiNameOggi();
	DateTime now = rtc.now();
	// verifico se esiste sulla SD: se esiste lo apro in append
	bool isNew = !SD.exists(NomeFileDatiOggi);
	// se non esiste c'è stato il cambio di anno data e lo creo
	// Apro in append
	File f = SD.open(NomeFileDatiOggi, FILE_APPEND);  // crea se non esiste
		if (!f){
			DEBUG_PRINTLN("Impossibile aprire il file di scrittura");
		 	return false;
		}
		if (isNew) {
			DEBUG_PRINTLN("Il file non esiste, scrivo la prima riga di intestazione");
			// Riga di intestazione del nuovo file dati
		  f.println("datetime,t_int_C,p_int_hPa,ur_int_pct, ua_int, t_est_C,p_est_hPa,ur_est_pct,ua_est, ventola_relay");
		}
		DEBUG_PRINTLN("Aggiungo i dati");	
		DatiMeteo di = datiCorrenti;
		DatiMeteo de = datiCorrenti_EXT;
		f.printf("%04d-%02d-%02d %02d:%02d:%02d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%d\n",
		      now.year(), now.month(), now.day(),
		      now.hour(), now.minute(), now.second(),
		      di.temperatura, di.pressione, di.umiditaRel, di.umiditaAss,
		      de.temperatura, de.pressione, de.umiditaRel, de.umiditaAss,
		      StatoVentola);
	f.close();
	return true;
}

