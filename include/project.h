#pragma once
//
#include <Arduino.h>
//
// Config
//
// flag di compilazione condizionale
#include "config/define.h"
// macro funzioni di compilazione condizionale es. DEBUG_PRINT
#include "config/prepro_settings.h"
// configurazione dei pin e dei parametri dell'hw in uso
#include "config/hw_settings.h"
// configurazione dei parametri della prova: intervallo di lettuta e Nmax letture
#include "config/parametri_funzionamento.h"
//
// variabili ed oggetti globali
//
#include "globals/global_variables.h"
#include "globals/global_objects.h"
#include "globals/htmlPage.h"
//
// Moduli
//
#include "modules/sensors.h"
#include "modules/clock.h"
#include "modules/humidity_functions.h"
#include "modules/oled.h"
#include "modules/Fan.h"
#include "modules/APweb.h"
#include "modules/button.h"
#include "modules/MicroSSD.h"
//#include "modules/wifi_conf.h"
//#include "modules/fs_conf.h"
//#include "modules/update_stato.h"


