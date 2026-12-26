#include "project.h"
#include "modules/button.h"
//
void init_button(){
  pinMode(TRIGGER_PIN, INPUT);
}
//
void chk_button(){
	//DEBUG_PRINTLN(static_cast<int>(STATO));
	// Controllo stato di pressione del pulsante
  button.currentState = digitalRead(TRIGGER_PIN);
  if (button.lastState == LOW && button.currentState == HIGH){       // fronte di salita
    button.pressedTime = millis();
    DEBUG_PRINTLN("Fronte salita");}
  else if (button.lastState == HIGH && button.currentState == LOW){ // fronte di discesa
  	// elaborazione dell'evento pulsante schiacciato
    button.releasedTime = millis();
    DEBUG_PRINTLN("Fronte discesa");
    long pressDuration = button.releasedTime - button.pressedTime;
    DEBUG_PRINTLN(pressDuration);
    // Valutazione della durata della pressione
    // Pressione lunga per settare orario o uscire da set orario
    if ((pressDuration > LONG_PRESS_TIME)){
    	DEBUG_PRINTLN("A long press is detected");
    	if(STATO != AppState::APMODE){
      	STATO = AppState::APMODE;
      	DEBUG_PRINTLN("Aggiornamento orario");}
    	else if(STATO == AppState::APMODE){
    		STATO = AppState::OLEDONDT;
    		DEBUG_PRINTLN("Uscita da aggiornamento orario");}
    }
    	// Pressione intermedia per accendere o spegnere permanenetmente l'OLED
    else if (((pressDuration > SHORT_PRESS_TIME) && (pressDuration < LONG_PRESS_TIME)) && (STATO != AppState::APMODE)){
    	DEBUG_PRINTLN("A short press is detected");
    	oldSTATO = STATO;
    	if(STATO == AppState::OLEDON){
    		STATO = AppState::OLEDOFF;
    	}
    	else if(STATO == AppState::OLEDOFF){
    		STATO = AppState::OLEDON;
    	}
    } 
    // Pressione rapida per accendere temporaneamente l'OLED     
    else if (((pressDuration > VERY_SHORT_PRESS_TIME) && (pressDuration < SHORT_PRESS_TIME)) && (STATO == AppState::OLEDOFF)){
    	// Faccio ripartire il timer dell'OLED
    	startMillisOLED = millis();
    	oldSTATO = STATO;
      STATO = AppState::OLEDONDT;
      //update_STATO();
      DEBUG_PRINTLN("An impulse press is detected");
      DEBUG_PRINTLN(pressDuration);
    }
  }
  // save the the last state
  button.lastState = button.currentState;
}
