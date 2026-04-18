#include <WiFi.h>
#include <WebServer.h>

#define ENA   25
#define ENB   26
#define IN_1  27
#define IN_2  14
#define IN_3  12
#define IN_4  13

WebServer server(80);

String command;
int speedCar = 200; // 0–255 for ESP32 PWM

const char* ssid = "ESP32_Car";

// PWM Channels
#define CH1 0
#define CH2 1

void setup() {
  Serial.begin(115200);

  pinMode(IN_1, OUTPUT);
  pinMode(IN_2, OUTPUT);
  pinMode(IN_3, OUTPUT);
  pinMode(IN_4, OUTPUT);

  // Setup PWM
  ledcSetup(CH1, 1000, 8); // channel, freq, resolution
  ledcSetup(CH2, 1000, 8);

  ledcAttachPin(ENA, CH1);
  ledcAttachPin(ENB, CH2);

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

  ledcWrite(CH1, speedCar);
  ledcWrite(CH2, speedCar);
}

void backward() {
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);

  ledcWrite(CH1, speedCar);
  ledcWrite(CH2, speedCar);
}

void left() {
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, HIGH);
  digitalWrite(IN_3, HIGH);
  digitalWrite(IN_4, LOW);

  ledcWrite(CH1, speedCar);
  ledcWrite(CH2, speedCar);
}

void right() {
  digitalWrite(IN_1, HIGH);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, HIGH);

  ledcWrite(CH1, speedCar);
  ledcWrite(CH2, speedCar);
}

void stopCar() {
  digitalWrite(IN_1, LOW);
  digitalWrite(IN_2, LOW);
  digitalWrite(IN_3, LOW);
  digitalWrite(IN_4, LOW);

  ledcWrite(CH1, 0);
  ledcWrite(CH2, 0);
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

    // Speed control (0–255)
    else if (command == "0") speedCar = 100;
    else if (command == "5") speedCar = 180;
    else if (command == "9") speedCar = 255;

    Serial.println(command);
  }
}

// ================= WEB =================

void handleRoot() {
  server.send(200, "text/plain", "ESP32 Car Ready");
}