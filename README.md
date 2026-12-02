# CoriotMQTT

Biblioteca para Arduino que permite conectar una placa ESP32 a un broker MQTT,
publicar datos y recibir mensajes mediante suscripciones. No administra la red:
utiliza un objeto `Client` ya conectado, como `WiFiClient`.

## Estructura

```text
CoriotMQTT/
├── src/                       # Código de la biblioteca
├── examples/                  # Ejemplos visibles desde Arduino IDE
│   ├── EjemploCoriotMQTT/
│   └── EjemploRecibirComandos/
├── library.properties         # Metadatos Arduino
└── README.md
```

## Requisitos

- Arduino IDE 2.x.
- Placa ESP32 instalada desde el gestor de tarjetas.
- Biblioteca **PubSubClient** de Nick O'Leary.
- **ArduinoJson**, para los ejemplos de telemetría y comandos.

## Instalación en Arduino IDE

1. Descarga este repositorio y asegúrate de que la carpeta se llame
   `CoriotMQTT`.
2. Copia la carpeta completa en la carpeta `libraries` de Arduino:
   - macOS: `~/Documents/Arduino/libraries/`
   - Windows: `Documentos/Arduino/libraries/`
   - Linux: `~/Arduino/libraries/`
3. En Arduino IDE abre **Programa > Incluir librería > Gestionar bibliotecas**.
4. Instala **PubSubClient**. Instala también **ArduinoJson** si usarás el
   ejemplo de comandos.
5. Reinicia Arduino IDE.

## Configuración y primer uso

1. Abre **Archivo > Ejemplos > Ejemplos de bibliotecas > CoriotMQTT >
   EjemploCoriotMQTT**.
2. Configura la red WiFi en el ejemplo:

   ```cpp
   const char* WIFI_SSID = "NOMBRE_DE_TU_WIFI";
   const char* WIFI_PASSWORD = "CLAVE_DE_TU_WIFI";
   ```

3. Revisa el broker, puerto y tópico:

   ```cpp
   const char* MQTT_HOST = "emqx.coriotlab.co";
   const uint16_t MQTT_PORT = 1883;
   const char* MQTT_TOPIC = "prueba/datos";
   ```

4. Si el broker exige autenticación, configura antes de `begin()`:

   ```cpp
   mqtt.setCredentials("usuario", "contraseña");
   ```

5. Selecciona tu placa ESP32 y el puerto en **Herramientas**, pulsa **Subir**
   y abre el monitor serial a `115200` baudios.

El ejemplo publica periódicamente telemetría CORIOT en
`coriot/{APPLICATION_CODE}/{DATA_TYPE}`.

Debes reemplazar `APPLICATION_CODE` por el código de la aplicación creado en
la plataforma y `DEVICE_CODE` por el código exacto del dispositivo registrado
en esa aplicación. `DATA_TYPE` identifica el tipo de telemetría, por ejemplo
`agua_calidad`. El dispositivo se identifica mediante `DEVICE_CODE` dentro del
JSON publicado.

Las mediciones de ejemplo (`water_ph` y `water_turb`) deben reemplazarse por
las lecturas reales de los sensores.

## Uso básico

```cpp
#include <WiFi.h>
#include <CoriotMQTT.h>

WiFiClient networkClient;
CoriotMQTT mqtt(networkClient, "emqx.coriotlab.co", 1883,
               "esp32-coriot-01");

void setup() {
  // Conectar WiFi antes de iniciar MQTT.
  mqtt.begin();
}

void loop() {
  mqtt.loop();
  mqtt.publish("prueba/datos", "{\"temperatura\":25}");
  delay(10000);
}
```

Debes llamar continuamente a `mqtt.loop()` para mantener la conexión,
gestionar reconexiones y entregar mensajes al callback.

## Recepción de mensajes

```cpp
void recibir(char* topic, uint8_t* payload, unsigned int length) {
  // Procesar el mensaje recibido.
}

void setup() {
  mqtt.setMessageCallback(recibir);
  mqtt.begin();
  mqtt.subscribe("prueba/comandos", 1);
}
```

La suscripción se restaura automáticamente después de una reconexión MQTT.

`EjemploRecibirComandos` muestra además cómo recibir comandos JSON CORIOT,
persistir temporizadores en NVS y controlar un actuador. Configura allí
`WIFI_SSID`, `WIFI_PASSWORD`, `APPLICATION_CODE`, `PUMP_CODE` y `PUMP_PIN`.

## API principal

`begin()`, `loop()`, `connected()`, `publish()`, `setCredentials()`,
`setMessageCallback()`, `subscribe()`, `unsubscribe()` y
`setReconnectInterval()`.

## Licencia

Agrega aquí la licencia del proyecto si corresponde.
