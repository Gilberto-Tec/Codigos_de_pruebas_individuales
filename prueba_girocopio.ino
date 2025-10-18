#include <Wire.h>
#include <MPU6050.h>

MPU6050 gyro;

// Offset para calibración
int gx_offset = 0, gy_offset = 0, gz_offset = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(D2, D1); // SDA=D2, SCL=D1 en NodeMCU
  
  Serial.println("Inicializando MPU6050...");
  gyro.initialize();

  if (gyro.testConnection()) {
    Serial.println("MPU6050 conectado correctamente");
  } else {
    Serial.println("Error al conectar MPU6050");
    while(1); // Detener si no se conecta
  }

  // Calibrar giroscopio
  calibrarGiroscopio();
}

void loop() {
  int16_t gx_raw, gy_raw, gz_raw;
  gyro.getRotation(&gx_raw, &gy_raw, &gz_raw);

  // Restar offset
  float gx = (gx_raw - gx_offset) / 131.0;
  float gy = (gy_raw - gy_offset) / 131.0;
  float gz = (gz_raw - gz_offset) / 131.0;

  Serial.print("Gx: "); Serial.print(gx); Serial.print(" °/s");
  Serial.print(" | Gy: "); Serial.print(gy); Serial.print(" °/s");
  Serial.print(" | Gz: "); Serial.println(gz); Serial.print(" °/s");

  delay(500);
}

// Función para calibrar giroscopio
void calibrarGiroscopio() {
  Serial.println("Calibrando giroscopio, mantenga el NodeMCU quieto...");
  long gx_sum = 0, gy_sum = 0, gz_sum = 0;
  int lecturas = 1000;

  for (int i = 0; i < lecturas; i++) {
    int16_t gx, gy, gz;
    gyro.getRotation(&gx, &gy, &gz);
    gx_sum += gx;
    gy_sum += gy;
    gz_sum += gz;
    delay(2);
  }

  gx_offset = gx_sum / lecturas;
  gy_offset = gy_sum / lecturas;
  gz_offset = gz_sum / lecturas;

  Serial.println("Calibración completa!");
  Serial.print("Offset -> Gx: "); Serial.print(gx_offset);
  Serial.print(" | Gy: "); Serial.print(gy_offset);
  Serial.print(" | Gz: "); Serial.println(gz_offset);
}
