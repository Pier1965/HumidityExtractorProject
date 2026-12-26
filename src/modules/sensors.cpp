#include "project.h"
#include <math.h>
#include "modules/sensors.h"
//
// Inizializzazione multiplexer
void initMux(){
  	Wire.beginTransmission(MUX_ADDR);
  	byte error = Wire.endTransmission();
  	if (error == 0) {
  		#ifdef DEBUG
					Serial.print("SUCCESS: PCA9548A trovato all'indirizzo 7x");
					Serial.println(MUX_CH_INT, HEX);
				// 2. Test opzionale: prova a scrivere sui registri (es. seleziona il canale 0)
				if (testPCA9548AChannel(MUX_CH_EXT)) {
				  Serial.println("SUCCESS: Comunicazione di scrittura (selezione canale) riuscita!");
				} else {
				  Serial.println("WARNING: Dispositivo trovato ma errore nella scrittura dei canali.");
		  	}
    	#endif
		} else {
			#ifdef DEBUG
				Serial.print("ERROR: PCA9548A NON trovato. Codice errore I2C: ");
				Serial.println(error);
				Serial.println("Controlla i cablaggi (SDA, SCL, VCC, GND).");
			#endif
		  while(1){}
		}
}
void initSensors(int sdaPin, int sclPin) {
		// Inizializza bus e sensori ATH e BMP
  	// Ritorna due oggetti Adafruit: BMP280 -> bmp e AHT20 -> aht    
    // Inizializzazione AHT20
    pcaSelect(MUX_CH_INT);
		  if (!aht.begin()) {
		  		DEBUG_PRINTLN("ERRORE: Impossibile inizializzare il sensore AHT20 interno!");
		  		while(1){};
		  } 
		  else
				DEBUG_PRINTLN("AHT20 interno trovato.");
		  // Inizializzazione BMP280 (usa l'indirizzo standard 0x76 o 0x77)
		  if (!bmp.begin(0x77) && !bmp.begin(0x76)) {
		  	DEBUG_PRINTLN("ERRORE: Impossibile trovare il sensore BMP280 interno!");
		  	while(1){};
			} else {
				DEBUG_PRINTLN("BMP280 interno trovato.");
				// Impostazioni consigliate per il BMP280
				bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
				                Adafruit_BMP280::SAMPLING_X2,
				                Adafruit_BMP280::SAMPLING_X16,
				                Adafruit_BMP280::FILTER_X16,
				                Adafruit_BMP280::STANDBY_MS_500);
			}
  	pcaDisable();
  	// Inizializzazione del sensore esterno collegato al multiplexer
  	pcaSelect(MUX_CH_EXT);
			if (!aht_ext.begin()) {
		  		DEBUG_PRINTLN("ERRORE: Impossibile inizializzare il sensore AHT20 esterno!");
		  		while(1){};
		  } 
		  else
				DEBUG_PRINTLN("AHT20 esterno trovato.");
		  // Inizializzazione BMP280 (usa l'indirizzo standard 0x76 o 0x77)
		  if (!bmp_ext.begin(0x77) && !bmp_ext.begin(0x76)) {
		  	DEBUG_PRINTLN("ERRORE: Impossibile trovare il sensore BMP280 esterno!");
		  	while(1){};
			} else {
				DEBUG_PRINTLN("BMP280 esterno trovato.");
				// Impostazioni consigliate per il BMP280
				bmp_ext.setSampling(Adafruit_BMP280::MODE_NORMAL,
				                Adafruit_BMP280::SAMPLING_X2,
				                Adafruit_BMP280::SAMPLING_X16,
				                Adafruit_BMP280::FILTER_X16,
				                Adafruit_BMP280::STANDBY_MS_500);
			}
  	pcaDisable();
}
// Funzione che attiva il canale specificato del PCA9548A (0-7)
void pcaSelect(uint8_t channel) {
    Wire.beginTransmission(MUX_ADDR);
    Wire.write(1 << channel);   // bit 7 impostato a 1 → attiva canale 7
    Wire.endTransmission();
}
//
void pcaDisable() {
    Wire.beginTransmission(MUX_ADDR);
    Wire.write(0x00);   // nessun canale attivo
    Wire.endTransmission();
}
void checkSensors(){
	// Aggiornamento lettura dati ogni DT_SAMPLINGS
	if((millis() - startMillisAcquisizioneDati) > DT_SAMPLINGS){
		// Lettura dei sensori di AHT20 e BMP280
		leggiSensori();
		// Azzero il timer di refresh acquisizione dati
		startMillisAcquisizioneDati = millis();
		// Scrittura su OLED 
		if((STATO == AppState::OLEDONDT) || (STATO == AppState::OLEDON))
			printMeteoData2OLED();
		#ifdef DEBUG
			Serial.println("------------ INTERNO ------------------------");
			Serial.printf("Temperatura interna (AHT20):	%.2f °C\n", datiCorrenti.temperatura);
			Serial.printf("Umidità interna relativa (AHT20): %.2f %%\n", datiCorrenti.umiditaRel);
			Serial.printf("Umidità interna assoluta: %.4f\n", datiCorrenti.umiditaAss);
			Serial.printf("Pressione interna (BMP280): %.2f hPa\n", datiCorrenti.pressione);
			//Serial.printf("Pulsante:   %d \n", button.lastState);
			Serial.println("------------ ESTERNO ------------------------");
			Serial.printf("Temperatura esterna (AHT20):	%.2f °C\n", datiCorrenti_EXT.temperatura);
			Serial.printf("Umidità relativa esterna (AHT20): %.2f %%\n", datiCorrenti_EXT.umiditaRel);
			Serial.printf("Umidità assoluta esterna: %.4f\n", datiCorrenti_EXT.umiditaAss);
			Serial.printf("Pressione esterna (BMP280): %.2f hPa\n", datiCorrenti_EXT.pressione);
			DateTime now = rtc.now();
			Serial.print("Data e ora: ");
			Serial.print(now.year(), DEC);
			Serial.print('/');
			Serial.print(now.month(), DEC);
			Serial.print('/');
			Serial.print(now.day(), DEC);
			Serial.print(" ");
			Serial.print(now.hour(), DEC);
			Serial.print(':');
			Serial.print(now.minute(), DEC);
			Serial.print(':');
			Serial.print(now.second(), DEC);
			Serial.println();
		#endif
	}
	// Scrivo i dati con frequenza DT_FILEW = 600000UL;
	if((millis() - startMillisWriteDataFile) > DT_FILEW){
		leggiSensori();
		// Azzero il timer di scrittura dati su file
		startMillisWriteDataFile = millis();
		// Scritura dei dati nel buffer circolare delle ultime 24h
		dailyHistory[dailyHistoryIndex].uaInt = datiCorrenti.umiditaAss*1000; // g/kg
		dailyHistory[dailyHistoryIndex].uaExt = datiCorrenti_EXT.umiditaAss*1000; // g/kg
		dailyHistory[dailyHistoryIndex].fanState = (StatoVentola == FanState::ON);
		// Indici: 0123 4 56 7 89 10 11 12 13 14 15 16 17 18
		// Testo:  2026 - 10 - 29    1  9  :  1  5  :  0  0
    //                           ^  ^     ^  ^
    //                           |__|     |__|
    //                           ORA      MINUTI
		// Caratteri 11 e 12 per l'ora (decine e unità)
		// '0' ascii -> 48 i dati timestamp sono in caratteri ascii per cui
		// 0ra: 19 -> 49 57 -> sottraendo 0 (48) -> (49-48)=1 (56-48)=9
		uint8_t ora = (datiCorrenti.timestamp[11] - '0') * 10 + (datiCorrenti.timestamp[12] - '0');
		// Caratteri 14 e 15 per i minuti (decine e unità)
		uint8_t minuto = (datiCorrenti.timestamp[14] - '0') * 10 + (datiCorrenti.timestamp[15] - '0');
		dailyHistory[dailyHistoryIndex].ora = ora;
		dailyHistory[dailyHistoryIndex].minuto = minuto;
		//
		// Incremento il puntatore alla prossima posizione in cui scrivere
		dailyHistoryIndex = (dailyHistoryIndex + 1) % N_DAILYDATA;
		DWSO++;
		//
		// Se la micro SD è stata rilevata correttamente, scrivo i dati su file?
		if(SDpresent){
			bool dataWritten = writeDataToFile();
			#ifdef DEBUG
				if(dataWritten)
					Serial.println("Datiscritti su microSD");
			#endif
		}
	}
}
void leggiSensori() {
    sensors_event_t humidity, temp_aht;
    DateTime now = rtc.now();
    // Lettura sensore interno
    //collegato al multiplexer
    //
    pcaSelect(MUX_CH_INT);
		  if (aht.getEvent(&humidity, &temp_aht)) {
		      datiCorrenti.temperatura = temp_aht.temperature;
		      datiCorrenti.umiditaRel = humidity.relative_humidity;
		      datiCorrenti.pressione = bmp.readPressure() / 100.0F;
		      datiCorrenti.umiditaAss = calUmiditaAss(datiCorrenti.temperatura, datiCorrenti.umiditaRel, datiCorrenti.pressione);
		      datiCorrenti.valida = true;
		      snprintf(datiCorrenti.timestamp, sizeof(datiCorrenti.timestamp), 
		       "%04u-%02u-%02u %02u:%02u:%02u",
		       (unsigned)now.year(), (unsigned)now.month(), (unsigned)now.day(),
		       (unsigned)now.hour(), (unsigned)now.minute(), (unsigned)now.second());
		  } else {
		  		DEBUG_PRINTLN("ERRORE: datiCorrenti non validi");
		      datiCorrenti.valida = false;
		  }
    pcaDisable();	
    // Lettura sensore esterno
    // collegato al multiplexer
    //
  	pcaSelect(MUX_CH_EXT);
		  if (aht_ext.getEvent(&humidity, &temp_aht)) {
		      datiCorrenti_EXT.temperatura = temp_aht.temperature;
		      datiCorrenti_EXT.umiditaRel = humidity.relative_humidity;
		      datiCorrenti_EXT.pressione = bmp_ext.readPressure() / 100.0F;
		      datiCorrenti_EXT.umiditaAss = calUmiditaAss(datiCorrenti_EXT.temperatura, datiCorrenti_EXT.umiditaRel, datiCorrenti_EXT.pressione);
		      datiCorrenti_EXT.valida = true;
		      snprintf(datiCorrenti_EXT.timestamp, sizeof(datiCorrenti_EXT.timestamp), 
		       "%04u-%02u-%02u %02u:%02u:%02u",
		       (unsigned)now.year(), (unsigned)now.month(), (unsigned)now.day(),
		       (unsigned)now.hour(), (unsigned)now.minute(), (unsigned)now.second());
		  } else {
		  		DEBUG_PRINTLN("ERRORE: datiCorrenti_ext non validi");
		      datiCorrenti_EXT.valida = false;
		  }
    pcaDisable();	
    // verifica della banda di oscillazione dei valori letti. Se la
    // differenza di Ua tra i due è minore della banda massima impostata
    // in parametri_funzionamento.h e rilevata dai test, allora impost Ua_ext=U_int
    if(fabsf(datiCorrenti.umiditaAss - datiCorrenti_EXT.umiditaAss) < BAND_MAX_INT_EXT)
    	datiCorrenti_EXT.umiditaAss = datiCorrenti.umiditaAss;
}
// Funzione di utilità per selezionare un canale (da 0 a 7) e verificare la risposta
bool testPCA9548AChannel(uint8_t channel) {
  if (channel > 7) return false;
  
  Wire.beginTransmission(MUX_ADDR);
  Wire.write(1 << channel); // Invia il bitmask per attivare il canale (es. 0x01 per ch 0)
  byte error = Wire.endTransmission();
  
  return (error == 0);
}

