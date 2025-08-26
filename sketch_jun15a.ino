#include <Keypad.h>

//#include <SoftwareSerial.h>
#include <ESP32Servo.h>

#define PIR_PIN 15      // פין לחיישן תנועה
#define BUZZER_PIN 33   // פין לזמזם
#define SERVO_PIN 13    // פין לסרוו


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


Servo doorServo;

const String correctCode = "161"; // קוד לפתיחת דלת
String inputCode = "";
bool doorOpening = false;
unsigned long doorOpenTime = 0;
unsigned long lastMotionTime = 0;
unsigned long motionCooldown = 8000; // כמה זמן לחכות בין התראות (במילישניות)
void setup() {
  Serial.begin(115200);
 
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  doorServo.attach(SERVO_PIN);

  doorServo.write(0); // דלת סגורה
}

void loop() {
  handleKeypad();
  handlePIR();
   handleDoorClose(); // בודק אם הגיע הזמן לסגור
}

void handleKeypad() {
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key pressed: ");
    Serial.println(key);

    if (key == '#') { // סיום קוד
      if (inputCode == correctCode) {
        openDoor();
      } else {
        Serial.println("Wrong code!");
        // אפשר להוסיף זמזום קצר לשגיאה
        buzzShort();
      }
      inputCode = "";
    } else if (key == '*') { // איפוס קוד
      inputCode = "";
    } else if (key >= '0' && key <= '9') {
      inputCode += key;
    }
  }
}

void openDoor() {
  if (!doorOpening) {
    Serial.println("Correct code! Opening door...");
    doorServo.write(90);
    doorOpening = true;
    doorOpenTime = millis();
    doorOpening = true;
  }
}

void handleDoorClose() {
  if (doorOpening && millis() - doorOpenTime >= 5000) {
    doorServo.write(0); // סגור דלת

    doorOpening = false;
    Serial.println("Door closed.");
  }}

void handlePIR() {
    int motion = digitalRead(PIR_PIN);
  unsigned long now = millis();

  if (motion == HIGH && now - lastMotionTime > motionCooldown) {
    Serial.println("Motion detected! Alarm!");
    buzzShort();
    lastMotionTime = now;
  }

}
  void buzzShort() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200); // זמזום קצר
  digitalWrite(BUZZER_PIN, LOW);
}



