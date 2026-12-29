#include "project.h"
//
//
void setup() {
	#ifdef DEBUG
  	Serial.begin(115200);
  	while (!Serial) delay(10);
  #endif
  delay(500);
  // Inizializzazione del bus I2C con i pin personalizzati
  DEBUG_PRINTLN("Inizializzazione del bus I2C");
  Wire.begin(I2C_SDA, I2C_SCL);
  DEBUG_PRINTLN("Inizializzazione Multiplexer");
  initMux();
  // Inizializzazione sensori temperatura umidita e pressione
  DEBUG_PRINTLN("Inizializzo AHTX0 e BMP280");
  initSensors(I2C_SDA, I2C_SCL);
  // Inizializzazione pulsante
  DEBUG_PRINTLN("Inizializzo pulsante");
  init_button();
  // Inizializzazione relay ventola
  DEBUG_PRINTLN("Inizializzo relay ventola");
  initRelayPin();
  // Inizializzazione timer lettura
  startMillis = millis();
  startMillisOLED = startMillis;
  startMillisAcquisizioneDati = startMillis;
  startMillisWriteDataFile = startMillis;
  // Inizializzazione stato di funzionamento
  STATO = AppState::OLEDOFF;
  // Inizializzazione orologio hardware DS3231
  DEBUG_PRINTLN("Inizializzo CLOCK");
  initCLK();
  // Inizializzazione OLED
	DEBUG_PRINTLN("Inizializzo OLED");
	initSCR();
	// Inizializzazione microSD
	DEBUG_PRINTLN("Inizializzo microSD");
	SDpresent = initMicroSD();
	// Inizializzazione del webserver
	DEBUG_PRINTLN("Inizializzo il webserver");
	initWebServer();
	// Watchdog per riavviare se qualcosa si blocca
	esp_task_wdt_init(30, true); // timeout 30 secondi, panic=true -> riavvia
	esp_task_wdt_add(NULL);      // sorveglia il task corrente (loop)
}
//
void loop() {
	// Lettura pulsante
	chk_button();
	//
	// devo leggere i sensori, scrivo in microSD?
	checkSensors();
	//
	// Gestione dati su OLED secondo lo stato di funzionamento
	checkStatoOLED();
	// 
	// Gestione stato ventola di estrazione
	handleFan();
	// Gestione della pagina web da access poin per lettura grafici
	// e impostazione soglie di umidità per partenza ventola e impostazione ora
  server.handleClient();
  //
  // reset del watchdog
  esp_task_wdt_reset();
}
