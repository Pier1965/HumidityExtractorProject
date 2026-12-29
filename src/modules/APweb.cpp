#include "project.h"
//
void initWebServer(){
	WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  #ifdef DEBUG
		Serial.print("Wi-Fi: ");
		Serial.println(AP_SSID);
		Serial.print("Pagina web: http://");
		Serial.println(WiFi.softAPIP());
	#endif
	// gestione dei messaggi scambiati tra pagina web su cell/pc e web server su esp
	server.on("/", HTTP_GET, handleRoot);
	server.onNotFound([]() {
    server.send(404, "text/plain", "Pagina non trovata");
    DEBUG_PRINTLN("Pagina non trovata");
    DEBUG_PRINTLN(server.uri()); // <--- Ti mostrerà /status o /favicon.ico
  });
  //
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/settime", HTTP_POST, handleSetTime);
  server.on("/history", HTTP_GET, sendJsonArray);
  server.on("/update", HTTP_POST, []() {
			// Callback 1: Eseguita al termine della richiesta (upload completato o fallito)
		  server.sendHeader("Connection", "close");
		  // Invia la risposta al browser in base all'esito
		  server.send(200, "text/plain", (Update.hasError()) ? "Aggiornamento Fallito!" : "Aggiornamento Riuscito! Riavvio in corso...");
		  // Attendi un attimo per permettere l'invio della risposta, poi riavvia
      delay(1000);
      ESP.restart();
    }, [](){
    	// Callback 2: Eseguita durante il flusso di upload del file
    	// reset del watchdog per evitare il riavvio se dovessero 
    	//essere necessari piu dei 30sec impostati in main.cpp
  		esp_task_wdt_reset();
      HTTPUpload& upload = server.upload();
      if (upload.status == UPLOAD_FILE_START) {
          Serial.printf("Aggiornamento: %s\n", upload.filename.c_str());
		    // Inizia l'aggiornamento. UPDATE_SIZE_UNKNOWN accetta qualsiasi dimensione
		    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {
		        Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        // Scrivi i dati ricevuti nella memoria flash
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
       		Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_END) {
      	// Finalizza l'aggiornamento
        if (Update.end(true)) { // true per impostare la dimensione al progresso corrente
      	  Serial.printf("Aggiornamento riuscito: %u byte\nRiavvio...\n", upload.totalSize);
        } else {
      	  Update.printError(Serial);
        }
      }
    }
  );
	server.begin();
}
//
void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", (const char*)index_html, index_html_len);
}
//
void handleStatus() {
  DateTime now = rtc.now();

  char dateTime[25];
  snprintf(dateTime, sizeof(dateTime),
           "%04d-%02d-%02d %02d:%02d:%02d",
           now.year(), now.month(), now.day(),
           now.hour(), now.minute(), now.second());

	char json[256];
	snprintf(json, sizeof(json),
		"{\"datetime\":\"%s\",\"relay\":%s,"
		"\"Tint\":%.1f,\"Test\":%.1f,"
		"\"Urint\":%.1f,\"Urest\":%.1f,"
		"\"Uaint\":%.2f,\"Uaest\":%.2f,"
		"\"Pint\":%.0f,\"Pest\":%.0f}",
		dateTime,
		(StatoVentola == FanState::ON) ? "true" : "false",
		datiCorrenti.temperatura, datiCorrenti_EXT.temperatura,
		datiCorrenti.umiditaRel,  datiCorrenti_EXT.umiditaRel,
		datiCorrenti.umiditaAss * 1000.0f, datiCorrenti_EXT.umiditaAss * 1000.0f,
		datiCorrenti.pressione,   datiCorrenti_EXT.pressione
	);
	server.send(200, "application/json", json);
}
//
void handleSetTime() {
  if (!server.hasArg("dt")) {
    server.send(400, "text/plain", "Data/ora mancante");
    return;
  }

  String value = server.arg("dt");

  // Formato atteso: YYYY-MM-DDTHH:MM
  // oppure YYYY-MM-DDTHH:MM:SS
  int y, mo, d, h, mi, s = 0;
  int n = sscanf(value.c_str(), "%d-%d-%dT%d:%d:%d",
                 &y, &mo, &d, &h, &mi, &s);

  if (n < 5 ||
      y < 2000 || y > 2099 ||
      mo < 1 || mo > 12 ||
      d < 1 || d > 31 ||
      h < 0 || h > 23 ||
      mi < 0 || mi > 59 ||
      s < 0 || s > 59) {
    server.send(400, "text/plain", "Data/ora non valida");
    return;
  }

  DateTime dt(y, mo, d, h, mi, s);

  // Evita date inesistenti, ad esempio 31 febbraio.
  if (dt.year() != y || dt.month() != mo || dt.day() != d ||
      dt.hour() != h || dt.minute() != mi || dt.second() != s) {
    server.send(400, "text/plain", "Data/ora non valida");
    return;
  }

  rtc.adjust(dt);

  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "Orologio aggiornato");
}
//
void sendJsonArray(){
	JsonDocument doc; 
	JsonArray dataArray = doc["data"].to<JsonArray>();
	//unsigned int itemToSend = ((isfirst24h) ? DWSO : N_DAILYDATA);
	// Sono passati DT_FILEW i primi 10 minuti dall'accensione? Primo dato scritto
	if(DWSO > 0){
		// Sono già passate 24h di raccolta dati?
		unsigned int itemToSend = (unsigned int) ((DWSO < N_DAILYDATA) ? DWSO : N_DAILYDATA);
		// Se si è durante il primo giorno, i dati da inviare partono dall'indice 0
		// altrimenti dal dato più vecchio, che ha indice dailyHistoryIndex 
		// ossia il dato che verrà sovrascritto la prossima volta
		unsigned int switchDay = ((DWSO < N_DAILYDATA) ? 0 : 1);
		for (unsigned int i=0; i < itemToSend; i++){
			int idx = (dailyHistoryIndex * switchDay + i) % N_DAILYDATA;
			JsonObject obj = dataArray.add<JsonObject>();
			obj["i"] = dailyHistory[idx].uaInt;
			obj["e"] = dailyHistory[idx].uaExt;
			obj["F"] = dailyHistory[idx].fanState;
			obj["h"] = dailyHistory[idx].ora;
			obj["m"] = dailyHistory[idx].minuto;
		}
	}
	String jsonString;
	serializeJson(doc, jsonString);
	// Ora devo inviare la stringa, ma come???
	server.send(200, "application/json", jsonString);
}
