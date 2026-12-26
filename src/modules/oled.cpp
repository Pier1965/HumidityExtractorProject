#include "project.h"
#include "modules/oled.h"

//
void initSCR(){
	// Inizializzo i due OLED
	displayPtr = &display_INT;
	pcaSelect(MUX_CH_OLED_INT);
		initinitSCR();
	pcaDisable();
	displayPtr = &display_EXT;
	pcaSelect(MUX_CH_OLED_EXT);
		initinitSCR();;
	pcaDisable();
}
void initinitSCR() {
		// SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
		if(!displayPtr->begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
		  DEBUG_PRINTLN(F("SSD1306 allocation failed... System locked"));
		  for(;;); // Don't proceed, loop forever
		}
		displayPtr->clearDisplay();
		displayPtr->setTextColor(WHITE, BLACK);
		displayPtr->setCursor(0, 0);
		displayPtr->setTextSize(1);
		displayPtr->println("OLED Inizialized");
		displayPtr->display();
		DEBUG_PRINTLN(F("SSD1306 allocation succeded!"));
		delay(2000);
		// Display static text
		displayPtr->clearDisplay();
		displayPtr->setCursor(0, 0);
		displayPtr->setTextSize(2);
		displayPtr->println("PPPC65");
		displayPtr->setCursor(0, 16);
		displayPtr->setTextSize(1);
		displayPtr->println("Garage");
		displayPtr->println("Ventilation");
		displayPtr->println("Manage");
		displayPtr->print("October 2026");
		displayPtr->display();
		delay(2000);
		displayPtr->clearDisplay();
		displayPtr->display();
		// Spengo fisicamente il display
		spegniOLED();
	STATO = AppState::OLEDOFF;
	OLEDRefreshed = false;
}
//
void checkStatoOLED(){
	switch (STATO) {
		case AppState::OLEDOFF:
		  if((oldSTATO == AppState::OLEDONDT) || (oldSTATO == AppState::OLEDON)){
		  	DEBUG_PRINTLN("Spegnimento OLED");
		  	OLEDRefreshed = false;
		    spegniOLED();
		    oldSTATO = STATO;
		  }
		  break;
		case AppState::OLEDONDT:
			// check dell'OLED acceso temporaneamente da spegnere
			if(oldSTATO == AppState::OLEDOFF){
							DEBUG_PRINTLN("Accensione temporanea OLED");
							accendiOLED();
              printMeteoData2OLED();
              oldSTATO = STATO;          
      }
			if((millis() - startMillisOLED) > DT_OLED){
				DEBUG_PRINTLN("Spegnimento OLED per passato DT");
		    spegniOLED();		    
				oldSTATO = AppState::OLEDOFF;
				STATO = AppState::OLEDOFF;
				OLEDRefreshed = false;
			} 
			else if(OLEDRefreshed == false)
        	printMeteoData2OLED();
			break;
		case AppState::OLEDON:
			if(OLEDRefreshed == false){
				DEBUG_PRINTLN("Accensione permanente OLED");
		    accendiOLED();
		    printMeteoData2OLED();
		    oldSTATO = STATO;
      }
		break;
	}
}
//
void printMeteoData2OLED(){
	// Stampo i dati interni ed esterni su entrambi gli OLED
	displayPtr = &display_INT;
	pcaSelect(MUX_CH_OLED_INT);
		printMeteoData(datiCorrenti);
	pcaDisable();
	displayPtr = &display_EXT;
	pcaSelect(MUX_CH_OLED_EXT);
		printMeteoData(datiCorrenti_EXT);
	pcaDisable();
	OLEDRefreshed = true;
}
//
void printMeteoData(const DatiMeteo &dati){
	displayPtr->clearDisplay();
	// Posiziono il cursore per scrittura data ora
	displayPtr->setCursor(0, 0);
	// scrittura data ora
  displayPtr->println(dati.timestamp);
  // Posiziono il cursore per scrittura temperatura
	displayPtr->setCursor(0, 16);
	// scrittura temperatura
  displayPtr->printf("Temp:  %.1f C", dati.temperatura);
  // Posiziono il cursore per scrittura umidita relativa
	displayPtr->setCursor(0, 16+1*12);
	// scrittura umidita relativa
  displayPtr->printf("Ur:  %.1f %%", dati.umiditaRel);
  // Posiziono il cursore per scrittura umidita assoluta
	displayPtr->setCursor(0, 16+2*12);
	// scrittura umidita assoluta
  displayPtr->printf("Ua:  %.4f", dati.umiditaAss);
  // Posiziono il cursore per scrittura pressione
	displayPtr->setCursor(0, 16+3*12);
	// scrittura pressione
  displayPtr->printf("Press: %.0f hPa", dati.pressione);
  displayPtr->display();
}
void printSCR_TXTMSG(unsigned char x, unsigned char y, String str){
	displayPtr->clearDisplay();
  displayPtr->setCursor(x, y);
  displayPtr->println(str);
  displayPtr->display();
}
void printSCR_MSG(String str){
	displayPtr->clearDisplay();
  displayPtr->setCursor(0, 0);
  displayPtr->println("LOG: ");
  displayPtr->println(str);
  displayPtr->display();
}
void printSCR_STATO(String str){
  displayPtr->setCursor(0, 3*HL);
  displayPtr->print("                      ");
  displayPtr->setCursor(0, 3*HL);
  displayPtr->print("STATO: ");
  displayPtr->println(str);
  displayPtr->display();
}
void printSCR_lettura(String str){
  displayPtr->setCursor(0, 6*HL+2);
  displayPtr->setTextSize(2);
  displayPtr->print("            ");
  displayPtr->setCursor(0, 6*HL+2);
  displayPtr->println(str);
  displayPtr->setTextSize(1);
  displayPtr->display();        
}
void spegniOLED() {
	displayPtr = &display_INT;
	pcaSelect(MUX_CH_OLED_INT);
    displayPtr->ssd1306_command(SSD1306_DISPLAYOFF);
  pcaDisable();
  displayPtr = &display_EXT;
	pcaSelect(MUX_CH_OLED_EXT);
    displayPtr->ssd1306_command(SSD1306_DISPLAYOFF);
  pcaDisable();
}
void accendiOLED() {
  displayPtr = &display_INT;
	pcaSelect(MUX_CH_OLED_INT);
    displayPtr->ssd1306_command(SSD1306_DISPLAYON);
  pcaDisable();
  displayPtr = &display_EXT;
	pcaSelect(MUX_CH_OLED_EXT);
    displayPtr->ssd1306_command(SSD1306_DISPLAYON);
  pcaDisable();
}
#ifdef WIFI
	void printSCR_notavail(){
	  displayPtr->clearDisplay();
	  displayPtr->setCursor(0, 0);
	  displayPtr->println("Canale non disponibile...");
	  //lcd.setCursor(0, 1);
	  displayPtr->print("Riconnessione...");
	  displayPtr->display();
	  //delay(1000);
	}
	void printSCR_yesnet(){
    displayPtr->clearDisplay();
    displayPtr->setCursor(0, 0);
    displayPtr->println("Internet OK");
    displayPtr->print("SSID: ");
    displayPtr->println(WiFi.SSID());
    displayPtr->print("IP: ");
    displayPtr->println(WiFi.localIP());
    displayPtr->display();
	}
	void printSCR_nonet(){
    displayPtr->clearDisplay();
    displayPtr->setCursor(0, 0);
    displayPtr->print("No Internet");
    displayPtr->display();
	}
	void printSCR_attesaWL(){
    displayPtr->clearDisplay();
    displayPtr->setCursor(0, 0);
    displayPtr->println("Attesa WIFI!");
    //lcd.setCursor(0, 1);
    displayPtr->print("Connessione...");
    displayPtr->display();
	}
	void printSCR_recuperoora(){
    displayPtr->clearDisplay();
    displayPtr->setCursor(0, 0);
    displayPtr->println("Attesa orario!");
    //lcd.setCursor(0, 1);
    displayPtr->print("Connessione NTP");
    displayPtr->display();
	}
	void printSCR_email(String str){
    displayPtr->setCursor(0, 4*HL);
    displayPtr->setTextSize(1);
    displayPtr->print("            ");
    displayPtr->setCursor(0, 4*HL);
    displayPtr->println(str);
    displayPtr->setTextSize(1);
    displayPtr->display();
	}
#endif
