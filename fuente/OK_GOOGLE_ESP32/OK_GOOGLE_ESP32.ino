// =====================================================================
//  "Ok Google, abre la puerta" con un ESP32
//  Controla una puerta (servo) y una luz (LED) con la voz desde tu celular Android. Sin programar.
//
//  Celular -> Google Home -> Sinric Pro -> ESP32
//
//  Placa:     ESP32 DevKit V1 (4 MB) · core esp32 3.3.x
//             Partition Scheme: "Huge APP (3MB No OTA/1MB SPIFFS)"
//  Librerías: SinricPro, WebSockets (Markus Sattler), ArduinoJson
//
//  Primera vez: crea la red Wi-Fi "MiCasa-XXXX"; abre http://192.168.4.1
//  Para volver a configurar: mantén presionado BOOT 3 segundos.
// =====================================================================
#include <WiFi.h>
#include <ESPmDNS.h>
#include "config.h"
#include "registro.h"
#include "ajustes.h"
#include "dispositivos.h"
#include "nube.h"
#include "portal.h"

static unsigned long wifiPerdidoDesde = 0;
static unsigned long bootDesde = 0;

static bool conectarWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.setHostname("micasa");
  WiFi.begin(ajustes.ssid.c_str(), ajustes.clave.c_str());
  registrar("[WIFI] Conectando a %s", ajustes.ssid.c_str());
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < WIFI_TIMEOUT_MS) {
    digitalWrite(PIN_ESTADO, (millis() / 500) % 2);
    atenderPuerta();
    revisarBoot();
    delay(5);
  }
  if (WiFi.status() != WL_CONNECTED) {
    registrar("[WIFI] No se pudo conectar. Revisa la contrasena y que la red sea de 2.4 GHz.");
    return false;
  }
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);   // responde más rápido
  registrar("[WIFI] Conectado. IP: %s (senal %d dBm)", WiFi.localIP().toString().c_str(), WiFi.RSSI());
  return true;
}

// BOOT presionado 3 segundos: abrir la configuración.
static void revisarBoot() {
  if (digitalRead(PIN_BOOT) == HIGH) { bootDesde = 0; return; }
  if (!bootDesde) bootDesde = millis();
  else if (millis() - bootDesde > BOOT_PRESIONADO_MS) {
    registrar("[INICIO] Boton BOOT: abriendo la configuracion...");
    pedirPortal();
    delay(300);
    ESP.restart();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ESTADO, OUTPUT);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  cargarAjustes();
  iniciarDispositivos();
  delay(300);

  Serial.println();
  Serial.println("==============================================");
  Serial.println("  OK GOOGLE + ESP32   v" VERSION_FIRMWARE);
  Serial.println("==============================================");

  bool pedido = portalPedido();
  if (pedido || !ajustes.configurado() || !conectarWiFi()) {
    iniciarPortal();
    return;
  }
  if (MDNS.begin("micasa")) registrar("[WIFI] Tambien en http://micasa.local");
  iniciarPaginaLocal();
  iniciarNube();
}

void loop() {
  atenderPuerta();
  if (enPortal) { atenderPortal(); return; }

  revisarBoot();
  servidor.handleClient();

  if (WiFi.status() != WL_CONNECTED) {
    if (!wifiPerdidoDesde) { wifiPerdidoDesde = millis(); registrar("[WIFI] Conexion perdida, reintentando..."); }
    if (millis() - wifiPerdidoDesde > 5UL * 60UL * 1000UL) ESP.restart();
    digitalWrite(PIN_ESTADO, (millis() / 500) % 2);
    delay(2);
    return;
  }
  if (wifiPerdidoDesde) { wifiPerdidoDesde = 0; registrar("[WIFI] Reconectado"); }

  atenderNube();
  // Fijo = conectado a Sinric Pro; parpadeo lento = todavía no.
  digitalWrite(PIN_ESTADO, SinricPro.isConnected() ? HIGH : (millis() / 500) % 2);
  delay(1);
}
