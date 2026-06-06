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
unsigned long tiempos[4] = {0, 0, 0, 0};
String nombres[4] = {"ROJA", "AZUL", "VERDE", "AMARILLA"};
char sala = '1';
char cama = '2';
int leds[4] = {LED_ROJA, LED_AZUL, LED_VERDE, LED_AMARILLA};

#define TIEMPO_APAGADO 15000 // 15 segundos

void mostrarEstado(String ultimoMsg) {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("*** RECEPTOR ***");
  display.println("");
  for (int i = 0; i < 4; i++) {
    display.print(nombres[i] + ": ");
    if (estados[i]) {
      unsigned long restante = (TIEMPO_APAGADO - (millis() - tiempos[i])) / 1000;
      display.println("ON " + String(restante) + "s");
    } else {
      display.println("off");
    }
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
  radio.setSpreadingFactor(9);
  radio.setBandwidth(125.0);
  radio.setCodingRate(5);
  radio.setPreambleLength(12);

  mostrarEstado("Esperando...");
}

void loop() {
  // Verificar apagado automatico
  for (int i = 0; i < 4; i++) {
    if (estados[i] && (millis() - tiempos[i] >= TIEMPO_APAGADO)) {
      estados[i] = false;
      digitalWrite(leds[i], LOW);
      mostrarEstado("Auto-apagado");
    }
  }

  // Recibir mensaje
  String mensaje = "";
  int state = radio.receive(mensaje);

  if (state == RADIOLIB_ERR_NONE) {
    for (int i = 0; i < 4; i++) {
      if (mensaje == nombres[i] + ":ON") {
        estados[i] = true;
        tiempos[i] = millis();
        digitalWrite(leds[i], HIGH);
        Serial.println(nombres[i]+"-"+sala+"-"+cama+"-"+"ON");
      } else if (mensaje == nombres[i] + ":OFF") {
        estados[i] = false;
        digitalWrite(leds[i], LOW);
        Serial.println(nombres[i]+"-"+sala+"-"+cama+"-"+"OFF");
      }
    }
    mostrarEstado(mensaje);
  }
}