// =====================================================================
//  config.h : pines y valores por defecto (ESP32 DevKit V1)
// =====================================================================
#pragma once

#define VERSION_FIRMWARE "1.2.1"

// ---------- Pines ----------
#define PIN_LUZ      18   // LED con resistencia de 220 ohms
#define PIN_SERVO    23   // señal del SG90 (puerta)
#define PIN_ESTADO    2   // LED azul de la placa
#define PIN_BOOT      0   // botón BOOT: 3 segundos abre la configuración

// ---------- Puerta (servo SG90) ----------
#define ANGULO_CERRADA    0
#define ANGULO_ABIERTA   90
#define SERVO_US_MIN    500   // pulso de 0 grados
#define SERVO_US_MAX   2400   // pulso de 180 grados
#define SERVO_MS_GRADO    8   // velocidad: milisegundos por grado
#define SERVO_SOLTAR_MS 600   // al llegar se deja de mandar señal (no zumba)

// ---------- Tiempos ----------
#define WIFI_TIMEOUT_MS    30000
#define PORTAL_TIMEOUT_MS  (5UL * 60UL * 1000UL)  // solo si ya había configuración
#define BOOT_PRESIONADO_MS 3000
