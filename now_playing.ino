#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <EEPROM.h>
#include "myTypes.h"
#include <Ticker.h>
#include <time.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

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
const int setupTimeOutLimit = 300;  // Zeit die AP bestehen bleibt. War mal 600, jetzt nur noch 5 Minuten

// MQTT-Daten
const char* mqtt_server = "<mqtt_server>";
const uint16_t mqtt_server_port = 1883; 
PubSubClient mqttclient(wifiClient);

// NTP Konfiguration
#define MY_NTP_SERVER "de.pool.ntp.org"
#define MY_TZ "CET-1CEST,M3.5.0/02,M10.5.0/03"
time_t now;
tm tm;
String uhrzeit_std;
String uhrzeit_min;
String weekDays[7] = { "Sonntag", "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag" };
String wochentag;
String months[12] = { "Januar", "Februar", "März", "April", "Mai", "Juni", "Juli", "August", "September", "Oktober", "November", "Dezember" };

// Version
const int fw_version = 1003;

// Konfig aus EEPROM lesen
const int cfgStart = 0;
configData_t cfg;

// Hardwaretyp des MAX7219
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 8
#define CS_PIN 15  //DIN => D7, CLK => D5
MD_Parola display = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

// BME - Temperatursensor
#define SEALEVELPRESSURE_HPA (1013.25)
Adafruit_BME280 bme;  // I2C

// Schalter um aufgestellte Schallplatte zu erkennen
int pinNowSpinning = D0;

//LDR an A0
//const int LDR = A0;
//int input_ldr = 0;

// Warteschleifen
unsigned long startMillisTemp;
unsigned long currentMillisTemp;
unsigned long startMillisWechsel;
unsigned long currentMillisWechsel;
unsigned long startMillisLDR;
unsigned long currentMillisLDR;

// Externe Daten deklarieren
// Kommen per MQTT Subscribe
String aussentemperatur;
String akkustand;
String puffer;
String pvleistung;
String tankfibo;
String pufferunten;
String pufferoben;

// Sonstiges
String freitext = "";
String freitextzeit = "";
String arr_freitext[10];
int arr_zaehler = 0;
int anzeigennummer = 0;
String luftfeuchte;
String temperatur;
int wechselzeit = 3000;  //Defaultwert
int helligkeit = 1;      //Defaultwert

//******************************************************
// SETUP
//******************************************************
void setup() {

  Serial.begin(115200);

  // Eeprom auslesen
  ladekonfig();
  
  if (cfg.brightness >= 0 && cfg.brightness <= 15) { 
    helligkeit = cfg.brightness;
  }
  if (cfg.changetime >= 1000 && cfg.changetime <= 10000) {
    wechselzeit = cfg.changetime;
  }

  display.begin();  
  display.setIntensity(helligkeit);
  display.displayClear();
  display.setTextAlignment(PA_CENTER);

  pinMode(pinNowSpinning, INPUT_PULLDOWN_16);
  //pinMode(LDR, INPUT);

  // Temperatursensor
  bool status;
  status = bme.begin(0x76);
  if (!status) {
    Serial.println("Kann BME-Sensor nicht finden. Verkabelung prüfen!");
    while (1);
  }

  // Initiial die Werte für Temperatur und Luftfeuchte setzen
  temperatur = String(bme.readTemperature());
  luftfeuchte = String(bme.readHumidity());

  // Sonstiges
  startMillisTemp = millis();
  startMillisWechsel = millis();

  // MAC auslesen und in Variablen schreiben
  WiFi.macAddress(mac);
  macAdresse = macToStr(mac);
  macAdresse.toUpperCase();
  myHostname = macToHostname(mac);

  // Starte WLAN-Verbindung
  starteWLAN();

  // MQTT
  mqttclient.setServer(mqtt_server, 1883);  // MQTT Standard-Port 1883
  mqttclient.setCallback(mqttCallback);

  // NTP
  configTime(MY_TZ, MY_NTP_SERVER);
}


