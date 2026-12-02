# Biblioteca CoriotMQTT

Biblioteca para establecer una conexión MQTT, publicar datos y recibir mensajes
mediante suscripción. No administra
WiFi ni otra conexión de red: recibe un objeto Arduino `Client` ya conectado.

## Dependencias

Instala `PubSubClient` de Nick O'Leary desde el gestor de bibliotecas del
Arduino IDE. El ejemplo usa además `WiFi`, incluida con el paquete ESP32.

## Uso

1. Copia la carpeta `Biblioteca` dentro de la carpeta `libraries` de Arduino,
   renombrándola como `CoriotMQTT`.
2. Reinicia el Arduino IDE.
3. Abre `EjemploCoriotMQTT.ino`.
4. Configura el nombre y la contraseña de tu red WiFi.
5. Selecciona una placa ESP32, compila y carga el programa.

El ejemplo conecta el ESP32 al WiFi y publica una vez el dato fijo
`{"valor":42}` en `prueba/datos`.

Para recibir comandos CORIOT abre `EjemploRecibirComandos.ino`. Este ejemplo se
suscribe a `coriot/{codigoAplicacion}/commands`, persiste temporizadores en la
memoria NVS del ESP32, ejecuta el actuador y confirma el resultado. Requiere
además la biblioteca `ArduinoJson`.

La suscripción configurada mediante `subscribe()` se restaura automáticamente
después de una reconexión MQTT. Debe llamarse `loop()` continuamente para que
PubSubClient pueda entregar los mensajes al callback.
