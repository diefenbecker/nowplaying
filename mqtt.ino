//**************************
// Mit MQTT-Server verbinden
//**************************
void reconnect() {
  int attempts = 0;           // Zähler für Verbindungsversuche
  const int maxAttempts = 2;  // Maximale Verbindungsversuche

  while (!mqttclient.connected() && attempts < maxAttempts) {
    Serial.print("Verbinde mit MQTT...");
    String clientId = "ESP8266Client-" + String(random(0xffff), HEX);

    if (mqttclient.connect(clientId.c_str())) {
      Serial.println("MQTT verbunden");      
      //Subscribes muessen entsprechend angepasst werden
      mqttclient.subscribe("openWB/vehicle/13/get/soc");
      mqttclient.subscribe("openWB/bat/8/get/soc");
      mqttclient.subscribe("heizung/pufferoben");
      mqttclient.subscribe("heizung/pufferunten");
      mqttclient.subscribe("heizung/aussentemp");
      mqttclient.subscribe("openWB/pv/10/get/power");
    } else {
      Serial.print("Fehler, rc=");
      Serial.println(mqttclient.state());
      Serial.println("Neuer Versuch in 5 Sekunden...");
      attempts++;
      delay(3000);
    }
  }

  if (!mqttclient.connected()) {
    Serial.println("Konnte keine Verbindung zu MQTT herstellen!");
    display.print("MQTT Fehler");
  }
}


void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  //Callbacks muessen entsprechend angepasst werden
  if (String(topic) == "openWB/vehicle/13/get/soc") {
    tankfibo = msg;
    Serial.println("MQTT-Daten empfangen: openWB/vehicle/13/get/soc");
  } else if (String(topic) == "openWB/bat/8/get/soc") {
    akkustand = msg;
    Serial.println("MQTT-Daten empfangen: openWB/bat/8/get/soc");
  } else if (String(topic) == "heizung/pufferoben") {
    pufferoben = msg;
    Serial.println("MQTT-Daten empfangen: heizung/pufferoben");
  } else if (String(topic) == "heizung/pufferunten") {
    pufferunten = msg;
    Serial.println("MQTT-Daten empfangen: heizung/pufferunten");
  } else if (String(topic) == "openWB/pv/10/get/power") {
    pvleistung = msg;
    Serial.println("MQTT-Daten empfangen: openWB/pv/10/get/power");
  } else if (String(topic) == "heizung/aussentemp") {
    aussentemperatur = msg;
    Serial.println("MQTT-Daten empfangen: heizung/aussentemp");
  }
}
