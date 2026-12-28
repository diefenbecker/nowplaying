//******************************************************
// Now Playing
// MAX7219-Matrix + BME280 + MQTT auf ESP8266
//
// Die Anzeigen (MQTT-Topics, Reihenfolge, Texte, ein/aus)
// werden über die Weboberfläche http://<ip>/anzeigen
// konfiguriert und im LittleFS als /anzeigen.json gespeichert.
//
// Benötigte Bibliotheken zusätzlich zu den bisherigen:
//   - ArduinoJson (Benoit Blanchon), Version 7.x
// In der IDE unter Werkzeuge -> Flash Size eine Variante
// MIT Dateisystem wählen, z.B. "4MB (FS:2MB OTA:~1019KB)".
//******************************************************
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <EEPROM.h>
#include <LittleFS.h>
#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <PubSubClient.h>
#include <Ticker.h>
#include <time.h>
#include "myTypes.h"
#include "anzeigen_html.h"

// WLAN-Daten
ESP8266WebServer server(80);
WiFiClient wifiClient;
Ticker setupTimeOut_timer;  // Timer um AP zu resetten
int webtypeGlob;
uint8_t mac[6];
String stationList = "";
int setupTimeOut = 0;  // Timeout für AP initialisieren
String macAdresse;
String ipAdresse;
String myHostname;
String apSSID = "WLAN-NowPlaying";
const int setupTimeOutLimit = 300;  // Zeit die AP bestehen bleibt (Sekunden)

// MQTT-Daten (Standardwerte, werden aus /anzeigen.json überschrieben)
char mqttServer[64] = "<mqtt_server>";
uint16_t mqttPort = 1883;
PubSubClient mqttclient(wifiClient);
unsigned long letzterMqttVersuch = 0;
bool mqttSofortVerbinden = true;
const unsigned long mqttWiederholIntervall = 15000;  // ms zwischen Verbindungsversuchen

// NTP Konfiguration
#define MY_NTP_SERVER "de.pool.ntp.org"
#define MY_TZ "CET-1CEST,M3.5.0/02,M10.5.0/03"
String weekDays[7] = { "Sonntag", "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag" };

// Version
const int fw_version = 1103;          // bei jeder neuen Version erhöhen!

// OTA: Update-Suche auf dem Server
// Das Gerät schaut stündlich, ob es eine Datei mit höherer
// Version gibt, z.B. .../ota/nowplaying/nowplaying_1104.bin
const char* OTA_ORDNER = "http://<dein_server>/ota/nowplaying/";
const char* OTA_NAME   = "nowplaying_";   // Dateiname = OTA_NAME + Version + ".bin"
const int   OTA_SPRUNG = 10;              // so viele Versionen weiter wird gesucht
const unsigned long OTA_INTERVALL = 3600000UL;   // stündlich
const unsigned long OTA_ERSTER    = 60000UL;     // erste Suche 1 Minute nach dem Start
String otaStatus = "noch nicht gesucht";
unsigned long otaLetzteSuche = 0;
bool otaErsteSuche = true;

// Neustart nach kurzer Wartezeit (damit die Antwortseite noch rausgeht)
bool neustartAngefordert = false;
unsigned long neustartAb = 0;

// Konfig aus EEPROM lesen
const int cfgStart = 0;
configData_t cfg;

// Hardwaretyp des MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 8
#define CS_PIN 15  //DIN => D7, CLK => D5
MD_Parola display = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// BME - Temperatursensor
Adafruit_BME280 bme;  // I2C
bool bmeOk = false;
float temperatur = NAN;
float luftfeuchte = NAN;

// Schalter um aufgestellte Schallplatte zu erkennen
int pinNowSpinning = D0;

// Konfigurierbare Anzeigen
Anzeige anzeigen[MAX_ANZEIGEN];
int anzahlAnzeigen = 0;
int aktuelleAnzeige = -1;
int scrollSpeed = 40;           // ms pro Schritt beim Lauftext
char anzeigeText[128] = "";     // muss global sein, MD_Parola merkt sich nur den Zeiger
bool lauftextAktiv = false;
bool platteAngezeigt = false;

