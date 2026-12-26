#include "project.h"
#include <math.h>
#include "modules/humidity_functions.h"
//
float calUmiditaAss(float tC, float ur, float pHPa){
  // p passata in hPa e t in C e umidita in percento
	float pPas = pHPa * 100;
	float Tk = tC + 273.15;
	float uru = ur / 100;
	float p_Sat = pSat(Tk);
	#ifdef DEBUG
		Serial.printf("P saturazione:     %.2f Pa\n", p_Sat);
	#endif
	// [kg_H2O/kg-ariasecca] Formula semi-empirica Hyland-Wexler
	float x = (0.622 * uru * p_Sat)/(pPas - uru * p_Sat);
	return(x);
}
float pSat(float T_kelvin){
	// calcolo della pressione disaturazione alla temperatura passata
	// [Pa]
	return(exp(65.81 - (7066.27 / T_kelvin) - (5.976 * log(T_kelvin))));
}
