// ------------------ MOTORES ------------------
// Lado derecho (Puente H 1)
int IN1_D1 = 27;
int IN2_D1 = 29;
int IN3_D2 = 31;
int IN4_D2 = 33;
int ENA_D = 4;   // Velocidad motor derecho
int ENB_D = 3;

// Lado izquierdo (Puente H 2)
int IN1_I1 = 26;
int IN2_I1 = 28;
int IN3_I2 = 30;
int IN4_I2 = 32;
int ENA_I = 7;   // Velocidad motor izquierdo
int ENB_I = 8;

void setup() {
  // Configurar pines de motores
  pinMode(IN1_D1, OUTPUT);
  pinMode(IN2_D1, OUTPUT);
  pinMode(IN3_D2, OUTPUT);
  pinMode(IN4_D2, OUTPUT);
  pinMode(ENA_D, OUTPUT);
  pinMode(ENB_D, OUTPUT);

  pinMode(IN1_I1, OUTPUT);
  pinMode(IN2_I1, OUTPUT);
  pinMode(IN3_I2, OUTPUT);
  pinMode(IN4_I2, OUTPUT);
  pinMode(ENA_I, OUTPUT);
  pinMode(ENB_I, OUTPUT);

  detenerMotores();
  delay(1000);
}

void loop() {
  // 1️⃣ Avanza recto
  avanzarRecto(180);
  delay(3000); // Ajusta según el largo de la mesa (3 segundos de avance)

  // 2️⃣ Gira a la derecha
  girarDerecha(180);
  delay(1200); // Ajusta el tiempo del giro según el espacio (1.2 segundos aprox)

  // 3️⃣ Detente
  detenerMotores();
  delay(5000); // Pausa antes de repetir

  // Puedes repetir o detener el loop si solo quieres que lo haga una vez:
  while (true); // El carrito se detiene para no repetir
}

// ------------------ FUNCIONES ------------------

void avanzarRecto(int velocidad) {
  // Motores derechos adelante
  digitalWrite(IN1_D1, HIGH);
  digitalWrite(IN2_D1, LOW);
  digitalWrite(IN3_D2, HIGH);
  digitalWrite(IN4_D2, LOW);
  analogWrite(ENA_D, velocidad);
  analogWrite(ENB_D, velocidad);

  // Motores izquierdos adelante
  digitalWrite(IN1_I1, HIGH);
  digitalWrite(IN2_I1, LOW);
  digitalWrite(IN3_I2, HIGH);
  digitalWrite(IN4_I2, LOW);
  analogWrite(ENA_I, velocidad);
  analogWrite(ENB_I, velocidad);
}

void girarDerecha(int velocidad) {
  // Motores derechos hacia atrás
  digitalWrite(IN1_D1, LOW);
  digitalWrite(IN2_D1, HIGH);
  digitalWrite(IN3_D2, LOW);
  digitalWrite(IN4_D2, HIGH);
  analogWrite(ENA_D, velocidad);
  analogWrite(ENB_D, velocidad);

  // Motores izquierdos hacia adelante
  digitalWrite(IN1_I1, HIGH);
  digitalWrite(IN2_I1, LOW);
  digitalWrite(IN3_I2, HIGH);
  digitalWrite(IN4_I2, LOW);
  analogWrite(ENA_I, velocidad);
  analogWrite(ENB_I, velocidad);
}

void detenerMotores() {
  // Apagar todos los motores
  digitalWrite(IN1_D1, LOW);
  digitalWrite(IN2_D1, LOW);
  digitalWrite(IN3_D2, LOW);
  digitalWrite(IN4_D2, LOW);
  digitalWrite(IN1_I1, LOW);
  digitalWrite(IN2_I1, LOW);
  digitalWrite(IN3_I2, LOW);
  digitalWrite(IN4_I2, LOW);
  analogWrite(ENA_D, 0);
  analogWrite(ENB_D, 0);
  analogWrite(ENA_I, 0);
  analogWrite(ENB_I, 0);
}
