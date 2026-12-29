// =====================================================================
//  portal.h : configuración desde el celular (red MiCasa-XXXX) y página
//             local http://micasa.local/ con botones y depuración
// =====================================================================
#pragma once
#include <WebServer.h>
#include <DNSServer.h>

static WebServer servidor(80);
static DNSServer dns;
static bool enPortal = false;
static String redesHtml;
static unsigned long portalDesde = 0;

static const char ESTILO[] PROGMEM = R"CSS(<!DOCTYPE html><html lang=es>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<style>
body{font-family:Arial,Helvetica,sans-serif;background:#0b1728;color:#eaf6ff;margin:0;padding:18px}
.c{max-width:460px;margin:auto;background:#12243a;border:1px solid #2c4a66;border-radius:14px;padding:20px}
h1{font-size:22px;margin:0 0 4px}p{color:#9eb5cb;font-size:14px;line-height:1.4}
label{display:block;margin:14px 0 5px;font-weight:bold;font-size:14px}
input,select,textarea{width:100%;box-sizing:border-box;padding:11px;border-radius:8px;border:1px solid #3b5a77;background:#0b1a2b;color:#fff;font-size:16px}
button{width:100%;margin-top:14px;padding:13px;border:0;border-radius:9px;background:#19b6d6;color:#04121d;font-size:17px;font-weight:bold}
button.g{background:#2c4a66;color:#eaf6ff}button.on{background:#56e49a}
input.ok{border-color:#56e49a}input.ok::placeholder{color:#fff;opacity:1}
small{color:#7f98b0}a{color:#5fe0ff}
#deb{height:200px;overflow-y:auto;background:#050d17;border:1px solid #2c4a66;border-radius:9px;padding:10px;font:12px/1.5 Consolas,monospace;color:#9fe8b0}
#deb div{white-space:pre-wrap;overflow-wrap:anywhere}
</style>
)CSS";

static String escaparHtml(const String& s) {
  String o;
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '<') o += "&lt;"; else if (c == '>') o += "&gt;";
    else if (c == '"') o += "&quot;"; else if (c == '&') o += "&amp;";
    else if (c == '\'') o += "&#39;"; else o += c;
  }
  return o;
}

// Llave que cambia en cada arranque: solo se aceptan órdenes hechas desde
// las páginas del ESP32, no desde otra web abierta en el mismo navegador.
static const String& llaveFormulario() {
  static String llave;
  if (llave.isEmpty()) llave = String(esp_random(), HEX) + String(esp_random(), HEX);
  return llave;
}

static bool esHex(const String& s, size_t largo) {
  if (s.length() != largo) return false;
  for (size_t i = 0; i < largo; i++) if (!isxdigit((unsigned char)s[i])) return false;
  return true;
}

// El App Secret y la contraseña del Wi-Fi nunca se enseñan: vacío = no cambiar.
// Los asteriscos son fijos: solo avisan que ya hay un dato guardado.
static void paginaPortal() {
  String h = FPSTR(ESTILO);
  h += F("<title>Configurar mi casa</title><div class=c><h1>🏠 Configurar mi casa</h1>"
         "<p>Elige tu Wi-Fi (2.4 GHz) y pon los datos de tu cuenta de sinric.pro.</p>"
         "<form method=post action=/guardar><input type=hidden name=llave value='");
  h += llaveFormulario();
  h += F("'><label>Red Wi-Fi</label>");
  if (enPortal) {
    h += F("<select onchange=\"document.getElementById('s').value=this.value;red()\"><option value=''>-- elige una red --</option>");
    h += redesHtml;
    h += F("</select>");
  }
  h += F("<input id=s name=ssid oninput='red()' placeholder='o escribe el nombre' value='");
  h += escaparHtml(ajustes.ssid);
  h += F("'><label>Contraseña del Wi-Fi</label><input id=w name=clave type=password autocomplete=new-password ");
  h += ajustes.clave.length() ? F("class=ok placeholder='**********'><small id=g>✅ Ya hay una contraseña guardada. Escribe aquí solo si quieres cambiarla.</small>")
                              : F("placeholder='contraseña'>");
  h += F("<label>Pegar todo junto (opcional)</label>"
         "<textarea id=t rows=3 placeholder='Pega tus notas: App Key, App Secret y los Device ID de la puerta y la luz, en ese orden'></textarea>"
         "<small id=r>Se acomodan solos en los cuadros de abajo.</small>"
         "<label>App Key</label><input id=k name=key autocomplete=off value='");
  h += escaparHtml(ajustes.appKey);
  h += F("'><label>App Secret</label><input id=x name=secret autocomplete=off ");
  h += ajustes.appSecret.length() ? F("class=ok placeholder='**********'><small>✅ Ya hay un App Secret guardado. Escribe aquí solo si quieres cambiarlo.</small>")
                                  : F("placeholder='App Secret'>");
  h += F("<label>🚪 Device ID de la puerta (tipo Blinds)</label><input id=d0 name=puerta autocomplete=off value='");
  h += escaparHtml(ajustes.idPuerta);
  h += F("'><label>💡 Device ID de la luz (tipo Switch, opcional)</label><input id=d1 name=luz autocomplete=off value='");
  h += escaparHtml(ajustes.idLuz);
  h += F("'>"
         "<button type=submit>Guardar y reiniciar</button></form>");
  if (!enPortal) h += F("<p style='text-align:center'><a href='/'>← Regresar</a></p>");
  h += F("<p><small>Firmware " VERSION_FIRMWARE "</small></p></div>"
         "<script>function red(){var s=document.getElementById('s'),w=document.getElementById('w'),g=document.getElementById('g');"
         "if(!g)return;var i=s.value.trim()==s.defaultValue;w.className=i?'ok':'';w.placeholder=i?'**********':'contraseña de la nueva red';g.hidden=!i}"
         "document.getElementById('t').oninput=function(){"
         "var u='[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}',v=this.value,n=0;"
         "function p(i,x){if(x){document.getElementById(i).value=x;n++}}"
         "var s=v.match(new RegExp(u+'-'+u,'i'));if(s){p('x',s[0]);v=v.replace(s[0],' ')}"
         "var k=v.match(new RegExp(u,'i'));if(k)p('k',k[0]);"
         "(v.match(/\\b[0-9a-f]{24}\\b/gi)||[]).slice(0,2).forEach(function(d,i){p('d'+i,d)});"
         "document.getElementById('r').textContent='Encontré '+n+' de 4 datos.'}</script>");
  servidor.sendHeader("Cache-Control", "no-store");
  servidor.send(200, "text/html", h);
}

static void paginaError(int codigo, const char* titulo, const String& texto) {
  servidor.send(codigo, "text/html", String(FPSTR(ESTILO)) + "<div class=c><h1>⚠️ " + titulo + "</h1><p>" + texto +
    "</p><a href='" + (enPortal ? "/" : "/config") + "'>Volver</a></div>");
}

static String campo(const char* nombre) {
  String v = servidor.arg(nombre);
  v.trim();
  return v;
}

static void guardarPortal() {
  if (servidor.arg("llave") != llaveFormulario()) {
    paginaError(403, "Página vieja", "El ESP32 se reinició desde que abriste el formulario. Ábrelo otra vez.");
    return;
  }
  String ssid = campo("ssid"), key = campo("key"), secret = campo("secret");
  String puerta = campo("puerta"), luz = campo("luz");
  if (secret.isEmpty()) secret = ajustes.appSecret;
  if (ssid.isEmpty()) { paginaError(400, "Falta el Wi-Fi", "Elige o escribe tu red."); return; }
  if (key.length() != 36 || secret.length() != 73) {
    paginaError(400, "Revisa las claves", "El App Key tiene 36 caracteres y el App Secret 73. Cópialos completos de sinric.pro, en Credentials.");
    return;
  }
  if (!esHex(puerta, 24) || (luz.length() && !esHex(luz, 24))) {
    paginaError(400, "Revisa los Device ID", "Cada uno tiene 24 letras y números. El de la puerta es obligatorio.");
    return;
  }
  if (puerta == luz) {
    paginaError(400, "Device ID repetido", "Cada dispositivo tiene su propio Device ID.");
    return;
  }
  if (ssid != ajustes.ssid || servidor.arg("clave").length()) ajustes.clave = servidor.arg("clave");
  ajustes.ssid = ssid;
  ajustes.appKey = key;
  ajustes.appSecret = secret;
  ajustes.idPuerta = puerta;
  ajustes.idLuz = luz;
  guardarAjustes();
  servidor.send(200, "text/html", String(FPSTR(ESTILO)) +
    "<div class=c><h1>✅ Guardado</h1><p>El ESP32 se reinicia y se conecta a <b>" + escaparHtml(ssid) + "</b>.</p>"
    "<p><b>1.</b> Regresa tu celular a su Wi-Fi.</p>"
    "<p><b>2.</b> Espera a que el LED azul se quede <b>fijo</b>.</p>"
    "<p><b>3.</b> En la app Google Home vincula <b>Sinric Pro</b>.</p>"
    "<p><b>4.</b> Di: <b>«Ok Google, abre la puerta»</b>.</p>"
    "<p>También puedes probarlo en <a href='http://micasa.local/'>http://micasa.local/</a></p></div>");
  registrar("[PORTAL] Configuracion guardada. Reiniciando...");
  delay(1500);
  ESP.restart();
}

static String nombrePuntoAcceso() {
  uint8_t mac[6];
  WiFi.macAddress(mac);
  char n[20];
  snprintf(n, sizeof(n), "MiCasa-%02X%02X", mac[4], mac[5]);
  return n;
}

static void iniciarPortal() {
  enPortal = true;
  portalDesde = millis();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_AP_STA);
  delay(100);
  registrar("[PORTAL] Buscando redes Wi-Fi...");
  int n = WiFi.scanNetworks();
  for (int i = 0; i < n && i < 20; i++) {
    String s = escaparHtml(WiFi.SSID(i));
    if (s.isEmpty() || redesHtml.indexOf("'" + s + "'") >= 0) continue;
    redesHtml += "<option value='" + s + "'>" + s + "</option>";
  }
  WiFi.scanDelete();

  String ap = nombrePuntoAcceso();
  WiFi.softAP(ap.c_str());
  delay(200);
  dns.start(53, "*", WiFi.softAPIP());
  servidor.on("/", HTTP_GET, paginaPortal);
  servidor.on("/guardar", HTTP_POST, guardarPortal);
  servidor.onNotFound([]() {
    servidor.sendHeader("Location", "http://192.168.4.1/", true);
    servidor.send(302, "text/plain", "");
  });
  servidor.begin();

  Serial.println();
  Serial.println("**************************************************************");
  Serial.println("*  MODO CONFIGURACION");
  Serial.printf ("*  1) Conecta tu celular o PC a la red Wi-Fi:  %s\n", ap.c_str());
  Serial.println("*  2) Abre en el navegador:  http://192.168.4.1");
  Serial.println("*  3) Elige tu Wi-Fi y pon los datos de sinric.pro");
  Serial.println("**************************************************************");
}

static void atenderPortal() {
  dns.processNextRequest();
  servidor.handleClient();
  digitalWrite(PIN_ESTADO, (millis() / 150) % 2);
  if (WiFi.softAPgetStationNum() > 0) portalDesde = millis();   // alguien está configurando
  if (ajustes.configurado() && millis() - portalDesde > PORTAL_TIMEOUT_MS) {
    registrar("[PORTAL] Nadie configuro en 5 minutos: reintento con lo guardado.");
    delay(200);
    ESP.restart();
  }
  delay(1);
}

// ---------- Página local: http://micasa.local/ ----------
static const char PAGINA_LOCAL[] PROGMEM = R"HTML(
<title>Mi casa</title>
<div class=c><h1>🏠 Mi casa</h1><p id=e>Conectando...</p>
<button class=g id=puerta>🚪 Puerta</button>
<button class=g id=luz>💡 Luz</button>
<label>Depuración (lo que está pasando)</label><div id=deb></div>
<button class=g onclick="location.href='/config'">⚙️ Configuración</button></div>
<script>
var n=0,up=0,E={},$=function(i){return document.getElementById(i)},T={puerta:['🚪 Puerta cerrada','🚪 Puerta abierta'],luz:['💡 Luz apagada','💡 Luz encendida']};
function linea(t){var d=document.createElement('div');d.textContent=t;$('deb').appendChild(d);while($('deb').children.length>150)$('deb').removeChild($('deb').firstChild);$('deb').scrollTop=1e6}
Object.keys(T).forEach(function(k){$(k).onclick=function(){
  fetch('/orden',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'llave='+LLAVE+'&d='+k+'&v='+(E[k]?0:1)}).then(function(r){if(r.status==403)location.reload();else leer()})}});
function leer(){return fetch('/datos?desde='+n,{cache:'no-store'}).then(function(r){return r.json()}).then(function(d){
  if(d.up<up){location.reload();return}
  up=d.up;if(d.n>n){d.lineas.forEach(linea);n=d.n}
  E=d;Object.keys(T).forEach(function(k){$(k).textContent=T[k][d[k]?1:0];$(k).className=d[k]?'on':'g'});
  $('e').textContent=d.nube?'🟢 Conectado a Google por Sinric Pro':'🟠 Sin conexión con Sinric Pro (los botones sí funcionan)';
 }).catch(function(){$('e').textContent='⚪ Sin conexión con el ESP32, reintentando...'})}
leer();setInterval(leer,1500);
</script>
)HTML";

static void paginaLocal() {
  servidor.sendHeader("Cache-Control", "no-store");
  servidor.send(200, "text/html", String(FPSTR(ESTILO)) + "<script>var LLAVE='" + llaveFormulario() + "'</script>" + FPSTR(PAGINA_LOCAL));
}

static void datosLocal() {
  uint32_t desde = strtoul(servidor.arg("desde").c_str(), nullptr, 10);
  uint32_t masVieja = regTotal > LINEAS_REGISTRO ? regTotal - LINEAS_REGISTRO : 0;
  if (desde < masVieja || desde > regTotal) desde = masVieja;
  String j = "{\"up\":" + String(millis() / 1000) + ",\"n\":" + String(regTotal);
  j += ",\"nube\":" + String(SinricPro.isConnected() ? "true" : "false");
  j += ",\"puerta\":" + String(puertaPct);
  j += ",\"luz\":" + String(luzOn ? 1 : 0) + ",\"lineas\":[";
  for (uint32_t i = desde; i < regTotal; i++) {
    if (i > desde) j += ",";
    j += "\"" + jsonEscapar(regLineas[i % LINEAS_REGISTRO]) + "\"";
  }
  j += "]}";
  servidor.sendHeader("Cache-Control", "no-store");
  servidor.send(200, "application/json", j);
}

static void ordenLocal() {
  if (servidor.arg("llave") != llaveFormulario()) { servidor.send(403, "text/plain", "Recarga la pagina"); return; }
  String d = servidor.arg("d");
  bool v = servidor.arg("v") == "1";
  registrar("[WEB] %s = %d", d.c_str(), v);
  if (d == "puerta")    { moverPuerta(v ? 100 : 0); avisarPuerta = true; }
  else if (d == "luz")  { ponerLuz(v); avisarLuz = true; }
  else { servidor.send(400, "text/plain", "Dispositivo desconocido"); return; }
  servidor.send(200, "text/plain", "ok");
}

static void iniciarPaginaLocal() {
  servidor.on("/", HTTP_GET, paginaLocal);
  servidor.on("/datos", HTTP_GET, datosLocal);
  servidor.on("/orden", HTTP_POST, ordenLocal);
  servidor.on("/config", HTTP_GET, paginaPortal);
  servidor.on("/guardar", HTTP_POST, guardarPortal);
  servidor.begin();
}
