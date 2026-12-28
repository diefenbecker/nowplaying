//********************************************************
// Konfigurierbare Anzeigen
//********************************************************

const char* ANZEIGEN_DATEI = "/anzeigen.json";

//********************************************************
// Eigene Zeichen für das Display
// Aufbau: Breite, dann eine Spalte pro Byte.
// Bit 0 (Wert 1) = oberste Pixelreihe, Bit 7 (Wert 128) = unterste.
// Die Felder müssen global sein, MD_Parola merkt sich nur den Zeiger.
//********************************************************
#define ZEICHEN_OBEN   '\x01'
#define ZEICHEN_UNTEN  '\x02'
#define ZEICHEN_GRAD   '\x03'

uint8_t zeichenOben[]  = { 5, 0x01, 0x01, 0x01, 0x01, 0x01 };  // Strich ganz oben
uint8_t zeichenUnten[] = { 5, 0x80, 0x80, 0x80, 0x80, 0x80 };  // Strich ganz unten
uint8_t zeichenGrad[]  = { 3, 0x07, 0x05, 0x07 };              // geschlossener Kreis oben: ###
                                                                //                           # #
                                                                //                           ###
// Nach display.begin() aufrufen
void eigeneZeichenAnlegen() {
  display.addChar(ZEICHEN_OBEN,  zeichenOben);
  display.addChar(ZEICHEN_UNTEN, zeichenUnten);
  display.addChar(ZEICHEN_GRAD,  zeichenGrad);
}

//********************************************************
// Platzhalter in der Vorlage durch die eigenen Zeichen ersetzen
void ersetzeSonderzeichen(String& t) {
  t.replace("{oben}",  String(ZEICHEN_OBEN));
  t.replace("{unten}", String(ZEICHEN_UNTEN));
  t.replace("{grad}",  String(ZEICHEN_GRAD));
  t.replace("\xC2\xB0", String(ZEICHEN_GRAD));   // direkt eingetipptes ° (UTF-8)
}

//********************************************************
// Für die Webseite: eigene Zeichen durch ähnliche Zeichen ersetzen
String fuerWeb(const String& text) {
  String t = text;
  t.replace(String(ZEICHEN_OBEN),  "\xE2\x80\xBE");  // ‾
  t.replace(String(ZEICHEN_UNTEN), "_");
  t.replace(String(ZEICHEN_GRAD),  "\xC2\xB0");      // °
  return t;
}

//********************************************************
void neueAnzeige(bool aktiv, uint8_t typ, const char* name, const char* topic1, const char* topic2,
                 const char* vorlage, uint8_t format, bool betrag) {
  if (anzahlAnzeigen >= MAX_ANZEIGEN) return;
  Anzeige& a = anzeigen[anzahlAnzeigen++];
  a.aktiv = aktiv;
  a.typ = typ;
  a.name = name;
  a.topic1 = topic1;
  a.topic2 = topic2;
  a.vorlage = vorlage;
  a.format = format;
  a.betrag = betrag;
  a.lauftext = false;
  a.wert1 = "";
  a.wert2 = "";
}

//********************************************************
// Standard-Anzeigen = die bisher fest programmierten Anzeigen
void setzeStandardAnzeigen() {
  anzahlAnzeigen = 0;
  neueAnzeige(true,  TYP_INNENTEMP,    "Innentemperatur",  "", "", "> {1} {grad}C", FMT_1NK, false);
  neueAnzeige(false, TYP_INNENFEUCHTE, "Innenluftfeuchte", "", "", "> {1} %",   FMT_1NK, false);
  neueAnzeige(true,  TYP_MQTT,    "Aussentemperatur", "heizung/aussentemp", "", "< {1} {grad}C", FMT_ROH, false);
  neueAnzeige(true,  TYP_UHRZEIT, "Uhrzeit", "", "", "{1} Uhr", FMT_ROH, false);
  neueAnzeige(true,  TYP_MQTT,    "Hausakku", "openWB/bat/8/get/soc", "", "Akku {1}%", FMT_ROH, false);
  neueAnzeige(true,  TYP_MQTT,    "PV-Leistung", "openWB/pv/10/get/power", "", "PV {1}", FMT_LEISTUNG, true);
  neueAnzeige(true,  TYP_MQTT,    "Pufferspeicher", "heizung/pufferoben", "heizung/pufferunten", "{oben} {1}  {unten} {2}", FMT_ROH, false);
  neueAnzeige(true,  TYP_MQTT,    "Tank Fibo", "openWB/vehicle/13/get/soc", "", "Fibo {1}%", FMT_ROH, false);
  neueAnzeige(false, TYP_MQTT,    "Tank Golf", "homeassistant/sensor/gti_fuel_level/state", "", "Golf {1}%", FMT_ROH, false);
  aktuelleAnzeige = -1;
}

