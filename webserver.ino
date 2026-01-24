void webHandleRoot() {
  String inhalt;
  float vcc = ESP.getVcc() / 1000.0;
  inhalt  = "<!DOCTYPE html>";
  inhalt += "<html><head><meta charset='utf-8' name='viewport' content='width=device-width, initial-scale=1.0'><meta http-equiv='refresh' content='60'><title>Now Playing</title></head><body style='font-family:verdana;background-color:#B9DFF8;color:#000000;margin:0px'>";
  inhalt += "<p style='background-color:#FFFFFF;color:#000000;padding:20px;padding-left:10px;margin:0px;'>";
  inhalt += "<span style='font-size:24px;font-weight:bold;'>Now Playing</span>&nbsp;<span style='font-size:12px;font-weight:normal;'>v1002</span></p>";  
  inhalt += "<p style='font-size:18px;font-weight:bold;background-color:#85C5EE;padding-left:10px;padding-top:10px;padding-bottom:10px;margin:0px;'>Startseite</p>";
  inhalt += "<br>";
  inhalt += "<div style='padding-left:10px;padding_right:10px;'>";
  inhalt += "Das ist die lieblose Webseite des 'Now Playing'-Anzeigers</br></br>";
  inhalt += "Temperatur: ";
  inhalt += bme.readTemperature();
  inhalt += " &deg;C<br>";
  inhalt += "Luftfeuchte: ";
  inhalt += bme.readHumidity();
  inhalt += " rel%<br>";
  inhalt += "Wechselzeit: ";
  inhalt += wechselzeit;
  inhalt += " ms<br>";
  inhalt += "Uhrzeit: ";
  time(&now);
  localtime_r(&now, &tm);
  uhrzeit_std=tm.tm_hour;
  if (uhrzeit_std.length() == 1) { uhrzeit_std="0" + uhrzeit_std; }
  uhrzeit_min=tm.tm_min;
  if (uhrzeit_min.length() == 1) { uhrzeit_min="0" + uhrzeit_min; }
  inhalt += uhrzeit_std;
  inhalt += ":";
  inhalt += uhrzeit_min;
  //inhalt += timeClient.getFormattedTime();
  inhalt += " Uhr<br>";
  inhalt += "Helligkeit: ";
  inhalt += helligkeit;
  inhalt += "<br>";
  /*
  inhalt += "Akkustand: ";
  inhalt += akkustand;
  inhalt += "<br>";
  inhalt += "PV-Leistung: ";
  inhalt += pvleistung;
  inhalt += "<br>";
  inhalt += "Heizungspuffer: ";
  inhalt += puffer;
  inhalt += "<br>";
  inhalt += "Aussentemperatur: ";
  inhalt += aussentemperatur;
  inhalt += "<br>";
  */
  
  inhalt += "<br>";
  inhalt += "<br>";
  inhalt += "<table>";
  inhalt += "<tr><td><i>http://ip_der_anzeige/on</i></td><td>Schaltet das Display aus</td></tr>";
  inhalt += "<tr><td><i>http://ip_der_anzeige/off</i></td><td>Schaltet das Display an</td></tr>";
  inhalt += "<tr><td><i>http://ip_der_anzeige/brightness?value=5</i></td><td>Wert zwischen 0 und 15 um Helligkeit des Diplays zu ändern</td></tr>";
  inhalt += "<tr><td><i>http://ip_der_anzeige/changetime?value=5000</i></td><td>Wert zwischen 1000 und 10000 für Wechselzeit im Millisekunden</td></tr>";
  inhalt += "</table>";
  inhalt += "</div>";
  inhalt += "</body>";
  inhalt += "</html>";

  server.send(200, "text/html", inhalt);
}


