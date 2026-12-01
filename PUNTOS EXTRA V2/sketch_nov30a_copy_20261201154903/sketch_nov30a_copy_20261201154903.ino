
/*
  PROYECTO: MONITOREO ECG Y CORRIENTE
  SENSOR 1: AD8232
  SENSOR 2: ACS712 20A
  CONTROLADOR: ARDUINO UNO
*/

const int ECG_PIN = A0;
const int ACS_PIN = A1;

const int LO_PLUS = 10;
const int LO_MINUS = 11;

// Configuracion del ACS712 de 20A
const float VOLTAJE_REFERENCIA = 5.0;
const float SENSIBILIDAD = 0.100;

// Variable para calibrar el sensor
float voltajeCero = 2.5;

void setup() {

  Serial.begin(9600);

  pinMode(LO_PLUS, INPUT);
  pinMode(LO_MINUS, INPUT);

  Serial.println("================================");
  Serial.println(" SISTEMA DE MONITOREO");
  Serial.println(" AD8232 + ACS712");
  Serial.println("================================");

  // Calibracion del ACS712 sin carga
  Serial.println("Calibrando ACS712...");

  long suma = 0;

  for (int i = 0; i < 500; i++) {
    suma += analogRead(ACS_PIN);
    delay(2);
  }

  voltajeCero =
    (suma / 500.0) * VOLTAJE_REFERENCIA / 1023.0;

  Serial.print("Voltaje cero: ");
  Serial.println(voltajeCero, 3);

  Serial.println("Sistema iniciado");
  delay(1000);
}

void loop() {

  // 1. Lectura del AD8232
  int valorECG = analogRead(ECG_PIN);

  // 2. Estado de los electrodos
  bool electrodoDesconectado =
    digitalRead(LO_PLUS) || digitalRead(LO_MINUS);

  // 3. Lectura del ACS712
  long sumaACS = 0;

  for (int i = 0; i < 50; i++) {
    sumaACS += analogRead(ACS_PIN);
  }

  float promedioACS = sumaACS / 50.0;

  float voltajeACS =
    promedioACS * VOLTAJE_REFERENCIA / 1023.0;

  float corriente =
    (voltajeACS - voltajeCero) / SENSIBILIDAD;

  // Mostrar magnitud de corriente
  corriente = abs(corriente);

  // 4. Mostrar resultados
  Serial.println("--------------------------------");

  Serial.print("ECG: ");
  Serial.println(valorECG);

  Serial.print("Electrodos: ");

  if (electrodoDesconectado) {
    Serial.println("DESCONECTADOS");
  } else {
    Serial.println("CONECTADOS");
  }

  Serial.print("ACS712 - Voltaje: ");
  Serial.print(voltajeACS, 3);
  Serial.println(" V");

  Serial.print("Corriente: ");
  Serial.print(corriente, 3);
  Serial.println(" A");

  delay(300);
}