//********************************************************
// Konfiguration aus LittleFS laden
void ladeAnzeigen() {
  File f = LittleFS.open(ANZEIGEN_DATEI, "r");
  if (!f) {
    Serial.println("Keine Anzeigen-Konfiguration gefunden, verwende Standardwerte");
    setzeStandardAnzeigen();
    speichereAnzeigen();
    return;
  }
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, f);
  f.close();
  if (err || !uebernehmeKonfig(doc)) {
    Serial.print("Anzeigen-Konfiguration fehlerhaft (");
    Serial.print(err.c_str());
    Serial.println("), verwende Standardwerte");
    setzeStandardAnzeigen();
    return;
  }
  Serial.print(anzahlAnzeigen);
  Serial.println(" Anzeigen geladen");
}

//********************************************************
// Konfiguration in LittleFS speichern
bool speichereAnzeigen() {
  JsonDocument doc;
  erzeugeKonfigJson(doc, false);
  File f = LittleFS.open(ANZEIGEN_DATEI, "w");
  if (!f) {
    Serial.println("Konnte Anzeigen-Konfiguration nicht speichern!");
    return false;
  }
  serializeJson(doc, f);
  f.close();
  Serial.println("Anzeigen-Konfiguration gespeichert");
  return true;
}

//********************************************************
// Text aus JSON lesen, kürzen und optional trimmen
String jsonText(JsonVariantConst v, unsigned int maxLaenge, bool trimmen) {
  const char* p = v | "";
  String s(p);
  if (trimmen) s.trim();
  if (s.length() > maxLaenge) s = s.substring(0, maxLaenge);
  return s;
}

//********************************************************
// JSON-Konfiguration übernehmen (vom Dateisystem oder aus dem Web)
// Bereits empfangene MQTT-Werte bleiben erhalten, wenn das Topic gleich bleibt.
bool uebernehmeKonfig(JsonDocument& doc) {
  JsonArrayConst liste = doc["anzeigen"];
  if (liste.isNull()) return false;

  // Alte Topics und Werte merken
  static String altTopic[MAX_ANZEIGEN * 2];
  static String altWert[MAX_ANZEIGEN * 2];
  int altAnzahl = 0;
  for (int i = 0; i < anzahlAnzeigen; i++) {
    if (anzeigen[i].topic1.length()) { altTopic[altAnzahl] = anzeigen[i].topic1; altWert[altAnzahl++] = anzeigen[i].wert1; }
    if (anzeigen[i].topic2.length()) { altTopic[altAnzahl] = anzeigen[i].topic2; altWert[altAnzahl++] = anzeigen[i].wert2; }
  }

  // MQTT-Server und allgemeine Einstellungen
  if (doc["mqtt"]["server"].is<const char*>()) {
    String srv = jsonText(doc["mqtt"]["server"], sizeof(mqttServer) - 1, true);
    if (srv.length()) strlcpy(mqttServer, srv.c_str(), sizeof(mqttServer));
  }
  long port = doc["mqtt"]["port"] | (long)mqttPort;
  if (port >= 1 && port <= 65535) mqttPort = (uint16_t)port;
  int sp = doc["scrollSpeed"] | scrollSpeed;
  scrollSpeed = constrain(sp, 10, 200);

  // Anzeigen
  anzahlAnzeigen = 0;
  for (JsonObjectConst o : liste) {
    if (anzahlAnzeigen >= MAX_ANZEIGEN) break;
    Anzeige& a = anzeigen[anzahlAnzeigen];
    a.aktiv = o["aktiv"] | true;
    int typ = o["typ"] | TYP_MQTT;
    a.typ = (typ >= 0 && typ < TYP_ANZAHL) ? typ : TYP_MQTT;
    a.name = jsonText(o["name"], 30, true);
    a.topic1 = jsonText(o["topic1"], 100, true);
    a.topic2 = jsonText(o["topic2"], 100, true);
    a.vorlage = jsonText(o["vorlage"], 60, false);
    int fmt = o["format"] | FMT_ROH;
    a.format = (fmt >= 0 && fmt < FMT_ANZAHL) ? fmt : FMT_ROH;
    a.betrag = o["betrag"] | false;
    a.lauftext = o["lauftext"] | false;

    a.wert1 = "";
    a.wert2 = "";
    for (int k = 0; k < altAnzahl; k++) {
      if (a.topic1.length() && altTopic[k] == a.topic1) a.wert1 = altWert[k];
      if (a.topic2.length() && altTopic[k] == a.topic2) a.wert2 = altWert[k];
    }
    anzahlAnzeigen++;
  }
  aktuelleAnzeige = -1;
  return true;
}

