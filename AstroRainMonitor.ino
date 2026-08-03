#include <WiFi.h>
#include <WiFiManager.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>


// ============================
// TELEGRAM
// ============================

#define BOT_TOKEN "TU_TOKEN"
#define CHAT_ID "TU_CHAT_ID"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);


// ============================
// HYDREON RG-15 UART
// ============================

#define RG15_RX 16
#define RG15_TX 17

HardwareSerial RG15Serial(2);


// ============================
// CONFIGURACION LLUVIA
// ============================

// Ignorar valores pequeños de ruido
#define RAIN_THRESHOLD 0.05


// Primeros 3 minutos
unsigned long intervaloAlarmaInicial = 10UL * 1000UL;

// Duración de alarma intensa
unsigned long duracionAlarmaInicial = 3UL * 60UL * 1000UL;


// Después de 3 minutos
unsigned long intervaloReporte = 20UL * 60UL * 1000UL;


// Tiempo sin lluvia para declarar fin
unsigned long tiempoFinLluvia = 5UL * 60UL * 1000UL;



// ============================
// VARIABLES
// ============================

bool lloviendo = false;

unsigned long inicioLluvia = 0;
unsigned long ultimoMensaje = 0;
unsigned long ultimaLluvia = 0;


float intensidad = 0;
float acumuladoEvento = 0;
float acumuladoTotal = 0;



// ============================
// SETUP
// ============================

void setup() {


  Serial.begin(115200);
  delay(1000);


  Serial.println();
  Serial.println("============================");
  Serial.println("Astro Rain Monitor");
  Serial.println("============================");


  // RG-15
  RG15Serial.begin(9600, SERIAL_8N1, RG15_RX, RG15_TX);



  // WIFI

  WiFiManager wm;

  Serial.println("Conectando WiFi...");


  if (!wm.autoConnect("ESP32-Rain-Setup")) {

    Serial.println("Error WiFi");
    ESP.restart();

  }


  Serial.println("WiFi conectado");

  Serial.print("IP: ");
  Serial.println(WiFi.localIP());


  // Telegram

  client.setInsecure();


  bot.sendMessage(
    CHAT_ID,
    "🌧️ Astro Rain Monitor iniciado\nESP32 conectada correctamente",
    ""
  );


}



// ============================
// LOOP
// ============================

void loop() {


  leerRG15();



  // ============================
  // DETECCION DE LLUVIA
  // ============================


  if (intensidad > RAIN_THRESHOLD) {


    ultimaLluvia = millis();



    // Primera detección

    if (!lloviendo) {


      lloviendo = true;

      inicioLluvia = millis();

      ultimoMensaje = millis();


      String mensaje =
      "🚨🚨 LLUVIA DETECTADA 🚨🚨\n\n";

      mensaje += "Protege el telescopio inmediatamente.\n\n";

      mensaje += "Intensidad: ";
      mensaje += intensidad;
      mensaje += " iph\n";

      mensaje += "Acumulado evento: ";
      mensaje += acumuladoEvento;
      mensaje += " in";


      bot.sendMessage(CHAT_ID, mensaje, "");


      Serial.println("Alerta inicial enviada");

    }



    // ============================
    // MENSAJES REPETITIVOS
    // ============================


    unsigned long tiempoLluvia =
    millis() - inicioLluvia;



    // Primeros 3 minutos

    if (tiempoLluvia < duracionAlarmaInicial) {


      if (millis() - ultimoMensaje >= intervaloAlarmaInicial) {


        String mensaje =
        "🚨 ALERTA DE LLUVIA ACTIVA 🚨\n\n";

        mensaje += "La lluvia continúa.\n";

        mensaje += "Intensidad: ";
        mensaje += intensidad;
        mensaje += " iph";


        bot.sendMessage(CHAT_ID, mensaje, "");


        ultimoMensaje = millis();

      }

    }



    // Después de 3 minutos

    else {


      if (millis() - ultimoMensaje >= intervaloReporte) {


        String mensaje =
        "🌧️ Lluvia continúa\n\n";


        mensaje += "Intensidad: ";
        mensaje += intensidad;
        mensaje += " iph\n";


        mensaje += "Evento: ";
        mensaje += acumuladoEvento;
        mensaje += " in\n";


        mensaje += "Total: ";
        mensaje += acumuladoTotal;
        mensaje += " in";


        bot.sendMessage(CHAT_ID, mensaje, "");


        ultimoMensaje = millis();

      }

    }

  }




  // ============================
  // FIN DE LLUVIA
  // ============================


  if (lloviendo &&
      millis() - ultimaLluvia > tiempoFinLluvia) {



    lloviendo = false;



    String mensaje =
    "☀️ LLUVIA TERMINADA\n\n";


    mensaje += "Acumulado del evento: ";

    mensaje += acumuladoEvento;

    mensaje += " in";


    bot.sendMessage(CHAT_ID, mensaje, "");


    Serial.println("Fin de lluvia enviado");


  }



  delay(1000);

}



// ============================
// LEER RG-15
// ============================

void leerRG15() {


  if (RG15Serial.available()) {


    String datos =
    RG15Serial.readStringUntil('\n');


    Serial.println(datos);



    int pEvento = datos.indexOf("EventAcc");
    int pTotal = datos.indexOf("TotalAcc");
    int pInt = datos.indexOf("RInt");



    if (pEvento > 0 &&
        pTotal > 0 &&
        pInt > 0) {



      String sInt =
      datos.substring(pInt + 5);


      intensidad =
      sInt.substring(0,
      sInt.indexOf("iph")).toFloat();



      String sEvento =
      datos.substring(pEvento + 8);


      acumuladoEvento =
      sEvento.substring(0,
      sEvento.indexOf("in")).toFloat();



      String sTotal =
      datos.substring(pTotal + 8);


      acumuladoTotal =
      sTotal.substring(0,
      sTotal.indexOf("in")).toFloat();



      Serial.print("Intensidad: ");
      Serial.println(intensidad);


    }

  }

}
