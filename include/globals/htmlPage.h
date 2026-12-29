#pragma once
// cd data && (echo '#include "globals/htmlPage.h"'; xxd -i index.html | sed 's/^unsigned/const unsigned/') > ../src/globals/htmlPage.cpp
/*
const per risparmiare RAM: xxd -i di default genera unsigned char index_html[], che occuperebbe RAM. Trasformandolo in const unsigned char (con sed), su ESP32 finisce direttamente in Flash (.rodata).

  
Niente \0 finale: xxd -i genera i byte esatti del file senza il terminatore \0, ma genera anche la variabile index_html_len. Quindi in handleRoot() useremo server.send_P passando esplicitamente la lunghezza!

  
Dove generare il file: invece di generare un .h (che, se incluso da project.h, finirebbe in più unità di compilazione), la soluzione più pulita in C/C++ è generare direttamente src/globals/htmlPage.cpp e tenere in include/globals/htmlPage.h solo le due dichiarazioni extern!
*/

extern const unsigned char index_html[];
extern const unsigned int index_html_len;