//********************************************************
// Konfiguration als JSON. mitWerten=true zusätzlich mit
// aktuellen Werten und Vorschau (für die Weboberfläche)
void erzeugeKonfigJson(JsonDocument& doc, bool mitWerten) {
  doc["mqtt"]["server"] = mqttServer;
  doc["mqtt"]["port"] = mqttPort;
  doc["scrollSpeed"] = scrollSpeed;
  if (mitWerten) {
    doc["version"] = fw_version;
    doc["max"] = MAX_ANZEIGEN;
    doc["helligkeit"] = helligkeit;
    doc["wechselzeit"] = wechselzeit;
    doc["mqttVerbunden"] = mqttclient.connected();
    doc["aktuell"] = platteAngezeigt ? String("NOW SPINNING") : fuerWeb(String(anzeigeText));
  }
  JsonArray liste = doc["anzeigen"].to<JsonArray>();
  for (int i = 0; i < anzahlAnzeigen; i++) {
    Anzeige& a = anzeigen[i];
    JsonObject o = liste.add<JsonObject>();
    o["aktiv"] = a.aktiv;
    o["typ"] = a.typ;
    o["name"] = a.name;
    o["topic1"] = a.topic1;
    o["topic2"] = a.topic2;
    o["vorlage"] = a.vorlage;
    o["format"] = a.format;
    o["betrag"] = a.betrag;
    o["lauftext"] = a.lauftext;
    if (mitWerten) {
      o["wert1"] = a.wert1;
      o["wert2"] = a.wert2;
      o["vorschau"] = fuerWeb(baueText(i));
    }
  }
}

//********************************************************
// Einen Rohwert entsprechend dem Format aufbereiten
String formatiereWert(const String& roh, uint8_t format, bool betrag) {
  if (roh.length() == 0) return "--";

  if (format == FMT_ROH) {
    if (betrag && roh.startsWith("-")) return roh.substring(1);
    return roh;
  }

  float v = roh.toFloat();
  if (betrag) v = fabsf(v);

  switch (format) {
    case FMT_GANZ: return String(lroundf(v));
    case FMT_1NK:  return String(v, 1);
    case FMT_2NK:  return String(v, 2);
    case FMT_LEISTUNG:
      if (fabsf(v) < 1000) return String(lroundf(v)) + "W";
      return String(v / 1000.0, 2) + "kW";
  }
  return roh;
}

//********************************************************
// Den Anzeigetext für Anzeige i zusammenbauen
String baueText(int i) {
  Anzeige& a = anzeigen[i];
  String w1 = "";
  String w2 = "";
  struct tm zeit;

  switch (a.typ) {
    case TYP_MQTT:
      w1 = formatiereWert(a.wert1, a.format, a.betrag);
      w2 = formatiereWert(a.wert2, a.format, a.betrag);
      break;
    case TYP_UHRZEIT:
      if (holeZeit(zeit)) {
        char b[8];
        snprintf(b, sizeof(b), "%02d:%02d", zeit.tm_hour, zeit.tm_min);
        w1 = b;
        w2 = weekDays[zeit.tm_wday];
      } else {
        w1 = "--:--";
        w2 = "--";
      }
      break;
    case TYP_DATUM:
      if (holeZeit(zeit)) {
        char b[8];
        snprintf(b, sizeof(b), "%02d.%02d.", zeit.tm_mday, zeit.tm_mon + 1);
        w1 = b;
        w2 = weekDays[zeit.tm_wday];
      } else {
        w1 = "--.--.";
        w2 = "--";
      }
      break;
    case TYP_INNENTEMP:
      w1 = (bmeOk && !isnan(temperatur)) ? formatiereWert(String(temperatur, 2), a.format, a.betrag) : "--";
      break;
    case TYP_INNENFEUCHTE:
      w1 = (bmeOk && !isnan(luftfeuchte)) ? formatiereWert(String(luftfeuchte, 2), a.format, a.betrag) : "--";
      break;
    case TYP_TEXT:
      break;
  }

  String t = a.vorlage;
  if (t.length() == 0) t = "{1}";
  ersetzeSonderzeichen(t);   // zuerst, damit Werte nicht verändert werden
  t.replace("{1}", w1);
  t.replace("{2}", w2);
  return t;
}

//********************************************************
// Anzeige i auf dem Display ausgeben
void zeigeAnzeige(int i) {
  String t = baueText(i);
  strlcpy(anzeigeText, t.c_str(), sizeof(anzeigeText));

  Serial.print("Anzeige ");
  Serial.print(i + 1);
  Serial.print(" (");
  Serial.print(anzeigen[i].name);
  Serial.print("): ");
  Serial.println(anzeigeText);

  display.displayClear();
  if (anzeigen[i].lauftext) {
    display.displayText(anzeigeText, PA_LEFT, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
    lauftextAktiv = true;
  } else {
    lauftextAktiv = false;
    display.setTextAlignment(PA_CENTER);
    display.print(anzeigeText);
  }
}

//********************************************************
// Zur nächsten aktiven Anzeige weiterschalten
void naechsteAnzeige() {
  if (anzahlAnzeigen == 0) {
    display.displayClear();
    return;
  }
  for (int n = 0; n < anzahlAnzeigen; n++) {
    aktuelleAnzeige = (aktuelleAnzeige + 1) % anzahlAnzeigen;
    if (anzeigen[aktuelleAnzeige].aktiv) {
      zeigeAnzeige(aktuelleAnzeige);
      return;
    }
  }
  // keine aktive Anzeige vorhanden
  lauftextAktiv = false;
  display.displayClear();
}

//********************************************************
// Nach einer Konfigurationsänderung sofort neu beginnen
void anzeigeNeuStarten() {
  aktuelleAnzeige = -1;
  lauftextAktiv = false;
  startMillisWechsel = millis() - (unsigned long)wechselzeit;
}
