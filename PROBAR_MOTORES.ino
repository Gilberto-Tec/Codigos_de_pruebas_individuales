// ------------------ MOTORES ------------------

// Lado derecho (Puente H 1)
int IN1_D1 = 47;
int IN2_D1 = 29;
int IN3_D2 = 31;
int IN4_D2 = 33;
int ENA_D = 4;   // PWM derecho
int ENB_D = 3;

// Lado izquierdo (Puente H 2)
int IN1_I1 = 26;
int IN2_I1 = 28;
int IN3_I2 = 30;
int IN4_I2 = 32;
int ENA_I = 7;   // PWM izquierdo
int ENB_I = 8;

// ------------------ VELOCIDAD ------------------
const int velAvance = 100;  // velocidad (0–255)

void setup() {
  // Motores derecho
  pinMode(IN1_D1, OUTPUT);
  pinMode(IN2_D1, OUTPUT);
  pinMode(IN3_D2, OUTPUT);
  pinMode(IN4_D2, OUTPUT);
  pinMode(ENA_D, OUTPUT);
  pinMode(ENB_D, OUTPUT);

  // Motores izquierdo
  pinMode(IN1_I1, OUTPUT);
  pinMode(IN2_I1, OUTPUT);
  pinMode(IN3_I2, OUTPUT);
  pinMode(IN4_I2, OUTPUT);
  pinMode(ENA_I, OUTPUT);
  pinMode(ENB_I, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  avanzarRecto();
  delay(10000); // avanza 10 segundos, cambia si quieres
  detenerMotores();
}

// ------------------ FUNCIONES ------------------

void avanzarRecto() {
  // Motores derechos adelante
  digitalWrite(IN1_D1, HIGH);
  digitalWrite(IN2_D1, LOW);
  digitalWrite(IN3_D2, HIGH);
  digitalWrite(IN4_D2, LOW);
  analogWrite(ENA_D, velAvance);
  analogWrite(ENB_D, velAvance);

  // Motores izquierdos adelante
  digitalWrite(IN1_I1, HIGH);
  digitalWrite(IN2_I1, LOW);
  digitalWrite(IN3_I2, HIGH);
  digitalWrite(IN4_I2, LOW);
  analogWrite(ENA_I, velAvance);
  analogWrite(ENB_I, velAvance);

  Serial.println("Avanzando con las 4 llantas...");
}

void detenerMotores() {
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

  Serial.println("Detenido.");
}
