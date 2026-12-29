// =====================================================================
//  dispositivos.h : puerta (servo) y luz (LED)
//  No conocen Google ni Sinric Pro: solo mueven los pines.
// =====================================================================
#pragma once

static int  puertaPct = 0;         // 0 = cerrada, 100 = abierta
static bool luzOn = false;

// true = cambió desde la página local y falta avisarle a Sinric Pro
static bool avisarPuerta = false, avisarLuz = false;

static int  anguloActual = ANGULO_CERRADA;
static int  anguloMeta   = ANGULO_CERRADA;
static bool servoActivo  = false;
static unsigned long servoPaso = 0;

static void escribirServo(int angulo) {
  uint32_t us = SERVO_US_MIN + (uint32_t)(SERVO_US_MAX - SERVO_US_MIN) * angulo / 180;
  ledcWrite(PIN_SERVO, us * 65536UL / 20000UL);     // 50 Hz, 16 bits
}

static void iniciarDispositivos() {
  digitalWrite(PIN_LUZ, LOW);
  pinMode(PIN_LUZ, OUTPUT);
  ledcAttach(PIN_SERVO, 50, 16);
  escribirServo(ANGULO_CERRADA);    // al encender, la puerta se cierra
  servoActivo = true;
  servoPaso = millis();
}

static void moverPuerta(int pct) {
  puertaPct = constrain(pct, 0, 100);
  anguloMeta = ANGULO_CERRADA + (ANGULO_ABIERTA - ANGULO_CERRADA) * puertaPct / 100;
  servoActivo = true;
  servoPaso = millis();
  if (puertaPct == 0) registrar("[PUERTA] Cerrando");
  else if (puertaPct == 100) registrar("[PUERTA] Abriendo");
  else registrar("[PUERTA] Abriendo al %d%%", puertaPct);
}

static void ponerLuz(bool encendida) {
  luzOn = encendida;
  digitalWrite(PIN_LUZ, encendida ? HIGH : LOW);
  registrar("[LUZ] %s", encendida ? "Encendida" : "Apagada");
}

// Mueve el servo poco a poco, sin detener el programa.
static void atenderPuerta() {
  if (!servoActivo) return;
  unsigned long ahora = millis();
  if (anguloActual != anguloMeta) {
    if (ahora - servoPaso < SERVO_MS_GRADO) return;
    servoPaso = ahora;
    anguloActual += anguloMeta > anguloActual ? 1 : -1;
    escribirServo(anguloActual);
  } else if (ahora - servoPaso > SERVO_SOLTAR_MS) {
    ledcWrite(PIN_SERVO, 0);
    servoActivo = false;
  }
}
