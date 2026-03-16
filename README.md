# Práctica 3 – Parte A

## Servidor Web con ESP32 (WiFi)

### Asignatura

Procesadores Digitales

### Autor

Jaume Gracià Moya

---

# 1. Objetivo de la práctica

El objetivo de esta práctica es comprender el funcionamiento de la conectividad **WiFi en la ESP32** y la creación de un **servidor web básico** utilizando el microcontrolador.

En esta parte de la práctica se implementa un **Web Server** en la ESP32 que permite visualizar una página web desde un navegador conectado a la misma red.

---

# 2. Funcionamiento del sistema

La ESP32 se conecta a una red WiFi existente utilizando el modo **Station (STA)**.
Una vez establecida la conexión, el microcontrolador crea un **servidor HTTP en el puerto 80**.

Cuando un cliente (ordenador o móvil) accede a la dirección IP asignada a la ESP32, el servidor responde enviando una página HTML.

La página contiene un pequeño ejemplo de **JavaScript** que permite mostrar la **fecha y hora actual** al pulsar un botón.

### Flujo de funcionamiento

1. La ESP32 inicia la comunicación serie.
2. Se conecta a la red WiFi definida en el código.
3. El router asigna una dirección IP al dispositivo.
4. Se inicia el servidor web.
5. Un cliente accede a la IP desde un navegador.
6. La ESP32 envía la página HTML al cliente.

---

# 3. Hardware utilizado

* ESP32-S3 DevKitC-1
* Ordenador con Visual Studio Code
* PlatformIO
* Conexión WiFi

---

# 4. Software utilizado

* Visual Studio Code
* PlatformIO
* Framework Arduino para ESP32
* Navegador web

---

# 5. Código implementado

El siguiente código implementa la conexión WiFi y la creación del servidor web en la ESP32.

```cpp
#include <WiFi.h>
#include <WebServer.h>

// SSID & Password
const char* ssid = "JeyTri";
const char* password = "77777777";

WebServer server(80);

void handle_root();

void setup() {

  Serial.begin(115200);

  Serial.println("Try Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected successfully");
  Serial.print("Got IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handle_root);

  server.begin();

  Serial.println("HTTP server started");

  delay(100);
}

void loop() {
  server.handleClient();
}

String HTML = "<!DOCTYPE html>\
<html>\
<body>\
<h1>My First JavaScript</h1>\
<button type=\"button\" onclick=\"document.getElementById('demo').innerHTML = Date()\">\
Click me to display Date and Time.\
</button>\
<p id=\"demo\"></p>\
</body>\
</html>";

void handle_root() {
  server.send(200, "text/html", HTML);
}
```

---

# 6. Acceso al servidor web

Una vez cargado el programa en la ESP32, en el **monitor serie** se muestra la dirección IP asignada por el router.

Ejemplo:

```
WiFi connected successfully
Got IP: 192.168.1.47
HTTP server started
```

Para acceder a la página web basta con abrir un navegador e introducir:

```
http://192.168.1.47
```

---

# 7. Resultado obtenido

Al acceder a la dirección IP de la ESP32 desde el navegador se muestra la página web generada por el microcontrolador.

La página contiene:

* Un título HTML
* Un botón interactivo
* Un script JavaScript que muestra la fecha y hora

Cuando el usuario pulsa el botón, se actualiza el contenido del párrafo con la fecha y hora actual.

---

# 8. Conclusión

En esta práctica se ha aprendido a:

* Conectar la ESP32 a una red WiFi.
* Implementar un servidor web básico.
* Enviar contenido HTML desde un microcontrolador.
* Acceder al servidor desde un navegador.

Este ejercicio demuestra cómo la ESP32 puede funcionar como un **servidor web embebido**, permitiendo desarrollar aplicaciones de control y monitorización a través de Internet o redes locales.

---

# Repositorio

Este repositorio contiene el código de la **Práctica 3 – Parte A** de la asignatura de Procesadores Digitales.

---
