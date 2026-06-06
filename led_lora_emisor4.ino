#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RadioLib.h>

// Pantalla
#define VEXT_PIN 36
#define SDA_PIN  17
#define SCL_PIN  18
#define RST_PIN  21
Adafruit_SSD1306 display(128, 64, &Wire, RST_PIN);

// LoRa
SX1262 radio = new Module(8, 14, 12, 13);

// LEDs
#define LED_ROJA     45
#define LED_AZUL     46
#define LED_VERDE    47
#define LED_AMARILLA 48

bool estados[4] = {false, false, false, false};
String nombres[4] = {"ROJA", "AZUL", "VERDE", "AMARILLA"};
int leds[4] = {LED_ROJA, LED_AZUL, LED_VERDE, LED_AMARILLA};

void mostrarEstado(String ultimoMsg) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("*** RECEPTOR 1 ***");
  display.println("");
  for (int i = 0; i < 4; i++) {
    display.print(nombres[i] + ": ");
    display.println(estados[i] ? "ON" : "off");
  }
  display.println("");
  display.print("Msg: ");
  display.println(ultimoMsg);
  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  for (int i = 0; i < 4; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }

  // Pantalla
  pinMode(VEXT_PIN, OUTPUT);
  digitalWrite(VEXT_PIN, LOW);
  delay(500);
  Wire.begin(SDA_PIN, SCL_PIN);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // LoRa
  radio.begin(915.0);

  mostrarEstado("Esperando...");
}

void loop() {
  String mensaje = "";
  int state = radio.receive(mensaje);

  if (state == RADIOLIB_ERR_NONE) {
    for (int i = 0; i < 4; i++) {
      if (mensaje == nombres[i] + ":ON") {
        estados[i] = true;
        digitalWrite(leds[i], HIGH);
      } else if (mensaje == nombres[i] + ":OFF") {
        estados[i] = false;
        digitalWrite(leds[i], LOW);
      }
    }
    mostrarEstado(mensaje);
  }
}