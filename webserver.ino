//********************************************************
// Gemeinsamer Seitenkopf. aktiv: 0=Start, 1=Anzeigen, 2=WLAN, 3=System, -1=ohne Menü (AP-Modus)
String seitenKopf(const char* titel, int aktiv, bool autoRefresh) {
  String s;
  s.reserve(900);
  s  = F("<!DOCTYPE html><html lang='de'><head><meta charset='utf-8'>"
         "<meta name='viewport' content='width=device-width, initial-scale=1.0'>");
  if (autoRefresh) s += F("<meta http-equiv='refresh' content='60'>");
  s += F("<title>Now Playing</title><link rel='stylesheet' href='/style.css'></head><body>"
         "<header class='top'><div class='logo'></div><h1>Now Playing</h1><span class='ver'>v");
  s += fw_version;
  s += F("</span>");
  if (aktiv >= 0) {
    s += F("<nav><a href='/'");
    if (aktiv == 0) s += F(" class='akt'");
    s += F(">Start</a><a href='/anzeigen'");
    if (aktiv == 1) s += F(" class='akt'");
    s += F(">Anzeigen</a><a href='/wlan'");
    if (aktiv == 2) s += F(" class='akt'");
    s += F(">WLAN</a><a href='/system'");
    if (aktiv == 3) s += F(" class='akt'");
    s += F(">System</a></nav>");
  }
  s += F("</header><main><h2>");
  s += titel;
  s += F("</h2>");
  return s;
}

// SEITEN_ENDE steht in anzeigen_html.h

//********************************************************
// Meldung nach Update o.ä.
void sendeMeldung(const String& titel, const String& text, bool neustart) {
  String s = seitenKopf(titel.c_str(), neustart ? -1 : 3, false);
  s += F("<div class='card'><p style='margin-top:0'>");
  s += text;
  s += F("</p>");
  if (neustart) {
    s += F("<p style='color:var(--muted);font-size:13px'>Das Display startet neu. Die Seite l&auml;dt in ca. 20 Sekunden automatisch neu.</p>"
           "<script>setTimeout(function(){location.href='/'},20000)</script>");
  } else {
    s += F("<div class='reihe'><a class='btn prim' href='/'>Zur &Uuml;bersicht</a>"
           "<a class='btn' href='/system'>Zur&uuml;ck zu System</a></div>");
  }
  s += F("</div>");
  s += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", s);
}

//********************************************************
// Seite System: Update-Suche, Firmware hochladen, Neustart
void webHandleSystem() {
  String s = seitenKopf("System", 3, false);
  s.reserve(3500);

  s += F("<form method='post' action='/system' class='card'><div class='reihe' style='justify-content:space-between'>"
         "<h3 style='margin:0'>Update-Suche auf dem Server</h3><label class='sw'><input type='checkbox' name='ota_check'");
  if (cfg.data_ota_check == 1) s += F(" checked");
  s += F("><span></span></label></div><p style='color:var(--muted);font-size:13px;margin:10px 0'>"
         "Das Display schaut st&uuml;ndlich, ob es unter <code>");
  s += OTA_ORDNER;
  s += F("</code> eine Datei mit h&ouml;herer Version gibt, z.B. <code>");
  s += OTA_NAME;
  s += fw_version + 1;
  s += F(".bin</code>, und installiert sie.<br>Letzte Suche: ");
  s += otaStatus;
  s += F("</p><input type='submit' class='btn prim' value='Speichern'></form>");

  s += F("<div class='card'><h3>Firmware</h3><p style='color:var(--muted);font-size:13px;margin:0 0 12px'>Installiert: v");
  s += fw_version;
  s += F(". Eine neue Version kannst du hier direkt hochladen (Arduino IDE: Sketch &rarr; Kompilierte Bin&auml;rdatei exportieren). "
         "Die Anzeigen-Konfiguration bleibt dabei erhalten.</p>"
         "<form method='post' action='/update' enctype='multipart/form-data' class='reihe' "
         "onsubmit=\"var b=this.querySelector('[type=submit]');b.disabled=true;b.value='Wird hochgeladen ... bitte warten';\">"
         "<input type='file' name='firmware' accept='.bin' required>"
         "<input type='submit' class='btn' value='Hochladen und installieren'></form>"
         "<form method='post' action='/ota' class='reihe' style='margin-top:12px'>"
         "<input type='submit' class='btn' value='Jetzt auf dem Server suchen'></form></div>");

  s += F("<div class='reihe'><a class='btn gefahr' href='/boot' onclick=\"return confirm('Display jetzt neu starten?')\">Neu starten</a></div>");
  s += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", s);
}

