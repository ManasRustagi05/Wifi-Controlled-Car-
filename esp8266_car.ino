#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define ENA   D5
#define ENB   D6
#define IN_1  D1
#define IN_2  D2
#define IN_3  D7
#define IN_4  D8

ESP8266WebServer server(80);

String command;
int speedCar = 800;

const char* ssid = "Wifi Car1";

void setup() {
  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  WiFi.softAP(ssid);
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.begin();
}

// ================= MOTOR =================

void forward() {
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);

  analogWrite(ENA, speedCar);
  analogWrite(ENB, speedCar);
}

void backward() {
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);

  analogWrite(ENA, speedCar);
  analogWrite(ENB, speedCar);
}

void left() {
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);
}

void right() {
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);
}

void stopCar() {
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW);
}

// ================= LOOP =================

void loop() {
  server.handleClient();

  if (server.hasArg("State")) {
    command = server.arg("State");

    if (command == "F") forward();
    else if (command == "B") backward();
    else if (command == "L") left();
    else if (command == "R") right();
    else if (command == "S") stopCar();

    Serial.println(command);
  }
}

// ================= WEB =================

void handleRoot() {
  server.send(200, "text/plain", "Car Ready");
}