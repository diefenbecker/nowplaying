//********************************************************
void ladekonfig() {
  // Konfiguration von EEPROM laden
  EEPROM.begin(4095);
  EEPROM.get( cfgStart, cfg );
  EEPROM.end();

  // Unbeschriebenes EEPROM (0xFF) oder fehlende Endezeichen abfangen
  if ((uint8_t)cfg.SSID[0] == 0xFF) cfg.SSID[0] = '\0';
  if ((uint8_t)cfg.password[0] == 0xFF) cfg.password[0] = '\0';
  cfg.SSID[sizeof(cfg.SSID) - 1] = '\0';
  cfg.password[sizeof(cfg.password) - 1] = '\0';
  // neu angehängt: bei älteren Geräten noch unbeschrieben -> aus
  if (cfg.data_ota_check != 1) cfg.data_ota_check = 0;
}

//********************************************************
void speicherekonfig() {
  // Konfiguration auf EEPROM speichern
  EEPROM.begin(4095);
  EEPROM.put( cfgStart, cfg );
  delay(200);
  EEPROM.commit();
  EEPROM.end();
}

//********************************************************
void eraseConfig() {
  // Konfiguration auf EEPROM löschen
  EEPROM.begin(4095);
  for (unsigned int i = cfgStart ; i < cfgStart + sizeof(cfg) ; i++) {
    EEPROM.write(i, 0);
  }
  delay(200);
  EEPROM.commit();
  EEPROM.end();
}
