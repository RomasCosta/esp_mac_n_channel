#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "WiFi.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println("Erro: OLED nao encontrado");
    for(;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,10);
  display.println("Terminal Mode: ON");
  display.display();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  
  Serial.println("\n--- WiFi Terminal Controller ---");
  Serial.println("Digite '1' para Escanear Redes");
  Serial.println("Digite '2' para Limpar o OLED");
}

void loop() {
  if (Serial.available() > 0) {
    char comando = Serial.read();
    if (comando == '1') {
      scanWiFi();
    } else if (comando == '2') {
      display.clearDisplay();
      display.display();
      Serial.println("OLED Limpo!");
    }
  }
}

void scanWiFi() {
  Serial.println("Escaneando...");
  display.clearDisplay();
  display.setCursor(0,0);
  display.println("Escaneando...");
  display.display();

  int n = WiFi.scanNetworks();
  
  Serial.printf("Encontradas %d redes:\n", n);
  
  display.clearDisplay();
  display.setCursor(0,0);
  display.printf("Redes: %d\n", n);
  display.println("---------------------");

  for (int i = 0; i < n; ++i) {
    String ssid = WiFi.SSID(i);
    String bssid = WiFi.BSSIDstr(i);
    int32_t rssi = WiFi.RSSI(i);
    int32_t chan = WiFi.channel(i);

    // Saída detalhada no Serial Terminal
    Serial.printf("%d: %s | CH: %2d | RSSI: %d | MAC: %s\n", i+1, ssid.c_str(), chan, rssi, bssid.c_str());
    
    // Exibição no OLED (limitado às 3 primeiras para caber todos os dados)
    if (i < 3) { 
      display.printf("ID:%d CH:%d\n", i+1, chan);
      display.printf("MAC:%s\n", bssid.c_str());
      display.println("---");
    }
  }
  
  display.display();
  Serial.println("--- Fim do Scan ---");
}