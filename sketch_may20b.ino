
// קוד לקבלת מיקום GPS ברכיב (Arduino לדוגמה)
#include <TinyGPS++.h>
#include <SoftwareSerial.h>
#include <WiFi.h>
#include <WebServer.h>

// פרטי רשת WiFi
const char* ssid = "RACHELICOMPUTER 7066";
const char* password = "588F2<m9";

TinyGPSPlus gps;
SoftwareSerial ss(2, 0); // RX, TX

WebServer server(80);

// משתנים למיקום
double latitude = 31.7683;
double longitude =  35.2137;

void setup() {
    Serial.begin(9600);
    ss.begin(9600);
      WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  // הגדרת נתיב /location
  server.on("/location", []() {
    String response;
    if (gps.location.isValid()) {
      response = "{ \"lat\": " + String(latitude, 6) + ", \"lng\": " + String(longitude, 6) + " }";
    } else {
      response = "{ \"error\": \"No valid GPS fix yet\" }";
    }
    server.sendHeader("Access-Control-Allow-Origin", "*");

    server.send(200, "application/json", response);
  });

  server.begin();
}

void loop() {
     server.handleClient();
    while (ss.available() > 0) {
        gps.encode(ss.read());
        if (gps.location.isUpdated()) {
             latitude = gps.location.lat();
             longitude = gps.location.lng();
             Serial.println("GPS: ");
             Serial.println(latitude, 6);
             Serial.print(", ");
             Serial.println(longitude, 6);
            // שלח את הקואורדינטות לאפליקציה
        }
    }
}