//******************************************************
// LOOP
//******************************************************
void loop() {
  
  // Client-Anfragen abfragen
  server.handleClient();

  // MQTT
  if (!mqttclient.connected()) {
    reconnect();
  }
  mqttclient.loop();

  // LDR abfragen
  //currentMillisLDR = millis();
  //if (currentMillisLDR - startMillisLDR >= 5000) {
  //startMillisLDR = currentMillisLDR;
  //input_ldr = analogRead(LDR);
  //Serial.print("Helligkeit: ");
  //Serial.println(input_ldr);
  //mit meinem LDR und 8.2K zwischen 500 und 1000 auf 1-15 mappen
  //input_ldr=map(input_ldr,700,1000,0,8);
  //if (input_ldr<0) { input_ldr=0; }
  //Serial.print("Helligkeit gemappt: ");
  //Serial.println(input_ldr);
  //display.setIntensity(input_ldr);
  //}

  // Daten aktualisieren
  currentMillisTemp = millis();
  if (currentMillisTemp - startMillisTemp >= 60000) {
    startMillisTemp = currentMillisTemp;
    //Interne Sensoren
    temperatur = String(bme.readTemperature());    
    luftfeuchte = String(bme.readHumidity());    
    //MQTT-Daten über Callback vom MQTT-Broker!!
  }

  if (digitalRead(pinNowSpinning) == HIGH) {
    //*************************************
    // Text wenn eine Platte abgestellt ist
    //*************************************
    display.print("NOW SPINNING");
    //Serial.println("Now Spinning");

  } else {
    //*********************************
    // Wenn keine Platte abgestellt ist
    //*********************************
    currentMillisWechsel = millis();
    if (currentMillisWechsel - startMillisWechsel >= wechselzeit) {

      startMillisWechsel = currentMillisWechsel;
      anzeigennummer++;
      Serial.print("Anzeigenummer: ");
      Serial.println(anzeigennummer);
      switch (anzeigennummer) {
        //*******************
        //Innentemperatur anzeigen
        //*******************
        case 1:          
          display.displayClear();
          if (temperatur.length() > 1) {
            display.print("> " + temperatur.substring(0, temperatur.length() - 1) + " \"C");
          } else {
            display.print("> -- \"C");
          }
          Serial.print("Temperatur: ");
          Serial.print(temperatur);
          Serial.println(" °C");
          break;
        //********************
        //Innenluftfeuchte anzeigen
        //********************
        /*
        case 2:
          display.displayClear();
          if (luftfeuchte.length() > 1) {
            display.print("> " + luftfeuchte.substring(0, luftfeuchte.length() - 1) + " %");
          } else {
            display.print("> -- %");
          }
          Serial.print("Luftfeuchte: ");
          Serial.print(luftfeuchte);
          Serial.println(" %");
          break;
        */
        //*************************
        //Aussentemperatur anzeigen
        //*************************
        case 2:
          display.displayClear();
          if (aussentemperatur.length() > 1) {
            //display.print("< " + aussentemperatur.substring(0, aussentemperatur.length() - 1) + " \"C");
            display.print("< " + aussentemperatur + " \"C");
          } else {
            display.print("< -- \"C");
          }          
          Serial.println(aussentemperatur);
          break;        
        //****************
        //Uhrzeit anzeigen
        //****************
        case 3:
          time(&now);
          localtime_r(&now, &tm);
          Serial.print("Uhrzeit: ");
          Serial.print(tm.tm_hour);
          Serial.print(":");
          Serial.print(tm.tm_min);
          Serial.print(":");
          Serial.println(tm.tm_sec);
          uhrzeit_std = String(tm.tm_hour);
          if (uhrzeit_std.length() == 1) { uhrzeit_std = "0" + uhrzeit_std; }
          uhrzeit_min = String(tm.tm_min);
          if (uhrzeit_min.length() == 1) { uhrzeit_min = "0" + uhrzeit_min; }

          wochentag = weekDays[tm.tm_wday];
          Serial.print("Wochentag: ");
          Serial.println(wochentag);

          display.displayClear();
          display.print(uhrzeit_std + ":" + uhrzeit_min + " Uhr");
          break;
        //******************
        //Akkustand anzeigen
        //******************
        case 4:
          display.displayClear();          
          if (akkustand.length() > 0) {
            akkustand = "Akku " + akkustand + "%";
            display.print(akkustand);
            Serial.println(akkustand);
          } else {
            akkustand = "Akku --%";
            display.print(akkustand);
            Serial.println(akkustand);
          }
          break;
        //********************
        //PV-Leistung anzeigen
        //********************
        case 5:
          display.displayClear();
          pvleistung=String(abs(pvleistung.toFloat()/1000));
          if (pvleistung.length() > 0) {
            pvleistung="PV "+ pvleistung + "KW";
            display.print(pvleistung);
          } else {
            pvleistung = "PV --KW";
            display.print(pvleistung);
          }
          Serial.println(pvleistung);
          break;
        case 6:
          //***************************
          //Puffertemperaturen anzeigen
          //***************************
          display.displayClear();
          if (pufferoben.length() > 0) {
            puffer = "- " + pufferoben + "  _ " + pufferunten;
            display.print(puffer);
          } else {
            puffer = "- --  _ --";
            display.print(puffer);
          }
          Serial.println(puffer);
          break;        
        //*************************
        //Tankfüllstände
        //*************************
        case 7:
          display.displayClear();
          if (tankfibo.length() > 0) {
            display.print("Fibo " + tankfibo + "%");
            Serial.println("Fibo " + tankfibo + "%");
          } else {
            display.print("Fibo -- %");
            Serial.println("Fibo -- %");
          }          
          break;
        default:
          Serial.println("das darf nicht zu sehen sein...");
          break;
      }
      if (anzeigennummer >= 7) {
        anzeigennummer = 0;
        Serial.println("Anzeigenummer reset");
      }
    }
  }
}

//nur Testweise. Wird nicht benötigt
/*
void showTime() {
  time(&now);              // read the current time
  localtime_r(&now, &tm);  // update the structure tm with the current time
  Serial.print("year:");
  Serial.print(tm.tm_year + 1900);  // years since 1900
  Serial.print("\tmonth:");
  Serial.print(tm.tm_mon + 1);  // January = 0 (!)
  Serial.print("\tday:");
  Serial.print(tm.tm_mday);  // day of month
  Serial.print("\thour:");
  Serial.print(tm.tm_hour);  // hours since midnight  0-23
  Serial.print("\tmin:");
  Serial.print(tm.tm_min);  // minutes after the hour  0-59
  Serial.print("\tsec:");
  Serial.print(tm.tm_sec);  // seconds after the minute  0-61*
  Serial.print("\twday");
  Serial.print(tm.tm_wday);  // days since Sunday 0-6
  if (tm.tm_isdst == 1)      // Daylight Saving Time flag
    Serial.print("\tDST");
  else
    Serial.print("\tstandard");
  Serial.println();
}
*/