//********************************************************
void webHandleConfig() {
  String inhalt;

  inhalt  = "<!DOCTYPE html>";
  inhalt += "<html><head><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>Now Playing</title></head><body style='font-family:verdana;background-color:#B9DFF8;color:#000000;margin:0px;font-size:11px;'>";
  inhalt += "<p style='font-size:24px;font-weight:bold;background-color:#FFFFFF;color:#000000;padding:30px;padding-left:10px;margin:0px;'>Now Playing<span style='font-size:12px;font-weight:normal;'>v1001</span></p>";
  inhalt += "<p style='font-size:18px;font-weight:bold;background-color:#85C5EE;padding-left:10px;padding-top:10px;padding-bottom:10px;margin:0px;'>Konfiguration</p>";

  inhalt += "<div style='padding-left:10px;padding-right:10px;'>";
  if (stationList == "") {
    inhalt += "<br>";
    inhalt += "<a href=\"/\"><button style=\"background-color: #F7D358; padding: 10px 26px; color: black; border: none; font-size: 16px; border-radius: 4px;\">zur&uuml;ck zur Startseite</button></a>";
    inhalt += "<br>";
  }

  inhalt += "</p><form method='get' action='save' enctype='multipart/form-data'>";

  inhalt += "<table style=''>";


  //**********
  //WLAN
  //**********
  inhalt += "<tr><td colspan=2 style='color:#ffffff;background-color:#2e86c1;padding:5px;'>WLAN</td></tr>";
  if (stationList != "") {
    inhalt += "<tr><td colspan=2>Folgende WLAN-Netze wurden gefunden:</td></tr>";
    inhalt += "<tr>";
    inhalt += stationList;
    inhalt += "<br><br></tr>";
  }
  inhalt += "<tr><td>SSID</td><td><input type='text' size=25 maxlength=30 name='SSID' value='";
  if (stationList == "") {
    inhalt += cfg.SSID;
  }
  inhalt += "'></td></tr>";
  inhalt += "<tr><td>Passwort (<i>max. 63 Zeichen</i>)</td><td><input type='text' size=35 maxlength=63 name='password' value='";
  if (stationList == "") {
    inhalt += cfg.password;
  }
  inhalt += "'></td></tr>";
  inhalt += "<tr><td>Dauer Access Point-Modus</td><td><input type='text' size=5 maxlength=4 name='dauer_ap_form' disabled value='";
  //if (stationList == "") { inhalt += cfg.data_dauer_ap; }
  inhalt += "'> Sekunden <span style='font-size:12px;'>(z.Zt. noch deaktiviert)</span></td></tr>";
  inhalt += "<tr><td><br></td><td><br></td></tr>";

  inhalt += "<tr><br><td colspan=2><input type=\"submit\" style=\"background-color: #4CAF50; padding: 10px 26px; color: white; border: none; font-size: 16px; border-radius: 4px;\" value=\"Konfiguration speichern\"></td></tr>";
  inhalt += "</table>";
  inhalt += "</div>";
  inhalt += "</form>";
  inhalt += "</body>";
  inhalt += "</html>";
  inhalt += "\r\n\r\n";
  server.send(200, "text/html", inhalt);
}

//********************************************************
void webHandleConfigSave() {
  String inhalt;

  inhalt  = "<!DOCTYPE html>";
  inhalt += "<html>";
  inhalt += "<html><head><meta name='viewport' content='width=device-width, initial-scale=1.0'><title>Now Playing</title></head><body style='font-family:verdana;background-color:#B9DFF8;color:#000000;margin:0px'>";
  inhalt += "<p style='font-size:24px;font-weight:bold;background-color:#FFFFFF;color:#000000;padding:30px;padding-left:10px;margin:0px;'>Now Playing</p>";
  inhalt += "<p style='font-size:18px;font-weight:bold;background-color:#85C5EE;padding-left:10px;padding-top:10px;padding-bottom:10px;margin:0px;'>Einstellungen gespeichert</p>";
  inhalt += "<br>";
  inhalt += "<div style='padding-left:10px'>";
  inhalt += "<a href=\"/\"><button style=\"background-color: #F7D358; padding: 10px 26px; color: black; border: none; font-size: 16px; border-radius: 4px;\">zur&uuml;ck zur Startseite</button></a>";
  inhalt += "<br>";
  inhalt += "<p>Die Konfiguration wurde erfolgreich gespeichert<br><br><b>Bei &Auml;nderungen an der WLAN-Konfiguration muss der ESP resetet oder vom Strom getrennt werden!</b></p>";
  inhalt += "</div>";
  inhalt += "</body>";
  inhalt += "</html>";
  inhalt += "\r\n\r\n";
  server.send(200, "text/html", inhalt);
  // ToDo: Weblink unterschiedlich bei AP und STA
  eraseConfig();
  cfg.valid = 1;

  //************************************************************
  //WLAN-Daten
  //************************************************************
  if (server.hasArg("SSID")) {
    String SSID;
    SSID = server.arg("SSID");
    SSID.replace("%2F", "/");
    SSID.toCharArray(cfg.SSID, (sizeof(cfg.SSID) - 1) );
  }
  if (server.hasArg("password")) {
    String password;
    password = server.arg("password");
    password.replace("%2F", "/");
    password.toCharArray(cfg.password, (sizeof(cfg.password) - 1) );
  }

  Serial.println("Speichere Konfiguration in EEPROM...");
  speicherekonfig();
  Serial.println("...fertig!");
  //system_restart();
}

