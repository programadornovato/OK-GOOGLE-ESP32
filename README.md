# OK GOOGLE CON ESP32 🚪📱 — «Ok Google, abre la puerta»

## 🎥 Video del proyecto

👉 **Muy pronto en el canal de YouTube Programador Novato.**

> 🧪 **En pruebas:** en una placa real ya se conecta al Wi-Fi y a Sinric Pro. Falta terminar de probar la voz, el servo y el LED.

Controla una **puerta** (servo) y una **luz** (LED) con la voz desde tu **celular Android**. Sin micrófono, sin bocina inteligente y **sin programar**.

**Tu celular → Google Home → Sinric Pro → ESP32**

> Proyecto educativo independiente; no es un producto de Google ni de Sinric Pro.

## 🧰 Materiales

| Componente | Notas |
|---|---|
| ESP32 de 38 pines (WROOM-32) | También sirve el de 30 pines: ahí 5V dice VIN |
| Servomotor SG90 | La puerta |
| LED y resistencia de 220 Ω | La luz |
| Celular Android con Google Home | Con "Ok Google" activado |

## 🔌 Conexiones

👉 **[Ver la presentación paso a paso](https://programadornovato.github.io/OK-GOOGLE-ESP32/PRESENTACION_OK_GOOGLE_ESP32.html)** (Enter = siguiente, ← = atrás, F = pantalla completa).

![Diagrama de conexiones](diagrama.png)

| Componente | Pin | ESP32 |
|---|---|---|
| Servo SG90 | señal / V+ / GND | **G23** / 5V / GND (junto a G23) |
| LED | + (con 220 Ω) / − | **G18** / GND (junto a G19) |

> ⚠️ **CMD está junto a 5V**: lee el nombre antes de conectar. No uses CMD, CLK ni SD0 a SD3, son de la memoria del ESP32.

Si el ESP32 se reinicia al mover la puerta, alimenta el servo con una fuente externa de 5 V / 2 A y une los GND.

## ⚡ Grabar el firmware

1. Abre **https://esptool.spacehuhn.com** (Chrome o Edge) y pulsa **Connect**.
2. Pulsa **Erase**.
3. Dirección **`0x0`**, elige [`firmware.bin`](https://github.com/programadornovato/OK-GOOGLE-ESP32/raw/main/firmware/firmware.bin) y pulsa **Program**.
4. **Disconnect** y presiona **EN**.

Grabarlo de nuevo borra el Wi-Fi y las claves guardadas.

## ☁️ Sinric Pro (gratis hasta 3 dispositivos)

1. Crea tu cuenta en **https://sinric.pro**.
2. En **Devices → Add Device** crea:

| Nombre | Tipo |
|---|---|
| Puerta | **Blinds** (es el que entiende «abre» y «cierra») |
| Luz | Switch |

3. Copia en un bloc de notas, en este orden: **App Key**, **App Secret** (en *Credentials*) y los **Device ID** de la puerta y la luz.

> 🔒 Son las llaves de tu casa: no las compartas ni las enseñes en capturas.

## 📱 Configurar

1. Conéctate a la red **`MiCasa-XXXX`** y abre **http://192.168.4.1**.
2. Elige tu Wi-Fi (**2.4 GHz**), escribe la contraseña y pega tus notas en **Pegar todo junto**.
3. Guarda y espera a que el **LED azul quede fijo**.
4. En la app **Google Home**: Agregar → *Funciona con Google Home* → **Sinric Pro** → inicia sesión.

¿Agregaste dispositivos después? Di: *«Ok Google, sincroniza mis dispositivos»*.

| LED azul | Significa |
|---|---|
| Parpadeo rápido | Modo configuración |
| Parpadeo lento | Conectando |
| Fijo | Listo |

Para volver a configurar, abre **http://micasa.local/config** o mantén presionado **BOOT** 3 segundos. La contraseña y el App Secret guardados se ven como `**********`.

## 🗣️ Qué decir

- «Ok Google, abre la puerta» · «cierra la puerta» · «abre la puerta al 50 por ciento»
- «Ok Google, prende la luz» · «apaga la luz»
- «Ok Google, **ya llegué**»: se crea como rutina en Google Home → Automatizaciones.

También hay botones y mensajes de depuración en **http://micasa.local**. Cualquiera conectado a tu Wi-Fi puede usarlos.

## 🩺 Problemas comunes

| Síntoma | Solución |
|---|---|
| El LED azul nunca queda fijo | Revisa App Key, App Secret, los Device ID y tu internet |
| Google no encuentra los dispositivos | «Ok Google, sincroniza mis dispositivos» |
| Funcionan los botones pero no la voz | Revisa que Google Home use la misma cuenta de Sinric Pro |
| Se reinicia al mover la puerta | Fuente externa de 5 V para el servo |

## ⚠️ Seguridad

Es una maqueta. La puerta usa el tipo *Blinds* para no pedir PIN. **No lo uses así en una puerta real**: ahí usa el tipo *Lock* con PIN. Al encender, el ESP32 cierra la puerta y apaga la luz.

## 🛠️ Compilar

`compilar.bat` compila `fuente/OK_GOOGLE_ESP32` y genera `firmware/firmware.bin`. Usa SinricPro 5.1.1, WebSockets 2.7.2 y ArduinoJson 7.4.3, instaladas en `C:\xz\esp32cam` sin tocar tu Arduino IDE.

---

Hecho por **Programador Novato** 🧡