// Warteschleifen
unsigned long startMillisTemp;
unsigned long startMillisWechsel;

// Freitext (per /receivefreedata)
String arr_freitext[10];
int arr_zaehler = 0;

// Sonstiges
int wechselzeit = 3000;  //Defaultwert
int helligkeit = 1;      //Defaultwert

//******************************************************
// SETUP
//******************************************************
void setup() {

  Serial.begin(115200);
  Serial.println();

  // Eeprom auslesen
  ladekonfig();

  if (cfg.brightness >= 0 && cfg.brightness <= 15) {
    helligkeit = cfg.brightness;
  }
  if (cfg.changetime >= 1000 && cfg.changetime <= 10000) {
    wechselzeit = cfg.changetime;
  }

  display.begin();
  eigeneZeichenAnlegen();
  display.setIntensity(helligkeit);
  display.displayClear();
  display.setTextAlignment(PA_CENTER);

  pinMode(pinNowSpinning, INPUT_PULLDOWN_16);

  // Temperatursensor (läuft auch ohne Sensor weiter, zeigt dann "--")
  bmeOk = bme.begin(0x76);
  if (!bmeOk) {
    Serial.println("Kann BME-Sensor nicht finden. Verkabelung prüfen!");
  }
  leseInnensensor();

  // Anzeigen-Konfiguration aus dem Dateisystem laden
  if (!LittleFS.begin()) {
    Serial.println("LittleFS konnte nicht gestartet werden!");
  }
  ladeAnzeigen();

  // MAC auslesen und in Variablen schreiben
  WiFi.macAddress(mac);
  macAdresse = macToStr(mac);
  macAdresse.toUpperCase();
  myHostname = macToHostname(mac);

  // Starte WLAN-Verbindung
  starteWLAN();

  // MQTT
  mqttclient.setServer(mqttServer, mqttPort);
  mqttclient.setCallback(mqttCallback);
  mqttclient.setBufferSize(512);
  mqttclient.setSocketTimeout(5);

  // NTP
  configTime(MY_TZ, MY_NTP_SERVER);

  startMillisTemp = millis();
  startMillisWechsel = millis();
}


//******************************************************
// LOOP
//******************************************************
void loop() {

  // Client-Anfragen abfragen
  server.handleClient();
  MDNS.update();

  // MQTT (blockiert nicht, wenn der Broker nicht erreichbar ist)
  mqttPflege();

  // Update-Suche auf dem Server
  if (cfg.data_ota_check == 1) otaLoop();
  if (neustartAngefordert && (long)(millis() - neustartAb) >= 0) {
    Serial.println("Neustart ...");
    delay(100);
    system_restart();
  }

  // Interne Sensoren jede Minute lesen
  if (millis() - startMillisTemp >= 60000) {
    startMillisTemp = millis();
    leseInnensensor();
  }

  //*************************************
  // Text wenn eine Platte abgestellt ist
  //*************************************
  if (digitalRead(pinNowSpinning) == HIGH) {
    if (!platteAngezeigt) {
      lauftextAktiv = false;
      display.displayClear();
      display.setTextAlignment(PA_CENTER);
      display.print("NOW SPINNING");
      platteAngezeigt = true;
    }
    return;
  }

  // Platte wurde gerade weggenommen -> sofort weiter mit den Anzeigen
  if (platteAngezeigt) {
    platteAngezeigt = false;
    naechsteAnzeige();
    startMillisWechsel = millis();
    return;
  }

  //*********************************
  // Wenn keine Platte abgestellt ist
  //*********************************
  if (lauftextAktiv) {
    // Lauftext: weiterschalten, sobald er komplett durchgelaufen ist
    if (display.displayAnimate()) {
      lauftextAktiv = false;
      naechsteAnzeige();
      startMillisWechsel = millis();
    }
  } else if (millis() - startMillisWechsel >= (unsigned long)wechselzeit) {
    startMillisWechsel = millis();
    naechsteAnzeige();
  }
}

//******************************************************
void leseInnensensor() {
  if (bmeOk) {
    temperatur = bme.readTemperature();
    luftfeuchte = bme.readHumidity();
  }
}
