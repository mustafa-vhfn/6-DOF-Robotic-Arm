#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <SoftwareSerial.h>
#include <FS.h>
#include <LittleFS.h>

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

ESP8266WebServer server(80);

const int rxPin = D6;
const int txPin = D7;
SoftwareSerial ArduinoSerial(rxPin, txPin);

void handleRoot() {
  File file = LittleFS.open("/index.html", "r");
  if (!file) {
    server.send(500, "text/plain", "index.html file not found");
    return;
  }
  String html = file.readString();
  file.close();
  html.replace("%IPADDRESS%", WiFi.localIP().toString());
  server.send(200, "text/html", html);
}

void handleSetServo() {
  if (server.hasArg("joint") && server.hasArg("angle")) {
    int joint = server.arg("joint").toInt();
    int angle = constrain(server.arg("angle").toInt(), 0, 180);

    String command = "J" + String(joint) + ":" + String(angle);
    ArduinoSerial.println(command);

    Serial.println(">> " + command);
    server.send(200, "text/plain", command);
  } else {
    server.send(400, "text/plain", "Missing parameters");
  }
}

void handleReset() {
  for (int i = 1; i <= 6; i++) {
    String command = "J" + String(i) + ":90";
    ArduinoSerial.println(command);
    delay(10);
  }
  server.send(200, "text/plain", "✅ All servos reset to 90°");
}

void setup() {
  Serial.begin(115200);
  ArduinoSerial.begin(9600);

  if (!LittleFS.begin()) {
    Serial.println("❌ LittleFS error");
    return;
  }

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connected!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/setServo", handleSetServo);
  server.on("/reset", handleReset);
  server.serveStatic("/", LittleFS, "/");
  server.begin();
  Serial.println("✅ Server started");
}

void loop() {
  server.handleClient();
}