//********************************************************
void webHandleSystemSave() {
  cfg.data_ota_check = server.hasArg("ota_check") ? 1 : 0;
  if (cfg.data_ota_check == 1) otaErsteSuche = true;   // bald suchen
  speicherekonfig();
  sendeMeldung("Gespeichert", cfg.data_ota_check == 1 ? F("&#10003; Die Update-Suche ist eingeschaltet.") : F("&#10003; Die Update-Suche ist ausgeschaltet."), false);
}

//********************************************************
// Eine Kachel für die Startseite
String kachel(const String& titel, const String& wert) {
  return "<div class='tile'><small>" + titel + "</small><b>" + wert + "</b></div>";
}

//********************************************************
void webHandleCss() {
  server.sendHeader("Cache-Control", "max-age=3600");
  server.send_P(200, "text/css", STYLE_CSS);
}

//********************************************************
void webHandleRoot() {
  String inhalt = seitenKopf("&Uuml;bersicht", 0, true);
  inhalt.reserve(4000);

  // Was gerade auf dem Display steht
  inhalt += F("<div class='card'><div class='reihe' style='justify-content:space-between;margin-bottom:10px'>"
              "<h3 style='margin:0'>Display gerade</h3><span class='pill ");
  inhalt += mqttclient.connected() ? F("ok'>MQTT verbunden") : F("err'>MQTT getrennt");
  inhalt += F("</span></div><div class='led gross'>");
  inhalt += platteAngezeigt ? String("NOW SPINNING") : htmlEscape(fuerWeb(String(anzeigeText)));
  inhalt += F("&nbsp;</div></div>");

  // Status-Kacheln
  int aktive = 0;
  for (int i = 0; i < anzahlAnzeigen; i++) if (anzeigen[i].aktiv) aktive++;
  inhalt += F("<div class='card'><h3>Status</h3><div class='grid'>");
  inhalt += kachel("Temperatur", (bmeOk && !isnan(temperatur)) ? String(String(temperatur, 1) + " &deg;C") : String("--"));
  inhalt += kachel("Luftfeuchte", (bmeOk && !isnan(luftfeuchte)) ? String(String(luftfeuchte, 1) + " %") : String("--"));
  inhalt += kachel("Uhrzeit", uhrzeitText() + " Uhr");
  inhalt += kachel("Anzeigen", String(aktive) + " / " + String(anzahlAnzeigen) + " aktiv");
  inhalt += kachel("Helligkeit", String(helligkeit) + " / 15");
  inhalt += kachel("Wechselzeit", String(wechselzeit / 1000.0, 1) + " s");
  inhalt += F("</div></div>");

  // Netzwerk
  inhalt += F("<div class='card'><h3>Netzwerk</h3><div class='grid'>");
  inhalt += kachel("IP-Adresse", ipAdresse);
  inhalt += kachel("Hostname", myHostname);
  inhalt += kachel("WLAN", htmlEscape(String(cfg.SSID)) + " (" + String(WiFi.RSSI()) + " dBm)");
  inhalt += kachel("MQTT-Server", String(mqttServer) + ":" + String(mqttPort));
  inhalt += F("</div></div>");

  // Schaltflächen
  inhalt += F("<div class='reihe' style='margin-bottom:14px'>"
              "<a class='btn prim' href='/anzeigen'>Anzeigen konfigurieren</a>"
              "<a class='btn' href='/wlan'>WLAN-Einstellungen</a>"
              "<a class='btn' href='/system'>System &amp; Update</a>"
              "<a class='btn' href='/on'>Display an</a>"
              "<a class='btn' href='/off'>Display aus</a></div>");

  // HTTP-Befehle
  inhalt += F("<div class='card'><h3>HTTP-Befehle</h3><table class='cmd'>"
              "<tr><td><code>/on</code></td><td>Schaltet das Display an</td></tr>"
              "<tr><td><code>/off</code></td><td>Schaltet das Display aus</td></tr>"
              "<tr><td><code>/brightness?value=5</code></td><td>Helligkeit 0&ndash;15</td></tr>"
              "<tr><td><code>/changetime?value=5000</code></td><td>Wechselzeit 1000&ndash;10000 ms</td></tr>"
              "<tr><td><code>/api/konfig</code></td><td>Konfiguration und aktuelle Werte als JSON</td></tr>"
              "</table></div>");

  inhalt += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", inhalt);
}

//********************************************************
// Seite zum Konfigurieren der Anzeigen (HTML liegt in anzeigen_html.h)
void webHandleAnzeigen() {
  server.send_P(200, "text/html; charset=utf-8", ANZEIGEN_HTML);
}

