#include "project.h"
#include "modules/Fan.h"
void handleFan(){
	if(StatoVentola == FanState::OFF){
		if(datiCorrenti.umiditaAss > Ua_INT_TRIGGER){
			// Si accende solo se la stanza è umida E fuori c'è un vantaggio chiaro
			if((datiCorrenti.umiditaAss - datiCorrenti_EXT.umiditaAss) > INTEXT_Ua_AHT20){
				switchFan();
				// *)
				startMillisWriteDataFile = millis() - DT_FILEW - 1;
				// 
			}
		}
	} else {
		if(datiCorrenti.umiditaAss <= (Ua_INT_TRIGGER - Ua_INT_HYSTERESIS) ||
			(datiCorrenti.umiditaAss - datiCorrenti_EXT.umiditaAss) < INTEXT_Ua_AHT20){
			switchFan();
			// *) Forzo l'aggiornamento della scrittura dei dati con il nuovo stato della ventola
			// quindi se la ventola si accende e spegne n volte ho 2*n dati in più
			// e una copertura temporale di:
			// N_DAILYDATA * MINUTITRAWRITESD (1440min) - 2*n*MINUTITRAWRITESD + Somma durata cambi stato
			// Ma in questo modo vedo se ho oscillazionei di accensione/spegnimento anomale
			startMillisWriteDataFile = millis() - DT_FILEW - 1;
		}
	}
}
//
void switchFan(){
	StatoVentola = (StatoVentola == FanState::ON) ? FanState::OFF : FanState::ON;
	digitalWrite(RELAY_PIN, (StatoVentola == FanState::ON) ? HIGH : LOW);
	DEBUG_PRINT("Nuovo stato ventola: ");
  DEBUG_PRINTLN(StatoVentola == FanState::ON ? "ACCESA (HIGH)" : "SPENTA (LOW)");
}
//
void initRelayPin(){
	digitalWrite(RELAY_PIN, LOW);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);   // relè OFF (active-high)
  DEBUG_PRINTLN("Relè inizializzato su OFF (pin HIGH)");
}

