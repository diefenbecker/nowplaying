#ifndef myTypes_h
#define myTypes_h

#include <WString.h>

typedef struct {
  int valid;                        

  //WLAN
  char SSID[31];
  char password[64];
  
  //Helligkeit
  int brightness;

  //Zeit zwischen den Anzeigen
  int changetime;

} configData_t;

#endif