//********************************************************
// GET /api/konfig -> aktuelle Konfiguration inkl. Werte als JSON
void webHandleApiKonfig() {
  JsonDocument doc;
  erzeugeKonfigJson(doc, true);
  String out;
  serializeJson(doc, out);
  server.send(200, "application/json", out);
}

//********************************************************
void sendeApiFehler(const char* fehler) {
  String out = "{\"ok\":false,\"fehler\":\"";
  out += fehler;
  out += "\"}";
  server.send(400, "application/json", out);
}

//********************************************************
// POST /api/konfig -> neue Konfiguration übernehmen und speichern
void webHandleApiSpeichern() {
  if (!server.hasArg("plain")) {
    sendeApiFehler("Keine Daten empfangen");
    return;
  }
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, server.arg("plain"));
  if (err) {
    sendeApiFehler("Ungueltiges JSON");
    return;
  }
  if (!uebernehmeKonfig(doc)) {
    sendeApiFehler("Anzeigenliste fehlt");
    return;
  }

  // Helligkeit und Wechselzeit liegen weiterhin im EEPROM
  bool eepromAendern = false;
  if (doc["helligkeit"].is<int>()) {
    int h = doc["helligkeit"];
    if (h >= 0 && h <= 15 && h != helligkeit) {
      helligkeit = h;
      display.setIntensity(helligkeit);
      cfg.brightness = helligkeit;
      eepromAendern = true;
    }
  }
  if (doc["wechselzeit"].is<int>()) {
    int w = doc["wechselzeit"];
    if (w >= 1000 && w <= 10000 && w != wechselzeit) {
      wechselzeit = w;
      cfg.changetime = wechselzeit;
      eepromAendern = true;
    }
  }
  if (eepromAendern) speicherekonfig();

  bool ok = speichereAnzeigen();
  mqttNeuVerbinden();
  anzeigeNeuStarten();

  if (ok) {
    server.send(200, "application/json", "{\"ok\":true}");
  } else {
    sendeApiFehler("Speichern im Dateisystem fehlgeschlagen");
  }
}

//********************************************************
// POST /api/standard -> Standard-Anzeigen wiederherstellen
void webHandleApiStandard() {
  setzeStandardAnzeigen();
  bool ok = speichereAnzeigen();
  mqttNeuVerbinden();
  anzeigeNeuStarten();
  if (ok) {
    server.send(200, "application/json", "{\"ok\":true}");
  } else {
    sendeApiFehler("Speichern im Dateisystem fehlgeschlagen");
  }
}

//********************************************************
// WLAN-Konfiguration (im AP-Modus Startseite, sonst /wlan)
void webHandleConfig() {
  bool apModus = (stationList != "");
  String inhalt = seitenKopf("WLAN-Einstellungen", apModus ? -1 : 2, false);
  inhalt.reserve(2500 + stationList.length());

  if (apModus) {
    inhalt += F("<div class='card'><h3>Gefundene Netze</h3>");
    inhalt += stationList;
    inhalt += F("<small style='color:var(--muted)'>Antippen &uuml;bernimmt den Namen.</small></div>");
  }

  inhalt += F("<form method='get' action='save' class='card'><h3>Zugangsdaten</h3><div class='grid'>"
              "<label class='f'>SSID (Netzwerkname)<input type='text' id='ssid' maxlength=30 name='SSID' value='");
  if (!apModus) inhalt += htmlEscape(String(cfg.SSID));
  inhalt += F("'></label><label class='f'>Passwort (max. 63 Zeichen)"
              "<input type='password' maxlength=63 name='password' value=''");
  if (!apModus) inhalt += F(" placeholder='leer lassen = unver&auml;ndert'");
  inhalt += F("></label></div><div class='reihe' style='margin-top:14px'>"
              "<input type='submit' class='btn prim' value='Speichern'></div></form>");
  inhalt += F("<div class='hinweis'>Nach einer &Auml;nderung der WLAN-Daten muss der ESP neu gestartet oder kurz vom Strom getrennt werden.</div>");
  inhalt += F("<script>document.querySelectorAll('ul.netze li').forEach(l=>l.onclick=()=>{document.getElementById('ssid').value=l.dataset.ssid;});</script>");

  inhalt += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", inhalt);
}

