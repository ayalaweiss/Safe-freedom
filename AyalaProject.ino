#include <WiFi.h>
#include <WebServer.h>
#include <Keypad.h>
#include <ESP32Servo.h>

#define PIR_PIN 15
#define BUZZER_PIN 33
#define SERVO_PIN 13

// *** החליפי לנתוני ה-WiFi שלך ***

const char* ssid = "racheli213"; // החלף בשם הרשת שלך
const char* password = "rg8462498";

// === מערכת בקרה ===
WebServer server(80);
WiFiClient clientEvent;
bool systemEnabled = false;

// === סרוו ודלת ===
Servo doorServo;
bool doorOpening = false;
unsigned long doorOpenTime = 0;

// === PIR ===
unsigned long lastMotionTime = 0;
unsigned long motionCooldown = 8000;

// === מקלדת ===
const int ROW_NUM = 4;
const int COLUMN_NUM = 4;
char keys[ROW_NUM][COLUMN_NUM] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
byte pin_rows[ROW_NUM] = {12, 14, 27, 26};
byte pin_column[COLUMN_NUM] = {5, 18, 19, 21};
Keypad keypad = Keypad(makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM);

const String correctCode = "161";
String inputCode = "";

void sendCorsHeaders() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "*");
}
// === הגדרה ראשונית ===
void setup() {
  Serial.begin(115200);
  Serial.println("📡 Connecting to WiFi...");
  // חיבור לרשת
  
  delay(1000);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  Serial.println(WiFi.localIP());

  // פינים
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // סרוו
  doorServo.setPeriodHertz(50);
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);

  // Routes
  server.on("/start", HTTP_GET, []() {
    sendCorsHeaders();
    systemEnabled = true;
    server.send(200, "application/json", "{\"status\":\"system enabled\"}");
  });

  server.on("/events", HTTP_GET, []() {
    sendCorsHeaders();
    clientEvent = server.client();
    clientEvent.println("HTTP/1.1 200 OK");
    clientEvent.println("Content-Type: text/event-stream");
    clientEvent.println("Cache-Control: no-cache");
    clientEvent.println("Connection: keep-alive");
    clientEvent.println();
  });
  server.onNotFound([]() {
  if (server.method() == HTTP_OPTIONS) {
    sendCorsHeaders();
    server.send(204); // No Content
  } else {
    server.send(404, "text/plain", "Not Found");
  }
});

  server.begin();
}

// === לולאה ===
void loop() {
  server.handleClient();

  if (systemEnabled) {
    handleKeypad();
    handlePIR();
    handleDoorClose();
  }
}

// === מקלדת ===
void handleKeypad() {
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key pressed: ");
    Serial.println(key);

    if (key == '#') {
      if (inputCode == correctCode) {
        openDoor();
      } else {
        Serial.println("Wrong code!");
        buzzShort();
      }
      inputCode = "";
    } else if (key == '*') {
      inputCode = "";
    } else if (key >= '0' && key <= '9') {
      inputCode += key;
    }
  }
}

// === פתיחה וסגירה ===
void openDoor() {
  if (!doorOpening) {
    Serial.println("Correct code! Opening door...");
    doorServo.write(90);
    doorOpening = true;
    doorOpenTime = millis();
  }
}

void handleDoorClose() {
  if (doorOpening && millis() - doorOpenTime >= 5000) {
    doorServo.write(0);
    doorOpening = false;
    Serial.println("Door closed.");
  }
}

// === חיישן תנועה ===
void handlePIR() {
  int motion = digitalRead(PIR_PIN);
  unsigned long now = millis();

  if (motion == HIGH && now - lastMotionTime > motionCooldown) {
    Serial.println("Motion detected! Alarm!");
    notifyClient("Motion detected!");
    buzzShort();
    lastMotionTime = now;
  }
}

// === באז קצר ===
void buzzShort() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
}

// === שליחת התראה ללקוח ב-SSE ===
void notifyClient(const String& message) {
  if (clientEvent && clientEvent.connected()) {
    clientEvent.print("data: ");
    clientEvent.print(message);
    clientEvent.print("\n\n");
  }
}