//********************************************************
void webHandleBoot() {
  String inhalt;

  inhalt  = "<!DOCTYPE html>";
  inhalt += "<html><head><meta name='viewport' content='width=device-width, initial-scale=1.0'></head><title>Now Playing</title><body style='font-family:verdana;background-color:#B9DFF8;color:#000000;margin:0px'>";
  inhalt += "<p style='font-size:24px;font-weight:bold;background-color:#FFFFFF;color:#000000;padding:30px;padding-left:10px;margin:0px;'>Now Playing<span style='font-size:12px;font-weight:normal;'>v1001</span></p>";
  inhalt += "<p style='font-size:18px;font-weight:bold;background-color:#85C5EE;padding-left:10px;padding-top:10px;padding-bottom:10px;margin:0px;'>Reboot des Sensors</p>";
  inhalt += "<br>";
  inhalt += "<div style='padding-left:10px;padding_right:10px;'>";
  inhalt += "<p>Der Sensor wird <b>jetzt</b> rebootet</p>";
  inhalt += "<p>Bitte in ca. 20 Sekunden <a href=\"/\">hier</a> klicken</p>";
  inhalt += "</body>";
  inhalt += "</html>";
  inhalt += "\r\n\r\n";
  server.send(200, "text/html", inhalt);
  //if (cfg.data_senson==1) {
  //   digitalWrite(sensor, LOW);
  //   delay (1500);
  //} else {
  system_restart();
  //}
}

void display_on() {
  display.displayShutdown(false);
  Serial.print("Display angeschaltet");
  server.send(200);
}

void display_off() {
  display.displayShutdown(true);
  Serial.print("Display ausgeschaltet");
  server.send(200);
}

void brightness() {

  //URL Beispiel um Daten zu übergeben
  //192.168.178.82/brightness?value=4

  String message="<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.print(server.argName(0));
  Serial.print(F(": "));
  Serial.println(server.arg(0));
  if (server.arg(0).toInt()>=0 && server.arg(0).toInt()<=15) {
    display.setIntensity(server.arg(0).toInt()); //Werte von 0-15
    Serial.print("Helligkeit gesetzt auf: ");
    Serial.println(server.arg(0));
    display.displayClear();
    helligkeit=server.arg(0).toInt();
    cfg.brightness = helligkeit;
    Serial.println("Speichere Helligkeit in EEPROM...");
    speicherekonfig();
    Serial.println("...fertig!");    
  }
}

void changetime() {

  //URL Beispiel um Daten zu übergeben
  //192.168.178.82/changetime?value=5000

  String message="<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.print(server.argName(0));
  Serial.print(F(": "));
  Serial.println(server.arg(0));
  if (server.arg(0).toInt()>=1000 && server.arg(0).toInt()<=10000) {
    Serial.print("Wechselzeit gesetzt auf: ");
    Serial.println(server.arg(0));
    display.displayClear();
    wechselzeit=server.arg(0).toInt();
    cfg.changetime = wechselzeit;
    Serial.println("Speichere Wechselzeit in EEPROM...");
    speicherekonfig();
    Serial.println("...fertig!");    
  }  
}

void receiveData() {

  //URL-Beispiel um Daten zu übergeben
  //192.111.31.11/receivedata?aussentemperatur=17.3&akkustand=67&pufferoben=70&pufferunten=56

  String message="<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.println("Daten empfangen...");
 
  //*************************************************
  // Aktuell auskommentiert da alles ueber MQTT läuft
  //*************************************************

  //Aussentemperatur
  //Serial.print(server.argName(0));
  //Serial.print(F(": "));
  //Serial.println(server.arg(0));
  //aussentemperatur="< " + server.arg(0) + " \"C";

  //Akkustand
  //Serial.print(server.argName(1));
  //Serial.print(F(": "));
  //Serial.println(server.arg(1));
  //akkustand="Akku "+ server.arg(1) + "%";

  //PV Leistung
  //Serial.print(server.argName(2));
  //Serial.print(F(": "));
  //Serial.println(server.arg(2));
  //pvleistung="PV "+ server.arg(2) + "KW";

  //Puffer oben u. unten
  //Serial.print(server.argName(3));
  //Serial.print(F(": "));
  //Serial.println(server.arg(3));
  //Serial.print(server.argName(4));
  //Serial.print(F(": "));
  //Serial.println(server.arg(4));
  //puffer = "- " + server.arg(3) + "  _ " + server.arg(4);

  //Tankstand Fibo
  //Serial.print(server.argName(5));
  //Serial.print(F(": "));
  //Serial.println(server.arg(5));
  //tankfibo = "Fibo " + server.arg(5) + "%";
  
}

void receivefreeData() {

  //URL Beispiel um Daten zu übergeben
  //192.111.31.11/receivedata?text=testtext&anzeigezeit=10000

  String message="<h1>Empfange Daten</h1>";
  message += "Daten werden empfangen...</br></br>";
  server.send(200, "text/html", message);

  Serial.println("Daten empfangen...");
 
  //Text
  Serial.print(server.argName(0));
  Serial.print(F(": "));
  Serial.println(server.arg(0));
  freitext = server.arg(0);
  
  //Zeit
  Serial.print(server.argName(1));
  Serial.print(F(": "));
  Serial.println(server.arg(1));
  freitextzeit = server.arg(1);

  arr_freitext[arr_zaehler] = freitext+"|"+freitextzeit;
  arr_zaehler++;
}