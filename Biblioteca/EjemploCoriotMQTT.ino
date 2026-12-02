#include <WiFi.h>
#include "CoriotMQTT.h"

// Instala la biblioteca "PubSubClient" desde el gestor de bibliotecas.
const char* WIFI_SSID = "NOMBRE_DE_TU_WIFI";
const char* WIFI_PASSWORD = "CLAVE_DE_TU_WIFI";

const char* MQTT_HOST = "emqx.coriotlab.co";
const uint16_t MQTT_PORT = 1883;
const char* MQTT_TOPIC = "prueba/datos";

WiFiClient networkClient;
CoriotMQTT mqtt(
    networkClient, MQTT_HOST, MQTT_PORT, "esp32-ejemplo-coriot");

bool datoEnviado = false;

void setup() {
  Serial.begin(115200);
  delay(500);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Conectando al WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("WiFi conectado. IP: ");
  Serial.println(WiFi.localIP());

  // Si el broker exige autenticación, descomenta y configura esta línea:
  // mqtt.setCredentials("usuario", "contraseña");

  mqtt.begin();
}

void loop() {
  // Es necesario llamar loop() continuamente para mantener la conexión.
  mqtt.loop();

  if (mqtt.connected() && !datoEnviado) {
    const char* datoEjemplo = "{\"valor\":42}";
    if (mqtt.publish(MQTT_TOPIC, datoEjemplo)) {
      datoEnviado = true;
      Serial.print("Publicado en ");
      Serial.print(MQTT_TOPIC);
      Serial.print(": ");
      Serial.println(datoEjemplo);
    }
  }
}