//********************************************************
void webHandleConfigSave() {
  bool apModus = (webtypeGlob == 1);

  if (server.hasArg("SSID") && server.arg("SSID").length() > 0) {
    String SSID = server.arg("SSID");
    SSID.toCharArray(cfg.SSID, sizeof(cfg.SSID));
  }
  if (server.hasArg("password")) {
    String password = server.arg("password");
    // Im normalen Betrieb bedeutet ein leeres Feld: Passwort nicht ändern
    if (apModus || password.length() > 0) {
      password.toCharArray(cfg.password, sizeof(cfg.password));
    }
  }
  cfg.valid = 1;

  Serial.println("Speichere Konfiguration in EEPROM...");
  speicherekonfig();
  Serial.println("...fertig!");

  String inhalt = seitenKopf("Gespeichert", apModus ? -1 : 2, false);
  inhalt += F("<div class='card'><p style='margin-top:0'>&#10003; Die WLAN-Konfiguration wurde gespeichert.</p>"
              "<div class='hinweis'>Bitte den ESP jetzt neu starten oder kurz vom Strom trennen, damit die neuen Daten verwendet werden.</div>");
  if (!apModus) inhalt += F("<div class='reihe' style='margin-top:14px'><a class='btn' href='/'>Zur &Uuml;bersicht</a></div>");
  inhalt += F("</div>");
  inhalt += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", inhalt);
}

//********************************************************
void webHandleBoot() {
  String inhalt = seitenKopf("Neustart", -1, false);
  inhalt += F("<div class='card'><p>Der ESP wird <b>jetzt</b> neu gestartet.</p>"
              "<p>Bitte in ca. 20 Sekunden <a href='/'>hier</a> klicken.</p></div>");
  inhalt += FPSTR(SEITEN_ENDE);
  server.send(200, "text/html", inhalt);
  delay(500);
  system_restart();
}

//********************************************************
// Aus dem Browser (Knopf auf der Startseite) zurück zur Übersicht,
// bei Aufrufen aus Skripten einfach 200 OK
void zurueckOderOk() {
  if (server.header("Referer").length() > 0) {
    server.sendHeader("Location", "/");
    server.send(303);
  } else {
    server.send(200);
  }
}

//********************************************************
void display_on() {
  display.displayShutdown(false);
  Serial.println("Display angeschaltet");
  zurueckOderOk();
}

void display_off() {
  display.displayShutdown(true);
  Serial.println("Display ausgeschaltet");
  zurueckOderOk();
}

//********************************************************
void brightness() {

  //URL Beispiel um Daten zu übergeben
  //192.168.178.82/brightness?value=4

  String message = "<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.print(server.argName(0));
  Serial.print(F(": "));
  Serial.println(server.arg(0));
  if (server.args() > 0 && server.arg(0).toInt() >= 0 && server.arg(0).toInt() <= 15) {
    helligkeit = server.arg(0).toInt();
    display.setIntensity(helligkeit);  //Werte von 0-15
    Serial.print("Helligkeit gesetzt auf: ");
    Serial.println(helligkeit);
    cfg.brightness = helligkeit;
    Serial.println("Speichere Helligkeit in EEPROM...");
    speicherekonfig();
    Serial.println("...fertig!");
  }
}

//********************************************************
void changetime() {

  //URL Beispiel um Daten zu übergeben
  //192.168.178.82/changetime?value=5000

  String message = "<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.print(server.argName(0));
  Serial.print(F(": "));
  Serial.println(server.arg(0));
  if (server.args() > 0 && server.arg(0).toInt() >= 1000 && server.arg(0).toInt() <= 10000) {
    wechselzeit = server.arg(0).toInt();
    Serial.print("Wechselzeit gesetzt auf: ");
    Serial.println(wechselzeit);
    cfg.changetime = wechselzeit;
    Serial.println("Speichere Wechselzeit in EEPROM...");
    speicherekonfig();
    Serial.println("...fertig!");
  }
}

//********************************************************
void receiveData() {
  // Nicht mehr benötigt, alle Daten kommen per MQTT.
  // Bleibt bestehen, damit alte Aufrufe keinen Fehler bekommen.
  server.send(200, "text/html", "<h1>Empfange Daten</h1>Daten kommen inzwischen per MQTT.");
  Serial.println("Daten empfangen (/receivedata wird nicht mehr ausgewertet)");
}

//********************************************************
void receivefreeData() {

  //URL Beispiel um Daten zu übergeben
  //192.111.31.11/receivefreedata?text=testtext&anzeigezeit=10000

  String message = "<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.println("Daten empfangen...");

  String freitext = server.arg("text");
  String freitextzeit = server.arg("anzeigezeit");
  Serial.print("text: ");
  Serial.println(freitext);
  Serial.print("anzeigezeit: ");
  Serial.println(freitextzeit);

  // Ringpuffer: ab dem 11. Eintrag wird der älteste überschrieben
  arr_freitext[arr_zaehler] = freitext + "|" + freitextzeit;
  arr_zaehler = (arr_zaehler + 1) % 10;
}
