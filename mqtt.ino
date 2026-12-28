//********************************************************
// MQTT
// Die Topics kommen aus der Anzeigen-Konfiguration,
// hier muss nichts mehr angepasst werden.
//********************************************************

//********************************************************
// In jedem loop() aufrufen. Verbindet nicht-blockierend neu.
void mqttPflege() {
  if (WiFi.status() != WL_CONNECTED) return;

  if (mqttclient.connected()) {
    mqttclient.loop();
    return;
  }

  if (mqttSofortVerbinden || millis() - letzterMqttVersuch >= mqttWiederholIntervall) {
    mqttSofortVerbinden = false;
    letzterMqttVersuch = millis();
    reconnect();
  }
}

//********************************************************
// Ein Verbindungsversuch zum MQTT-Server
void reconnect() {
  Serial.print("Verbinde mit MQTT-Server ");
  Serial.print(mqttServer);
  Serial.print(":");
  Serial.print(mqttPort);
  Serial.print(" ... ");

  String clientId = "NowPlaying-" + String(ESP.getChipId(), HEX);

  if (mqttclient.connect(clientId.c_str())) {
    Serial.println("verbunden");
    abonniereTopics();
  } else {
    Serial.print("Fehler, rc=");
    Serial.print(mqttclient.state());
    Serial.print(". Neuer Versuch in ");
    Serial.print(mqttWiederholIntervall / 1000);
    Serial.println(" Sekunden");
  }
}

//********************************************************
// Alle Topics der Anzeigen abonnieren
void abonniereTopics() {
  for (int i = 0; i < anzahlAnzeigen; i++) {
    if (anzeigen[i].topic1.length()) mqttclient.subscribe(anzeigen[i].topic1.c_str());
    if (anzeigen[i].topic2.length()) mqttclient.subscribe(anzeigen[i].topic2.c_str());
  }
}

//********************************************************
// Nach Änderung der Konfiguration: Verbindung trennen,
// beim nächsten loop() mit neuem Server/Topics verbinden
void mqttNeuVerbinden() {
  if (mqttclient.connected()) mqttclient.disconnect();
  mqttclient.setServer(mqttServer, mqttPort);
  mqttSofortVerbinden = true;
}

//********************************************************
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  msg.reserve(length);
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();

  // Ein Topic kann in mehreren Anzeigen verwendet werden
  for (int i = 0; i < anzahlAnzeigen; i++) {
    if (anzeigen[i].topic1 == topic) anzeigen[i].wert1 = msg;
    if (anzeigen[i].topic2 == topic) anzeigen[i].wert2 = msg;
  }

  Serial.print("MQTT-Daten empfangen: ");
  Serial.print(topic);
  Serial.print(" = ");
  Serial.println(msg);
}
