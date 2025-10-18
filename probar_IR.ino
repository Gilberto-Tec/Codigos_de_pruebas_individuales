// --- Pines de los sensores ---
const int sensorIzq = 49;   // Sensor izquierdo (normal)
const int sensorDer = 25;   // Sensor derecho (invertido)

void setup() {
  Serial.begin(9600);
  pinMode(sensorIzq, INPUT);
  pinMode(sensorDer, INPUT);
}

void loop() {
  int izq = digitalRead(sensorIzq);
  int der = digitalRead(sensorDer);  // Invertido para corregir la lectura

  Serial.print("Izq: ");
  Serial.print(izq);
  Serial.print("  Der: ");
  Serial.println(der);

  delay(200);
}
