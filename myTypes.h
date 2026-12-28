#ifndef myTypes_h
#define myTypes_h

#include <WString.h>

//********************************************************
// Grundkonfiguration (liegt weiterhin im EEPROM)
//********************************************************
typedef struct {
  int valid;

  //WLAN
  char SSID[31];
  char password[64];

  //Helligkeit
  int brightness;

  //Zeit zwischen den Anzeigen
  int changetime;

  //***********************************************************************************
  //ab hier muessen neue Definitionen folgen, damit alte Werte nicht ueberschrieben werden
  //***********************************************************************************

  //Update-Suche auf dem Server (1 = an)
  int data_ota_check;

} configData_t;

//********************************************************
// Konfigurierbare Anzeigen (liegen im LittleFS als JSON)
//********************************************************
#define MAX_ANZEIGEN 16

// Typen einer Anzeige
#define TYP_MQTT          0   // Wert(e) von MQTT-Topics
#define TYP_UHRZEIT       1   // {1} = HH:MM, {2} = Wochentag
#define TYP_DATUM         2   // {1} = TT.MM., {2} = Wochentag
#define TYP_INNENTEMP     3   // {1} = Temperatur BME280
#define TYP_INNENFEUCHTE  4   // {1} = Luftfeuchte BME280
#define TYP_TEXT          5   // nur die Vorlage als fester Text
#define TYP_ANZAHL        6

// Formatierung der Werte
#define FMT_ROH           0   // unverändert
#define FMT_GANZ          1   // gerundet auf ganze Zahl
#define FMT_1NK           2   // 1 Nachkommastelle
#define FMT_2NK           3   // 2 Nachkommastellen
#define FMT_LEISTUNG      4   // unter 1000 -> "123W", sonst "1.23kW"
#define FMT_ANZAHL        5

struct Anzeige {
  bool    aktiv;
  uint8_t typ;
  String  name;
  String  topic1;
  String  topic2;
  String  vorlage;    // z.B. "Akku {1}%" oder "- {1}  _ {2}"
  uint8_t format;
  bool    betrag;     // Vorzeichen entfernen
  bool    lauftext;   // Text durchlaufen lassen statt statisch anzeigen
  String  wert1;      // zuletzt empfangener Rohwert Topic 1
  String  wert2;      // zuletzt empfangener Rohwert Topic 2
};

#endif
