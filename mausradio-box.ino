#include "Audio.h"
#include "WiFi.h"

#define I2S_BCLK 26
#define I2S_LRC  25
#define I2S_DOUT 22

const char* ssid = "DEIN_WLAN";
const char* pass = "DEIN_PASSWORT";
const char* url  = "http://wdr-diemaus-live.icecastssl.wdr.de/wdr/diemaus/live/mp3/128/stream.mp3";

Audio audio;
unsigned long lastData = 0;

void startStream() {
  audio.connecttohost(url);
  lastData = millis();
}

void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) delay(500);

  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audio.setVolume(18);   // 0-21, am Radio dann nachregeln
  startStream();
}

void loop() {
  audio.loop();
  if (audio.isRunning()) lastData = millis();

  // Watchdog: wenn >30 s nichts läuft, kompletter Neustart
  if (millis() - lastData > 30000) ESP.restart();
}