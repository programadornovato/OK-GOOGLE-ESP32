// =====================================================================
//  ajustes.h : configuración guardada en la memoria flash (NVS)
// =====================================================================
#pragma once
#include <Preferences.h>

struct Ajustes {
  String ssid;
  String clave;
  String appKey;        // de sinric.pro > Credentials
  String appSecret;
  String idPuerta;      // Device ID de cada dispositivo (24 caracteres)
  String idLuz;         // opcional

  bool configurado() const {
    return ssid.length() && appKey.length() && appSecret.length() && idPuerta.length();
  }
};

static Ajustes ajustes;
static Preferences prefs;
static const char* NS_AJUSTES = "okgoogle";

static void cargarAjustes() {
  prefs.begin(NS_AJUSTES, false);
  ajustes.ssid         = prefs.getString("ssid", "");
  ajustes.clave        = prefs.getString("clave", "");
  ajustes.appKey       = prefs.getString("key", "");
  ajustes.appSecret    = prefs.getString("secret", "");
  ajustes.idPuerta     = prefs.getString("puerta", "");
  ajustes.idLuz        = prefs.getString("luz", "");
  prefs.end();
}

static void guardarAjustes() {
  prefs.begin(NS_AJUSTES, false);
  prefs.putString("ssid", ajustes.ssid);
  prefs.putString("clave", ajustes.clave);
  prefs.putString("key", ajustes.appKey);
  prefs.putString("secret", ajustes.appSecret);
  prefs.putString("puerta", ajustes.idPuerta);
  prefs.putString("luz", ajustes.idLuz);
  prefs.end();
}

// El botón BOOT deja esta marca y reinicia: así se abre la configuración
// sin borrar lo que ya estaba guardado.
static void pedirPortal() {
  prefs.begin(NS_AJUSTES, false);
  prefs.putBool("portal", true);
  prefs.end();
}

static bool portalPedido() {
  prefs.begin(NS_AJUSTES, false);
  bool p = prefs.getBool("portal", false);
  if (p) prefs.putBool("portal", false);
  prefs.end();
  return p;
}
