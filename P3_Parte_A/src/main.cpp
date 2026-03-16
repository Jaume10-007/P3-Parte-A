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

