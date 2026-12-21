#include "Arduino.h"
#include "Audio.h"
#include "WiFi.h"

// Pinbelegung, auf den Platine mit D25, D26 und D27 gekennzeichnet
#define I2S_LRCK      25 
#define I2S_DOUT      26
#define I2S_BCK       27

// Name und Passwort des WLAN eintragen. Bei offenen Netzen (z. B. Freifunk) das Passwort leer lassen ("")
const char* ssid = "WLAN-NAME_(SSID)"; 
const char* pass = "WLAN-KENNWORT"; 

// URL des Radiostreams, der abgespielt werden soll.
const char* url  = "http://wdr-diemaus-live.icecastssl.wdr.de/wdr/diemaus/live/mp3/128/stream.mp3";

Audio audio;

void audio_info(const char* info) {
    Serial.printf("%s\n", info);
}

unsigned long lastData = 0;

// Die Funktion, die später den Stream startet
void startStream() {
  audio.connecttohost(url);
  lastData = millis();
}

// Initialisierung: WLAN-Verbindung, Verbindung zum DAC herstellen und den Stream starten
void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  if(pass) { 
    WiFi.begin(ssid, pass); 
  } else { 
    WiFi.begin(ssid); 
  }
  while (WiFi.status() != WL_CONNECTED) {delay(500); Serial.print("."); }
  Serial.println("connected");

  audio.setPinout(I2S_BCK, I2S_LRCK, I2S_DOUT);
  audio.setVolume(21);   // 0-21, am Radio dann nachregeln
  startStream();
}

// Den Stream weiterlaufen lassen, falls der Stream abbricht, nach 30 s neu starten
void loop() {
  audio.loop();
  if (audio.isRunning()) lastData = millis();

  // Watchdog: wenn >30 s nichts läuft, kompletter Neustart
  if (millis() - lastData > 30000) ESP.restart();
}
