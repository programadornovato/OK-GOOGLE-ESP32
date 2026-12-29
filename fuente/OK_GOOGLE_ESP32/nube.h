// =====================================================================
//  nube.h : conexión con Sinric Pro (Google Home -> Sinric Pro -> ESP32)
// =====================================================================
#pragma once
#define SINRICPRO_NOMDNS        // el nombre micasa.local lo publica este programa
#include <SinricPro.h>
#include <SinricProBlinds.h>
#include <SinricProSwitch.h>

static unsigned long nubeDesde = 0;
static bool avisoClaves = false;

// La puerta es de tipo "Blinds" (persiana): acepta "abre" y "cierra".
static bool alMoverPuerta(const String&, int& posicion) {
  posicion = constrain(posicion, 0, 100);
  registrar("[GOOGLE] Puerta al %d%%", posicion);
  moverPuerta(posicion);
  return true;
}
static bool alAjustarPuerta(const String&, int& cambio) {
  moverPuerta(puertaPct + cambio);
  cambio = puertaPct;           // Sinric Pro espera la posición final
  return true;
}
static bool alEncenderPuerta(const String&, bool& estado) {
  registrar("[GOOGLE] %s la puerta", estado ? "Abre" : "Cierra");
  moverPuerta(estado ? 100 : 0);
  return true;
}
static bool alCambiarLuz(const String&, bool& estado) {
  registrar("[GOOGLE] %s la luz", estado ? "Enciende" : "Apaga");
  ponerLuz(estado);
  return true;
}
static void iniciarNube() {
  SinricProBlinds& puerta = SinricPro[ajustes.idPuerta];
  puerta.onRangeValue(alMoverPuerta);
  puerta.onAdjustRangeValue(alAjustarPuerta);
  puerta.onPowerState(alEncenderPuerta);
  if (ajustes.idLuz.length()) {
    SinricProSwitch& luz = SinricPro[ajustes.idLuz];
    luz.onPowerState(alCambiarLuz);
  }
  SinricPro.onConnected([]() {
    registrar("[SINRIC] Conectado. Ya puedes decir: Ok Google, abre la puerta");
    // Google debe ver el estado real (al encender: cerrada y apagada).
    avisarPuerta = avisarLuz = true;
  });
  SinricPro.onDisconnected([]() { registrar("[SINRIC] Desconectado, reintentando..."); });
  registrar("[SINRIC] Conectando...");
  nubeDesde = millis();
  SinricPro.begin(ajustes.appKey, ajustes.appSecret);
}

// Avisa a Google lo que se cambió desde la página local. Sinric Pro acepta un
// aviso por segundo y dispositivo: si lo rechaza, se intenta otra vez.
static void avisarCambios() {
  static unsigned long ultimo = 0;
  if (!SinricPro.isConnected() || millis() - ultimo < 1100) return;
  ultimo = millis();
  if (avisarPuerta) {
    SinricProBlinds& puerta = SinricPro[ajustes.idPuerta];
    if (puerta.sendRangeValueEvent(puertaPct)) avisarPuerta = false;
  }
  if (avisarLuz) {
    if (ajustes.idLuz.isEmpty()) avisarLuz = false;
    else {
      SinricProSwitch& luz = SinricPro[ajustes.idLuz];
      if (luz.sendPowerStateEvent(luzOn)) avisarLuz = false;
    }
  }
}

static void atenderNube() {
  SinricPro.handle();
  avisarCambios();
  if (!avisoClaves && !SinricPro.isConnected() && millis() - nubeDesde > 40000) {
    avisoClaves = true;
    registrar("[SINRIC] No conecta. Revisa App Key, App Secret, los Device ID y tu internet.");
  }
}
