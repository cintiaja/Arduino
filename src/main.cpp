#include <Arduino.h>
#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

void setup() {
  pinMode(35, INPUT);       // el botón
  pinMode(4, OUTPUT);
  digitalWrite(4, HIGH);    // luz prendida

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_PINK);

  while (digitalRead(35) == LOW) delay(10);  // espera a que lo sueltes
  delay(100);
}

void loop() {
  if (digitalRead(35) == LOW) {                // ¿lo apretaste?
    while (digitalRead(35) == LOW) delay(10);  // espera a que lo sueltes
    delay(100);

    digitalWrite(4, LOW);                      // apaga la luz
    tft.writecommand(TFT_SLPIN);               // duerme la pantalla
    esp_sleep_enable_ext0_wakeup(GPIO_NUM_35, 0);  // despierta con el mismo botón
    esp_deep_sleep_start();                    // a mimir 😴
  }
}