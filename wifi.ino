//********************************************************
// WIFI Funktionen
//********************************************************

void starteWLAN() {
  Serial.println("Starte WLAN-Verbindung");
  if ( strlen(cfg.SSID) > 0 ) {
    WiFi.disconnect();
    delay(100);
    WiFi.mode(WIFI_STA);
    WiFi.hostname(myHostname);
    Serial.print("Verbinde mit WLAN (per STA): ");
    Serial.println(cfg.SSID);
    WiFi.begin(cfg.SSID, cfg.password);
    if ( checkWifi() == 20 ) {
      launchWeb(0);
      return;
    }
  } else {
    Serial.println("Kein WLAN konfiguriert");
  }
  //AP aufbauen wenn keine Verbindung zustande kam
  Serial.println("Öffne Access-Point");
  setupAP();
}

//********************************************************
int checkWifi(void) {
  //Prüfe ob WLAN-Verbindung besteht
  int c = 0;
  int zeitWLANSuche = 60;
  Serial.print("Prüfe WLAN-Verbindung...");
  while ( c < zeitWLANSuche ) {
    if (WiFi.status() == WL_CONNECTED) {
      return (20);
    }
    delay(500);
    Serial.print(".");
    c++;
  }
  Serial.println("\nWiFi Zeitüberschreitung bei Verbindung");
  return (10);
}

//********************************************************
void launchWeb(int webtype) {
  // Starte den Webserver: 1=AccessPoint, 0=Normaler Webserver
  Serial.println("\nWLAN verbinden");
  //**************
  // 1=AP aufbauen
  //**************
  if (webtype == 1) {
    ipAdresse = ipAddress(1);
    Serial.print("IP: "); Serial.println(ipAdresse);
    server.on("/", webHandleConfig);                                // Zeige Konfigseite
    server.on("/save", webHandleConfigSave);                        // Speichere Konfigdaten
  //*******************************
  // 0=Normalen Webserver erstellen
  //*******************************
  } else {
    // DNS Hostnamen erstellen solange Sensor Client im WIFI-Netz ist
    if (!MDNS.begin((char*) myHostname.c_str())) {
      Serial.println("Fehler beim Erstellen des MDNS-Responder!");
    } else {
      Serial.println("MDNS responder gestartet: " + myHostname);
      MDNS.addService("http", "tcp", 80);
    }
    ipAdresse = ipAddress(0);
    Serial.print("MAC-Adresse: "); Serial.println(macAdresse);
    Serial.print("IP-Adresse: "); Serial.println(ipAdresse);
    Serial.print("Hostname: "); Serial.println(myHostname);
    zeigeIPLauftext();

    server.on("/", webHandleRoot);                          // Startseite anzeigen
    server.on("/wlan", webHandleConfig);                    // WLAN-Einstellungen
    server.on("/save", webHandleConfigSave);                // WLAN-Einstellungen speichern
    server.on("/anzeigen", webHandleAnzeigen);              // Anzeigen konfigurieren
    server.on("/api/konfig", HTTP_GET, webHandleApiKonfig);         // Konfiguration als JSON
    server.on("/api/konfig", HTTP_POST, webHandleApiSpeichern);     // Konfiguration speichern
    server.on("/api/standard", HTTP_POST, webHandleApiStandard);    // Standard wiederherstellen
    server.on("/on", display_on);                           // Display anschalten
    server.on("/off", display_off);                         // Display aussschalten
    server.on("/receivedata", receiveData);                 // Daten empfangen
    server.on("/receivefreedata", receivefreeData);         // Freitextdaten empfangen
    server.on("/brightness", brightness);                   // Helligkeit ändern
    server.on("/changetime", changetime);                   // Wechselzeit ändern
    server.on("/system", HTTP_GET, webHandleSystem);        // Firmware und Update-Suche
    server.on("/system", HTTP_POST, webHandleSystemSave);   // Update-Suche ein/aus speichern
    server.on("/boot", webHandleBoot);                      // Neustart
    server.on("/update", HTTP_POST, webHandleUploadFertig, webHandleUploadDaten);  // Firmware hochladen
    server.on("/ota", HTTP_POST, webHandleOtaSuche);        // auf dem Server suchen
    server.on("/ota_install", HTTP_POST, webHandleOtaInstall); // gefundene Version installieren
  }
  server.on("/style.css", webHandleCss);                  // Gemeinsames Stylesheet
  server.collectHeaders("Referer");                       // für Zurück-Leitung bei /on und /off
  server.onNotFound([]() {
    server.send(404, "text/plain", "Seite nicht gefunden");
  });
  server.begin();
  Serial.println("Webserver gestartet");
  webtypeGlob = webtype;
}

//********************************************************
void setupAP(void) {
  // Erstelle AP mit eigenen WIFI.-Netzwerk zur konfiguration des Sensors
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  int n = WiFi.scanNetworks();                              // Scanne WLAN-Netzwerke
  Serial.println("Verfügare WLANs durchsucht");
  if (n == 0) {                                             // Keine WLAN-Netze gefunden
    Serial.println("Keine WLAN-Netzwerke gefunden");
    stationList = "<b>Keine WLAN-Netzwerke gefunden!</b>";
  } else {                                                  // WLAN-Netze gefunden
    Serial.print(n);
    Serial.println(" WLAN Netzwerke gefunden:");
    stationList = "<ul class='netze'>";
    for (int i = 0; i < n; ++i)
    {
      // Anzeigen der SSID der gefundenen Netzwerke
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(" dB)");
      Serial.println((WiFi.encryptionType(i) == ENC_TYPE_NONE) ? " (Offen)" : "*");

      String ssid = htmlEscape(WiFi.SSID(i));
      stationList += "<li data-ssid='" + ssid + "'><span>";
      stationList += (WiFi.encryptionType(i) == ENC_TYPE_NONE) ? "" : "&#128274; ";
      stationList += ssid + "</span><span style='color:var(--muted)'>";
      stationList += WiFi.RSSI(i);
      stationList += " dBm</span></li>";
      delay(10);
    }
    stationList += "</ul>";
  }
  Serial.println();
  WiFi.disconnect();
  delay(100);
  WiFi.mode(WIFI_AP);

  WiFi.softAP((char*) apSSID.c_str());
  Serial.print("Access point (AP) mit Namen: ");
  Serial.print(apSSID);
  Serial.println(" gestartet");
  setupTimeOut_timer.attach(1, setupTimeOutCount);
  launchWeb(1);
}
//********************************************************

//********************************************************
// IP-Adresse beim Start einmal als Lauftext durchlaufen lassen
// (passt als statischer Text nicht ganz aufs Display)
void zeigeIPLauftext() {
  static char ipText[32];          // muss erhalten bleiben, MD_Parola merkt sich nur den Zeiger
  snprintf(ipText, sizeof(ipText), "IP %s", ipAdresse.c_str());
  display.displayClear();
  display.displayText(ipText, PA_LEFT, scrollSpeed, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
  unsigned long start = millis();
  while (!display.displayAnimate() && millis() - start < 20000) {
    yield();                       // WLAN im Hintergrund weiterlaufen lassen
  }
  display.displayClear();
  display.setTextAlignment(PA_CENTER);
}
