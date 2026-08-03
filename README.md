# AstroRainMonitor

Sistema de detección de lluvia para proteger telescopios, observatorios remotos e instrumentos astronómicos utilizando un sensor Hydreon RG-15, un ESP32 y notificaciones automáticas mediante Telegram.

## 🎥 Video del Proyecto

https://youtu.be/QByHzh8ODHI

## 🚀 Características

- Detección temprana de lluvia mediante sensor óptico profesional Hydreon RG-15.
- Alertas instantáneas por Telegram.
- Seguimiento continuo del evento de lluvia.
- Notificación de finalización de lluvia.
- Configuración WiFi sencilla mediante WiFiManager.
- Ideal para observatorios remotos y sistemas de astrofotografía automatizados.

## 📦 Componentes Utilizados

### Hydreon RG-15 Optical Rain Gauge

https://www.ebay.com/itm/388868504119

### ESP32 DevKit V1

https://www.amazon.com/dp/B0718T232Z?ref_=pe_125775000_1044873430_t_fed_asin_title&th=1

### Placa expansora

https://www.aliexpress.us/item/3256806873167924.html?spm=a2g0o.order_list.order_list_main.37.124f1802Z0tamt&gatewayAdapt=glo2usa

## 🔌 Conexiones

```text
RG-15 TX  -> ESP32 GPIO16
RG-15 RX  -> ESP32 GPIO17
RG-15 GND -> ESP32 GND
RG-15 VCC -> Alimentación adecuada
```

## 📱 Configuración de Telegram

1. Instalar Telegram.
2. Buscar y abrir BotFather.
3. Crear un nuevo bot usando:

```text
/newbot
```

4. Guardar el BOT TOKEN proporcionado por Telegram.
5. Buscar userinfobot.
6. Obtener el CHAT ID.
7. Abrir el bot creado y pulsar Start.

## 💻 Código Fuente

El sketch principal se encuentra en:

```text
AstroRainMonitor.ino
```

Antes de compilar, sustituya:

```cpp
#define BOT_TOKEN "TU_TOKEN"
#define CHAT_ID "TU_CHAT_ID"
```

por sus propios datos de Telegram.

## 🛠 Instalación Arduino IDE

Descargar Arduino IDE:

https://www.arduino.cc/en/software

Instalar soporte ESP32 añadiendo:

```text
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
```

en:

```text
File → Preferences → Additional Boards Manager URLs
```

## 🔧 Driver USB ESP32

https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers

## 🌦 Funcionamiento

Cuando el sensor RG-15 detecta lluvia:

1. El ESP32 recibe los datos vía UART.
2. Se activa una alerta inmediata.
3. Se envía una notificación a Telegram.
4. Se generan recordatorios periódicos mientras continúa la lluvia.
5. Se envía un mensaje cuando la lluvia termina.

## 🌌 Aplicaciones

- Observatorios remotos.
- Astrofotografía automatizada.
- Protección de telescopios.
- Protección de cámaras astronómicas.
- Estaciones meteorológicas astronómicas.
- Automatización de techos y cúpulas.

## ⭐ Apoya el Proyecto

Si este proyecto te resulta útil, considera darle una estrella (Star) al repositorio y suscribirte al canal de YouTube.
