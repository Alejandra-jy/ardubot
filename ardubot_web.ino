/*
  ArduBot - control desde la web (joystick por Bluetooth)
  Mismo cableado que ya tenias. No hace falta instalar librerias.

    Driver IN1..IN4 -> D8, D9, D10, D11
    HC-SR04 TRIG -> D6, ECHO -> D7
    JDY-23  TXD -> D2, RXD -> D3

  Protocolo (texto, 9600 baudios):
    movil -> robot:  M<izq>,<der>\n     cada valor entre -255 y 255
    robot -> movil:  D<cm>,<bloqueado>\n
*/

#include <SoftwareSerial.h>

SoftwareSerial bluetooth(2, 3); // RX, TX

const int IN1 = 8, IN2 = 9, IN3 = 10, IN4 = 11;
const int TRIG_PIN = 6, ECHO_PIN = 7;

// --- Calibracion (cambia true/false si algo va al reves) ---
const bool INVERTIR_IZQUIERDO = true;   // segun tu cableado actual
const bool INVERTIR_DERECHO   = false;
const bool INTERCAMBIAR       = false;  // true si gira al lado contrario

const int DISTANCIA_SEGURIDAD_CM = 15;
const unsigned long TIEMPO_SIN_ORDENES_MS = 400; // parada de seguridad
const unsigned long PERIODO_PWM_US = 8000;       // PWM por software

int velIzq = 0, velDer = 0;
long distancia = 0;
unsigned long ultimaOrden = 0, ultimoSensor = 0, ultimoEnvio = 0;
char linea[16];
byte largo = 0;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println(F("ArduBot web listo"));
}

void loop() {
  leerBluetooth();
  unsigned long ahora = millis();

  if (ahora - ultimoSensor >= 100) {
    ultimoSensor = ahora;
    distancia = leerDistanciaCM();
  }

  if (ahora - ultimaOrden > TIEMPO_SIN_ORDENES_MS) {
    velIzq = 0;
    velDer = 0;
  }

  bool obstaculo = distancia > 0 && distancia <= DISTANCIA_SEGURIDAD_CM;

  if (ahora - ultimoEnvio >= 500) {
    ultimoEnvio = ahora;
    bluetooth.print('D');
    bluetooth.print(distancia);
    bluetooth.print(',');
    bluetooth.print(obstaculo ? 1 : 0);
    bluetooth.print('\n');
  }

  int izq = velIzq, der = velDer;
  if (obstaculo && izq + der > 0) { // bloquea avanzar, deja retroceder y girar
    izq = 0;
    der = 0;
  }
  moverMotores(izq, der);
}

void leerBluetooth() {
  while (bluetooth.available()) {
    char c = bluetooth.read();
    if (c == 'M') {              // inicio de orden
      largo = 0;
      linea[largo++] = c;
    } else if (c == '\n') {
      linea[largo] = '\0';
      procesar();
      largo = 0;
    } else if (largo > 0 && largo < sizeof(linea) - 1) {
      linea[largo++] = c;
    }
  }
}

void procesar() {
  if (linea[0] != 'M') return;
  char *coma = strchr(linea, ',');
  if (coma == NULL || coma == linea + 1 || coma[1] == '\0') return;
  velIzq = constrain(atoi(linea + 1), -255, 255);
  velDer = constrain(atoi(coma + 1), -255, 255);
  ultimaOrden = millis();
}

void moverMotores(int izq, int der) {
  if (INTERCAMBIAR) { int t = izq; izq = der; der = t; }
  if (INVERTIR_IZQUIERDO) izq = -izq;
  if (INVERTIR_DERECHO) der = -der;

  unsigned long fase = micros() % PERIODO_PWM_US;
  motor(IN1, IN2, izq, fase);
  motor(IN3, IN4, der, fase);
}

void motor(int pinA, int pinB, int vel, unsigned long fase) {
  bool activo = fase < (unsigned long)abs(vel) * PERIODO_PWM_US / 255;
  digitalWrite(pinA, activo && vel > 0 ? HIGH : LOW);
  digitalWrite(pinB, activo && vel < 0 ? HIGH : LOW);
}

long leerDistanciaCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duracion = pulseIn(ECHO_PIN, HIGH, 8000); // ~1,3 m maximo
  return duracion * 0.034 / 2;                   // 0 = nada cerca
}
