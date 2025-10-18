#include <Wire.h>
#include "Adafruit_TCS34725.h"

// Ajustes: integration time y gain
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_300MS, TCS34725_GAIN_4X);

// Pines LED y LEDs externos
#define LED_MODULO D4      // pin para encender LED blanco del módulo 
#define LED_ROJO   D5
#define LED_VERDE  D6
#define LED_AMARILLO D7

void setup() {
  Serial.begin(9600);
  pinMode(LED_MODULO, OUTPUT);
  digitalWrite(LED_MODULO, LOW); // arrancamos apagado
  pinMode(LED_ROJO, OUTPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARILLO, LOW);

  Serial.println("Iniciando TCS34725...");
  if (!tcs.begin()) {
    Serial.println("No se encontró TCS34725. Revisa conexiones I2C.");
    while (1);
  }
  // Opcional: apagar interrupciones del sensor
  tcs.setInterrupt(false);
}

void loop() {
  // Encendemos LED del módulo para iluminación controlada
  digitalWrite(LED_MODULO, HIGH);
  delay(50); // espera a estabilizar iluminación

  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  // Apagamos LED del módulo si prefieres (no use)
  // digitalWrite(LED_MODULO, LOW);

  Serial.print("Raw R G B C: ");
  Serial.print(r); Serial.print(" ");
  Serial.print(g); Serial.print(" ");
  Serial.print(b); Serial.print(" ");
  Serial.println(c);

  // Protege división por cero
  float rn=0, gn=0, bn=0;
  if (c != 0) {
    rn = r / (float)c;
    gn = g / (float)c;
    bn = b / (float)c;
  }

  Serial.print("Norm R G B: ");
  Serial.print(rn, 3); Serial.print(" ");
  Serial.print(gn, 3); Serial.print(" ");
  Serial.println(bn, 3);

  // Apagar todos LEDs externos
  digitalWrite(LED_ROJO, LOW);
  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARILLO, LOW);

  // Lógica para detectar colores usando proporciones
  // Parámetros a ajustar según tu sensor/iluminación
  const float umbral_abs = 0.06; // brillo mínimo relativo para considerar color
  const float diff = 0.12;       // diferencia mínima entre componentes

  // Si la luz total es muy baja, no detectamos
  if (c < 50) {
    Serial.println("Poca luz (c<50) -> no detectado");
  } else {
    // Detectar AMARILLO: R y G altos y similares, B bajo
    if (rn > umbral_abs && gn > umbral_abs && fabs(rn - gn) < diff && bn < 0.25 && (rn + gn) > 0.6) {
      Serial.println("Color detectado: AMARILLO");
      digitalWrite(LED_AMARILLO, HIGH);
    }
    // Detectar ROJO
    else if (rn > gn + diff && rn > bn + diff && rn > umbral_abs) {
      Serial.println("Color detectado: ROJO");
      digitalWrite(LED_ROJO, HIGH);
    }
    // Detectar VERDE
    else if (gn > rn + diff && gn > bn + diff && gn > umbral_abs) {
      Serial.println("Color detectado: VERDE");
      digitalWrite(LED_VERDE, HIGH);
    }
    else {
      Serial.println("Color no identificado / neutro");
    }
  }

  delay(700);
}
