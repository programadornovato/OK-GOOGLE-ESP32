// =====================================================================
//  registro.h : mensajes de depuración. Salen por el Monitor Serie y en
//  http://micasa.local/ (solo se guardan los últimos LINEAS_REGISTRO).
// =====================================================================
#pragma once
#include <stdarg.h>

#define LINEAS_REGISTRO 40

static String   regLineas[LINEAS_REGISTRO];
static uint32_t regTotal = 0;

static void registrar(const char* formato, ...) __attribute__((format(printf, 1, 2)));
static void registrar(const char* formato, ...) {
  char b[220];
  va_list args;
  va_start(args, formato);
  vsnprintf(b, sizeof(b), formato, args);
  va_end(args);
  for (char* p = b; *p; p++) if ((uint8_t)*p < 0x20) *p = ' ';
  Serial.println(b);
  regLineas[regTotal % LINEAS_REGISTRO] = "+" + String(millis() / 1000) + "s " + b;
  regTotal++;
}

static String jsonEscapar(const String& s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}
