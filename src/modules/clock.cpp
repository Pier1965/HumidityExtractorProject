#include "project.h"
#include "modules/clock.h"
//
void initCLK(){
	if (!rtc.begin()) {
    DEBUG_PRINTLN("Errore: RTC non trovato!");
    while (1);
  }
   // Aggiorna l'ora SOLO se la batteria era staccata o scarica!
  if (rtc.lostPower()) {
    DEBUG_PRINTLN("RTC ha perso alimentazione, imposto orario di default.");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}
